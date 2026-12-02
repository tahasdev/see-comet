# build_forge.ps1 — Mode 1: Comet Forge Build Script (clang-cl + Ninja + Skia m124)
# Usage:
#   .\build_forge.ps1              (Default: build)
#   .\build_forge.ps1 rebuild      (Clean, configure, and build)
#   .\build_forge.ps1 clean        (Clean build directory)

param(
    [ValidateSet("build", "rebuild", "clean", "configure")]
    [string]$Action = "build",
    [ValidateSet("Release", "Debug")]
    [string]$Config = "Release",
    [string]$MsvcDir = $(if ($env:MSVC_DIR) { $env:MSVC_DIR } else { "<path-to-msvc>\VC" }),
    [string]$MingwDir = $(if ($env:MINGW64_HOME) { $env:MINGW64_HOME } else { "<path-to-mingw64>" })
)

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

$VCVARS     = Join-Path $MsvcDir "Auxiliary\Build\vcvars64.bat"
$CLANG_CL   = Join-Path $MingwDir "bin\clang-cl.exe"
$NINJA      = Join-Path $MingwDir "bin\ninja.exe"
$BUILD_DIR  = "$PSScriptRoot\build_clang"
$SOURCE_DIR = $PSScriptRoot

if (-not (Test-Path $VCVARS))   { Write-Error "vcvars64.bat not found: $VCVARS"; exit 1 }
if (-not (Test-Path $CLANG_CL)) { Write-Error "clang-cl not found: $CLANG_CL"; exit 1 }
if (-not (Test-Path $NINJA))    { Write-Error "ninja not found: $NINJA"; exit 1 }

function Exec-VC([string]$cmd) {
    cmd /c "call `"$VCVARS`" && $cmd"
    if ($LASTEXITCODE -ne 0) {
        Write-Error "Command failed (Exit code: $LASTEXITCODE)"
    }
}

switch ($Action) {
    "clean" {
        Write-Host "==> [Comet Forge] Cleaning: $BUILD_DIR" -ForegroundColor Yellow
        if (Test-Path $BUILD_DIR) { Remove-Item $BUILD_DIR -Recurse -Force }
        Write-Host "==> Cleaned." -ForegroundColor Green
    }
    "configure" {
        Write-Host "==> [Comet Forge] CMake Configure ($Config)..." -ForegroundColor Cyan
        Exec-VC "cmake -S `"$SOURCE_DIR`" -B `"$BUILD_DIR`" -G Ninja -DUSE_WEBKIT_NATIVE=OFF "-DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded`$<CONFIG:Debug>:Debug`" -DCMAKE_C_COMPILER=`"$CLANG_CL`" -DCMAKE_CXX_COMPILER=`"$CLANG_CL`" -DCMAKE_BUILD_TYPE=$Config"
        Write-Host "==> Configure complete." -ForegroundColor Green
    }
    "build" {
        if (-not (Test-Path "$BUILD_DIR\build.ninja")) {
            Write-Host "==> Configuring for the first time..." -ForegroundColor Cyan
            Exec-VC "cmake -S `"$SOURCE_DIR`" -B `"$BUILD_DIR`" -G Ninja -DUSE_WEBKIT_NATIVE=OFF "-DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded`$<CONFIG:Debug>:Debug`" -DCMAKE_C_COMPILER=`"$CLANG_CL`" -DCMAKE_CXX_COMPILER=`"$CLANG_CL`" -DCMAKE_BUILD_TYPE=$Config"
        }
        Write-Host "==> [Comet Forge] Fast Build (-j8, OBJECT Library)..." -ForegroundColor Cyan
        Exec-VC "cmake --build `"$BUILD_DIR`" -j8"
        Write-Host "==> Build SUCCEEDED!" -ForegroundColor Green
    }
    "rebuild" {
        Write-Host "==> [Comet Forge] Rebuilding..." -ForegroundColor Yellow
        if (Test-Path $BUILD_DIR) { Remove-Item $BUILD_DIR -Recurse -Force }
        Exec-VC "cmake -S `"$SOURCE_DIR`" -B `"$BUILD_DIR`" -G Ninja -DUSE_WEBKIT_NATIVE=OFF "-DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded`$<CONFIG:Debug>:Debug`" -DCMAKE_C_COMPILER=`"$CLANG_CL`" -DCMAKE_CXX_COMPILER=`"$CLANG_CL`" -DCMAKE_BUILD_TYPE=$Config"
        Exec-VC "cmake --build `"$BUILD_DIR`" -j8"
        Write-Host "==> Rebuild SUCCEEDED!" -ForegroundColor Green
    }
}
