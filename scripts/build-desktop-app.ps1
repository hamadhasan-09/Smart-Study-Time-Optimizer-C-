param(
    [string]$QtPath = "C:\Qt\6.12.0\msvc2022_64"
)

$ErrorActionPreference = "Stop"

$repoRoot = Split-Path -Parent $PSScriptRoot
$desktopFolder = Join-Path $repoRoot "desktop-app"
$buildFolder = Join-Path $desktopFolder "build"

if (-not (Test-Path $QtPath)) {
    $qtCandidates = @()
    if (Test-Path "C:\Qt") {
        $qtCandidates = Get-ChildItem "C:\Qt" -Directory |
            Sort-Object Name -Descending |
            ForEach-Object { Join-Path $_.FullName "msvc2022_64" }
    }

    $foundQt = $qtCandidates | Where-Object { Test-Path $_ } | Select-Object -First 1
    if ($foundQt) {
        $QtPath = $foundQt
    }
}

if (-not (Test-Path $QtPath)) {
    Write-Error "Qt MSVC 2022 kit was not found. Pass its folder with -QtPath."
    exit 1
}

if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) {
    Write-Error "CMake was not found. Install CMake and add it to PATH."
    exit 1
}

if (-not (Get-Command ninja -ErrorAction SilentlyContinue)) {
    Write-Error "Ninja was not found. Install Ninja and add it to PATH."
    exit 1
}

$programFilesX86 = [Environment]::GetFolderPath("ProgramFilesX86")
$vswhere = Join-Path $programFilesX86 "Microsoft Visual Studio\Installer\vswhere.exe"
if (-not (Test-Path $vswhere)) {
    Write-Error "Visual Studio Installer was not found. Install Visual Studio 2022 C++ Build Tools."
    exit 1
}

$vsPath = & $vswhere -latest -products "*" -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath |
    Select-Object -First 1

if (-not $vsPath) {
    Write-Error "MSVC C++ tools were not found. Install Desktop development with C++."
    exit 1
}

$setupScript = Join-Path $vsPath "Common7\Tools\VsDevCmd.bat"
if (-not (Test-Path $setupScript)) {
    Write-Error "Could not find MSVC environment setup: $setupScript"
    exit 1
}

$commandLine = 'call "' + $setupScript + '" -arch=x64 >nul && cmake -S "' + $desktopFolder + '" -B "' + $buildFolder + '" -G Ninja -DCMAKE_PREFIX_PATH="' + $QtPath + '" && cmake --build "' + $buildFolder + '" --config Release && ctest --test-dir "' + $buildFolder + '" -C Release --output-on-failure'
& cmd.exe /d /c $commandLine

if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

Write-Host ""
Write-Host "Build and tests completed successfully."

$appExe = Join-Path $buildFolder "SmartStudyTimeOptimizer.exe"
$windeployqt = Join-Path $QtPath "bin\windeployqt.exe"
$env:VCINSTALLDIR = Join-Path $vsPath "VC\"

if (-not (Test-Path $appExe)) {
    Write-Error "The application executable was not created: $appExe"
    exit 1
}

if (-not (Test-Path $windeployqt)) {
    Write-Error "windeployqt was not found: $windeployqt"
    exit 1
}

$deployFolder = Join-Path $repoRoot "dist\SmartStudyTimeOptimizer"
if (Test-Path $deployFolder) {
    Remove-Item $deployFolder -Recurse -Force
}

New-Item -ItemType Directory -Path $deployFolder -Force | Out-Null
$deployExe = Join-Path $deployFolder "SmartStudyTimeOptimizer.exe"
Copy-Item $appExe $deployExe

& $windeployqt --release --compiler-runtime --no-translations $deployExe
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

$zipPath = Join-Path $repoRoot "SmartStudyTimeOptimizer-Windows.zip"
if (Test-Path $zipPath) {
    Remove-Item $zipPath -Force
}

Compress-Archive -Path (Join-Path $deployFolder "*") -DestinationPath $zipPath -Force

Write-Host "Portable application folder: $deployFolder"
Write-Host "Portable ZIP package: $zipPath"
Write-Host "Run: .\dist\SmartStudyTimeOptimizer\SmartStudyTimeOptimizer.exe"
