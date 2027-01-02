//! PGlove's defensive wrapper around Brave's adblock-rust engine.
//!
//! The default list is a small PGlove-maintained bootstrap list. It is not a
//! replacement for EasyList/EasyPrivacy or Brave Shields' maintained lists.
//! Filter-list updates are deliberately not fetched by this library.

use adblock::lists::ParseOptions;
use adblock::request::Request;
use adblock::{Engine, FilterSet};
use std::cell::RefCell;
use std::ffi::CStr;
use std::os::raw::c_char;

const MAX_FILTER_LIST_BYTES: usize = 4 * 1024 * 1024;
const MAX_TOTAL_FILTER_LIST_BYTES: usize = 16 * 1024 * 1024;
const MAX_URL_BYTES: usize = 16 * 1024;

const REQUEST_TYPES: &[&str] = &[
    "beacon", "csp", "document", "fetch", "font", "image", "media", "object",
    "other", "ping", "popup", "script", "stylesheet", "subdocument", "websocket",
    "xmlhttprequest",
];

const DEFAULT_FILTER_LIST: &str = include_str!("../default-filter-list.txt");

// adblock-rust 0.14 contains RefCell-backed state and is neither Send nor Sync.
// Keep one engine per CEF IO thread. RefCell is sufficient here because each
// thread owns its slot; avoid OnceLock's synchronization machinery in this FFI path.
thread_local! {
    static DEFAULT_ENGINE: RefCell<Option<FilterEngine>> = const { RefCell::new(None) };
}

/// Errors returned for invalid or oversized browser inputs.
#[derive(Debug, Clone, PartialEq, Eq)]
pub enum FilterError {
    FilterListTooLarge,
    UrlTooLarge,
    UnsupportedScheme,
    UnsupportedRequestType,
    InvalidRequest,
}

/// Compiled network filter engine. Build a new instance when filter lists change.
pub struct FilterEngine {
    engine: Engine,
}

impl FilterEngine {
    /// Compile caller-supplied filter lists into an immutable matching engine.
    pub fn from_filter_lists(lists: &[&str]) -> Result<Self, FilterError> {
        let total_bytes = lists.iter().try_fold(0usize, |total, list| {
            if list.len() > MAX_FILTER_LIST_BYTES {
                return Err(FilterError::FilterListTooLarge);
            }
            total
                .checked_add(list.len())
                .filter(|size| *size <= MAX_TOTAL_FILTER_LIST_BYTES)
                .ok_or(FilterError::FilterListTooLarge)
        })?;

        // Validate the complete input before parsing any list, so an oversized
        // aggregate is rejected without partially compiling earlier entries.
        let mut set = FilterSet::new(false);
        for list in lists {
            set.add_filter_list((*list).to_owned(), ParseOptions::default());
        }

        Ok(Self {
            engine: Engine::new_with_filter_set(set),
        })
    }

    /// Return whether a request should be blocked by the loaded network rules.
    pub fn should_block(
        &self,
        url: &str,
        source_url: &str,
        request_type: &str,
        method: &str,
    ) -> Result<bool, FilterError> {
        if url.len() > MAX_URL_BYTES || source_url.len() > MAX_URL_BYTES {
            return Err(FilterError::UrlTooLarge);
        }

        let url_scheme = url.split_once(':').map(|(scheme, _)| scheme.to_ascii_lowercase());
        let source_scheme = source_url
            .split_once(':')
            .map(|(scheme, _)| scheme.to_ascii_lowercase());

        if !matches!(url_scheme.as_deref(), Some("http" | "https"))
            || !matches!(source_scheme.as_deref(), Some("http" | "https"))
        {
            return Err(FilterError::UnsupportedScheme);
        }

        if !REQUEST_TYPES.contains(&request_type.to_ascii_lowercase().as_str()) {
            return Err(FilterError::UnsupportedRequestType);
        }

        let request = Request::new(url, source_url, request_type, method)
            .map_err(|_| FilterError::InvalidRequest)?;

        Ok(self.engine.check_network_request(&request).should_block())
    }
}

/// Check a request using PGlove's bundled bootstrap rules.
///
/// # Safety
/// Every pointer must be non-null and point to a valid NUL-terminated UTF-8
/// string for the duration of this call. CEF's std::string::c_str() satisfies
/// this contract.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn pglove_adblock_should_block(
    url: *const c_char,
    source_url: *const c_char,
    request_type: *const c_char,
    method: *const c_char,
) -> i32 {
    if url.is_null() || source_url.is_null() || request_type.is_null() || method.is_null() {
        return -1;
    }

    let (url, source_url, request_type, method) = unsafe {
        let Ok(url) = CStr::from_ptr(url).to_str() else { return -1 };
        let Ok(source_url) = CStr::from_ptr(source_url).to_str() else { return -1 };
        let Ok(request_type) = CStr::from_ptr(request_type).to_str() else { return -1 };
        let Ok(method) = CStr::from_ptr(method).to_str() else { return -1 };
        (url, source_url, request_type, method)
    };

    DEFAULT_ENGINE.with(|slot| {
        let mut slot = slot.borrow_mut();
        if slot.is_none() {
            *slot = FilterEngine::from_filter_lists(&[DEFAULT_FILTER_LIST]).ok();
        }
        let Some(engine) = slot.as_ref() else {
            return -1;
        };
        match engine.should_block(url, source_url, request_type, method) {
            Ok(true) => 1,
            Ok(false) => 0,
            Err(_) => -1,
        }
    })
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::ffi::CString;

    const TEST_FILTERS: &str = "||ads.example^\n@@||ads.example/allowed.js$script";

    #[test]
    fn blocks_matching_third_party_script() {
        let engine = FilterEngine::from_filter_lists(&[TEST_FILTERS]).unwrap();
        assert!(engine
            .should_block(
                "https://ads.example/banner.js",
                "https://news.example/",
                "script",
                "GET",
            )
            .unwrap());
    }

    #[test]
    fn honors_filter_exception() {
        let engine = FilterEngine::from_filter_lists(&[TEST_FILTERS]).unwrap();
        assert!(!engine
            .should_block(
                "https://ads.example/allowed.js",
                "https://news.example/",
                "script",
                "GET",
            )
            .unwrap());
    }

    #[test]
    fn accepts_image_requests_for_favicons_and_images() {
        let engine = FilterEngine::from_filter_lists(&["||ads.example^$image"]).unwrap();
        assert!(engine
            .should_block(
                "https://ads.example/favicon.ico",
                "https://news.example/",
                "image",
                "GET",
            )
            .unwrap());
    }

    #[test]
    fn rejects_missing_source_context() {
        let engine = FilterEngine::from_filter_lists(&[TEST_FILTERS]).unwrap();
        assert_eq!(
            engine.should_block("https://ads.example/a.js", "", "script", "GET"),
            Err(FilterError::UnsupportedScheme)
        );
    }

    #[test]
    fn rejects_non_web_schemes() {
        let engine = FilterEngine::from_filter_lists(&[TEST_FILTERS]).unwrap();
        assert_eq!(
            engine.should_block("file:///etc/passwd", "https://example.com/", "document", "GET"),
            Err(FilterError::UnsupportedScheme)
        );
    }

    #[test]
    fn rejects_unknown_request_types() {
        let engine = FilterEngine::from_filter_lists(&[TEST_FILTERS]).unwrap();
        assert_eq!(
            engine.should_block(
                "https://ads.example/a.js",
                "https://news.example/",
                "unknown-kind",
                "GET",
            ),
            Err(FilterError::UnsupportedRequestType)
        );
    }

    #[test]
    fn rejects_oversized_filter_lists() {
        let too_large = "x".repeat(MAX_FILTER_LIST_BYTES + 1);
        assert_eq!(
            FilterEngine::from_filter_lists(&[&too_large]).err(),
            Some(FilterError::FilterListTooLarge)
        );
    }

    #[test]
    fn rejects_aggregate_filter_lists_over_limit() {
        let list = "x".repeat(MAX_FILTER_LIST_BYTES);
        assert_eq!(
            FilterEngine::from_filter_lists(&[&list, &list, &list, &list, "x"]).err(),
            Some(FilterError::FilterListTooLarge)
        );
    }

    #[test]
    fn ffi_uses_bundled_default_rules() {
        let url = CString::new("https://doubleclick.net/ad.js").unwrap();
        let source = CString::new("https://publisher.example/").unwrap();
        let kind = CString::new("script").unwrap();
        let method = CString::new("GET").unwrap();
        let result = unsafe {
            pglove_adblock_should_block(
                url.as_ptr(),
                source.as_ptr(),
                kind.as_ptr(),
                method.as_ptr(),
            )
        };
        assert_eq!(result, 1);
    }
}
