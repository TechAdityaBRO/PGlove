# PGlove unified engine, privacy and Tor integration plan

**Status: architecture target and implementation plan — not an implemented engine swap.**

PGlove's target is one browser product combining:

- Thorium-inspired Chromium performance work.
- Brave-inspired privacy protections and content blocking.
- A real, isolated Tor-only browsing mode.

These are complementary layers, not three browser engines merged into one executable.

## 1. Engine foundation: Thorium direction

### Current baseline

The desktop host currently embeds the pinned official CEF distribution recorded in
`browser/engine/cef-host/CEF_VERSION.txt`. CEF supplies Chromium; the host
application is not currently built from Thorium source. Android uses the
platform-provided Chromium WebView and is a separate runtime.

### Target and compatibility gate

Investigate a Thorium-derived desktop engine only after proving that the
required Thorium source changes can be built and maintained with a CEF-compatible
distribution and PGlove's supported platforms.

A normal Thorium browser binary is not a drop-in replacement for CEF. Do not
replace the pinned CEF archive with a Thorium installer or mix CEF headers,
libraries, resources, subprocesses and runtime files from different builds.

If a maintained Thorium-derived CEF build is not available, keep the supported
CEF baseline and selectively evaluate upstreamable performance patches or build
configuration improvements. Do not apply AVX, PGO, ThinLTO or other flags to
the small CEF host and claim that this optimizes the prebuilt Chromium engine.

### Performance acceptance

- Reproducible, same-device baseline before changes.
- Record exact engine revision, compiler, build flags and CPU capabilities.
- Run Speedometer, JetStream and MotionMark with repeated runs and report
  medians and variance.
- Measure cold/warm startup, navigation responsiveness, CPU and memory across
  representative tab counts.
- Keep sandboxing enabled and require security-update tracking.
- Publish no speed claims until measured against the same test conditions.

## 2. Brave-inspired privacy layer

Implement privacy protections as PGlove-owned browser services, not by
pretending the full Brave browser can be loaded as a plug-in.

Planned services:

1. Network request filtering using maintained, versioned filter lists.
2. First-party and third-party request classification with clear exceptions.
3. HTTPS upgrades where supported, with safe failure behaviour.
4. Cookie and storage controls, including per-site controls.
5. Anti-tracking and fingerprinting protections that do not break sites
   silently; expose the protection level and site exception state.
6. A privacy dashboard showing what was blocked and why, without collecting
   browsing data by default.

Requirements:

- Pin list revisions and verify downloaded list integrity.
- Treat filter lists and remote updates as untrusted input.
- Update lists atomically; retain a known-good version if an update fails.
- Make protections observable and controllable by the user.
- Avoid claiming Brave Shields parity unless feature-by-feature tests establish it.
- Review upstream licenses and notices before adapting any third-party code.

## 3. Tor-only Anonymous mode

The existing detailed Tor contract is in [tor/ARCHITECTURE.md](tor/ARCHITECTURE.md).
It remains a required part of this target.

### User-visible modes

| Mode | Network route | Profile |
| --- | --- | --- |
| Normal | Direct | Normal persistent profile |
| Incognito | Direct | Ephemeral non-Tor profile |
| Anonymous Tab / Window | Tor only | Dedicated ephemeral Tor profile |

Anonymous contexts must never fall back to direct networking. Block navigation
until Tor bootstrap and an end-to-end proxy health check succeed. If Tor loses
health, cancel requests and show a clear error. A running SOCKS listener alone
does not prove that traffic is using Tor.

Use separate context storage and isolation identities for anonymous sessions.
Prevent DNS, IPv6, WebSocket, redirect, download and other request paths from
bypassing the Tor route. Do not mix anonymous and normal cookies, cache,
permissions or service-worker storage.

### Platform architecture

- Desktop: a maintained Tor supervisor owns lifecycle and bootstrap; CEF owns
  request-context routing and fails closed on health loss.
- Android: WebView proxy configuration is process-wide. Anonymous browsing
  therefore needs a separate process and isolated WebView lifecycle; do not
  claim per-tab isolation in a shared process.
- Package verified Tor runtime artifacts with integrity checks. Never fetch and
  execute an unverified binary at runtime.

Tor improves network privacy but cannot guarantee total anonymity. The UI and
documentation must explain limits such as account sign-ins, fingerprinting,
downloaded files, extensions and endpoint compromise.

## 4. Integration order

1. **Baseline and inventory:** build and smoke-test the current CEF host and
   Android app; capture reproducible performance and routing baselines.
2. **Engine feasibility:** determine whether a Thorium-derived CEF build can
   be produced, updated for Chromium security fixes, packaged and tested on
   supported desktop platforms.
3. **Privacy service:** define request interception, filter-list lifecycle,
   site controls and automated request-blocking tests.
4. **Tor supervisor:** implement bootstrap, health, authenticated local IPC,
   isolation identities and lifecycle management.
5. **Desktop routing:** bind dedicated CEF request contexts to Tor and prove
   fail-closed behaviour for every supported request type.
6. **Android isolation:** implement a separate anonymous process and validate
   that it cannot use direct networking.
7. **UI integration:** expose engine/build identity, privacy controls, Tor
   connection state and clear failure states through the PGlove browser UI.
8. **Release gates:** run security, leak, performance, clean-install and
   upgrade tests before shipping.

## 5. Definition of done

The target is not complete until:

- The engine is built from a documented, reproducible source and version.
- PGlove browser chrome is connected to the native host.
- Privacy filtering and site controls work in real navigation.
- Tor mode routes all supported traffic through Tor and fails closed.
- Normal, Incognito and Anonymous contexts have verified separation.
- Windows, Linux, macOS and Android claims are limited to platforms that pass
  their own build and runtime tests.
- Performance claims have reproducible benchmark evidence.
- Release notes identify known limitations and upstream security versions.

## Current truth

This document records the intended architecture and implementation sequence.
It does not itself add Thorium code, Brave code, a Tor runtime, request
filtering, or working Anonymous mode. Existing CEF and Tor design documents
remain authoritative for their current implementation status.
