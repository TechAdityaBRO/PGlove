//! PGlove's small, defensive wrapper around Brave's adblock-rust engine.
//!
//! This crate deliberately accepts filter-list text from the caller. It does not
//! download remote lists, execute filter resources, or change browser traffic.
//! A native CEF/Android adapter must be added and tested before blocking is active.

use adblock::lists::ParseOptions;
use adblock::request::Request;
use adblock::{Engine, FilterSet};

const MAX_FILTER_LIST_BYTES: usize = 4 * 1024 * 1024;
const MAX_URL_BYTES: usize = 16 * 1024;

const REQUEST_TYPES: &[&str] = &[
    "beacon", "csp", "document", "fetch", "font", "image", "media", "object",
    "other", "ping", "popup", "script", "stylesheet", "subdocument", "websocket",
    "xmlhttprequest",
];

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
    ///
    /// Filter lists are treated as untrusted input and size-limited before parsing.
    /// The caller is responsible for authenticating and updating list contents.
    pub fn from_filter_lists(lists: &[&str]) -> Result<Self, FilterError> {
        let mut set = FilterSet::new(false);

        for list in lists {
            if list.len() > MAX_FILTER_LIST_BYTES {
                return Err(FilterError::FilterListTooLarge);
            }
            set.add_filter_list((*list).to_owned(), ParseOptions::default());
        }

        Ok(Self {
            engine: Engine::new_with_filter_set(set),
        })
    }

    /// Return whether a request should be blocked by the loaded network rules.
    ///
    /// Only HTTP(S) requests are considered. Invalid inputs return an error so
    /// the browser adapter can make an explicit, documented decision rather
    /// than silently treating malformed input as a successful match.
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

#[cfg(test)]
mod tests {
    use super::*;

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
}
