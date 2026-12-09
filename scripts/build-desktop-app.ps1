param(
    [string]$QtPath = "C:\Qt\6.12.0\msvc2022_64"
)

$ErrorActionPreference = "Stop"

$repoRoot = Split-Path -Parent $PSScriptRoot
$buildFolder = Join-Path $repoRoot "build"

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
    throw "Qt MSVC 2022 kit was not found. Pass its folder with -QtPath."
}
if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) {
    throw "CMake was not found. Install CMake and add it to PATH."
}
if (-not (Get-Command ninja -ErrorAction SilentlyContinue)) {
    throw "Ninja was not found. Install Ninja and add it to PATH."
}

$programFilesX86 = [Environment]::GetFolderPath("ProgramFilesX86")
$vswhere = Join-Path $programFilesX86 "Microsoft Visual Studio\Installer\vswhere.exe"
if (-not (Test-Path $vswhere)) {
    throw "Visual Studio Installer was not found. Install Visual Studio 2022 C++ Build Tools."
}

$vsPath = & $vswhere -latest -products "*" -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath |
    Select-Object -First 1
if (-not $vsPath) {
    throw "MSVC C++ tools were not found. Install Desktop development with C++."
}

$setupScript = Join-Path $vsPath "Common7\Tools\VsDevCmd.bat"
if (-not (Test-Path $setupScript)) {
    throw "Could not find MSVC environment setup: $setupScript"
}

$commandLine = 'call "' + $setupScript + '" -arch=x64 >nul && cmake -S "' + $repoRoot + '" -B "' + $buildFolder + '" -G Ninja -DCMAKE_PREFIX_PATH="' + $QtPath + '" && cmake --build "' + $buildFolder + '" && ctest --test-dir "' + $buildFolder + '" --output-on-failure'
& cmd.exe /d /c $commandLine
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

$appExe = Join-Path $buildFolder "SmartStudyTimeOptimizer.exe"
$windeployqt = Join-Path $QtPath "bin\windeployqt.exe"
$env:VCINSTALLDIR = Join-Path $vsPath "VC\"

if (-not (Test-Path $appExe)) {
    throw "The application executable was not created: $appExe"
}
if (-not (Test-Path $windeployqt)) {
    throw "windeployqt was not found: $windeployqt"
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

Write-Host "Build and tests completed successfully."
Write-Host "Application: $appExe"
Write-Host "Portable folder: $deployFolder"
Write-Host "Portable ZIP: $zipPath"
