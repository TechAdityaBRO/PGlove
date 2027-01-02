[CmdletBinding()]
param()
$ErrorActionPreference = "Stop"

$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "../..")).Path
$infoPath = Join-Path $repoRoot "browser/engine/cef-host/CEF_VERSION.txt"
$info = Get-Content $infoPath
$version = ($info | Where-Object { $_ -match '^[0-9]+\.' } | Select-Object -First 1).Trim()
$expected = ($info | Where-Object { $_ -match '^windows64_sha1=' } | Select-Object -First 1) -replace '^windows64_sha1=', ''
if ($expected -notmatch '^[A-Fa-f0-9]{40}$') { throw "Pinned Windows CEF SHA-1 is missing or malformed." }

$baseUrl = "https://cef-builds.spotifycdn.com"
$name = "cef_binary_${version}_windows64.tar.bz2"
$downloadDir = Join-Path $repoRoot "build/deps/cef-download"
New-Item -ItemType Directory -Force $downloadDir | Out-Null
$archive = Join-Path $downloadDir $name
$url = "$baseUrl/$name"

# Reuse only a complete archive that matches the repository's pinned digest.
if (Test-Path $archive) {
    $cached = (Get-FileHash $archive -Algorithm SHA1).Hash.ToLowerInvariant()
    if ($cached -ne $expected.ToLowerInvariant()) {
        Write-Host "Cached CEF archive failed SHA-1; removing it."
        Remove-Item $archive -Force
    } else {
        Write-Host "Reusing SHA-1-verified CEF archive from Actions cache."
    }
}
if (-not (Test-Path $archive)) {
    Write-Host "Downloading official CEF $version for Windows x64."
    & curl.exe --fail --location --retry 6 --retry-all-errors --retry-delay 3 --connect-timeout 30 --continue-at - --output $archive $url
    if ($LASTEXITCODE -ne 0) { throw "CEF download failed with curl exit code $LASTEXITCODE." }
}

$sidecarPath = "$archive.sha1"
& curl.exe --fail --location --retry 5 --retry-all-errors --retry-delay 2 --connect-timeout 30 --output $sidecarPath "$url.sha1"
if ($LASTEXITCODE -ne 0) { throw "CEF SHA-1 sidecar download failed with curl exit code $LASTEXITCODE." }
$sidecar = [System.IO.File]::ReadAllText($sidecarPath).Trim()
if ($sidecar -notmatch '^[A-Fa-f0-9]{40}(?:\s|$)') { throw "Official CEF SHA-1 sidecar is malformed." }
if ($sidecar.Substring(0, 40).ToLowerInvariant() -ne $expected.ToLowerInvariant()) {
    throw "Official CEF sidecar does not match the repository pin."
}
$actual = (Get-FileHash $archive -Algorithm SHA1).Hash.ToLowerInvariant()
if ($actual -ne $expected.ToLowerInvariant()) { throw "CEF archive SHA-1 mismatch." }

$extractDir = Join-Path $downloadDir "extracted"
$root = $null
if (Test-Path $extractDir) {
    $root = Get-ChildItem $extractDir -Directory | Select-Object -First 1
}
if (-not $root -or -not (Test-Path (Join-Path $root.FullName "include/cef_app.h"))) {
    if (Test-Path $extractDir) { Remove-Item $extractDir -Recurse -Force }
    New-Item -ItemType Directory -Force $extractDir | Out-Null
    tar -xjf $archive -C $extractDir
    if ($LASTEXITCODE -ne 0) { throw "CEF archive extraction failed with exit code $LASTEXITCODE." }
    $root = Get-ChildItem $extractDir -Directory | Select-Object -First 1
}
if (-not $root -or -not (Test-Path (Join-Path $root.FullName "include/cef_app.h"))) {
    throw "Invalid CEF archive: include/cef_app.h is missing."
}
"CEF_ROOT=$($root.FullName)" >> $env:GITHUB_ENV
Write-Host "Verified CEF archive SHA-1: $actual"
Write-Host "CEF_ROOT=$($root.FullName)"
