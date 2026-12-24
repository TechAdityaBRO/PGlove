#include "pglove_app.h"
#include "pglove_client.h"

#include <cstddef>
#include <string>
#include <vector>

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

class PGloveBrowserViewDelegate final : public CefBrowserViewDelegate {
 public:
  cef_runtime_style_t GetBrowserRuntimeStyle() override {
    return CEF_RUNTIME_STYLE_ALLOY;
  }
 private:
  IMPLEMENT_REFCOUNTING(PGloveBrowserViewDelegate);
};

class PGloveWindowDelegate final : public CefWindowDelegate,
                                   public CefButtonDelegate {
 public:
  PGloveWindowDelegate(CefRefPtr<CefBrowserView> browser_view,
                       CefRefPtr<PGloveClient> client,
                       const CefBrowserSettings& browser_settings,
                       CefRefPtr<CefBrowserViewDelegate> view_delegate,
                       const std::string& initial_url)
      : active_view_(browser_view),
        client_(client),
        browser_settings_(browser_settings),
        view_delegate_(view_delegate),
        initial_url_(initial_url) {
    tab_strip_ = CefPanel::CreatePanel(nullptr);
    toolbar_ = CefPanel::CreatePanel(nullptr);
    content_ = CefPanel::CreatePanel(nullptr);

    tabs_.push_back({browser_view, CefLabelButton::CreateLabelButton(this, "Tab 1")});
    tabs_.front().button->SetBackgroundColor(0xFFB8F36B);
    tab_strip_->AddChildView(tabs_.front().button);
    new_tab_ = CefLabelButton::CreateLabelButton(this, "+");
    tab_strip_->AddChildView(new_tab_);

    back_ = CefLabelButton::CreateLabelButton(this, "‹");
    forward_ = CefLabelButton::CreateLabelButton(this, "›");
    reload_ = CefLabelButton::CreateLabelButton(this, "↻");
    home_ = CefLabelButton::CreateLabelButton(this, "Home");
    address_ = CefTextfield::CreateTextfield(nullptr);
    go_ = CefLabelButton::CreateLabelButton(this, "Go");

    toolbar_->AddChildView(back_);
    toolbar_->AddChildView(forward_);
    toolbar_->AddChildView(reload_);
    toolbar_->AddChildView(home_);
    toolbar_->AddChildView(address_);
    toolbar_->AddChildView(go_);

    CefBoxLayoutSettings tab_settings;
    tab_settings.horizontal = true;
    tab_settings.inside_border_insets = CefInsets(7, 10, 4, 10);
    tab_settings.between_child_spacing = 6;
    tab_strip_->SetToBoxLayout(tab_settings);

    CefBoxLayoutSettings toolbar_settings;
    toolbar_settings.horizontal = true;
    toolbar_settings.inside_border_insets = CefInsets(7, 10, 8, 10);
    toolbar_settings.between_child_spacing = 7;
    toolbar_settings.cross_axis_alignment = CEF_AXIS_ALIGNMENT_CENTER;
    auto toolbar_layout = toolbar_->SetToBoxLayout(toolbar_settings);
    toolbar_layout->SetFlexForView(address_, 1);

    CefBoxLayoutSettings content_settings;
    content_settings.horizontal = false;
    content_layout_ = content_->SetToBoxLayout(content_settings);

    tab_strip_->SetBackgroundColor(0xFF0B111A);
    toolbar_->SetBackgroundColor(0xFF111B27);
    content_->SetBackgroundColor(0xFF0B111A);
    address_->SetBackgroundColor(0xFF1B2736);
    back_->SetBackgroundColor(0xFF202D3E);
    forward_->SetBackgroundColor(0xFF202D3E);
    reload_->SetBackgroundColor(0xFF202D3E);
    home_->SetBackgroundColor(0xFF202D3E);
    go_->SetBackgroundColor(0xFFB8F36B);
    new_tab_->SetBackgroundColor(0xFFB8F36B);
  }

  void OnWindowCreated(CefRefPtr<CefWindow> window) override {
    window_ = window;
    window->SetTitle("PGlove");
    window->AddChildView(tab_strip_);
    window->AddChildView(toolbar_);
    window->AddChildView(content_);
    content_->AddChildView(active_view_);
    if (content_layout_) content_layout_->SetFlexForView(active_view_, 1);

    CefBoxLayoutSettings root_settings;
    root_settings.horizontal = false;
    root_settings.between_child_spacing = 0;
    root_settings.cross_axis_alignment = CEF_AXIS_ALIGNMENT_STRETCH;
    auto root_layout = window->SetToBoxLayout(root_settings);
    root_layout->SetFlexForView(content_, 1);
    address_->SetText(initial_url_);
    window->Show();
  }

  void OnWindowDestroyed(CefRefPtr<CefWindow> window) override {
    window_ = nullptr;
    active_view_ = nullptr;
    content_ = nullptr;
    toolbar_ = nullptr;
    tab_strip_ = nullptr;
    tabs_.clear();
  }

  bool CanClose(CefRefPtr<CefWindow> window) override {
    const auto browser = active_view_ ? active_view_->GetBrowser() : nullptr;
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
    if (button == new_tab_) {
      CreateTab(kHomeUrl);
      return;
    }
    for (std::size_t i = 0; i < tabs_.size(); ++i) {
      if (button == tabs_[i].button) {
        SwitchToTab(i);
        return;
      }
    }

    const auto browser = active_view_ ? active_view_->GetBrowser() : nullptr;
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
  struct Tab {
    CefRefPtr<CefBrowserView> view;
    CefRefPtr<CefButton> button;
  };

  void CreateTab(const std::string& url) {
    CefRefPtr<CefBrowserView> view = CefBrowserView::CreateBrowserView(
        client_, url, browser_settings_, nullptr, nullptr, view_delegate_);
    if (!view) {
      LOG(ERROR) << "Failed to create a PGlove tab.";
      return;
    }
    const std::string label = "Tab " + std::to_string(tabs_.size() + 1);
    CefRefPtr<CefButton> tab_button =
        CefLabelButton::CreateLabelButton(this, label);
    tabs_.push_back({view, tab_button});
    tab_strip_->AddChildView(tab_button);
    SwitchToTab(tabs_.size() - 1);
  }

  void SwitchToTab(std::size_t index) {
    if (index >= tabs_.size() || tabs_[index].view == active_view_) return;
    if (active_view_) content_->RemoveChildView(active_view_);
    active_view_ = tabs_[index].view;
    for (size_t i = 0; i < tabs_.size(); ++i) {
      tabs_[i].button->SetBackgroundColor(
          i == index ? 0xFFB8F36B : 0xFF202D3E);
    }
    content_->AddChildView(active_view_);
    if (content_layout_) content_layout_->SetFlexForView(active_view_, 1);
  }

  CefRefPtr<CefWindow> window_;
  CefRefPtr<CefBrowserView> active_view_;
  CefRefPtr<PGloveClient> client_;
  CefBrowserSettings browser_settings_;
  CefRefPtr<CefBrowserViewDelegate> view_delegate_;
  std::string initial_url_;
  CefRefPtr<CefPanel> tab_strip_;
  CefRefPtr<CefPanel> toolbar_;
  CefRefPtr<CefPanel> content_;
  CefRefPtr<CefBoxLayout> content_layout_;
  CefRefPtr<CefButton> new_tab_;
  CefRefPtr<CefButton> back_;
  CefRefPtr<CefButton> forward_;
  CefRefPtr<CefButton> reload_;
  CefRefPtr<CefButton> home_;
  CefRefPtr<CefTextfield> address_;
  CefRefPtr<CefButton> go_;
  std::vector<Tab> tabs_;

  IMPLEMENT_REFCOUNTING(PGloveWindowDelegate);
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
  CefWindow::CreateTopLevelWindow(
      new PGloveWindowDelegate(browser_view, client, browser_settings,
                               view_delegate, url));
}

CefRefPtr<CefClient> PGloveApp::GetDefaultClient() {
  return new PGloveClient();
}
