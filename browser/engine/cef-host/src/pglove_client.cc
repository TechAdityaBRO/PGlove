#include "pglove_client.h"
#include "include/cef_browser.h"

void PGloveClient::OnTitleChange(CefRefPtr<CefBrowser> browser,
                                 const CefString& title) {
  // CEF Chrome runtime owns its browser window chrome and title handling.
  // Keep this callback as the extension point for PGlove's future native UI.
  (void)browser;
  (void)title;
}
