# PGlove Browser

This directory contains the in-repository browser application work for
[TechAdityaBRO/PGlove](https://github.com/TechAdityaBRO/PGlove).

## Implementation status

**Early development — not yet a complete or installable browser.**

The first source-code slice is now present:

- `ui/`: responsive browser start-page and navigation chrome (HTML/CSS/JavaScript).
- `engine/cef-runtime-checker/`: Rust command-line validator for staged CEF runtime files.
- `platform/windows/`: .NET 8 C# runtime diagnostic helper.
- `tools/validate_runtime.py`: Python runtime inventory and SHA-256 manifest generator.
- `scripts/`: PowerShell and CMD entry points for Windows development checks.

The interface deliberately reports that navigation is unavailable until a native
CEF host exposes the documented `window.pglove` bridge. It does not fake page
rendering or silently open links in another browser.

## Engine direction

The desktop target remains CEF (Chromium Embedded Framework), with a separate
Android Chromium WebView adapter planned. The Rust and C# programs currently
validate staged runtime files; they do **not** host CEF yet. No CEF binaries are
checked into this repository, and no platform installer has been generated.

## Development checks

Python runtime validation:

```powershell
python browser/tools/validate_runtime.py path/to/staged/cef --platform Windows --manifest artifacts/cef-manifest.json
```

Rust checker:

```powershell
cargo run --manifest-path browser/engine/cef-runtime-checker/Cargo.toml -- path/to/staged/cef
```

Windows helper build:

```powershell
./browser/scripts/build-windows.ps1
```

The Windows script builds the .NET diagnostic helper. If `PGLOVE_CEF_DIR` is
set, it also checks the staged runtime. It does not create a browser installer.

## Next engineering gates

1. Pin and verify a supported CEF distribution and license notices.
2. Implement the native CEF browser-process/subprocess host and safe UI bridge.
3. Add tab lifecycle, navigation, downloads, permissions and request filtering.
4. Add platform-specific runtime staging and smoke tests.
5. Produce and test genuine Windows, Android, Debian, RPM and macOS packages.

Do not call this a finished browser or publish installer files until those gates
pass. Keep all development on the dedicated feature branch until reviewed.
