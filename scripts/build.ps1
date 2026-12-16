$ErrorActionPreference = "Stop"

$projectFolder = Split-Path -Parent $PSScriptRoot
$programFilesX86 = [Environment]::GetFolderPath("ProgramFilesX86")
$vswhere = Join-Path $programFilesX86 "Microsoft Visual Studio\Installer\vswhere.exe"

if (-not (Test-Path $vswhere)) {
    throw "Visual Studio Installer was not found. Install Visual Studio 2022 C++ Build Tools."
}

$vsPath = & $vswhere -latest -products "*" -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath |
    Select-Object -First 1

if (-not $vsPath) {
    throw "MSVC C++ tools were not found. Install the Desktop development with C++ workload."
}

$setupScript = Join-Path $vsPath "Common7\Tools\VsDevCmd.bat"
$sourceFile = Join-Path $projectFolder "main.cpp"
$outputFile = Join-Path $projectFolder "study.exe"

if (-not (Test-Path $setupScript)) {
    throw "Could not find the Visual Studio environment setup script: $setupScript"
}

$commandLine = 'call "' + $setupScript + '" -arch=x64 >nul && cl /nologo /EHsc /std:c++17 /Fe:"' + $outputFile + '" "' + $sourceFile + '"'
& cmd.exe /d /c $commandLine

if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

Write-Host "Build successful. Run .\study.exe"
