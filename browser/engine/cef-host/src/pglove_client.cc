#include "pglove_client.h"

#include "include/cef_app.h"
#include "include/cef_browser.h"
#include "include/wrapper/cef_helpers.h"

namespace {
// CEF calls these lifecycle callbacks on the UI thread. Keep a process-wide
// count because popup windows may use a separate PGloveClient instance.
int g_open_browser_count = 0;
}  // namespace

void PGloveClient::OnTitleChange(CefRefPtr<CefBrowser> browser,
                                 const CefString& title) {
  // CEF Chrome runtime owns its browser window chrome and title handling.
  // Keep this callback as the extension point for PGlove's future native UI.
  (void)browser;
  (void)title;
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
