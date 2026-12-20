# Windows release pipeline

The workflow at `.github/workflows/windows-release.yml` builds a **Windows x64
development release** from the native CEF host, then creates:

- a portable ZIP containing the full staged CEF runtime;
- an NSIS setup executable with Start Menu/Desktop shortcuts and an uninstaller;
- SHA-256 checksums and build metadata.

It runs manually from Actions or for tags named `browser-v*`. Artifacts are
uploaded to the workflow run only; this workflow does not publish a GitHub
Release, sign binaries, or distribute installers publicly.

## Required repository variables

Configure these under **Settings → Secrets and variables → Actions → Variables**:

| Variable | Value |
| --- | --- |
| `CEF_WINDOWS_X64_ARCHIVE_URL` | HTTPS URL of the official CEF Windows x64 binary distribution ZIP matching `browser/engine/cef-host/CEF_VERSION.txt` |
| `CEF_WINDOWS_X64_ARCHIVE_SHA256` | Published SHA-256 digest for that exact ZIP |

The workflow verifies the archive hash before extraction or compilation. Use
one complete, matching CEF distribution; never combine headers, libraries,
wrapper sources or runtime files from different CEF builds.

## Build outputs

- `PGlove-Setup-win-x64-vVERSION.exe`
- `PGlove-Portable-win-x64-vVERSION.zip`
- `SHA256SUMS.txt`

The installer includes the complete CEF runtime folder, not just
`PGlove.exe`. The CEF sandbox remains enabled. The workflow uses an optimized
Release configuration and x64 MSVC toolchain; it does not apply unsafe registry
tweaks, disable security features, or force process priority.

## Windows 11 compatibility and performance

The build targets Windows x64 and is intended to run on supported Windows 11
systems. The hosted compilation runner is Windows Server 2022, not a Windows 11
desktop. A real Windows 11 install/launch/HTTPS-navigation smoke test is still
required before calling a release Windows 11-verified.

Use normal Chromium/CEF GPU and sandbox defaults. Do not disable the sandbox,
force high process priority, change power plans, or apply undocumented registry
"debloat" settings. Performance claims comparable to Edge require repeatable
cold-start, memory, navigation and rendering benchmarks on the same Windows 11
hardware.

## Current integration limitation

The native CEF host source is present, but the PGlove custom UI has not yet been
connected to the browser through a native bridge. The current UI prototype is
included separately in the package as
`development-ui-prototype/` and explicitly labelled as not integrated. This
workflow therefore produces a compiled CEF host package, not a finished
custom-UI browser.

## Not included yet

- Windows code signing / SmartScreen reputation;
- in-place updates and rollback;
- real Windows 11 desktop smoke tests;
- custom UI/native IPC integration;
- signed Linux, macOS or Android packages.

Do not describe an unsigned CI artifact as a production-ready public release.
