$ErrorActionPreference = "Stop"

$consoleFolder = $PSScriptRoot
$programFilesX86 = [Environment]::GetFolderPath("ProgramFilesX86")
$vswhere = Join-Path $programFilesX86 "Microsoft Visual Studio\Installer\vswhere.exe"

if (-not (Test-Path $vswhere)) {
    throw "Visual Studio Installer was not found. Install Visual Studio C++ Build Tools."
}

$vsPath = & $vswhere -latest -products "*" -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath |
    Select-Object -First 1
if (-not $vsPath) {
    throw "MSVC C++ tools were not found. Install Desktop development with C++."
}

$setupScript = Join-Path $vsPath "Common7\Tools\VsDevCmd.bat"
$sourceFile = Join-Path $consoleFolder "main.cpp"
$outputFile = Join-Path $consoleFolder "study.exe"

if (-not (Test-Path $setupScript)) {
    throw "Could not find MSVC environment setup: $setupScript"
}

$commandLine = 'call "' + $setupScript + '" -arch=x64 >nul && cl /nologo /EHsc /Zi /Fe:"' + $outputFile + '" "' + $sourceFile + '"'
& cmd.exe /d /c $commandLine
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

Write-Host "Legacy console build successful. Run .\legacy\console\study.exe"
