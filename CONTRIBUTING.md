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
<details>
<summary>Current public stargazers and contributors</summary>

_The full public roster is populated by the community-credits workflow._

</details>
<!-- PGlove community roster: end -->

A star is appreciated, but it is not a contribution requirement. Please do not
ask people to star the project in exchange for review or support.

## Community standards

Community participation follows [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md).
Report security vulnerabilities privately using [SECURITY.md](SECURITY.md).
