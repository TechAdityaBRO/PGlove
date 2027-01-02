# PGlove

**A browser with a new generation.**  
Made in India 🇮🇳 for the world.

<p align="center">
  <a href="https://pglove.jo3.org/"><strong>Website</strong></a> ·
  <a href="https://pglove.jo3.org/releases.html">Release centre</a> ·
  <a href="https://pglove.jo3.org/docs.html">Documentation</a> ·
  <a href="https://pglove.jo3.org/platforms.html">Platforms</a> ·
  <a href="https://github.com/TechAdityaBRO/PGlove/releases">Downloads</a> ·
  <a href="https://github.com/TechAdityaBRO/PGlove/issues">Report an issue</a>
</p>

<p align="center">
  <img alt="Latest release" src="https://img.shields.io/github/v/release/TechAdityaBRO/PGlove?sort=date&display_name=tag">
  <img alt="License" src="https://img.shields.io/github/license/TechAdityaBRO/PGlove">
  <img alt="Stars" src="https://img.shields.io/github/stars/TechAdityaBRO/PGlove">
  <img alt="Last commit" src="https://img.shields.io/github/last-commit/TechAdityaBRO/PGlove">
</p>

---

## The browser, reimagined

PGlove is an open-source browser project focused on a clear, approachable browsing experience and cross-platform development. The project is built in the open: current capabilities, unfinished work and release availability are documented separately so that a prototype is never mistaken for a shipped feature.

- **Desktop:** native application development using Chromium Embedded Framework (CEF).
- **Android:** a separate app built on Android System WebView.
- **Legacy 1.x:** the earlier Tauri 2, Rust and platform-WebView implementation.

## Project status

| Track | Technology | Status |
| --- | --- | --- |
| PGlove 1.x | Tauri 2, Rust, platform WebView | Legacy line; v1.0.3 is its final published release. |
| PGlove 2.x desktop | CEF / Chromium | Active development; browser UI integration and end-to-end workflows remain in progress. |
| PGlove 2.x Android | Android System WebView | Active development; feature parity with desktop is not claimed. |

**Release status:** v2.0.0 is the last stable 2.x release. v2.0.12 is a prerelease. v2.1.0 is under development and has not been published as a stable release. Always use the [GitHub Releases page](https://github.com/TechAdityaBRO/PGlove/releases) as the source of truth.

### What is in place

- CEF desktop host source and CI build jobs for Windows, Linux and macOS.
- Desktop packaging workflows for a Windows installer, Linux archive and macOS application bundle.
- Android WebView app with multi-tab navigation, tab URL restoration after activity recreation, and HTTP/HTTPS downloads.
- Android release workflow with a persistent-signing requirement for stable releases.
- Responsive project website and a separate desktop browser UI prototype.

### What still needs validation

- Full integration of the desktop browser UI with the native CEF host.
- Complete and tested tabs, navigation, bookmarks, history, downloads and permission workflows.
- Android device testing across supported versions.
- Security review, accessibility checks and end-to-end acceptance testing.
- Publisher signing and notarization for desktop installers.
- Repeatable performance benchmarks on documented hardware.

A successful compile or package is not proof that every browser workflow works. Performance targets are not published results; see the [Speedometer 3.1 test plan](browser/performance/SPEEDOMETER-3.1.md).

## Browser experience

The website now uses original animated product storytelling and interactive blue-glass surfaces. Desktop screenshots and recordings are kept out of the public product page; CI capture artifacts remain available for engineering validation when a workflow produces them.

## Downloads

Download only builds listed on the [PGlove GitHub Releases page](https://github.com/TechAdityaBRO/PGlove/releases). The release page identifies whether a build is stable or prerelease and lists the assets actually published.

Planned v2.1.0 package targets include:

- Windows x64 installer (.exe)
- Linux x64 portable archive (.tar.gz)
- macOS application bundle (.zip)
- Arch Linux package (.pkg.tar.zst)
- Android release APK (.apk)
- SHA-256 checksums

These are planned targets, not a claim that all packages are currently available. GitHub Actions artifacts are temporary build outputs and may require repository access.

## Architecture

### Desktop

The browser/ directory contains the CEF host, build scripts, packaging configuration, UI prototype and engineering notes. CEF embeds Chromium in a native desktop application.

- Windows: native x64 host and NSIS installer pipeline.
- Linux: native x64 host and portable archive pipeline.
- macOS: native x64 host and application bundle pipeline.

### Android

The android/ directory contains the Android app. It uses the device's system-provided WebView, which is updated through the device's WebView provider. It does not bundle desktop CEF.

### Repository map

| Path | Purpose |
| --- | --- |
| android/ | Android WebView app and Gradle build |
| browser/ | CEF host, desktop UI prototype, scripts and packaging |
| index.html | Main website |
| features.html, extensions.html, roadmap.html, support.html | Website pages |
| privacy/, terms/ | Legal pages |
| tools/ | Asset and sub-page generators |
| .github/workflows/ | CI, desktop, Android and release automation |

## Build and development

### Desktop CEF

Start with [browser/README.md](browser/README.md) for prerequisites and platform-specific build commands. Build scripts are in browser/scripts/; CI workflows are in .github/workflows/.

### Android

See [android/README.md](android/README.md). The project uses Gradle and the Android SDK.

Build a debug APK:

```bash
cd android
./gradlew :app:assembleDebug
```

On Windows, use gradlew.bat instead of ./gradlew.

### Website

The website is hand-written HTML, CSS and JavaScript, with no framework or bundler. It is hosted through GitHub Pages. Review the PowerShell generators in tools/ before editing generated pages so regeneration does not overwrite manual changes.

## Privacy and security

The desktop CEF host supports SOCKS5 routing through a local Tor daemon when launched with --tor. This is not Tor Browser parity and does not guarantee anonymity. Fingerprinting defenses, first-party isolation, managed Tor lifecycle and Android Tor routing are not implemented.

The project aims to avoid telemetry and unnecessary tracking in its browser application. Review each platform implementation and its dependencies before making privacy claims about a particular build.

Please report security vulnerabilities privately using [SECURITY.md](SECURITY.md), rather than posting exploit details in a public issue.

## Contributing

Contributions, bug reports and focused feature proposals are welcome.

1. Read [CONTRIBUTING.md](CONTRIBUTING.md).
2. Check [existing issues](https://github.com/TechAdityaBRO/PGlove/issues) before opening a duplicate.
3. Include the platform, build/version, reproduction steps and relevant logs in bug reports.
4. Do not claim features, compatibility or performance results that have not been tested.

Community participation follows the [Code of Conduct](CODE_OF_CONDUCT.md). See [COMMUNITY.md](COMMUNITY.md) for community information.


## Community

A big thank-you to everyone who stars, forks, and contributes to PGlove. These are public GitHub profile photos; select an avatar to visit that person's profile.

<!-- PGlove community roster: start -->
### ⭐ Stargazers — 22 stars (22 public profiles available)

<a href="https://github.com/aditechsudo" title="@aditechsudo"><img src="https://avatars.githubusercontent.com/u/370591390?v=4" width="56" height="56" alt="@aditechsudo" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/AmmaTechPro" title="@AmmaTechPro"><img src="https://avatars.githubusercontent.com/u/270946712?v=4" width="56" height="56" alt="@AmmaTechPro" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/anitagitub" title="@anitagitub"><img src="https://avatars.githubusercontent.com/u/307964613?v=4" width="56" height="56" alt="@anitagitub" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/BRO-GANG" title="@BRO-GANG"><img src="https://avatars.githubusercontent.com/u/263923585?v=4" width="56" height="56" alt="@BRO-GANG" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/Cr4shOv3rrid3" title="@Cr4shOv3rrid3"><img src="https://avatars.githubusercontent.com/u/20394927?v=4" width="56" height="56" alt="@Cr4shOv3rrid3" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/cuteylaila" title="@cuteylaila"><img src="https://avatars.githubusercontent.com/u/371055547?v=4" width="56" height="56" alt="@cuteylaila" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/fullstackivanhzz" title="@fullstackivanhzz"><img src="https://avatars.githubusercontent.com/u/336279201?v=4" width="56" height="56" alt="@fullstackivanhzz" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/heyongjun666" title="@heyongjun666"><img src="https://avatars.githubusercontent.com/u/130472181?v=4" width="56" height="56" alt="@heyongjun666" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/khalilgharbaoui" title="@khalilgharbaoui"><img src="https://avatars.githubusercontent.com/u/8024057?v=4" width="56" height="56" alt="@khalilgharbaoui" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/Musiker15" title="@Musiker15"><img src="https://avatars.githubusercontent.com/u/49867381?v=4" width="56" height="56" alt="@Musiker15" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/nguyenxuanhai-arch" title="@nguyenxuanhai-arch"><img src="https://avatars.githubusercontent.com/u/149055727?v=4" width="56" height="56" alt="@nguyenxuanhai-arch" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/ninamaprotech-maker" title="@ninamaprotech-maker"><img src="https://avatars.githubusercontent.com/u/325234494?v=4" width="56" height="56" alt="@ninamaprotech-maker" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/nullbyte89" title="@nullbyte89"><img src="https://avatars.githubusercontent.com/u/272588952?v=4" width="56" height="56" alt="@nullbyte89" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/Pranjall-Gupta" title="@Pranjall-Gupta"><img src="https://avatars.githubusercontent.com/u/174760024?v=4" width="56" height="56" alt="@Pranjall-Gupta" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/RamyAkin" title="@RamyAkin"><img src="https://avatars.githubusercontent.com/u/141675045?v=4" width="56" height="56" alt="@RamyAkin" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/sameershaik22" title="@sameershaik22"><img src="https://avatars.githubusercontent.com/u/202689126?v=4" width="56" height="56" alt="@sameershaik22" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/TechAdityaBRO" title="@TechAdityaBRO"><img src="https://avatars.githubusercontent.com/u/273487397?v=4" width="56" height="56" alt="@TechAdityaBRO" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/TechDarshil" title="@TechDarshil"><img src="https://avatars.githubusercontent.com/u/348293253?v=4" width="56" height="56" alt="@TechDarshil" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/TestAksGirl" title="@TestAksGirl"><img src="https://avatars.githubusercontent.com/u/361854183?v=4" width="56" height="56" alt="@TestAksGirl" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/ukgabi" title="@ukgabi"><img src="https://avatars.githubusercontent.com/u/358408808?v=4" width="56" height="56" alt="@ukgabi" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/w4deve" title="@w4deve"><img src="https://avatars.githubusercontent.com/u/329279584?v=4" width="56" height="56" alt="@w4deve" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/wintopye" title="@wintopye"><img src="https://avatars.githubusercontent.com/u/260358617?v=4" width="56" height="56" alt="@wintopye" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>

[View stargazers](https://github.com/TechAdityaBRO/PGlove/stargazers).

### 🍴 Fork owners (7)

<a href="https://github.com/aditechsudo/PGlove" title="Fork by @aditechsudo"><img src="https://avatars.githubusercontent.com/u/370591390?v=4" width="56" height="56" alt="Fork by @aditechsudo" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/AmmaTechPro/PGlove" title="Fork by @AmmaTechPro"><img src="https://avatars.githubusercontent.com/u/270946712?v=4" width="56" height="56" alt="Fork by @AmmaTechPro" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/anitagitub/PGlove" title="Fork by @anitagitub"><img src="https://avatars.githubusercontent.com/u/307964613?v=4" width="56" height="56" alt="Fork by @anitagitub" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/cuteylaila/PGlove" title="Fork by @cuteylaila"><img src="https://avatars.githubusercontent.com/u/371055547?v=4" width="56" height="56" alt="Fork by @cuteylaila" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/ninamaprotech-maker/PGlove" title="Fork by @ninamaprotech-maker"><img src="https://avatars.githubusercontent.com/u/325234494?v=4" width="56" height="56" alt="Fork by @ninamaprotech-maker" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/TechDarshil/PGlove" title="Fork by @TechDarshil"><img src="https://avatars.githubusercontent.com/u/348293253?v=4" width="56" height="56" alt="Fork by @TechDarshil" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/TestAksGirl/PGlove" title="Fork by @TestAksGirl"><img src="https://avatars.githubusercontent.com/u/361854183?v=4" width="56" height="56" alt="Fork by @TestAksGirl" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>

- [@aditechsudo](https://github.com/aditechsudo) — [their PGlove fork](https://github.com/aditechsudo/PGlove)
- [@AmmaTechPro](https://github.com/AmmaTechPro) — [their PGlove fork](https://github.com/AmmaTechPro/PGlove)
- [@anitagitub](https://github.com/anitagitub) — [their PGlove fork](https://github.com/anitagitub/PGlove)
- [@cuteylaila](https://github.com/cuteylaila) — [their PGlove fork](https://github.com/cuteylaila/PGlove)
- [@ninamaprotech-maker](https://github.com/ninamaprotech-maker) — [their PGlove fork](https://github.com/ninamaprotech-maker/PGlove)
- [@TechDarshil](https://github.com/TechDarshil) — [their PGlove fork](https://github.com/TechDarshil/PGlove)
- [@TestAksGirl](https://github.com/TestAksGirl) — [their PGlove fork](https://github.com/TestAksGirl/PGlove)

[Explore all forks](https://github.com/TechAdityaBRO/PGlove/forks).

### 💻 Contributors (7)

<a href="https://github.com/aditechsudo" title="@aditechsudo"><img src="https://avatars.githubusercontent.com/u/370591390?v=4" width="56" height="56" alt="@aditechsudo" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/AmmaTechPro" title="@AmmaTechPro"><img src="https://avatars.githubusercontent.com/u/270946712?v=4" width="56" height="56" alt="@AmmaTechPro" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/anitagitub" title="@anitagitub"><img src="https://avatars.githubusercontent.com/u/307964613?v=4" width="56" height="56" alt="@anitagitub" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/cuteylaila" title="@cuteylaila"><img src="https://avatars.githubusercontent.com/u/371055547?v=4" width="56" height="56" alt="@cuteylaila" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/TechAdityaBRO" title="@TechAdityaBRO"><img src="https://avatars.githubusercontent.com/u/273487397?v=4" width="56" height="56" alt="@TechAdityaBRO" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/TechDarshil" title="@TechDarshil"><img src="https://avatars.githubusercontent.com/u/348293253?v=4" width="56" height="56" alt="@TechDarshil" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>
<a href="https://github.com/TestAksGirl" title="@TestAksGirl"><img src="https://avatars.githubusercontent.com/u/361854183?v=4" width="56" height="56" alt="@TestAksGirl" style="border-radius:50%;object-fit:cover;vertical-align:middle;margin:4px" /></a>

- [@aditechsudo](https://github.com/aditechsudo) — 5 contributions
- [@AmmaTechPro](https://github.com/AmmaTechPro) — 1 contribution
- [@anitagitub](https://github.com/anitagitub) — 1 contribution
- [@cuteylaila](https://github.com/cuteylaila) — 2 contributions
- [@TechAdityaBRO](https://github.com/TechAdityaBRO) — 548 contributions
- [@TechDarshil](https://github.com/TechDarshil) — 1 contribution
- [@TestAksGirl](https://github.com/TestAksGirl) — 3 contributions

[View contribution activity](https://github.com/TechAdityaBRO/PGlove/graphs/contributors).
<!-- PGlove community roster: end -->

## Links

- [PGlove website](https://pglove.jo3.org/)
- [GitHub repository](https://github.com/TechAdityaBRO/PGlove)
- [GitHub Releases](https://github.com/TechAdityaBRO/PGlove/releases)
- [Roadmap](https://pglove.jo3.org/roadmap.html)
- [Support](https://pglove.jo3.org/support.html)
- [Codeberg mirror](https://codeberg.org/TechAditya/PGlove/)
- Email: [pglove@atomicmail.io](mailto:pglove@atomicmail.io)

## Credits

PGlove is developed by Aditya Kumar Sethi and contributors, with BRO GANG Studios and D1M Studios. The project is made in India.

Pokémon and all related trademarks belong to The Pokémon Company. PGlove's archived Pokémon-themed work is an unaffiliated fan project and is not endorsed by The Pokémon Company.

## License

PGlove is licensed under the [BSD 3-Clause License](LICENSE).


## Website and documentation

The public website has dedicated pages for [features](https://pglove.jo3.org/features.html), [platforms](https://pglove.jo3.org/platforms.html), [architecture](https://pglove.jo3.org/architecture.html), [security](https://pglove.jo3.org/security.html), [releases](https://pglove.jo3.org/releases.html), [performance](https://pglove.jo3.org/performance.html), and [documentation](https://pglove.jo3.org/docs.html). The visual direction and implementation tokens are recorded in [DESIGN.md](DESIGN.md).

The website is a product overview, not a substitute for release evidence. Refer to the platform notes and v2.1 stability gates before describing a feature as production-ready.
