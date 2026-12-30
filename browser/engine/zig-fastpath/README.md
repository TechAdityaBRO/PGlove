# PGlove Zig fast path

This small, allocation-free C ABI library is compiled for every native desktop
host (Windows, Linux and macOS). It currently recognizes bounded HTTP(S) URLs
before PGlove enters the Rust request-filtering layer. Internal schemes such as
`about:`, `data:` and unsupported protocols bypass that network-only filter
path.

The library is deliberately narrow: Chromium/CEF remains responsible for page
loading, rendering, JavaScript and networking. Zig does not replace CEF or claim
to make the whole browser "bare metal".

## Build and test

Requires Zig 0.14.1.

```sh
zig test browser/engine/zig-fastpath/url.zig
zig build-lib browser/engine/zig-fastpath/url.zig -O ReleaseFast -static
```

CMake builds the static library and links it into the native CEF host. The
exported `pglove_url_is_http(const char*, size_t)` ABI is intentionally
platform-neutral and contains no platform-specific system calls.

## ARM64 direction

The same source is compiled natively for ARM64 and x86-64. The initial ARM64
release targets are Windows on Snapdragon (ARM64) and macOS on Apple silicon
(ARM64). A native Zig build is not by itself a complete browser port: each
release still needs a matching ARM64 CEF distribution, native toolchain,
packaging, signing where required, and device smoke tests.
