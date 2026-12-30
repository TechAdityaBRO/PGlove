# PGlove browser engine architecture

**Status:** Native Windows CEF host source added; build and runtime validation are pending.

## Engine choice

Desktop PGlove uses Chromium Embedded Framework (CEF), which embeds Chromium
inside a native application. The current desktop release workflow targets x64. The first ARM64 release targets are Windows on Snapdragon and macOS on Apple silicon; those packages remain gated on matching official CEF ARM64 distributions, verified checksums and native-device smoke tests. Android will
use a separate Android Chromium WebView adapter; it cannot use the desktop CEF
binary. Linux and macOS need their own native entry points and packaging work.

CEF exposes different runtime styles. PGlove's first host requests the Chrome
runtime style, which uses CEF's Chromium browser UI where supported. This is an
engine integration milestone, not a claim that PGlove has implemented every
Google Chrome feature.

## Current implementation

- Native C++ CEF application and browser-process startup.\n- A cross-platform Zig fast path recognizes bounded HTTP(S) URLs before request filtering; the same source is built for Windows, Linux and macOS.
- CEF subprocess dispatch through the application bootstrap.
- CEF Views browser window.
- Windows sandbox bootstrap kept enabled.
- CEF runtime staging through the distribution's CMake metadata.
- Version baseline recorded in `engine/cef-host/CEF_VERSION.txt`.

The native source is not yet compiled or smoke-tested. It requires a matching
official CEF binary distribution and the Windows C++ build toolchain.

## Application layers still required

1. **Browser chrome:** Connect the PGlove toolbar, address/search, tabs and
   navigation controls to CEF through a narrow, validated IPC interface.
2. **Browser services:** Implement tab lifecycle, bookmarks, history, downloads,
   permissions, profiles and settings.
3. **Protection:** Add request interception, filter-list updates, per-site
   exceptions and failure-safe behavior.
4. **Platform adapters:** Add Linux/macOS CEF entry points and an Android
   Chromium WebView integration behind shared browser service interfaces.
5. **Distribution:** Package each platform's complete engine runtime, helper
   processes, resources and required metadata.

## Security and maintenance gates

- Track the exact CEF and Chromium versions used by each release.
- Update promptly when upstream Chromium security fixes are available.
- Verify hashes and provenance for downloaded engine distributions.
- Keep the renderer sandbox enabled; do not disable it to make packaging easier.
- Treat external page content as untrusted and validate every native/UI message.
- Do not collect browsing history or telemetry without an explicit product
  decision and clear user-facing controls.

## Performance acceptance criteria

Do not promise to beat Edge based on architecture alone. Compare the same
machine, OS, network and repeatable page set. Record cold/warm startup, idle and
multi-tab memory, CPU usage, page-load timing and responsiveness.

## Not yet complete

- Built and smoke-tested CEF executable
- PGlove-branded browser chrome and native bridge
- Durable tabs, bookmarks, history, downloads and permissions
- Ad/tracker protection
- Verified Windows ARM64 (Snapdragon) and macOS ARM64 (Apple silicon) CEF builds and installers\n- Linux ARM64 engine adapter and Android engine adapter
- Real installers, signing and update mechanism
- Automated browser integration and security tests


## Android adapter

The `android/` project now contains an initial native Android shell using the
system-provided Android WebView (Chromium-based). It is intentionally separate
from desktop CEF because CEF desktop distributions are not Android runtimes.
The first APK target is a debug artifact built by `.github/workflows/android-apk.yml`.
This initial app is single-tab and does not yet share desktop browser services.

## UI direction

PGlove's desktop UI is being refreshed with a distinct visual identity: a compact
Edge-inspired Windows toolbar and a quieter Safari-inspired macOS presentation.
The current HTML/CSS is still a start-page prototype; it is not yet a working
replacement for CEF's browser chrome. Native navigation, tabs and page lifecycle
must be connected through a validated CEF bridge before those controls can be
called functional.
