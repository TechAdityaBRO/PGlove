[CmdletBinding()]
param(
    [ValidateSet("Debug", "Release")]
    [string]$Configuration = "Release",
    [string]$CefRoot = $env:CEF_ROOT
)
$ErrorActionPreference = "Stop"
$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "../..")).Path
$sourceDir = Join-Path $repoRoot "browser/engine/cef-host"
$buildDir = Join-Path $repoRoot "build/cef-host"

if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) {
    throw "CMake 3.21 or newer is required."
}
if ([string]::IsNullOrWhiteSpace($CefRoot) -or -not (Test-Path (Join-Path $CefRoot "include/cef_app.h"))) {
    throw "Set CEF_ROOT to an extracted official CEF Windows x64 binary distribution."
}
if (-not (Test-Path (Join-Path $CefRoot "libcef_dll/CMakeLists.txt"))) {
    throw "CEF_ROOT is missing the matching libcef_dll_wrapper source. Use a complete CEF binary distribution."
}
if (-not (Test-Path (Join-Path $CefRoot "Release/libcef.lib"))) {
    throw "CEF_ROOT is missing Release/libcef.lib. Check that this is the Windows x64 distribution."
}
if (-not (Test-Path (Join-Path $CefRoot "Release/bootstrap.exe"))) {
    throw "CEF_ROOT is missing Release/bootstrap.exe required for the sandboxed bootstrap build."
}

Write-Host "Configuring PGlove against CEF at: $CefRoot"
cmake -S $sourceDir -B $buildDir -A x64 -DCEF_ROOT="$CefRoot" -DUSE_SANDBOX=ON
if ($LASTEXITCODE -ne 0) { throw "CEF CMake configuration failed." }

cmake --build $buildDir --config $Configuration --parallel
if ($LASTEXITCODE -ne 0) { throw "PGlove CEF host build failed." }

$outputDir = Join-Path $buildDir $Configuration
$required = @("PGlove.exe", "PGlove.dll", "libcef.dll", "icudtl.dat")
$missing = $required | Where-Object { -not (Test-Path (Join-Path $outputDir $_)) }
if ($missing.Count -gt 0) {
    throw "Build completed but the staged runtime is incomplete: $($missing -join ', ')"
}
Write-Host "PGlove native Chromium host built. Output: $outputDir"
Write-Host "Run PGlove.exe from this directory; do not copy the executable alone."
