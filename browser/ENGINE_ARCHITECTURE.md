# Browser engine architecture investigation

**Status:** Investigation / scaffold. No engine is integrated yet.

## Why CEF is being evaluated

PGlove's requested direction is a real Chromium engine rather than the system
WebView2 runtime or a Firefox automation layer. CEF provides a supported
embedding API over Chromium and has a multi-process architecture.

CEF documentation distinguishes:
- **Alloy runtime:** the lower-level CEF runtime based on Chromium's Content API.
- **Chrome runtime:** adds selected functionality from Chromium's Chrome layer,
  such as autofill, extensions and standard permission/device dialogs.

The Chrome runtime is not the complete Google Chrome product. PGlove still
needs to implement its own browser UI, bookmarks, history, downloads, settings,
protection controls and other product features.

## Required integration work

1. Select and pin a supported CEF binary distribution and Chromium version.
2. Build a native host with correct browser-process and subprocess entry points.
3. Package required CEF resources and platform-specific helper executables.
4. Preserve Chromium sandboxing and process boundaries.
5. Connect navigation, lifecycle, permissions, downloads and popup handling to
   the PGlove UI through a narrow, validated IPC layer.
6. Implement network request interception for ad/tracker protection, including
   filter-list updates, per-site exceptions and failure-safe behavior.
7. Add automated tests and repeatable Windows packaging before calling the
   browser usable.

## Security and maintenance gates

- Track the upstream CEF/Chromium release branch used by each PGlove build.
- Define an update deadline for security fixes before shipping public builds.
- Verify signatures and hashes for downloaded engine distributions.
- Keep renderer processes sandboxed; do not solve integration problems by
  disabling sandbox protections.
- Test filter-list updates and ensure a broken list cannot block all browsing.
- Avoid collecting browsing history or telemetry without an explicit product
  decision and clear user-facing controls.

## Performance acceptance criteria

Do not promise to beat Edge based on architecture alone. Compare the same
machine, OS, network, Chromium version where possible, and a repeatable set of
pages. Record cold start, warm start, idle memory, multi-tab memory, CPU use,
page-load timings and responsiveness. Publish the test conditions with results.

## Not yet implemented

- CEF runtime integration
- Browser window and tab lifecycle
- Address/search and navigation UI
- Bookmarks, history and downloads
- Ad/tracker filtering
- Installer and update mechanism
- Automated browser integration tests

This file records the implementation plan; it is not a claim that these
features already exist.
