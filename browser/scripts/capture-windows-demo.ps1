param(
  [Parameter(Mandatory = $true)][string]$InstallerPath,
  [Parameter(Mandatory = $true)][string]$OutputDirectory
)

$ErrorActionPreference = "Stop"
New-Item -ItemType Directory -Force -Path $OutputDirectory | Out-Null
$installer = (Resolve-Path $InstallerPath).Path

Write-Host "Installing the built PGlove package silently..."
$install = Start-Process -FilePath $installer -ArgumentList @("/S") -Wait -PassThru
if ($install.ExitCode -ne 0) { throw "PGlove installer exited with code $($install.ExitCode)." }

$exe = Join-Path $env:ProgramFiles "PGlove\PGlove.exe"
if (-not (Test-Path $exe)) { throw "Installed browser executable was not found: $exe" }

Write-Host "Launching the installed PGlove browser..."
$browser = Start-Process -FilePath $exe -ArgumentList @("--url=https://pglove.jo3.org/") -PassThru
try {
  $deadline = (Get-Date).AddSeconds(50)
  do {
    Start-Sleep -Seconds 1
    $browser.Refresh()
    if ($browser.HasExited) { throw "PGlove exited during startup (code $($browser.ExitCode))." }
  } while ($browser.MainWindowHandle -eq [IntPtr]::Zero -and (Get-Date) -lt $deadline)
  if ($browser.MainWindowHandle -eq [IntPtr]::Zero) {
    throw "PGlove started but no visible desktop window appeared within 50 seconds."
  }

  Add-Type @"
using System;
using System.Runtime.InteropServices;
public static class PGloveDemoWindow {
  [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr hWnd);
  [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr hWnd, int nCmdShow);
}
"@
  [PGloveDemoWindow]::ShowWindow($browser.MainWindowHandle, 9) | Out-Null
  [PGloveDemoWindow]::SetForegroundWindow($browser.MainWindowHandle) | Out-Null
  Start-Sleep -Seconds 10
  $browser.Refresh()
  if ($browser.HasExited) { throw "PGlove exited before demo capture (code $($browser.ExitCode))." }

  choco install ffmpeg --no-progress -y
  $env:Path += ";C:\ProgramData\chocolatey\bin;C:\tools\ffmpeg\bin"
  $ffmpegCommand = Get-Command ffmpeg.exe -ErrorAction SilentlyContinue
  if (-not $ffmpegCommand) { throw "FFmpeg was not found after installation." }
  $ffmpeg = $ffmpegCommand.Source

  $screenshot = Join-Path $OutputDirectory "pglove-demo.png"
  $video = Join-Path $OutputDirectory "pglove-demo.mp4"

  & $ffmpeg -hide_banner -loglevel error -y -f gdigrab -framerate 1 -i desktop -frames:v 1 $screenshot
  if ($LASTEXITCODE -ne 0 -or -not (Test-Path $screenshot)) {
    throw "Could not capture the PGlove desktop screenshot."
  }
  if ((Get-Item $screenshot).Length -lt 10000) {
    throw "Captured screenshot is unexpectedly small; refusing to publish a likely blank or failed capture."
  }

  & $ffmpeg -hide_banner -loglevel error -y -f gdigrab -framerate 12 -i desktop -t 12 -vf "scale=1280:-2" -c:v libx264 -preset ultrafast -crf 30 -pix_fmt yuv420p -movflags +faststart $video
  if ($LASTEXITCODE -ne 0 -or -not (Test-Path $video)) {
    throw "Could not record the PGlove demo video."
  }
  if ((Get-Item $video).Length -lt 10000) {
    throw "Captured video is unexpectedly small; refusing to publish a failed recording."
  }

  @"
PGlove Windows x64 automated demo
Installer: $([IO.Path]::GetFileName($installer))
Launch URL: https://pglove.jo3.org/
Capture: GitHub Actions Windows desktop, 12-second screen recording
"@ | Set-Content -Path (Join-Path $OutputDirectory "DEMO-INFO.txt") -Encoding utf8
}
finally {
  if ($browser -and -not $browser.HasExited) {
    taskkill.exe /PID $browser.Id /T /F | Out-Null
  }
}
