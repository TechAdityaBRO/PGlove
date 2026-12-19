# Contributing to PGlove

Thanks for helping improve PGlove. This repository contains the public website and distribution pages; changes to the browser engine or extension packages may live in separate repositories.

## Before opening a change

1. Check existing issues and pull requests for related work.
2. Keep changes focused and explain the user-visible impact.
3. Do not replace, rename, or remove published download artifacts or public URLs without maintainer approval.
4. Never commit credentials, API tokens, private keys, personal data, or generated build output.

## Local checks

PGlove's website is a static HTML/CSS/JavaScript site. No package install or build step is required.

- Open changed pages locally and test desktop and narrow mobile widths.
- Check navigation, buttons, download links, and in-page anchors.
- Test keyboard navigation and reduced-motion settings when changing interactions.
- Run the repository's GitHub Actions checks before requesting review.

## Pull requests

- Use a descriptive title, such as `Fix mobile navigation spacing`.
- Describe what changed, why it changed, and how it was tested.
- Include screenshots for visual changes when practical.
- Call out any changed URLs, release artifacts, metadata, or external services.
- Keep unrelated formatting or generated-file changes out of the diff.

A maintainer will review compatibility and may request changes before merging.
