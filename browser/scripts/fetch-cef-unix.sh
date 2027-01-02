#!/usr/bin/env bash
set -euo pipefail

platform="${CEF_PLATFORM:-}"
case "$platform" in
  linux64) digest_key="linux64_sha1" ;;
  macosx64) digest_key="macosx64_sha1" ;;
  *) echo "Set CEF_PLATFORM to linux64 or macosx64." >&2; exit 2 ;;
esac

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
INFO="${ROOT}/browser/engine/cef-host/CEF_VERSION.txt"
VERSION="$(sed -n '2p' "$INFO")"
EXPECTED="$(sed -n "s/^"${digest_key}"=//p" "$INFO")"
[[ "$VERSION" =~ ^[0-9]+\.[0-9]+\.[0-9]+ ]] || { echo "Invalid CEF version pin." >&2; exit 1; }
[[ "$EXPECTED" =~ ^[a-fA-F0-9]{40}$ ]] || { echo "Missing or malformed CEF SHA-1 pin for $platform." >&2; exit 1; }

BASE_URL="https://cef-builds.spotifycdn.com"
NAME="cef_binary_${VERSION}_${platform}.tar.bz2"
DOWNLOAD_DIR="${ROOT}/build/deps/cef-download"
mkdir -p "$DOWNLOAD_DIR"
ARCHIVE="${DOWNLOAD_DIR}/${NAME}"
# CEF archives are large; resume interrupted transfers and retry transient CDN
# resets rather than restarting a several-hundred-megabyte download.
# A cache hit is accepted only after hashing the full archive against the repo pin.
# Partial or corrupt cache entries are discarded and safely downloaded again.
if [[ -f "$ARCHIVE" ]]; then
  if [[ "$platform" == "linux64" ]]; then
    CACHED="$(sha1sum "$ARCHIVE" | awk '{print $1}')"
  else
    CACHED="$(shasum -a 1 "$ARCHIVE" | awk '{print $1}')"
  fi
  if [[ "$CACHED" != "$EXPECTED" ]]; then
    echo "Cached CEF archive failed SHA-1; downloading a fresh copy."
    rm -f "$ARCHIVE"
  else
    echo "Reusing SHA-1-verified CEF archive from Actions cache."
  fi
fi
if [[ ! -f "$ARCHIVE" ]]; then
  curl --fail --location --retry 6 --retry-all-errors --retry-delay 3 \
    --connect-timeout 30 --max-time 0 --continue-at - "${BASE_URL}/${NAME}" -o "$ARCHIVE"
fi
curl --fail --location --retry 5 --retry-all-errors --retry-delay 2 \
  --connect-timeout 30 --max-time 60 "${BASE_URL}/${NAME}.sha1" -o "${ARCHIVE}.sha1"

PUBLISHED="$(tr -d '[:space:]' < "${ARCHIVE}.sha1")"
[[ "$PUBLISHED" == "$EXPECTED" ]] || { echo "Official CEF sidecar does not match the repository pin." >&2; exit 1; }
if [[ "$platform" == "linux64" ]]; then
  ACTUAL="$(sha1sum "$ARCHIVE" | awk '{print $1}')"
else
  ACTUAL="$(shasum -a 1 "$ARCHIVE" | awk '{print $1}')"
fi
[[ "$ACTUAL" == "$EXPECTED" ]] || { echo "CEF archive SHA-1 mismatch." >&2; exit 1; }

EXTRACT_DIR="${DOWNLOAD_DIR}/extracted"
CEF_ROOT=""
if [[ -d "$EXTRACT_DIR" ]]; then
  CEF_ROOT="$(find "$EXTRACT_DIR" -mindepth 1 -maxdepth 1 -type d -print -quit)"
fi
if [[ -z "$CEF_ROOT" || ! -f "${CEF_ROOT}/include/cef_app.h" ]]; then
  rm -rf "$EXTRACT_DIR"
  mkdir -p "$EXTRACT_DIR"
  tar -xjf "$ARCHIVE" -C "$EXTRACT_DIR"
  CEF_ROOT="$(find "$EXTRACT_DIR" -mindepth 1 -maxdepth 1 -type d -print -quit)"
fi
[[ -f "${CEF_ROOT}/include/cef_app.h" ]] || { echo "Invalid CEF archive: cef_app.h missing." >&2; exit 1; }
if [[ -n "${GITHUB_ENV:-}" ]]; then
  echo "CEF_ROOT=${CEF_ROOT}" >> "$GITHUB_ENV"
fi
printf 'Verified CEF %s (%s), SHA-1 %s\nCEF_ROOT=%s\n' "$VERSION" "$platform" "$ACTUAL" "$CEF_ROOT"
