#!/usr/bin/env bash
set -euo pipefail

if [[ -z "${CEF_ROOT:-}" || ! -f "${CEF_ROOT}/include/cef_app.h" ]]; then
  echo "CEF_ROOT must point to an extracted official CEF distribution." >&2
  exit 2
fi

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
HOST_DIR="${ROOT}/browser/engine/cef-host"
BUILD_DIR="${ROOT}/build/cef-host"
CONFIGURATION="${CONFIGURATION:-Release}"

if [[ "${OSTYPE:-}" == darwin* ]]; then
  cmake -S "${HOST_DIR}" -B "${BUILD_DIR}" -G Xcode \
    -DCEF_ROOT="${CEF_ROOT}" -DPROJECT_ARCH="${CMAKE_OSX_ARCHITECTURES:-x86_64}" \
    -DUSE_SANDBOX=ON
  cmake --build "${BUILD_DIR}" --config "${CONFIGURATION}" --target PGlove --parallel
  APP="${BUILD_DIR}/${CONFIGURATION}/PGlove.app"
  [[ -d "${APP}" ]] || { echo "Expected app bundle missing: ${APP}" >&2; exit 1; }
  [[ -f "${CEF_ROOT}/LICENSE.txt" ]] || { echo "CEF LICENSE.txt is missing from the pinned distribution." >&2; exit 1; }
  mkdir -p "${APP}/Contents/Resources"
  cp "${CEF_ROOT}/LICENSE.txt" "${APP}/Contents/Resources/CEF-LICENSE.txt"
  cp "${ROOT}/browser/privacy/THIRD_PARTY_NOTICES.md" "${APP}/Contents/Resources/THIRD-PARTY-NOTICES.txt"
  cp "${ROOT}/browser/privacy/licenses/MPL-2.0.txt" "${APP}/Contents/Resources/MPL-2.0.txt"
  printf 'PGlove native CEF host\nCEF: %s\nPlatform: macOS x64\n' "$(sed -n '2p' "${HOST_DIR}/CEF_VERSION.txt")" > "${APP}/Contents/Resources/BUILD-INFO.txt"
  ditto -c -k --sequesterRsrc --keepParent "${APP}" "${ROOT}/build/PGlove-macos.zip"
else
  cmake -S "${HOST_DIR}" -B "${BUILD_DIR}" -G Ninja \
    -DCMAKE_BUILD_TYPE="${CONFIGURATION}" -DCEF_ROOT="${CEF_ROOT}" -DUSE_SANDBOX=ON
  cmake --build "${BUILD_DIR}" --target PGlove --parallel
  OUT="${BUILD_DIR}/${CONFIGURATION}"
  for file in PGlove libcef.so icudtl.dat chrome-sandbox; do
    [[ -e "${OUT}/${file}" ]] || { echo "Required Linux runtime file missing: ${OUT}/${file}" >&2; exit 1; }
  done
  [[ -f "${CEF_ROOT}/LICENSE.txt" ]] || { echo "CEF LICENSE.txt is missing from the pinned distribution." >&2; exit 1; }
  cp "${CEF_ROOT}/LICENSE.txt" "${OUT}/CEF-LICENSE.txt"
  cp "${ROOT}/browser/privacy/THIRD_PARTY_NOTICES.md" "${OUT}/THIRD-PARTY-NOTICES.txt"
  cp "${ROOT}/browser/privacy/licenses/MPL-2.0.txt" "${OUT}/MPL-2.0.txt"
  printf 'PGlove native CEF host\nCEF: %s\nPlatform: Linux x64\n' "$(sed -n '2p' "${HOST_DIR}/CEF_VERSION.txt")" > "${OUT}/BUILD-INFO.txt"
  chmod 4755 "${OUT}/chrome-sandbox"
  tar -C "${OUT}" -czf "${ROOT}/build/PGlove-linux-x64.tar.gz" .
fi
