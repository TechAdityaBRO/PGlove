#include "pglove_app.h"
#include "pglove_client.h"

#include <string>

#include "include/cef_browser.h"
#include "include/cef_command_line.h"
#include "include/base/cef_logging.h"
#include "include/views/cef_box_layout.h"
#include "include/views/cef_browser_view.h"
#include "include/views/cef_button.h"
#include "include/views/cef_button_delegate.h"
#include "include/views/cef_label_button.h"
#include "include/views/cef_panel.h"
#include "include/views/cef_textfield.h"
#include "include/views/cef_window.h"
#include "include/wrapper/cef_helpers.h"

namespace {
constexpr char kDefaultUrl[] = "https://www.google.com";
constexpr char kHomeUrl[] = "about:blank";

std::string DestinationFromInput(const CefString& input) {
  std::string value = input.ToString();
  const auto first = value.find_first_not_of(" \t\r\n");
  if (first == std::string::npos) return {};
  const auto last = value.find_last_not_of(" \t\r\n");
  value = value.substr(first, last - first + 1);
  if (value.find("://") != std::string::npos ||
      value.rfind("about:", 0) == 0) {
    return value;
  }
  if (value.find(' ') == std::string::npos &&
      value.find('.') != std::string::npos) {
    return "https://" + value;
  }
  // Search terms are sent to the configured search provider as a URL query.
  std::string encoded;
  for (unsigned char c : value) {
    if (c == ' ') {
      encoded += '+';
    } else if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
               (c >= '0' && c <= '9') || c == '-' || c == '_' ||
               c == '.' || c == '~') {
      encoded += static_cast<char>(c);
    } else {
      constexpr char hex[] = "0123456789ABCDEF";
      encoded += '%';
      encoded += hex[c >> 4];
      encoded += hex[c & 15];
    }
  }
  return "https://www.google.com/search?q=" + encoded;
}

class PGloveWindowDelegate final : public CefWindowDelegate,
                                   public CefButtonDelegate {
 public:
  explicit PGloveWindowDelegate(CefRefPtr<CefBrowserView> browser_view)
      : browser_view_(browser_view) {
    toolbar_ = CefPanel::CreatePanel(nullptr);
    back_ = CefLabelButton::CreateLabelButton(this, "Back");
    forward_ = CefButton::CreateLabelButton(this, "Forward");
    reload_ = CefButton::CreateLabelButton(this, "Reload");
    home_ = CefButton::CreateLabelButton(this, "Home");
    address_ = CefTextfield::CreateTextfield(nullptr);
    go_ = CefButton::CreateLabelButton(this, "Go");

    toolbar_->AddChildView(back_);
    toolbar_->AddChildView(forward_);
    toolbar_->AddChildView(reload_);
    toolbar_->AddChildView(home_);
    toolbar_->AddChildView(address_);
    toolbar_->AddChildView(go_);

    CefBoxLayoutSettings toolbar_settings;
    toolbar_settings.horizontal = true;
    toolbar_settings.inside_border_insets = CefInsets(8, 10, 8, 10);
    toolbar_settings.between_child_spacing = 8;
    toolbar_settings.cross_axis_alignment = CEF_AXIS_ALIGNMENT_CENTER;
    auto toolbar_layout = toolbar_->SetToBoxLayout(toolbar_settings);
    toolbar_layout->SetFlexForView(address_, 1);
  }

  void OnWindowCreated(CefRefPtr<CefWindow> window) override {
    window_ = window;
    window->SetTitle("PGlove");
    window->AddChildView(toolbar_);
    window->AddChildView(browser_view_);

    CefBoxLayoutSettings root_settings;
    root_settings.horizontal = false;
    root_settings.between_child_spacing = 0;
    root_settings.cross_axis_alignment = CEF_AXIS_ALIGNMENT_STRETCH;
    auto root_layout = window->SetToBoxLayout(root_settings);
    root_layout->SetFlexForView(browser_view_, 1);
    window->Show();
    address_->SetText(kDefaultUrl);
  }

  void OnWindowDestroyed(CefRefPtr<CefWindow> window) override {
    window_ = nullptr;
    browser_view_ = nullptr;
    toolbar_ = nullptr;
  }

  bool CanClose(CefRefPtr<CefWindow> window) override {
    const auto browser = browser_view_ ? browser_view_->GetBrowser() : nullptr;
    return !browser || browser->GetHost()->TryCloseBrowser();
  }

  CefSize GetPreferredSize(CefRefPtr<CefView> view) override {
    return CefSize(1280, 820);
  }

  cef_runtime_style_t GetWindowRuntimeStyle() override {
    return CEF_RUNTIME_STYLE_ALLOY;
  }

  void OnButtonPressed(CefRefPtr<CefButton> button) override {
    CEF_REQUIRE_UI_THREAD();
    const auto browser = browser_view_ ? browser_view_->GetBrowser() : nullptr;
    if (!browser) return;

    if (button == back_) {
      if (browser->CanGoBack()) browser->GoBack();
    } else if (button == forward_) {
      if (browser->CanGoForward()) browser->GoForward();
    } else if (button == reload_) {
      browser->Reload();
    } else if (button == home_) {
      browser->GetMainFrame()->LoadURL(kHomeUrl);
      address_->SetText(kHomeUrl);
    } else if (button == go_) {
      const std::string destination = DestinationFromInput(address_->GetText());
      if (!destination.empty()) {
        browser->GetMainFrame()->LoadURL(destination);
        address_->SetText(destination);
      }
    }
  }

 private:
  CefRefPtr<CefWindow> window_;
  CefRefPtr<CefBrowserView> browser_view_;
  CefRefPtr<CefPanel> toolbar_;
  CefRefPtr<CefButton> back_;
  CefRefPtr<CefButton> forward_;
  CefRefPtr<CefButton> reload_;
  CefRefPtr<CefButton> home_;
  CefRefPtr<CefTextfield> address_;
  CefRefPtr<CefButton> go_;

  IMPLEMENT_REFCOUNTING(PGloveWindowDelegate);
};

class PGloveBrowserViewDelegate final : public CefBrowserViewDelegate {
 public:
  cef_runtime_style_t GetBrowserRuntimeStyle() override {
    return CEF_RUNTIME_STYLE_ALLOY;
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

  CefRefPtr<CefBrowserView> browser_view = CefBrowserView::CreateBrowserView(
      client, url, browser_settings, nullptr, nullptr, view_delegate);
  if (!browser_view) {
    LOG(ERROR) << "Failed to create the PGlove browser view.";
    CefQuitMessageLoop();
    return;
  }
  CefWindow::CreateTopLevelWindow(new PGloveWindowDelegate(browser_view));
}

CefRefPtr<CefClient> PGloveApp::GetDefaultClient() {
  return new PGloveClient();
}
