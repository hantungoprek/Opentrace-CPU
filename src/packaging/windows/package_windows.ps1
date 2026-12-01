$ErrorActionPreference = "Stop"

$RootDir = (Resolve-Path "$PSScriptRoot\..\..\..").Path
$BuildDir = Join-Path $RootDir "build-windows-x64"
$DistDir = Join-Path $RootDir "dist\windows"

Write-Host "=== Building Windows 10+ x64 Release ==="
cmake --preset windows-x64-release -S $RootDir
cmake --build --preset windows-x64-release --config Release

Write-Host "=== Running Unit Tests ==="
ctest --preset windows-x64-release

Write-Host "=== Staging Windows Binaries ==="
New-Item -ItemType Directory -Force -Path $DistDir | Out-Null
Copy-Item "$BuildDir\Release\cpu_benchmark_gui.exe" -Destination $DistDir -Force
Copy-Item "$BuildDir\Release\cpu_benchmark_cli.exe" -Destination $DistDir -Force

if (Get-Command windeployqt -ErrorAction SilentlyContinue) {
    windeployqt --release (Join-Path $DistDir "cpu_benchmark_gui.exe")
} else {
    Write-Warning "windeployqt not found in PATH. Ensure Qt6 runtime DLLs are bundled."
}

Write-Host "=== Generating Windows Package via CPack ==="
cpack --config "$BuildDir\CPackConfig.cmake" -C Release -G ZIP -B $DistDir
Write-Host "Windows release candidate staged at: $DistDir"
