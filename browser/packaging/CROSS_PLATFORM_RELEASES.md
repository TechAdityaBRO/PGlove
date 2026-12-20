# Cross-platform desktop binary release plan

**Branch:** `feature/cross-platform-binary-releases`

This workflow is deliberately honest about the current platform support. It
builds a real Windows x64 NSIS installer from the existing native CEF host.
macOS and Linux jobs run on native runners but do not emit placeholder packages:
they report a notice and stop until their native CEF entry points and packaging
pipelines have been implemented and validated.

## Requested output policy

| Platform | Intended deliverable | Installation model |
| --- | --- | --- |
| Windows x64 | `PGlove-Setup-win-x64-vVERSION.exe` | Real NSIS installer, shortcuts, install directory and uninstaller |
| macOS | `PGlove-macos-ARCH.dmg` and/or signed app ZIP | Native `.app` bundle; signing and notarization required for smooth distribution |
| Linux x64 | `.AppImage`, `.deb`, `.rpm` | Standalone binary or native package; no source archives in user-facing release assets |

The workflow uploads build artifacts only. It does not create a GitHub Release,
publish to stores, or deploy anything.

## Current implementation status

- **Windows:** existing CEF host and NSIS installer are built on Windows Server
  2022. The installer contains the complete staged CEF runtime. It remains an
  unsigned development build until code signing and clean Windows 11 install
  tests are completed.
- **macOS:** no native CEF entry point exists yet. A `.dmg` must not be made
  from the Windows executable or a web prototype.
- **Linux:** no native CEF entry point exists yet. AppImage/deb/rpm packaging
  must wait for a real Linux CEF executable and its complete runtime tree.

## Build and optimization principles

1. Build on native runners: Windows, macOS and Linux respectively.
2. Pin the exact CEF distribution per OS and architecture; verify its published
   SHA-256 before extraction.
3. Use Release builds, parallel compilation and only the runtime files required
   by the matching CEF distribution.
4. Keep CEF subprocesses, shared libraries, resource packs, locales and sandbox
   support files together. Never ship the main executable alone.
5. Run static checks, package validation, install/launch smoke tests and HTTPS
   navigation tests before calling an artifact usable.
6. Generate SHA-256 checksums and build metadata for every artifact.
7. Upload binaries as workflow artifacts for review; do not auto-publish.
8. Keep symbols/debug files out of end-user packages, but retain them as
   restricted CI artifacts when needed for crash diagnosis.

## Windows installation behavior

The Windows deliverable is an actual NSIS setup executable, not a renamed ZIP.
It installs the staged runtime, creates Start Menu and optional Desktop
shortcuts, registers an uninstaller, and supports clean removal. It is not
code-signed yet, so Windows may show an unknown-publisher warning.

## macOS completion gates

- Implement and compile a native CEF macOS host on a macOS runner.
- Bundle the matching CEF frameworks, helper applications and resources into
  a valid `.app`.
- Validate arm64 and x86_64 separately before considering a universal build.
- Sign with Developer ID, notarize, staple and test Gatekeeper installation.
- Create a DMG containing the signed app; verify it mounts and launches on a
  clean supported macOS version.

## Linux completion gates

- Implement and compile a native CEF Linux host on Ubuntu.
- Package the matching `libcef.so`, subprocess, resources, locales and required
  libraries while respecting the CEF distribution's runtime requirements.
- Produce AppImage and Debian packages first; add RPM after dependency metadata
  is tested on a supported Fedora/RHEL environment.
- Test on clean virtual machines/containers and at least one real desktop
  session. Keep Chromium sandbox support enabled and document required system
  libraries.

## Important product limitation

The current PGlove UI prototype is not connected to the native CEF host. A
successful Windows build is therefore a compiled CEF host package, not yet the
finished custom PGlove browser experience. Do not claim full browser feature
parity, production readiness or Windows 11 verification until integration and
the release gates above pass.
