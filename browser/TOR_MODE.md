# PGlove desktop Tor mode

PGlove desktop can route Chromium network requests through a **real local Tor
daemon** using its SOCKS5 listener. This is network routing, not a cosmetic
private-browsing switch.

## Scope and requirements

- Desktop CEF builds: Windows x64, Linux x64 and macOS x64.
- A separately installed and running Tor daemon with a SOCKS5 listener bound
  to loopback, normally `127.0.0.1:9050`.
- Android System WebView does not use this desktop CEF integration and does
  not currently provide Tor mode.
- PGlove does not bundle or launch the Tor daemon in this change. The Tor
  Project's daemon must be installed and maintained separately.

Do not expose the Tor SOCKS listener to a LAN or the public internet.

## Start PGlove through Tor

Start the local Tor daemon first, then launch PGlove with the Tor switch:

**Windows (PowerShell):**

```powershell
& "$env:ProgramFiles\PGlove\PGlove.exe" --tor
```

**Linux:**

```sh
pglove --tor
```

**macOS:**

```sh
open -a PGlove --args --tor
```

The default endpoint is `127.0.0.1:9050`. To use another local port:

```sh
pglove --tor --tor-socks=127.0.0.1:9150
```

Only a loopback IPv4 endpoint is accepted. The browser configures a single
SOCKS5 proxy without a direct-proxy fallback, blocks Chromium's ordinary local DNS lookups except for the loopback Tor
endpoint, disables asynchronous DNS and the Chromium `DnsOverHttps` feature,
disables DNS prefetch and background networking, disables QUIC, and restricts
WebRTC to proxied UDP handling. The SOCKS5 CONNECT request uses the hostname
address type, so the Tor daemon resolves the destination hostname rather than
PGlove resolving it locally. Chromium sends SOCKS5 destination hostnames to the proxy for
resolution. If Tor is not listening or cannot reach the
network, web requests should fail rather than silently use the normal
connection. The window title indicates that Tor proxy mode was requested; it
does not prove that the daemon has bootstrapped.

## Verify the route

With the Tor daemon running, execute:

```sh
python browser/tools/verify_tor_proxy.py
```

For a non-default local SOCKS port:

```sh
python browser/tools/verify_tor_proxy.py --socks 127.0.0.1:9150
```

The browser source-check workflow also runs loopback-only SOCKS5 protocol tests. They verify the SOCKS5 greeting, that the destination hostname is sent in the SOCKS5 domain-name field for proxy-side DNS resolution, and that authentication failures or malformed replies are rejected. These tests use a fake local proxy; they do not replace a real Tor daemon test or packet-capture leak assessment.

The verifier connects to the local SOCKS5 endpoint and asks the Tor Project's
`check.torproject.org` API whether the resulting exit connection is Tor. It
fails if the proxy is unavailable or the exit is not identified as Tor.

## Important limitations

This is not the Tor Browser. PGlove does not yet implement Tor Browser's
fingerprinting defenses, first-party isolation, hardened security settings,
new-identity workflow, circuit controls, or a bundled managed Tor lifecycle.
A SOCKS route alone does not make a user anonymous. Avoid mixing Tor and
non-Tor profiles or signing into identifying accounts. Do not claim full
anonymity or Tor Browser parity.

The source configuration is guarded by a static CI check, but that is not a
packet-capture leak test. The integration must still be tested on each
supported desktop OS with a real Tor daemon and packet capture, including DNS,
DoH, IPv6, WebRTC, WebSocket, redirects, downloads and daemon shutdown/restart
behavior before it is considered release-ready.
