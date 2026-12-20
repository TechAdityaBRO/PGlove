[CmdletBinding()]
param(
    [string]$Configuration = "Release",
    [string]$RuntimeDirectory = $env:PGLOVE_CEF_DIR,
    [switch]$SkipRuntimeCheck
)
$ErrorActionPreference = "Stop"
$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "../..")).Path
$checker = Join-Path $repoRoot "browser/platform/windows/PGlove.EngineCheck.csproj"

Write-Host "PGlove Windows development build"
Write-Host "Repository: $repoRoot"

if (-not (Get-Command dotnet -ErrorAction SilentlyContinue)) {
    throw ".NET 8 SDK is required. Install it from https://dotnet.microsoft.com/download/dotnet/8.0"
}
dotnet build $checker --configuration $Configuration
if ($LASTEXITCODE -ne 0) { throw "C# diagnostic helper build failed." }

if (-not $SkipRuntimeCheck) {
    if ([string]::IsNullOrWhiteSpace($RuntimeDirectory)) {
        Write-Warning "PGLOVE_CEF_DIR is unset. Built the diagnostic helper only; no browser installer is produced."
        exit 0
    }
    $exe = Join-Path $repoRoot "browser/platform/windows/bin/$Configuration/net8.0/PGlove.EngineCheck.exe"
    if (-not (Test-Path $exe)) {
        $exe = Join-Path $repoRoot "browser/platform/windows/bin/$Configuration/net8.0/PGlove.EngineCheck"
    }
    & $exe $RuntimeDirectory
    if ($LASTEXITCODE -ne 0) { throw "CEF runtime validation failed." }
}
Write-Host "Development checks completed. This script does not create a browser installer."
