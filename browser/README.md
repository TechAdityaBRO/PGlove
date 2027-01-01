# PGlove Browser

This directory contains the in-repository browser application work for
[TechAdityaBRO/PGlove](https://github.com/TechAdityaBRO/PGlove).

## Implementation status

**The desktop CEF host now has native navigation controls and an initial
multi-tab implementation.** Cross-platform CI builds are required before this
change is considered validated. The custom HTML/CSS start page is still a
separate prototype and is not connected to the native CEF host.

Current source:

- `engine/cef-host/`: native C++ CEF host, native tab strip, browser-process startup, subprocess dispatch and sandbox bootstrap.
- `engine/cef-host/CEF_VERSION.txt`: CEF/Chromium version baseline for the integration.
- `engine/cef-runtime-checker/`: Rust command-line validator for staged CEF runtime files.
- `dart-tooling/`: optional Rust bridge to a separately installed Dart SDK; staged beside the desktop browser.
- `dart/`: Dart-to-JavaScript and Dart-to-Wasm compiler smoke fixture plus platform support notes.
- `engine/zig-fastpath/`: allocation-free Zig URL-scheme fast path linked into Windows, Linux and macOS native hosts.
- `ui/`: responsive HTML/CSS/JavaScript browser start-page prototype with platform-aware visual tokens; native bridge integration remains future work.
- `ui/PLATFORM_DESIGN.md`: cross-platform UX rules based on WinUI/Fluent, macOS HIG and Linux desktop conventions.
- `platform/windows/`: .NET 8 C# runtime diagnostic helper.
- `tools/validate_runtime.py`: Python runtime inventory and SHA-256 manifest generator.
- `scripts/`: PowerShell and CMD development helpers.

## Real Chromium engine

The native host uses an official CEF binary distribution. CI builds Windows x64,
Linux x64 and macOS x64 Release packages. CEF embeds Chromium and runs browser,
renderer and GPU processes. The Windows build keeps CEF sandboxing enabled and
uses its bootstrap executable.

This is not WebView2. The native tab strip creates separate CEF BrowserViews, supports tab selection,
creates blank tabs and now has per-tab close controls. Closing a tab closes its
underlying CEF browser; closing the last tab creates a fresh blank tab, and
window shutdown asks every tab to close. Session restoration, persistent
bookmarks/history, desktop downloads, permissions, and the custom start-page
bridge remain unimplemented. Desktop Tor routing is available through a local
Tor SOCKS5 daemon with the `--tor` switch; see [TOR_MODE.md](TOR_MODE.md).
Android remains a separate System WebView application and does not use this
desktop Tor integration.

The selected CEF version baseline is recorded in
`engine/cef-host/CEF_VERSION.txt`. Use one complete CEF distribution for
headers, wrapper source, libraries and runtime assets; never mix versions.

## Build the native Windows host

Requirements: Windows x64, Visual Studio 2022 with C++ desktop tools, CMake 3.21+,
and a matching official CEF Windows x64 binary distribution.

Set `CEF_ROOT` to the extracted CEF distribution directory, then run:

```powershell
./browser/scripts/build-cef-windows.ps1
```

Or configure manually:

```powershell
cmake -S browser/engine/cef-host -B build/cef-host -A x64 -DCEF_ROOT="$env:CEF_ROOT" -DUSE_SANDBOX=ON
cmake --build build/cef-host --config Release
```

Run the generated `PGlove.exe` from the CEF output directory, not by itself.
The adjacent DLLs, subprocess/runtime files, resource packs and locales are
required.

## Validation tools

```powershell
python browser/tools/validate_runtime.py path/to/staged/cef --platform Windows --manifest artifacts/cef-manifest.json
cargo run --manifest-path browser/engine/cef-runtime-checker/Cargo.toml -- path/to/staged/cef
./browser/scripts/build-windows.ps1
```

These validators check runtime file presence and hashes; they do not prove a
browser launch, engine compatibility or sandbox correctness.

## Dart and Flutter support

PGlove uses its embedded Chromium engine to render Dart web apps compiled to JavaScript or WebAssembly, including Flutter web output supported by the pinned Chromium version. CI compiles a Dart fixture to both targets. The desktop package also includes the optional `pglove-dart` helper for local Dart analysis, formatting, running and DevTools. The official Dart SDK remains separately installed and must be on `PATH`; websites cannot invoke the local helper. See [Dart support](dart/README.md) for setup, limitations and safety boundaries.

## Desktop Tor mode

The native CEF host accepts `--tor` to route browser traffic through a local
SOCKS5 endpoint (default `127.0.0.1:9050`). It accepts an alternate loopback
endpoint with `--tor-socks=127.0.0.1:PORT`. A separately installed Tor daemon
must be running; PGlove does not bundle or launch Tor. The CEF proxy is
configured without an explicit direct fallback, local resolver rules block
ordinary hostname lookups, asynchronous DNS and the Chromium DoH feature are
disabled, QUIC is disabled and WebRTC is restricted to proxied UDP handling.
These are source-level protections, not proof of zero leaks; packet-capture
validation with a real Tor daemon is still required. Verify the actual Tor exit using
`python browser/tools/verify_tor_config.py  # static configuration guard
python browser/tools/verify_tor_proxy.py  # real Tor exit check`. This is not Tor Browser parity;
read [TOR_MODE.md](TOR_MODE.md) for limitations and testing requirements.

## Next engineering gates

1. Get clean Windows, Linux and macOS CEF builds for the native tabs change and Zig fast path.
2. Add native ARM64 release builds for Windows on Snapdragon and macOS on Apple silicon after matching CEF ARM64 distributions and checksums are pinned.
2. Validate tab close and multi-browser shutdown on Windows, Linux and macOS; then add session restore.
3. Connect PGlove's own start page through a narrow, validated native bridge.
4. Implement downloads, permission prompts, persistent bookmarks and history.
5. Add request filtering and per-site protection controls.
6. Complete Android browser features and validate the system-WebView adapter.
7. Run repeatable security, performance and release tests before publishing installers.

Do not call this a finished browser or publish installer files until those gates
pass. Keep all development on the dedicated feature branch until reviewed.

## Android APK

An initial Android app lives in `android/`. It uses the device's Android
System WebView provider (Chromium-based), not desktop CEF. See
[`android/README.md`](../android/README.md) for build instructions. The release
workflow produces a signed APK when the four Android signing secrets are
configured in GitHub Actions.


## Website and project documentation

The public product site is maintained from the repository root. Its main entry point is `index.html`; shared site assets live under `assets/`. The following pages provide separate, linkable explanations rather than putting every topic on the homepage:

- `/platforms.html` — platform-specific implementation tracks and validation boundaries.
- `/architecture.html` — CEF desktop host, Android WebView and UI prototype overview.
- `/security.html` — security scope, privacy caveats and responsible disclosure links.
- `/docs.html` — index of user and contributor documentation.
- `/releases.html` — release channel and package availability.
- `/performance.html` — benchmark methodology and measured results when available.

The visual system is documented in the repository-root `DESIGN.md`. The product-site CSS is `assets/product-site.css`. The design is inspired by clean browser product-marketing conventions, not copied from Google Chrome. Do not use third-party logos, illustrations or claims of affiliation.

## Status language

Use **available** only for artifacts that exist and can be downloaded. Use **built** for CI outputs, **tested** only when a named test has passed, and **supported** only when the target platform has been validated. A successful compile is not proof that the browser launches, renders a page, or completes real-world workflows.
