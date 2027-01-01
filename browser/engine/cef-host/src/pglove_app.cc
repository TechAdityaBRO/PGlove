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

bool IsLoopbackTorSocksEndpoint(const std::string& endpoint) {
  constexpr char kPrefix[] = "127.0.0.1:";
  if (endpoint.rfind(kPrefix, 0) != 0) return false;
  const std::string port = endpoint.substr(sizeof(kPrefix) - 1);
  if (port.empty() || port.size() > 5) return false;
  for (const char digit : port) {
    if (digit < '0' || digit > '9') return false;
  }
  const int value = std::stoi(port);
  return value > 0 && value <= 65535;
}

std::string DestinationFromInput(const CefString& input) {
  std::string value = input.ToString();
  const auto first = value.find_first_not_of(" \t\r\n");
  if (first == std::string::npos) return {};
  const auto last = value.find_last_not_of(" \t\r\n");
  value = value.substr(first, last - first + 1);
  // Address-bar input is untrusted. Only permit normal web navigation and
  // the single internal blank-page URL; never pass executable or local-file
  // schemes from typed input to CEF.
  if (value.find("://") != std::string::npos) {
    const auto separator = value.find("://");
    std::string scheme = value.substr(0, separator);
    for (char& c : scheme) {
      if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    if (scheme == "http" || scheme == "https") return value;
    return {};
  }
  if (value.rfind("about:", 0) == 0) {
    return value == "about:blank" ? value : std::string{};
  }
  // Reject dangerous URI schemes instead of turning them into search terms.
  std::string lowered = value;
  for (char& c : lowered) {
    if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
  }
  if (lowered.rfind("javascript:", 0) == 0 ||
      lowered.rfind("data:", 0) == 0 ||
      lowered.rfind("file:", 0) == 0 ||
      lowered.rfind("vbscript:", 0) == 0 ||
      lowered.rfind("chrome:", 0) == 0 ||
      lowered.rfind("devtools:", 0) == 0) {
    return {};
  }
  for (unsigned char c : value) {
    if (c < 0x20 || c == 0x7f) return {};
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
                       const std::string& initial_url,
                       bool tor_enabled)
      : active_view_(browser_view),
        client_(client),
        browser_settings_(browser_settings),
        view_delegate_(view_delegate),
        initial_url_(initial_url),
        tor_enabled_(tor_enabled) {
    tab_strip_ = CefPanel::CreatePanel(nullptr);
    toolbar_ = CefPanel::CreatePanel(nullptr);
    content_ = CefPanel::CreatePanel(nullptr);

    Tab first_tab;
    first_tab.view = browser_view;
    first_tab.button = CefLabelButton::CreateLabelButton(this, "Tab 1");
    first_tab.close_button = CefLabelButton::CreateLabelButton(this, "×");
    first_tab.button->SetBackgroundColor(0xFF287BFF);
    first_tab.close_button->SetBackgroundColor(0xFF123E7A);
    tabs_.push_back(first_tab);
    tab_strip_->AddChildView(tabs_.front().button);
    tab_strip_->AddChildView(tabs_.front().close_button);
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

    tab_strip_->SetBackgroundColor(0xFF06152F);
    toolbar_->SetBackgroundColor(0xFF082653);
    content_->SetBackgroundColor(0xFF06152F);
    address_->SetBackgroundColor(0xFF0B326D);
    back_->SetBackgroundColor(0xFF123E7A);
    forward_->SetBackgroundColor(0xFF123E7A);
    reload_->SetBackgroundColor(0xFF123E7A);
    home_->SetBackgroundColor(0xFF123E7A);
    go_->SetBackgroundColor(0xFF287BFF);
    new_tab_->SetBackgroundColor(0xFF287BFF);
  }

  void OnWindowCreated(CefRefPtr<CefWindow> window) override {
    window_ = window;
    window->SetTitle(tor_enabled_ ? "PGlove — Tor via SOCKS5" : "PGlove");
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
    CEF_REQUIRE_UI_THREAD();
    bool all_browsers_can_close = true;
    // Ask every tab to close. Checking only the active tab can leave hidden
    // renderers alive after the native window disappears.
    for (const auto& tab : tabs_) {
      const auto browser = tab.view ? tab.view->GetBrowser() : nullptr;
      if (browser && !browser->GetHost()->TryCloseBrowser()) {
        all_browsers_can_close = false;
      }
    }
    return all_browsers_can_close;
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
      if (button == tabs_[i].close_button) {
        CloseTab(i);
        return;
      }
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
    CefRefPtr<CefButton> close_button;
  };

  void CreateTab(const std::string& url) {
    CefRefPtr<CefBrowserView> view = CefBrowserView::CreateBrowserView(
        client_, url, browser_settings_, nullptr, nullptr, view_delegate_);
    if (!view) {
      LOG(ERROR) << "Failed to create a PGlove tab.";
      return;
    }
    const std::string label = "Tab " + std::to_string(next_tab_id_++);
    Tab tab;
    tab.view = view;
    tab.button = CefLabelButton::CreateLabelButton(this, label);
    tab.close_button = CefLabelButton::CreateLabelButton(this, "×");
    tab.button->SetBackgroundColor(0xFF123E7A);
    tab.close_button->SetBackgroundColor(0xFF123E7A);
    tabs_.push_back(tab);
    tab_strip_->AddChildView(tab.button);
    tab_strip_->AddChildView(tab.close_button);
    SwitchToTab(tabs_.size() - 1);
  }

  void CloseTab(std::size_t index) {
    if (index >= tabs_.size()) return;

    // Keep one usable tab in the window. Create its replacement before
    // removing the final tab so the browser window never becomes empty.
    if (tabs_.size() == 1) {
      CreateTab(kHomeUrl);
    }

    if (index >= tabs_.size()) return;
    Tab closing_tab = tabs_[index];
    const bool was_active = closing_tab.view == active_view_;

    if (was_active && content_) {
      content_->RemoveChildView(closing_tab.view);
      active_view_ = nullptr;
    }

    if (tab_strip_) {
      tab_strip_->RemoveChildView(closing_tab.button);
      tab_strip_->RemoveChildView(closing_tab.close_button);
    }

    tabs_.erase(tabs_.begin() + static_cast<std::ptrdiff_t>(index));

    // Close the underlying CEF browser, not just its Views wrapper.
    const auto browser = closing_tab.view ? closing_tab.view->GetBrowser() : nullptr;
    if (browser) {
      browser->GetHost()->CloseBrowser(true);
    }

    if (was_active && !tabs_.empty()) {
      const std::size_t next_index = index < tabs_.size() ? index : tabs_.size() - 1;
      SwitchToTab(next_index);
    }
    UpdateTabStyles();
  }

  void UpdateTabStyles() {
    for (std::size_t i = 0; i < tabs_.size(); ++i) {
      const bool selected = tabs_[i].view == active_view_;
      tabs_[i].button->SetBackgroundColor(
          selected ? 0xFF287BFF : 0xFF123E7A);
    }
  }

  void SwitchToTab(std::size_t index) {
    if (index >= tabs_.size() || tabs_[index].view == active_view_) return;

    // Hidden tabs keep their page state, but Chromium can throttle their
    // background rendering and related work instead of treating every tab as
    // an actively visible page.
    if (active_view_) {
      const auto previous_browser = active_view_->GetBrowser();
      if (previous_browser) previous_browser->GetHost()->WasHidden(true);
      content_->RemoveChildView(active_view_);
    }

    active_view_ = tabs_[index].view;
    const auto next_browser = active_view_ ? active_view_->GetBrowser() : nullptr;
    if (next_browser) next_browser->GetHost()->WasHidden(false);

    UpdateTabStyles();
    content_->AddChildView(active_view_);
    if (content_layout_) content_layout_->SetFlexForView(active_view_, 1);
  }

  CefRefPtr<CefWindow> window_;
  CefRefPtr<CefBrowserView> active_view_;
  CefRefPtr<PGloveClient> client_;
  CefBrowserSettings browser_settings_;
  CefRefPtr<CefBrowserViewDelegate> view_delegate_;
  std::string initial_url_;
  const bool tor_enabled_;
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
  std::size_t next_tab_id_ = 2;

  IMPLEMENT_REFCOUNTING(PGloveWindowDelegate);
};
}  // namespace

void PGloveApp::OnBeforeCommandLineProcessing(
    const CefString& process_type,
    CefRefPtr<CefCommandLine> command_line) {
  (void)process_type;
  if (command_line->HasSwitch("tor")) {
    std::string endpoint = command_line->GetSwitchValue("tor-socks").ToString();
    if (endpoint.empty()) endpoint = "127.0.0.1:9050";
    if (!IsLoopbackTorSocksEndpoint(endpoint)) {
      LOG(ERROR) << "Tor SOCKS endpoint must be a loopback IPv4 address and valid port; "
                 << "using a closed local endpoint to prevent direct fallback.";
      endpoint = "127.0.0.1:1";
    }
    // A single SOCKS5 proxy is configured with no DIRECT fallback. If the
    // local Tor daemon is unavailable, network requests fail instead of
    // silently leaving through the user's normal connection.
    command_line->AppendSwitchWithValue("proxy-server", "socks5://" + endpoint);
    command_line->AppendSwitchWithValue("proxy-bypass-list", "<-loopback>");
    // SOCKS5 resolves destination hostnames at the proxy. Block Chromium's
    // unrelated local DNS lookups while allowing resolution of the local
    // Tor SOCKS endpoint itself.
    command_line->AppendSwitchWithValue(
        "host-resolver-rules", "MAP * ~NOTFOUND, EXCLUDE 127.0.0.1");
    // Prevent speculative and asynchronous local DNS paths and explicitly
    // disable Secure DNS/DoH for this browser process. SOCKS5 receives the
    // destination hostname and performs the remote lookup through Tor.
    command_line->AppendSwitch("dns-prefetch-disable");
    command_line->AppendSwitch("disable-async-dns");
    command_line->AppendSwitchWithValue("disable-features", "DnsOverHttps");
    command_line->AppendSwitch("disable-background-networking");
    command_line->AppendSwitch("disable-quic");
    command_line->AppendSwitchWithValue(
        "webrtc-ip-handling-policy", "disable_non_proxied_udp");
    command_line->AppendSwitch("force-webrtc-ip-handling-policy");
    LOG(INFO) << "PGlove Tor routing enabled through local SOCKS5 endpoint "
              << endpoint;
  }
#if defined(__linux__)
  // Prefer the native Wayland backend in Hyprland/GNOME/KDE sessions when the
  // pinned CEF build provides it; Chromium can fall back to X11/XWayland.
  if (!command_line->HasSwitch("ozone-platform") &&
      !command_line->HasSwitch("ozone-platform-hint")) {
    command_line->AppendSwitchWithValue("ozone-platform-hint", "auto");
  }
#else
  (void)command_line;
#endif
}

void PGloveApp::OnContextInitialized() {
  CEF_REQUIRE_UI_THREAD();
  const auto command_line = CefCommandLine::GetGlobalCommandLine();
  std::string url = command_line->GetSwitchValue("url").ToString();
  if (url.empty()) url = kDefaultUrl;

  const bool tor_enabled = command_line->HasSwitch("tor");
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
                               view_delegate, url, tor_enabled));
}

CefRefPtr<CefClient> PGloveApp::GetDefaultClient() {
  return new PGloveClient();
}
