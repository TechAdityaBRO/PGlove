# PGlove native Chromium host — Windows milestone

This target is a native CEF application using the CEF C++ API. It is not
WebView2 and does not delegate page rendering to an installed browser.

## Prerequisites

- Windows x64
- Visual Studio 2022 C++ desktop workload
- CMake 3.21+
- Python 3
- An extracted official CEF Windows x64 binary distribution
- The matching libcef_dll_wrapper source from that same distribution

Set the CEF_ROOT environment variable to the extracted distribution directory.
Do not mix headers, libraries, resources or subprocess files from different
CEF versions.

## Configure and build

Run from the repository root in PowerShell:

    cmake -S browser/engine/cef-host -B build/cef-host -A x64 -DCEF_ROOT="$env:CEF_ROOT"
    cmake --build build/cef-host --config Release

Run PGlove.exe from the CEF-staged output directory so it can locate its runtime
DLLs and resource packs. You may supply a URL:

    .\PGlove.exe --url=https://example.com

## What this milestone provides

- CEF process dispatch through CefExecuteProcess.
- Chromium initialization and shutdown.
- Browser, renderer and GPU subprocess lifecycle.
- CEF Chrome runtime browser view and native window.
- Runtime staging through CEF distribution CMake metadata.
- Chromium sandbox kept enabled.

## Known limits

This is an engine integration milestone, not the finished PGlove product.
The first target is Windows x64 only. Linux/macOS host entry points, PGlove's
custom toolbar/start page integration, durable tabs/bookmarks/history/downloads,
permissions UI, content filtering and signed installers remain future work.

Do not copy only PGlove.exe out of the output directory. A CEF application
requires matching libcef runtime, subprocess support, resource packs, locales
and other distribution files. Follow README.txt and LICENSE.txt in the exact
CEF binary distribution used to build the app.
