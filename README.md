# PGlove

**A browser with a new generation.**  
Made in India 🇮🇳 for the world.

[Website](https://pglove.jo3.org/) · [Release centre](https://pglove.jo3.org/releases.html) · [Downloads](https://github.com/TechAdityaBRO/PGlove/releases) · [Issues](https://github.com/TechAdityaBRO/PGlove/issues) · [Codeberg mirror](https://codeberg.org/TechAditya/PGlove/)

![Latest release](https://img.shields.io/github/v/release/TechAdityaBRO/PGlove?sort=date&display_name=tag)
![License](https://img.shields.io/github/license/TechAdityaBRO/PGlove)
![Stars](https://img.shields.io/github/stars/TechAdityaBRO/PGlove)
![Last commit](https://img.shields.io/github/last-commit/TechAdityaBRO/PGlove)
![Browser checks](https://github.com/TechAdityaBRO/PGlove/actions/workflows/browser-checks.yml/badge.svg)
![Desktop builds](https://github.com/TechAdityaBRO/PGlove/actions/workflows/desktop-binaries.yml/badge.svg)

---

## Project status — December 2026

PGlove has two distinct development tracks. They are documented separately because they use different browser architectures.

| Track | Technology | Current status |
| --- | --- | --- |
| **PGlove 1.x** | Tauri 2, Rust and the platform WebView (WebView2 on Windows) | Legacy stable line; v1.0.3 is the last stable release. |
| **PGlove 2.x** | Chromium Embedded Framework (CEF) on desktop; Android System WebView on Android | New cross-platform browser work. CI builds exist; product UI and browser features are still being integrated and validated. |

The latest published 2.x build is `v2.0.12`, marked as a prerelease. It has platform assets on the [GitHub Releases page](https://github.com/TechAdityaBRO/PGlove/releases), but it is not a stable release. PGlove `v2.1.0` is still under development; do not treat a tag or a successful compile as proof that a finished browser has shipped.

### What is working

- Cross-platform CEF host source and native CI build jobs for Windows x64, Linux x64 and macOS x64.
- Desktop packaging workflows for a Windows installer, Linux archive and macOS application bundle.
- An Android browser using the device's Chromium-based System WebView, with multi-tab navigation, tab URL restoration after activity recreation, and HTTP/HTTPS downloads.
- An Android release workflow that builds a release-variant APK and verifies its signing before publishing.
- A responsive PGlove website and a separate desktop browser UI prototype.

### What is still in progress

- Connecting the custom PGlove desktop UI to the native CEF host.
- Completing and testing real browser workflows such as tabs, navigation, bookmarks, history, downloads and permissions in the new host.
- Completing Android bookmarks, persistent history, site permission prompts and testing across supported Android versions and devices.
- End-to-end acceptance testing, accessibility checks and repeatable performance benchmarks.
- Publisher signing and notarization for desktop installers. Unsigned packages can trigger operating-system warnings.

**Performance note:** Windows 11 and low-resource hardware are design targets, not benchmark results. No claim of being faster than Chrome, Edge or Safari is made without repeatable tests. PGlove's Speedometer 3.1 target and measurement procedure are documented in [browser/performance/SPEEDOMETER-3.1.md](browser/performance/SPEEDOMETER-3.1.md). The initial target is a median score of 42; it has not yet been measured or achieved.

## See PGlove in action

A real desktop screenshot and walkthrough will be added after CI successfully installs and launches the actual Windows build. No placeholder images are used.

## Download

Use the [GitHub Releases page](https://github.com/TechAdityaBRO/PGlove/releases) as the source of truth for downloadable builds.

The current v2.0.12 prerelease has Windows, Linux, macOS and Android assets on the Releases page. PGlove v2.1.0 is not published yet. Its release workflow is intended to attach:
- Windows x64 installer (`.exe`)
- Linux x64 portable archive (`.tar.gz`)
- macOS x64 application bundle (`.zip`)
- Arch Linux package (`.pkg.tar.zst`)
- Android release APK (`.apk`)
- SHA-256 checksums

Only files visible on the [Releases page](https://github.com/TechAdityaBRO/PGlove/releases) are public downloads. GitHub Actions artifacts are temporary build outputs and may require repository access.

The Android release workflow currently generates a temporary signing key in CI rather than using a persistent publisher key. Consequently, separately built APKs may not be update-compatible with one another. Read the release notes before replacing an installed build; uninstalling an earlier build can remove its local app data.

## Architecture

### Desktop: Chromium Embedded Framework

The `browser/` directory contains the CEF host, build scripts, packaging configuration, UI prototype and engineering notes. CEF embeds Chromium in a native desktop application; it is separate from the older Tauri/WebView2 v1.x implementation.

- Windows: native x64 host and NSIS installer pipeline.
- Linux: native x64 host and portable archive pipeline.
- macOS: native x64 host and application bundle pipeline.

A passing CI build confirms that the configured target compiles and packages. It does not, by itself, confirm that all browser interactions work correctly.

### Android: Android System WebView

The `android/` directory contains the Android app. It uses Android's system-provided WebView, which is based on Chromium and is updated through the device's WebView provider. It does not bundle desktop CEF.

The current Android app is an early browser shell. Feature parity with the desktop target is not claimed.

## Repository layout

| Path | Purpose |
| --- | --- |
| `android/` | Android WebView app and Gradle build |
| `browser/` | CEF host, desktop UI prototype, scripts and packaging |
| `index.html` | Main PGlove website |
| `features.html`, `extensions.html`, `roadmap.html`, `support.html` | Website sub-pages |
| `privacy/`, `terms/` | Legal pages |
| `tools/` | Deterministic asset and sub-page generators |
| `.github/workflows/` | CI, desktop, Android and release automation |

## Build and development

### Desktop CEF

Read [browser/README.md](browser/README.md) for prerequisites and platform-specific commands. The native build scripts live in `browser/scripts/`; the CI workflows are in `.github/workflows/`.

### Android

Read [android/README.md](android/README.md). The project uses Gradle and the Android SDK. A debug APK can be built locally with:

```bash
cd android
./gradlew :app:assembleDebug
```

On Windows, use `gradlew.bat` instead of `./gradlew`.

### Website

The website is hand-written HTML, CSS and JavaScript, with no framework or bundler. The project is hosted through GitHub Pages behind Cloudflare DNS.

Website sub-pages and visual assets are generated by the PowerShell scripts in `tools/`. Review those generators before editing generated pages so future regeneration does not overwrite changes.

## Privacy and security

The desktop CEF host supports real Tor SOCKS5 routing when launched with
`--tor` and a local Tor daemon is running. See
[desktop Tor mode](browser/TOR_MODE.md) for setup and the end-to-end exit check.
This is not Tor Browser parity: fingerprinting defenses, first-party isolation,
managed Tor lifecycle and Android Tor routing are not implemented.

The project aims to avoid telemetry and unnecessary tracking in its browser application. Review each platform implementation and its dependencies before making privacy claims about a particular build. Report security vulnerabilities privately using [SECURITY.md](SECURITY.md), rather than posting exploit details in a public issue.

## Contributing

Contributions, bug reports and focused feature proposals are welcome.

1. Read [CONTRIBUTING.md](CONTRIBUTING.md).
2. Check existing [issues](https://github.com/TechAdityaBRO/PGlove/issues) before opening a duplicate.
3. Include the platform, build/version, reproduction steps and relevant logs in bug reports.
4. Do not claim browser features or performance results that have not been tested.

Community participation follows [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md).

## Community and links

- [All public stargazers and contributors](COMMUNITY.md) — refreshed automatically from GitHub.

<!-- PGlove community roster: start -->
### ⭐ Public stargazers (21)

<a href="https://github.com/aditechsudo" title="@aditechsudo"><img src="https://avatars.githubusercontent.com/u/370591390?v=4" width="48" height="48" alt="@aditechsudo" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/AmmaTechPro" title="@AmmaTechPro"><img src="https://avatars.githubusercontent.com/u/270946712?v=4" width="48" height="48" alt="@AmmaTechPro" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/anitagitub" title="@anitagitub"><img src="https://avatars.githubusercontent.com/u/307964613?v=4" width="48" height="48" alt="@anitagitub" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/BRO-GANG" title="@BRO-GANG"><img src="https://avatars.githubusercontent.com/u/263923585?v=4" width="48" height="48" alt="@BRO-GANG" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/Cr4shOv3rrid3" title="@Cr4shOv3rrid3"><img src="https://avatars.githubusercontent.com/u/20394927?v=4" width="48" height="48" alt="@Cr4shOv3rrid3" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/cuteylaila" title="@cuteylaila"><img src="https://avatars.githubusercontent.com/u/371055547?v=4" width="48" height="48" alt="@cuteylaila" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/fullstackivanhzz" title="@fullstackivanhzz"><img src="https://avatars.githubusercontent.com/u/336279201?v=4" width="48" height="48" alt="@fullstackivanhzz" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/heyongjun666" title="@heyongjun666"><img src="https://avatars.githubusercontent.com/u/130472181?v=4" width="48" height="48" alt="@heyongjun666" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/khalilgharbaoui" title="@khalilgharbaoui"><img src="https://avatars.githubusercontent.com/u/8024057?v=4" width="48" height="48" alt="@khalilgharbaoui" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/Musiker15" title="@Musiker15"><img src="https://avatars.githubusercontent.com/u/49867381?v=4" width="48" height="48" alt="@Musiker15" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/nguyenxuanhai-arch" title="@nguyenxuanhai-arch"><img src="https://avatars.githubusercontent.com/u/149055727?v=4" width="48" height="48" alt="@nguyenxuanhai-arch" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/ninamaprotech-maker" title="@ninamaprotech-maker"><img src="https://avatars.githubusercontent.com/u/325234494?v=4" width="48" height="48" alt="@ninamaprotech-maker" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/nullbyte89" title="@nullbyte89"><img src="https://avatars.githubusercontent.com/u/272588952?v=4" width="48" height="48" alt="@nullbyte89" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/Pranjall-Gupta" title="@Pranjall-Gupta"><img src="https://avatars.githubusercontent.com/u/174760024?v=4" width="48" height="48" alt="@Pranjall-Gupta" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/RamyAkin" title="@RamyAkin"><img src="https://avatars.githubusercontent.com/u/141675045?v=4" width="48" height="48" alt="@RamyAkin" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/sameershaik22" title="@sameershaik22"><img src="https://avatars.githubusercontent.com/u/202689126?v=4" width="48" height="48" alt="@sameershaik22" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/TechAdityaBRO" title="@TechAdityaBRO"><img src="https://avatars.githubusercontent.com/u/273487397?v=4" width="48" height="48" alt="@TechAdityaBRO" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/TechDarshil" title="@TechDarshil"><img src="https://avatars.githubusercontent.com/u/348293253?v=4" width="48" height="48" alt="@TechDarshil" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/TestAksGirl" title="@TestAksGirl"><img src="https://avatars.githubusercontent.com/u/361854183?v=4" width="48" height="48" alt="@TestAksGirl" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/ukgabi" title="@ukgabi"><img src="https://avatars.githubusercontent.com/u/358408808?v=4" width="48" height="48" alt="@ukgabi" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/wintopye" title="@wintopye"><img src="https://avatars.githubusercontent.com/u/260358617?v=4" width="48" height="48" alt="@wintopye" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a>

- [@aditechsudo](https://github.com/aditechsudo)
- [@AmmaTechPro](https://github.com/AmmaTechPro)
- [@anitagitub](https://github.com/anitagitub)
- [@BRO-GANG](https://github.com/BRO-GANG)
- [@Cr4shOv3rrid3](https://github.com/Cr4shOv3rrid3)
- [@cuteylaila](https://github.com/cuteylaila)
- [@fullstackivanhzz](https://github.com/fullstackivanhzz)
- [@heyongjun666](https://github.com/heyongjun666)
- [@khalilgharbaoui](https://github.com/khalilgharbaoui)
- [@Musiker15](https://github.com/Musiker15)
- [@nguyenxuanhai-arch](https://github.com/nguyenxuanhai-arch)
- [@ninamaprotech-maker](https://github.com/ninamaprotech-maker)
- [@nullbyte89](https://github.com/nullbyte89)
- [@Pranjall-Gupta](https://github.com/Pranjall-Gupta)
- [@RamyAkin](https://github.com/RamyAkin)
- [@sameershaik22](https://github.com/sameershaik22)
- [@TechAdityaBRO](https://github.com/TechAdityaBRO)
- [@TechDarshil](https://github.com/TechDarshil)
- [@TestAksGirl](https://github.com/TestAksGirl)
- [@ukgabi](https://github.com/ukgabi)
- [@wintopye](https://github.com/wintopye)

### 💻 Contributors (7)

<a href="https://github.com/aditechsudo" title="@aditechsudo"><img src="https://avatars.githubusercontent.com/u/370591390?v=4" width="48" height="48" alt="@aditechsudo" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/AmmaTechPro" title="@AmmaTechPro"><img src="https://avatars.githubusercontent.com/u/270946712?v=4" width="48" height="48" alt="@AmmaTechPro" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/anitagitub" title="@anitagitub"><img src="https://avatars.githubusercontent.com/u/307964613?v=4" width="48" height="48" alt="@anitagitub" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/cuteylaila" title="@cuteylaila"><img src="https://avatars.githubusercontent.com/u/371055547?v=4" width="48" height="48" alt="@cuteylaila" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/TechAdityaBRO" title="@TechAdityaBRO"><img src="https://avatars.githubusercontent.com/u/273487397?v=4" width="48" height="48" alt="@TechAdityaBRO" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/TechDarshil" title="@TechDarshil"><img src="https://avatars.githubusercontent.com/u/348293253?v=4" width="48" height="48" alt="@TechDarshil" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a> <a href="https://github.com/TestAksGirl" title="@TestAksGirl"><img src="https://avatars.githubusercontent.com/u/361854183?v=4" width="48" height="48" alt="@TestAksGirl" style="border-radius:50%;object-fit:cover;vertical-align:middle" /></a>

- [@aditechsudo](https://github.com/aditechsudo) — 5 contributions
- [@AmmaTechPro](https://github.com/AmmaTechPro) — 1 contributions
- [@anitagitub](https://github.com/anitagitub) — 1 contributions
- [@cuteylaila](https://github.com/cuteylaila) — 2 contributions
- [@TechAdityaBRO](https://github.com/TechAdityaBRO) — 419 contributions
- [@TechDarshil](https://github.com/TechDarshil) — 1 contributions
- [@TestAksGirl](https://github.com/TestAksGirl) — 3 contributions
<!-- PGlove community roster: end -->
- [Live GitHub stargazers](https://github.com/TechAdityaBRO/PGlove/stargazers)
- [Live GitHub contributor graph](https://github.com/TechAdityaBRO/PGlove/graphs/contributors)
- [PGlove website](https://pglove.jo3.org/)
- [GitHub repository](https://github.com/TechAdityaBRO/PGlove)
- [GitHub Releases](https://github.com/TechAdityaBRO/PGlove/releases)
- [Codeberg mirror](https://codeberg.org/TechAditya/PGlove/)
- [itch.io](https://progroupco.itch.io/pglove)
- [Support page](https://pglove.jo3.org/support.html)
- Email: [pglove@atomicmail.io](mailto:pglove@atomicmail.io)

## Credits

PGlove is developed by Aditya Kumar Sethi and contributors, with BRO GANG Studios and D1M Studios. The project is made in India.

Pokémon and all related trademarks belong to The Pokémon Company. PGlove's archived Pokémon-themed work is an unaffiliated fan project and is not endorsed by The Pokémon Company.

## License

PGlove is licensed under the [BSD 3-Clause License](LICENSE).
