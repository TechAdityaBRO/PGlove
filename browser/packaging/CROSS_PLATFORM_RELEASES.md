# Cross-platform desktop binary releases

The workflow builds on native runners and uploads reviewable artifacts only.
It does not create a GitHub Release, publish to stores, merge branches or deploy.

## Deliverables

| Platform | Artifact | Delivery model |
| --- | --- | --- |
| Windows x64 | PGlove-Setup-win-x64-vVERSION.exe | Real NSIS installer with install directory, shortcuts and uninstaller |
| macOS x64 | PGlove-macos-x64-vVERSION.zip | Native .app bundle with CEF framework and helper app bundles |
| Linux x64 | PGlove-linux-x64-vVERSION.tar.gz | Portable native binary plus matching CEF runtime |

macOS and Linux deliver binaries, not traditional installers. Windows remains
the only platform with an interactive installation executable.

The Linux archive keeps Chromium sandboxing enabled. After extraction, set the
verified chrome-sandbox helper to root ownership and mode 4755 before launching:

    sudo chown root:root ./chrome-sandbox
    sudo chmod 4755 ./chrome-sandbox

The Windows installer and Unix packages include the CEF license text from the
exact distribution used to build them.

## CEF dependency integrity

The workflow pins the exact stable CEF distribution version in
browser/engine/cef-host/CEF_VERSION.txt. It downloads the official standard
distribution from the CEF automated-build host and verifies the published
SHA-1 sidecar before extraction. SHA-256 checksums are generated for the
resulting PGlove artifacts. The CEF archive checksum is an integrity check
against the upstream-published sidecar; it is not a detached signature.

Do not replace the pinned URL with an arbitrary mirror or skip checksum
verification. Keep all CEF headers, libraries, frameworks, subprocesses,
resource packs and locales from the same archive.

## Build and validation policy

1. Build each platform on its native GitHub Actions runner.
2. Use Release configuration and parallel compilation.
3. Keep the Chromium sandbox enabled.
4. Verify required runtime files before packaging.
5. Generate SHA-256 checksums and build metadata.
6. Upload artifacts for review; do not auto-publish them.
7. Complete clean-machine launch and HTTPS navigation smoke tests before
   describing an artifact as tested or production-ready.

## Current implementation limits

The native CEF entry points and platform build/package workflows now exist for
Windows x64, Linux x64 and macOS x64. CI compilation and artifact upload still
need to pass on all three runners. The current PGlove UI prototype is not
connected to the native CEF host, so these artifacts are engine integration
builds rather than the finished custom browser experience.

Windows setup is unsigned and may display an unknown-publisher warning.
macOS output is not Developer ID signed or notarized. Linux runtime dependency
coverage must be validated on clean supported distributions. No public release
should be made until these platform-specific gates pass.
