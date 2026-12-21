# PGlove Tor integration

**Status: design contract only — no Tor traffic is routed by this document or the current browser runtime.**

## Product behaviour

| Context | Network route | Storage |
| --- | --- | --- |
| Normal tabs | Direct | Normal profile |
| Incognito | Direct | Ephemeral Chromium profile |
| Anonymous Tab | Tor only | Dedicated ephemeral Tor profile |
| Anonymous Window | Tor only | Separate ephemeral Tor profile |

Anonymous contexts must never fall back to direct networking. If Tor is stopped,
not bootstrapped, unhealthy, or its proxy becomes unreachable, navigation and
new requests in that context must fail closed. The UI must show a clear
connection state and must not claim anonymity merely because a SOCKS listener
is open.

## Desktop architecture

1. **Rust Tor supervisor** owns the Tor client lifecycle, data directory,
   bootstrap state, SOCKS listener, health checks, shutdown, and per-session
   isolation credentials. Prefer a maintained Tor implementation and pin
   dependencies and release artifacts. The supervisor exposes a narrow,
   local-only authenticated IPC contract; it must not expose a remote control
   endpoint.
2. **C++ / CEF** owns browser contexts and request routing. Each anonymous
   context gets a distinct temporary cache/profile and a distinct SOCKS
   isolation identity. Normal and Incognito contexts remain direct. Do not
   use a process-wide Chromium proxy switch for this mixed-routing design.
3. CEF navigation must be held until the Rust supervisor reports a completed
   bootstrap and a successful end-to-end SOCKS health probe. On health loss,
   cancel anonymous-context requests and surface a connection error.
4. Closing an anonymous tab/window destroys its CEF context and asks the
   supervisor to revoke its isolation identity and remove its temporary data.
   Cleanup must also run after crashes and unclean shutdowns.

## Android architecture

Android uses Chromium WebView, not desktop CEF. Android WebView proxy settings
are process-wide, so applying a proxy in the normal app process would also
change normal browsing. Anonymous browsing therefore requires a dedicated
Android process with its own WebView instance and Tor service connection.
Normal browsing remains in the main process. Do not claim per-tab proxy
isolation using one shared WebView process.

The Android implementation must prove that the anonymous process has no
direct-network fallback, and must terminate/clear its ephemeral WebView data
when the anonymous window closes.

## Language responsibilities

- **Rust:** Tor supervisor, lifecycle, bootstrap/health state, isolation and
  local IPC contract.
- **C++:** desktop CEF request-context creation, proxy binding, navigation
  gating, and lifecycle cleanup.
- **Kotlin:** Android anonymous-process/activity lifecycle and WebView adapter.
- **Python:** integration tests that verify route separation, bootstrap failure,
  proxy loss, cleanup, and absence of direct fallback.
- **Zig:** reproducible packaging and integrity checks for platform Tor runtime
  artifacts; never download or trust an unverified executable at runtime.
- **C3:** a small, independently testable parser/validator for the versioned
  supervisor-to-host protocol schema, if it adds value beyond generated
  bindings. Do not duplicate the Tor networking stack in C3.

## Required acceptance tests

1. Normal and Incognito requests use direct routing while Tor is stopped.
2. Anonymous Tab and Anonymous Window cannot navigate before bootstrap.
3. Anonymous requests traverse Tor; verify using a controlled test endpoint
   and compare the observed exit address with the direct route.
4. Stopping Tor during a page load blocks subsequent anonymous requests and
   never retries directly.
5. Two anonymous contexts receive separate isolation identities and storage.
6. Closing one anonymous context does not terminate another active context.
7. Closing/crashing the final anonymous context removes its temporary profile.
8. Malformed IPC, stale session IDs, and supervisor restarts fail closed.
9. Android's direct and anonymous processes are independently tested.
10. Tests cover IPv4, IPv6, DNS, WebSocket, redirects, downloads, and proxy
    authentication; no traffic type may silently bypass the Tor route.

## Privacy and limitations

Tor can improve network privacy, but it does not make a person fully
anonymous. Browser fingerprinting, signed-in accounts, downloaded files,
malicious extensions, endpoint compromise, and user actions can still reveal
identity. PGlove must not promise complete anonymity.
