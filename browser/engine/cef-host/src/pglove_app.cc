#include "pglove_app.h"
#include "pglove_client.h"

#include <string>

#include "include/cef_browser.h"
#include "include/cef_command_line.h"
#include "include/base/cef_logging.h"
#include "include/views/cef_browser_view.h"
#include "include/views/cef_window.h"
#include "include/wrapper/cef_helpers.h"

namespace {
constexpr char kDefaultUrl[] = "https://www.google.com";

class PGloveWindowDelegate final : public CefWindowDelegate {
 public:
  explicit PGloveWindowDelegate(CefRefPtr<CefBrowserView> browser_view)
      : browser_view_(browser_view) {}

  void OnWindowCreated(CefRefPtr<CefWindow> window) override {
    window->AddChildView(browser_view_);
    window->Show();
  }
  void OnWindowDestroyed(CefRefPtr<CefWindow> window) override {
    browser_view_ = nullptr;
  }
  bool CanClose(CefRefPtr<CefWindow> window) override {
    const auto browser = browser_view_ ? browser_view_->GetBrowser() : nullptr;
    return !browser || browser->GetHost()->TryCloseBrowser();
  }
  CefSize GetPreferredSize(CefRefPtr<CefView> view) override {
    return CefSize(1280, 820);
  }
  cef_runtime_style_t GetWindowRuntimeStyle() override {
    return CEF_RUNTIME_STYLE_CHROME;
  }
 private:
  CefRefPtr<CefBrowserView> browser_view_;
  IMPLEMENT_REFCOUNTING(PGloveWindowDelegate);
};

class PGloveBrowserViewDelegate final : public CefBrowserViewDelegate {
 public:
  cef_runtime_style_t GetBrowserRuntimeStyle() override {
    return CEF_RUNTIME_STYLE_CHROME;
  }
 private:
  IMPLEMENT_REFCOUNTING(PGloveBrowserViewDelegate);
};
}  // namespace

void PGloveApp::OnContextInitialized() {
  CEF_REQUIRE_UI_THREAD();
  const auto command_line = CefCommandLine::GetGlobalCommandLine();
  std::string url = command_line->GetSwitchValue("url").ToString();
  if (url.empty()) url = kDefaultUrl;

  CefBrowserSettings browser_settings;
  CefRefPtr<PGloveClient> client(new PGloveClient());
  CefRefPtr<CefBrowserViewDelegate> view_delegate(
      new PGloveBrowserViewDelegate());

  // CEF Chrome runtime provides Chromium's browser UI for this engine
  // integration milestone. PGlove branding and product features follow later.
  CefRefPtr<CefBrowserView> browser_view = CefBrowserView::CreateBrowserView(
      client, url, browser_settings, nullptr, nullptr, view_delegate);
  if (!browser_view) {
    LOG(ERROR) << "Failed to create the PGlove Chromium browser view.";
    CefQuitMessageLoop();
    return;
  }
  CefWindow::CreateTopLevelWindow(new PGloveWindowDelegate(browser_view));
}

CefRefPtr<CefClient> PGloveApp::GetDefaultClient() {
  return new PGloveClient();
}
