PGlove adblock engine
====================

This crate reuses Brave's adblock-rust library (adblock 0.14.0, MPL-2.0) as the network-rule matching engine. It is not a fork of Brave Browser and does not copy Brave's browser UI or private services.

PGlove-specific hardening
-------------------------
- Caps each filter-list input at 4 MiB before parsing.
- Caps request and source URLs at 16 KiB.
- Accepts only HTTP(S) request contexts.
- Validates resource types before passing them to the upstream engine.
- Compiles a complete filter set into an immutable engine; replace the engine atomically when a validated list update is ready.
- Does not fetch remote filter lists, execute redirects/scriptlets, or make network requests from the filtering library.

Current scope
-------------
This is a tested engine foundation only. It is NOT yet connected to CEF's resource request handler or Android WebView's request interception. Therefore it does not currently block ads in the shipped PGlove browser.

The next integration step is a C ABI or carefully scoped native adapter, with per-tab source context, exception handling, request-type mapping, and end-to-end browser tests. A failed or missing filter engine must never disable Chromium's sandbox or silently alter Tor routing.

Build and test
--------------
Run: cargo test --manifest-path browser/privacy/adblock-engine/Cargo.toml

Upstream and licensing
----------------------
- Upstream: https://github.com/brave/adblock-rust
- Crate: https://crates.io/crates/adblock
- License: Mozilla Public License 2.0 (MPL-2.0)
- License text: https://github.com/brave/adblock-rust/blob/master/LICENSE

The dependency remains a separate crate rather than being copied into PGlove. Keep its license and notices with distributed builds. Review the exact upstream version and transitive dependency notices whenever the pinned version changes.
