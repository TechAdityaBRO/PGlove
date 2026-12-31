# PGlove 2.1.0 stable release gates

**Target:** first stable release in the 2.x line  
**Current status:** NOT release-ready. This checklist records acceptance evidence; a passing compile alone is not a release sign-off.

PGlove v2.0.12 remains a prerelease. Do not create a stable v2.1.0 tag until all mandatory gates below have evidence attached and the release owner has reviewed them.

## 1. Desktop browser experience

- [x] Replace the CEF Chrome-runtime window with PGlove-owned Alloy-style browser chrome.
- [x] Connect address/search, back, forward, reload, home, tab creation and tab switching to the native browser.
- [x] Implement per-tab close controls, close the underlying CEF browser, keep a replacement tab when the last tab closes, and request closure of every tab on window shutdown.
- [ ] Validate tab close with beforeunload handlers, multiple tabs, last-tab replacement and window shutdown on every supported desktop platform.
- [ ] Implement session restore.
- [ ] Add a narrow, validated UI/native IPC bridge; reject malformed and untrusted page-origin messages.
- [ ] Implement downloads with destination selection and safe failure handling.
- [ ] Implement bookmarks and history with clear-data controls.
- [ ] Implement permission prompts and per-site settings.
- [ ] Verify popup, new-window, file download and external protocol behavior.

## 2. Android

- [x] Implement multiple independent WebView tabs with tab switching and close controls.
- [x] Restore open tab URLs and the selected tab after activity recreation.
- [x] Add HTTP/HTTPS downloads through Android DownloadManager with sanitized filenames.
- [ ] Verify the release APK installs and launches on supported Android versions.
- [ ] Test navigation, tab lifecycle, process recreation, downloads and permission prompts on real devices.
- [ ] Ensure the UI reports WebView/provider limitations accurately.
- [ ] Android Tor routing is not supported; do not display a Tor mode control on Android.

## 3. Privacy and security

- [x] Connect Brave's adblock-rust matching engine to desktop CEF resource requests with a small bundled starter list.
- [ ] Add maintained, integrity-checked filter-list updates, per-site exceptions and a visible protection status.
- [ ] Add HTTPS upgrade behavior with safe failure handling.
- [ ] Test cookie/storage controls and clear-browsing-data behavior.
- [ ] Complete security review of the native/UI bridge and download handling.
- [x] Add desktop CEF SOCKS5 routing behind `--tor`, with a loopback-only endpoint, no configured direct-proxy fallback, QUIC disabled and WebRTC non-proxied UDP restricted.
- [x] Add an end-to-end verifier that checks the SOCKS5 route against check.torproject.org.
- [ ] Verify the route through a real Tor daemon on Windows, Linux and macOS.
- [ ] Test DNS, IPv6, WebSocket, redirects, downloads and all non-browser network paths for leaks or direct fallback.
- [ ] Add a managed Tor daemon lifecycle and hardened browser isolation before considering Tor Browser-like privacy claims.
- [ ] Never advertise full anonymity or Tor Browser parity.

## 4. Engine and performance

- [ ] Record exact CEF/Chromium versions and verified distribution provenance.
- [ ] Confirm engine compatibility before considering any Thorium-derived CEF build; do not mix binaries from different distributions.
- [ ] Run repeatable Speedometer, JetStream and MotionMark tests on documented hardware/software.
- [ ] Record startup, memory, CPU and responsiveness baselines; do not claim improvements without comparable measurements.
- [ ] Confirm sandbox remains enabled on supported desktop platforms.

## 5. Build, packaging and release

- [ ] Build Windows, Linux and macOS packages from clean CI environments.
- [ ] Build and validate the Android release APK.
- [ ] Launch each desktop package on a clean supported machine and complete HTTPS navigation smoke tests.
- [ ] Verify installer/uninstaller behavior and required runtime files.
- [ ] Generate SHA-256 checksums and verify them against uploaded artifacts.
- [ ] Review licenses, notices, crash behavior and release notes.
- [ ] Run the full automated test suite; attach CI run links and manual test evidence.
- [ ] Capture a screenshot and short video by installing and launching the actual Windows package in CI; attach the generated media to the PR and README.
- [ ] Publish v2.1.0 as a non-prerelease only after all mandatory gates are checked and reviewed.

## Release policy

If a feature is intentionally deferred, remove it from release claims and document the limitation. Never imply that a private tab is Tor anonymity, that a starter blocklist equals full Brave Shields, or that successful compilation proves browser stability.

**Release owner sign-off:** pending  
**Stable tag:** not created  
