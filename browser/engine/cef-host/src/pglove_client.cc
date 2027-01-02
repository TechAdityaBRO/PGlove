#include "pglove_client.h"

#include <cstddef>
#include <string>
#include <utility>

#include "include/cef_app.h"
#include "include/cef_browser.h"
#include "include/cef_frame.h"
#include "include/cef_request.h"
#include "include/cef_resource_request_handler.h"
#include "include/wrapper/cef_helpers.h"

extern "C" bool pglove_url_is_http(const char* url, std::size_t len);

extern "C" int pglove_adblock_should_block(
    const char* url,
    const char* source_url,
    const char* request_type,
    const char* method);

namespace {
int g_open_browser_count = 0;

std::string ResourceTypeName(CefRequest::ResourceType type) {
  switch (type) {
    case RT_MAIN_FRAME: return "document";
    case RT_SUB_FRAME: return "subdocument";
    case RT_STYLESHEET: return "stylesheet";
    case RT_SCRIPT: return "script";
    case RT_IMAGE:
    case RT_FAVICON: return "image";
    case RT_FONT_RESOURCE: return "font";
    case RT_OBJECT: return "object";
    case RT_MEDIA: return "media";
    case RT_WORKER:
    case RT_SHARED_WORKER:
    case RT_SERVICE_WORKER: return "script";
    case RT_XHR: return "xmlhttprequest";
    case RT_PING: return "ping";
    case RT_CSP_REPORT: return "csp";
    case RT_PLUGIN_RESOURCE: return "object";
    case RT_PREFETCH:
    case RT_SUB_RESOURCE:
    default: return "other";
  }
}

class PGloveAdblockRequestHandler final : public CefResourceRequestHandler {
 public:
  explicit PGloveAdblockRequestHandler(std::string request_initiator)
      : request_initiator_(std::move(request_initiator)) {}

  ReturnValue OnBeforeResourceLoad(
      CefRefPtr<CefBrowser> browser,
      CefRefPtr<CefFrame> frame,
      CefRefPtr<CefRequest> request,
      CefRefPtr<CefCallback> callback) override {
    CEF_REQUIRE_IO_THREAD();
    (void)browser;
    (void)callback;
    if (!request) return RV_CONTINUE;

    const std::string url = request->GetURL().ToString();
    if (url.empty() || url.size() > 16 * 1024 ||
        !pglove_url_is_http(url.data(), url.size())) {
      return RV_CONTINUE;
    }

    // Prefer Chromium's explicit initiator, then the originating frame, then
    // the first-party cookie context. Referrers can be intentionally stripped
    // and are not a reliable substitute for request-origin attribution.
    std::string source_url = request_initiator_;
    if (source_url.empty() && frame) source_url = frame->GetURL().ToString();
    if (source_url.empty()) {
      source_url = request->GetFirstPartyForCookies().ToString();
    }

    // Never invent a first-party source by using the destination URL itself:
    // that can change third-party filter decisions. Unknown context fails open.
    if (source_url.empty() || source_url.size() > 16 * 1024) {
      return RV_CONTINUE;
    }

    const std::string resource_type = ResourceTypeName(request->GetResourceType());
    const std::string method = request->GetMethod().ToString();
    const int decision = pglove_adblock_should_block(
        url.c_str(), source_url.c_str(), resource_type.c_str(), method.c_str());

    return decision == 1 ? RV_CANCEL : RV_CONTINUE;
  }

 private:
  const std::string request_initiator_;
  IMPLEMENT_REFCOUNTING(PGloveAdblockRequestHandler);
};
}  // namespace

void PGloveClient::SetTitleChangeCallback(TitleChangeCallback callback) {
  CEF_REQUIRE_UI_THREAD();
  title_change_callback_ = std::move(callback);
}

CefRefPtr<CefResourceRequestHandler> PGloveClient::GetResourceRequestHandler(
    CefRefPtr<CefBrowser> browser,
    CefRefPtr<CefFrame> frame,
    CefRefPtr<CefRequest> request,
    bool is_navigation,
    bool is_download,
    const CefString& request_initiator,
    bool& disable_default_handling) {
  CEF_REQUIRE_IO_THREAD();
  (void)browser;
  (void)frame;
  (void)request;
  (void)is_navigation;
  (void)is_download;
  disable_default_handling = false;
  return new PGloveAdblockRequestHandler(request_initiator.ToString());
}

void PGloveClient::OnTitleChange(CefRefPtr<CefBrowser> browser,
                                 const CefString& title) {
  CEF_REQUIRE_UI_THREAD();
  if (browser && title_change_callback_) {
    title_change_callback_(browser->GetIdentifier(), title);
  }
}

void PGloveClient::OnAfterCreated(CefRefPtr<CefBrowser> browser) {
  CEF_REQUIRE_UI_THREAD();
  ++g_open_browser_count;
}

void PGloveClient::OnBeforeClose(CefRefPtr<CefBrowser> browser) {
  CEF_REQUIRE_UI_THREAD();
  if (g_open_browser_count > 0) {
    --g_open_browser_count;
  }
  if (g_open_browser_count == 0) {
    CefQuitMessageLoop();
  }
}
