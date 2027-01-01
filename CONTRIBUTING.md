# Contributing to PGlove

Thanks for helping improve PGlove. This repository contains the browser
application, Android client, native CEF host, website and release automation.

## Before opening a change

1. Check existing issues and pull requests for related work.
2. Keep changes focused and explain the user-visible impact.
3. Do not replace, rename, or remove published download artifacts or public URLs without maintainer approval.
4. Never commit credentials, API tokens, private keys, personal data, or generated build output.
5. Never describe a feature as working unless its implementation and relevant tests support the claim.

## Local checks

### Desktop CEF

Read [browser/README.md](browser/README.md) for platform build prerequisites.
Use one complete official CEF distribution for headers, wrapper source,
libraries and runtime assets; do not mix CEF versions.

### Android

Read [android/README.md](android/README.md). Run the unit tests and build a
debug APK:

```sh
gradle -p android :app:testDebugUnitTest :app:assembleDebug
```

### Tor routing

Read [browser/TOR_MODE.md](browser/TOR_MODE.md). Tor changes must preserve
fail-closed behavior: no direct network fallback when the SOCKS5 proxy is
unavailable. Run the Tor exit verifier against a local Tor daemon before
claiming that routing works:

```sh
python browser/tools/verify_tor_proxy.py
```

Do not describe PGlove as Tor Browser or promise anonymity. The desktop Tor
integration requires a separately installed local Tor daemon; Android does not
currently support this mode.

### Website and UI

- Open changed pages locally and test desktop and narrow mobile widths.
- Check navigation, buttons, download links, and in-page anchors.
- Test keyboard navigation and reduced-motion settings when changing interactions.
- Include real screenshots for visual changes where practical. The desktop CI
  workflow installs and launches the Windows package and captures a screenshot
  and short video; these files are published to the PR branch after a successful
  run.

## Pull requests

- Use a descriptive title, such as `Fix mobile navigation spacing`.
- Describe what changed, why it changed, and how it was tested.
- Include relevant CI links and manual test evidence.
- Call out changed URLs, release artifacts, metadata, or external services.
- Keep unrelated formatting or generated-file changes out of the diff.
- Do not create release tags or publish stable artifacts as part of ordinary
  feature work.

## Credit and recognition

PGlove thanks everyone who stars the repository and contributes code,
documentation, testing or issue reports. The public, GitHub-attributed roster
is maintained in [COMMUNITY.md](COMMUNITY.md), with links to the live
[stargazers](https://github.com/TechAdityaBRO/PGlove/stargazers) and
[contributors](https://github.com/TechAdityaBRO/PGlove/graphs/contributors)
pages. GitHub does not expose private stargazers through the public API, so
private stars cannot be listed.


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

A star is appreciated, but it is not a contribution requirement. Please do not
ask people to star the project in exchange for review or support.

## Community standards

Community participation follows [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md).
Report security vulnerabilities privately using [SECURITY.md](SECURITY.md).
