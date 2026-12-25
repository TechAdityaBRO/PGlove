# Arch Linux package

This directory builds an installable `pglove-bin` package from the verified
Linux x64 CEF archive produced by PGlove's desktop build workflow. It installs
the browser under `/opt/pglove`, adds `/usr/bin/pglove` and registers a
`pglove.desktop` launcher for desktop environments such as Aditya Linux /
Hyprland.

The package deliberately consumes the exact CI-built archive instead of
rebuilding Chromium/CEF inside makepkg. The workflow passes the archive's
SHA-256 digest into makepkg; do not replace this with `SKIP`.

## Local package build

1. Build PGlove using `browser/scripts/fetch-cef-unix.sh` and
   `browser/scripts/build-cef-unix.sh`.
2. Copy the resulting archive to this directory as
   `PGlove-linux-x64-v2.1.0.tar.gz` (replace the version as needed).
3. Calculate its digest and build:

```sh
export PGLOVE_VERSION=2.1.0
export PGLOVE_ARCHIVE_SHA256="$(sha256sum "PGlove-linux-x64-v${PGLOVE_VERSION}.tar.gz" | cut -d' ' -f1)"
makepkg --cleanbuild --syncdeps --install
```

Install the resulting `.pkg.tar.zst` with pacman. The package keeps CEF's
sandbox enabled and installs only the verified `chrome-sandbox` helper as
root-owned mode 4755. Do not run PGlove with `--no-sandbox`.

## Wayland / Hyprland

The Linux host asks Chromium's Ozone backend to auto-select the display
platform. On a Wayland session, CEF can use its Wayland backend when that
backend is present in the pinned CEF build; otherwise it can use XWayland.
Actual launch and navigation still need testing on a real Aditya Linux image.
