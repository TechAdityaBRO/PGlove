#!/usr/bin/env python3
"""Guard the desktop CEF workflow against known CI configuration regressions."""

from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]


def require(condition: bool, message: str) -> None:
    if not condition:
        raise SystemExit(message)


desktop = (ROOT / ".github/workflows/desktop-binaries.yml").read_text(encoding="utf-8")
checks = (ROOT / ".github/workflows/browser-checks.yml").read_text(encoding="utf-8")
unix_fetch = (ROOT / "browser/scripts/fetch-cef-unix.sh").read_text(encoding="utf-8")
windows_fetch = (ROOT / "browser/scripts/fetch-cef-windows.ps1").read_text(encoding="utf-8")
version_file = (ROOT / "browser/engine/cef-host/CEF_VERSION.txt").read_text(encoding="utf-8")

require("  pull_request:" in desktop, "Desktop builds must run for pull requests.")
require('branches: [main, "feature/**"]' in desktop, "Desktop builds must run on main and feature branch pushes.")
require("runs-on: macos-26-intel" in desktop, "macOS x64 CEF must use an Intel runner.")
require('version="0.1.' in desktop and "GITHUB_RUN_NUMBER" in desktop, "Non-tag CI builds need an automatic version fallback.")
require("fetch-cef-windows.ps1" in desktop and "fetch-cef-unix.sh" in desktop, "Desktop workflow must invoke both platform-specific CEF fetch helpers.")
require(unix_fetch.startswith("#!/usr/bin/env bash"), "Unix CEF fetch helper must be a Bash script.")
require("CEF_PLATFORM" in unix_fetch and "sha1sum" in unix_fetch and "shasum" in unix_fetch, "Unix CEF fetch helper must validate Linux and macOS distributions.")
require(windows_fetch.startswith("[CmdletBinding()]"), "Windows CEF fetch helper must be a PowerShell script.")
require("Get-FileHash" in windows_fetch and "windows64_sha1" in windows_fetch, "Windows CEF fetch helper must validate the pinned Windows archive.")
cmake_host = (ROOT / "browser/engine/cef-host/CMakeLists.txt").read_text(encoding="utf-8")
require("file(TO_CMAKE_PATH" in cmake_host and "CEF_LIB_DEBUG_CMAKE" in cmake_host and "CEF_LIB_RELEASE_CMAKE" in cmake_host,
        "Windows CEF library paths must be normalized before calling CEF's CMake logical-target macro.")
require("--retry-all-errors" in unix_fetch and "--continue-at -" in unix_fetch,
        "Unix CEF downloads must retry transient failures and resume interrupted archives.")
require("[System.IO.File]::ReadAllText" in windows_fetch and ".Content.Trim()" not in windows_fetch, "Windows CEF sidecar must be read as text, not treated as a byte array.")
require(re.search(r"^windows64_sha1=[a-fA-F0-9]{40}$", version_file, re.MULTILINE), "Pinned Windows CEF digest is missing or malformed.")
require(re.search(r"^linux64_sha1=[a-fA-F0-9]{40}$", version_file, re.MULTILINE), "Pinned Linux CEF digest is missing or malformed.")
require(re.search(r"^macosx64_sha1=[a-fA-F0-9]{40}$", version_file, re.MULTILINE), "Pinned macOS CEF digest is missing or malformed.")
require("desktop-binaries.yml" in checks and "validate_desktop_ci.py" in checks, "Source checks must run when the desktop workflow changes and execute this validator.")

print("Desktop CI workflow, platform runners, CEF helper types, and checksum pins look consistent.")
