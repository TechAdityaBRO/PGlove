# PGlove Browser

This directory is the home of the desktop browser application inside the main
`TechAdityaBRO/PGlove` repository.

## Current status

**Development scaffold only — not a runnable browser yet.**

The existing v1.0.3 browser engine is maintained separately from this repository.
The archived `PGlove-Pokemon-Rust` project is a Tauri 2 + WebView2 implementation,
and `PGlove2` is an experimental Firefox-based rebuild scaffold. Neither is
silently treated as the production engine here.

The goal of this workstream is to bring the browser application into this
repository without misrepresenting a WebView or Firefox wrapper as Chromium.

## Product goals

- A genuine, maintained Chromium-based rendering engine.
- A familiar browser interface: tabs, address/search bar, navigation, bookmarks,
  history, downloads, settings and keyboard shortcuts.
- Built-in ad and tracker protection with per-site controls and an allowlist.
- Sensible memory use, responsive startup and clear performance benchmarks.
- Secure defaults, process isolation, sandboxing where supported, and a
  documented browser-engine update process.

## Engine direction

The current investigation is focused on Chromium Embedded Framework (CEF).
CEF is a multi-process Chromium embedding framework, not a drop-in replacement
for WebView2. Its browser, renderer and GPU processes, platform-specific
packaging, runtime files and update cadence must all be handled deliberately.

No claim is made that PGlove is faster than Microsoft Edge. Performance goals
will be measured against defined test cases after a working build exists.

## Planned layout

- `engine/` — native Chromium/CEF host and platform integration.
- `ui/` — PGlove browser chrome and application interface.
- `protection/` — request filtering, filter-list updates, site exceptions and
  protection controls.
- `tests/` — navigation, permissions, downloads, protection and regression tests.
- `packaging/` — platform installers and engine runtime packaging.

Directories will be introduced with working code rather than empty placeholders.

## Development rules

1. Keep browser work on a dedicated feature branch until reviewed.
2. Do not remove or rewrite the stable release assets as part of engine work.
3. Keep Chromium/CEF security updates and supported versions documented.
4. Do not disable Chromium sandboxing as a shortcut for packaging.
5. Never claim a feature or benchmark is complete until it has been tested.

## References

- [CEF project](https://github.com/chromiumembedded/cef)
- [CEF architecture](https://chromiumembedded.github.io/cef/architecture)
- [CEF general usage](https://chromiumembedded.github.io/cef/general_usage)
- [CEF hands-on tutorial](https://chromiumembedded.github.io/cef/hands_on_tutorial)
