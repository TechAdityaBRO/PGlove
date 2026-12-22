# PGlove 2.1.0 stable release gates

**Target:** first stable release in the 2.x line  
**Current status:** NOT release-ready. This file is a tracked acceptance checklist, not evidence that any gate has passed.

PGlove v2.0.3 remains a prerelease. Do not change it to stable or publish a v2.1.0 tag until the required gates below have evidence attached.

## 1. Desktop browser experience

- [ ] Replace the CEF Chrome-runtime window with PGlove-owned browser chrome.
- [ ] Connect address/search, back, forward, reload, home and tab controls to the native browser.
- [ ] Add a narrow, validated UI/native IPC bridge; reject malformed and untrusted page-origin messages.
- [ ] Implement tab create, switch, close and lifecycle cleanup.
- [ ] Implement downloads with destination selection and safe failure handling.
- [ ] Implement bookmarks and history with clear-data controls.
- [ ] Implement permission prompts and per-site settings.
- [ ] Verify popup, new-window, file download and external protocol behavior.

## 2. Android

- [ ] Verify the release APK installs and launches on supported Android versions.
- [ ] Test navigation, tab lifecycle, process recreation, downloads and permission prompts.
- [ ] Ensure the UI reports WebView/provider limitations accurately.
- [ ] Keep anonymous/Tor mode unavailable until its isolated-process routing and leak tests pass.

## 3. Privacy and security

- [ ] Implement request filtering with maintained, integrity-checked filter lists.
- [ ] Add per-site exceptions and a visible protection status.
- [ ] Add HTTPS upgrade behavior with safe failure handling.
- [ ] Test cookie/storage controls and clear-browsing-data behavior.
- [ ] Complete security review of the native/UI bridge and download handling.
- [ ] Do not advertise Tor or anonymity until a real Tor service is integrated and DNS, IPv6, WebSocket, redirect and fallback leak tests pass.
- [ ] Keep Tor mode fail-closed: never silently fall back to a direct connection.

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
- [ ] Publish v2.1.0 as a non-prerelease only after all mandatory gates are checked and reviewed.

## Release policy

A successful compile or package upload is not a browser acceptance test. A checklist item may be checked only when its implementation and test evidence are present in the repository or linked CI artifacts. If a feature is intentionally deferred, remove it from release claims and document the limitation; do not imply it is available.

**Release owner sign-off:** pending  
**Stable tag:** not created  
