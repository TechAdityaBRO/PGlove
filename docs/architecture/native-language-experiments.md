# Native language experiments: Zig, C3 and Odin

**Status:** Proposal only. No production integration is implied by this document.

## Goal

Evaluate whether small, isolated native components written in Zig, C3 or Odin could improve PGlove's maintainability, portability or measured performance. The existing browser architecture remains unchanged unless an experiment demonstrates a clear benefit and is separately reviewed.

## Current architecture boundary

- Desktop browser host: Chromium Embedded Framework (CEF).
- Android browser shell: Android System WebView.
- Existing application and browser integration code remains in its current languages.
- These experiments must not replace CEF, Chromium, Android WebView, or platform security boundaries.

## Candidate roles

| Language | Possible experiment | Why evaluate it |
| --- | --- | --- |
| Zig | A standalone native utility or data-processing module | Explicit control over allocation, predictable native builds and C interoperability. |
| C3 | A small systems component or alternative implementation of a utility | Explore a C-family language with modern language features and straightforward native integration. |
| Odin | A graphics, rendering-support or developer-visualisation utility | Explore a data-oriented language for tooling and graphics-adjacent work. |

These are candidate areas, not approved assignments. A language should only be used where the component's requirements fit its strengths.

## Integration principles

1. **Keep experiments isolated.** Place each prototype in its own directory and do not add it to the default application build initially.
2. **Use a narrow C ABI where interoperability is required.** Define ownership, error handling, string encoding, integer widths and allocation/free responsibilities explicitly.
3. **Avoid cross-language ownership ambiguity.** Memory allocated by one module must be released by the same module unless the interface explicitly documents a safe allocator contract.
4. **Preserve browser security boundaries.** Do not move URL handling, certificate validation, sandbox policy, permission decisions, credential storage or other security-sensitive browser responsibilities into experimental code without a dedicated threat model and review.
5. **Do not duplicate Chromium functionality.** Experiments must complement the CEF host rather than attempt to replace its browser engine.
6. **Keep Android separate.** Desktop native experiments do not automatically apply to Android System WebView or its lifecycle and packaging constraints.
7. **Make adoption evidence-based.** A prototype is not production-ready merely because it compiles.

## Evaluation plan

For each candidate module:

- Define one narrowly scoped task and a baseline implementation.
- Record compiler version, target platform, build flags and dependency versions.
- Measure release-build performance with repeatable inputs and multiple runs.
- Measure binary size, build time, memory use and integration complexity where relevant.
- Add correctness tests, error-path tests and platform-specific CI coverage.
- Document maintenance risks, debugging experience and contributor requirements.
- Compare results against the existing implementation before recommending adoption.

No speed or memory improvement should be claimed without published, reproducible measurements.

## Suggested staged rollout

### Stage 1 — Research
Confirm toolchain maturity, supported targets, licensing, dependency health and CI feasibility for Zig, C3 and Odin.

### Stage 2 — Independent prototypes
Build one small, non-critical utility in each language, without linking it into the shipping browser.

### Stage 3 — Benchmark and review
Compare prototypes with an equivalent baseline. Review ABI stability, memory ownership, security implications and maintenance cost.

### Stage 4 — Optional integration proposal
If an experiment provides a meaningful, measured advantage, open a separate implementation PR for that component. Require tests and maintainer review before enabling it in normal builds.

## Initial acceptance criteria

- The proposal does not change existing browser behavior or release artifacts.
- Each prototype can be built independently and has documented prerequisites.
- Benchmarks are reproducible and compare equivalent work.
- No production dependency is added until its value and maintenance impact are reviewed.
- Existing CEF and Android WebView integration remains the source of browser functionality.

## Decision

This PR records an exploration path only. It does not commit PGlove to adopting all three languages. The project should select zero, one or more languages based on evidence from isolated prototypes.
