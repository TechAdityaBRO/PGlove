# PGlove Browser

This directory contains the in-repository browser application work for
[TechAdityaBRO/PGlove](https://github.com/TechAdityaBRO/PGlove).

## Implementation status

**Native CEF host and cross-platform Release packaging are in CI.** A successful compile/package is not yet a full browser acceptance test; the custom UI is not connected to the CEF host.

Current source:

- `engine/cef-host/`: native Windows C++ host using the Chromium Embedded Framework (CEF) API, CEF Chrome runtime style, browser-process startup, subprocess dispatch and sandbox bootstrap.
- `engine/cef-host/CEF_VERSION.txt`: CEF/Chromium version baseline for the integration.
- `engine/cef-runtime-checker/`: Rust command-line validator for staged CEF runtime files.
- `ui/`: responsive HTML/CSS/JavaScript browser start-page prototype. It is not yet connected to the native CEF host.
- `platform/windows/`: .NET 8 C# runtime diagnostic helper.
- `tools/validate_runtime.py`: Python runtime inventory and SHA-256 manifest generator.
- `scripts/`: PowerShell and CMD development helpers.

## Real Chromium engine

The native host uses an official CEF binary distribution. CI builds Windows x64, Linux x64 and macOS x64 Release packages. CEF embeds Chromium and runs browser, renderer and GPU processes.
The build keeps CEF's Windows sandbox enabled and uses its bootstrap executable.

This is not WebView2. It is also not the complete PGlove browser yet: the custom
PGlove toolbar, app UI bridge, tab/bookmark/history/download services, protection
filtering, Android adapter, Linux/macOS hosts and installers remain unfinished.

The selected CEF version baseline is recorded in `engine/cef-host/CEF_VERSION.txt`.
Use one complete CEF distribution for headers, wrapper source, libraries and
runtime assets; never mix versions.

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

## Next engineering gates

1. Build the Windows CEF host against the pinned distribution and smoke-test HTTPS navigation.
2. Connect PGlove's own UI to CEF through a narrow, validated IPC bridge.
3. Implement real tab lifecycle, downloads, permissions, bookmarks and history.
4. Add request filtering and per-site protection controls.
5. Complete Android browser features and validate the system-WebView adapter on supported devices.
6. Run repeatable security, performance and release tests before publishing installers.

Do not call this a finished browser or publish installer files until those gates
pass. Keep all development on the dedicated feature branch until reviewed.


## Android APK

An initial Android app lives in `android/`. It uses the device's Android
System WebView provider (Chromium-based), not desktop CEF. See
[`android/README.md`](android/README.md) for build instructions. The release workflow produces a signed APK when the four Android signing
secrets are configured in GitHub Actions.
