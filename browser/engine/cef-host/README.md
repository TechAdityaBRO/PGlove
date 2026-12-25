# PGlove native Chromium host

PGlove embeds Chromium through the Chromium Embedded Framework (CEF) C++ API.
It is not WebView2 and does not delegate page rendering to an installed browser.

## Platform build requirements

| Platform | Toolchain | Output |
| --- | --- | --- |
| Windows x64 | Windows 10/11, Visual Studio 2022 C++ workload, CMake 3.21+, Python 3, stable Rust | Sandboxed host and staged runtime; packaged as a real NSIS setup executable |
| Linux x64 | Ubuntu 22.04+ class environment, GCC 10+, CMake 3.21+, Ninja, GTK/X11 development libraries, stable Rust | Portable .tar.gz archive; Arch `.pkg.tar.zst` built in CI |
| macOS x64 | macOS 13+, Xcode toolchain supported by the pinned CEF release, CMake 3.21+, stable Rust | Native .app bundle in a ZIP archive |

Use a complete official CEF standard binary distribution for the exact version
in CEF_VERSION.txt. The matching libcef_dll_wrapper, headers, runtime libraries,
resource packs and helper files must come from that same archive.

## Local Windows build

Set CEF_ROOT to the extracted official Windows x64 distribution, then run
from the repository root in PowerShell:

    ./browser/scripts/build-cef-windows.ps1 -Configuration Release -CefRoot "$env:CEF_ROOT"

Run PGlove.exe from the staged output directory. Do not copy the executable
alone; the matching DLLs, resource packs and sandbox bootstrap are required.

## Local Linux/macOS build

Set CEF_ROOT to the extracted distribution for the host OS and architecture:

    chmod +x browser/scripts/build-cef-unix.sh
    ./browser/scripts/build-cef-unix.sh

Linux output is build/PGlove-linux-x64.tar.gz. macOS output is
build/PGlove-macos.zip. The archive contains the application runtime, not
CEF source code.

On Linux, after extracting the archive, the CEF sandbox helper must be
installed with root ownership before launching the browser. From the extracted
PGlove directory, run:

    sudo chown root:root ./chrome-sandbox
    sudo chmod 4755 ./chrome-sandbox

Do this only for the matching chrome-sandbox binary from the verified CEF
distribution. Do not apply setuid permissions to arbitrary files.

## Arch Linux / Hyprland\n\nPGlove provides an Arch `PKGBUILD` in `browser/packaging/arch`. It installs the\nverified runtime under `/opt/pglove`, adds a launcher and desktop entry, and\ndeclares the shared libraries required by the bundled CEF runtime. The Linux\nhost requests Chromium Ozone auto-selection so Wayland sessions can use the\nnative backend when it is included in the pinned CEF build, with XWayland as\nthe compatibility path. This does not replace a real Hyprland launch test.\n\n## Native process architecture

- Windows uses CEF's sandbox bootstrap executable and client DLL.
- Linux uses one executable for browser and Chromium subprocess dispatch.
- macOS uses a native Cocoa application entry point plus CEF helper app bundles.
- All desktop targets share the same PGlove application and client handlers.
- Chromium sandboxing remains enabled; do not switch it off to make a build pass.
- The browser window uses CEF Alloy runtime style and native CEF Views controls.
- The native tab strip creates independent CEF BrowserViews, switches the active
  view, and opens a fresh blank tab from the + control.
- Back, forward, reload, home, address entry and Go are handled by the native
  browser process; page rendering remains in the embedded Chromium view.
- Desktop requests pass through a CEF resource-request handler backed by
  PGlove's Rust wrapper around Brave's adblock-rust library.

## Current product limitations

The bundled ad rules are a small bootstrap list, not a maintained full
subscription. There is no cosmetic filtering, redirect/scriptlet engine,
per-site exception UI, or live block counter yet. Android WebView is not
connected to this Rust engine. Tabs are session-only and cannot yet be closed
or restored. Persistent bookmarks/history, downloads, permission prompts,
the native UI bridge, automatic updates, code signing and release-grade install
testing remain separate work. Tor routing and anonymity protections are not
implemented.

A successful CI compile proves that a native CEF binary was built; it does not
prove full browser feature parity or production readiness. Every platform still
needs clean-machine launch and HTTPS navigation smoke tests before public
release.
