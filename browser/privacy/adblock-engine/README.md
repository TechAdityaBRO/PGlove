# PGlove adblock engine

PGlove reuses Brave's upstream `adblock-rust` crate (`adblock = 0.14.0`,
MPL-2.0) as its network-rule matching engine. The Rust library is exposed as
both an `rlib` for tests and a native static library for the desktop CEF host.

## Desktop integration

The CEF host's `CefRequestHandler::GetResourceRequestHandler` returns a
resource handler that evaluates requests in CEF's IO thread callback. The
handler maps CEF resource types to the filter engine's request types and passes
the request URL plus initiator context through a narrow C ABI.

The engine is linked into the CEF host by CMake. CEF evaluates resource
requests on its IO threads, and the wrapper keeps a lazily compiled engine in
thread-local storage because adblock-rust 0.14 contains `RefCell`-backed state
and does not implement `Send` or `Sync`. Do not move this engine into a
process-wide static or share it between threads without replacing the upstream
engine with a genuinely thread-safe design. A positive match cancels the
request; unsupported or malformed contexts fail open to preserve browser
compatibility.

CEF favicons are classified as `image` requests so that image-specific filter
rules apply consistently. For source attribution, PGlove prefers CEF's request
initiator, then the originating frame URL, then the first-party cookie URL.
It does not use the referrer as a substitute (referrers may be stripped by
policy), and it never substitutes the destination URL for missing source
context. If no trustworthy source context is available, the request is allowed
rather than being incorrectly treated as first-party.

## Default rules and limitations

`default-filter-list.txt` is a small PGlove-maintained bootstrap list of
advertising domains. It is enabled for desktop CEF requests, but it is **not**
a comprehensive filter subscription and does not provide Brave Shields parity.
Remote list downloads, integrity-checked updates, cosmetic filtering, scriptlets,
redirect resources, per-site exceptions, visible block counts, and Android
WebView integration are not implemented.

The wrapper limits each supplied filter list to 4 MiB and the aggregate input
to 16 MiB before compilation. This bounds memory pressure from callers that
supply multiple lists; it does not implement a subscription or update manager.

Do not advertise comprehensive ad blocking until maintained lists and
end-to-end tests have been added. A request that cannot be classified is
allowed rather than being blocked speculatively.

## Build and test

Run:

```sh
cargo test --manifest-path browser/privacy/adblock-engine/Cargo.toml
```

Desktop CMake builds also require a stable Rust toolchain and Cargo in PATH.

## Upstream and licensing

- Upstream: https://github.com/brave/adblock-rust
- Crate: https://crates.io/crates/adblock
- License: Mozilla Public License 2.0 (MPL-2.0)
- License text: https://github.com/brave/adblock-rust/blob/master/LICENSE

The PGlove wrapper and adapter are independently written. Keep the upstream
MPL-2.0 license and notices with distributed builds, and review transitive
notices whenever the pinned upstream version changes.
