# PGlove Browser

This directory contains the in-repository browser application work for
[TechAdityaBRO/PGlove](https://github.com/TechAdityaBRO/PGlove).

## Implementation status

**Native Chromium host source is now present; the executable has not yet been built or smoke-tested.**

Current source:

- `engine/cef-host/`: native Windows C++ host using the Chromium Embedded Framework (CEF) API, CEF Chrome runtime style, browser-process startup, subprocess dispatch and sandbox bootstrap.
- `engine/cef-host/CEF_VERSION.txt`: CEF/Chromium version baseline for the integration.
- `engine/cef-runtime-checker/`: Rust command-line validator for staged CEF runtime files.
- `ui/`: responsive HTML/CSS/JavaScript browser start-page prototype. It is not yet connected to the native CEF host.
- `platform/windows/`: .NET 8 C# runtime diagnostic helper.
- `tools/validate_runtime.py`: Python runtime inventory and SHA-256 manifest generator.
- `scripts/`: PowerShell and CMD development helpers.

## Real Chromium engine

The first native host target is Windows x64 and links against an official CEF binary
distribution. CEF embeds Chromium and runs browser, renderer and GPU processes.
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
5. Add Android, Linux and macOS native engine adapters and platform packaging.
6. Run repeatable security, performance and release tests before publishing installers.

Do not call this a finished browser or publish installer files until those gates
pass. Keep all development on the dedicated feature branch until reviewed.


## Android APK

An initial Android app lives in `android/`. It uses the device's Android
System WebView provider (Chromium-based), not desktop CEF. See
[`android/README.md`](android/README.md) for build instructions. The APK
workflow publishes a debug artifact for testing; it is not a signed production
release.
