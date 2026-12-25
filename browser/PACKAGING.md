# PGlove packaging plan

**Status:** Native desktop build pipeline with an Arch Linux package target. The Arch package is CI-built from the verified Linux x64 CEF archive; a clean-machine install and launch test is still required before calling it production-ready.

This repository currently contains the website/distribution project and the
initial browser workspace. Do not publish placeholder or empty files with
installer extensions. A package is real only after it contains a built,
launchable application and its required runtime components.

## Requested deliverables

| Platform | Format | Intended build host |
| --- | --- | --- |
| Windows x64 | NSIS setup `.exe` | Windows GitHub Actions runner |
| Android | `.apk` | Linux or macOS runner with Android SDK/NDK |
| Arch Linux x64 | `.pkg.tar.zst` | Arch Linux container using makepkg |\n| Debian/Ubuntu x64 | `.deb` | Ubuntu Linux runner |
| Fedora/RHEL x64 | `.rpm` | Linux runner with RPM tooling |
| macOS | `.dmg` | macOS runner |

Architecture variants (Windows ARM64, Linux ARM64, macOS Apple Silicon/Intel)
should be added after the first builds are tested and supported.

## Engine strategy

The desktop and Android browser engines must be treated as platform adapters
behind a shared browser application interface.

- **Windows, Linux and macOS:** evaluate a pinned, supported CEF/Chromium
  distribution. CEF requires its browser subprocess, shared libraries, resource
  packs and platform-specific runtime files to be packaged together.
- **Android:** use Android's Chromium-based WebView through the Android app
  integration. This is not the desktop CEF runtime, and the minimum supported
  Android version and WebView provider requirements must be documented.

The shared UI and browser services should expose consistent navigation, tabs,
history, bookmarks, downloads, permissions and protection controls. Platform
differences must be explicit; do not claim identical engine behavior.

## Build pipeline

Build on native runners where possible:

1. Run formatting, static analysis and unit tests.
2. Build the application for the runner's target platform.
3. Package the platform's browser engine/runtime resources.
4. Create the installer/package.
5. Install and launch it in a smoke-test environment.
6. Record artifact checksums, build metadata and engine version.
7. Upload artifacts to CI for review; do not publish a release automatically.

Suggested GitHub Actions matrix:

- `windows-latest`: NSIS `.exe`
- Arch Linux container: `.pkg.tar.zst` from the verified Linux CEF archive\n- `ubuntu-latest`: `.deb` and `.rpm`
- `macos-latest`: `.dmg`
- Android SDK-enabled runner: debug/test APK first, then signed release APK

## Arch Linux package\n\nThe `browser/packaging/arch` directory contains a `PKGBUILD`, launcher and\ndesktop entry. CI builds the package from the Linux binary artifact and passes\nits computed SHA-256 digest to makepkg. The package installs under\n`/opt/pglove`, registers `/usr/bin/pglove`, and preserves CEF's root-owned\nsetuid sandbox helper. See that directory's README for local build steps.\n\n## Release signing

- Android release APKs must be signed with a protected release key. Never commit
  keystores, passwords or signing secrets.
- macOS distribution outside the App Store requires signing and notarization
  for a smooth Gatekeeper experience.
- Windows signing should be added when a trusted code-signing certificate is
  available.
- Linux packages should include correct metadata, dependencies and checksums.

Unsigned development artifacts may be produced for testing, but must be clearly
labelled as such.

## Release gates

A platform is not marked complete until its artifact:

- is generated from this repository by a reproducible workflow;
- contains the correct browser engine and runtime resources;
- installs and launches on a clean supported environment;
- can navigate to HTTPS pages and handle downloads safely;
- passes basic tab, history, permission and protection tests;
- reports its actual engine and version in About;
- has a published checksum and clear signing status.

## Important constraints

- Do not bundle an arbitrary system browser executable and call it PGlove.
- Do not disable Chromium sandboxing to make packaging easier.
- Do not ship an outdated Chromium runtime; define a security-update process.
- Do not promise Edge-beating performance without repeatable benchmarks.
- Do not publish packages until the engine integration and smoke tests pass.

## References

- [Tauri bundle targets](https://v2.tauri.app/reference/config/)
- [Tauri Android APK builds](https://v2.tauri.app/distribute/google-play/)
- [CEF application components and architecture](https://chromiumembedded.github.io/cef/tutorial)
- [Tauri Windows installers](https://v2.tauri.app/distribute/windows-installer/)
- [Tauri distribution guide](https://tauri.app/distribute/)
