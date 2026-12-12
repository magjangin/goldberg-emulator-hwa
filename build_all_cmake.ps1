param(
    [switch]$Clean,
    [switch]$Package,
    [string]$CMakeExe = "",
    [string]$VcpkgToolchain = ""
)

$ErrorActionPreference = "Stop"

function Resolve-CMakeExecutable {
    param([string]$Override)
    if ($Override -and (Test-Path $Override)) { return $Override }

    $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    if (Test-Path $vswhere) {
        $vsPath = & $vswhere -latest -products * -requires Microsoft.Component.MSBuild -property installationPath 2>$null
        if ($vsPath) {
            $candidate = Join-Path $vsPath "Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
            if (Test-Path $candidate) { return $candidate }
        }
    }

    $cmd = Get-Command cmake -ErrorAction SilentlyContinue
    if ($cmd) { return $cmd.Source }

    $fallback = "C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
    if (Test-Path $fallback) { return $fallback }

    throw "cmake.exe not found. Pass -CMakeExe or install Visual Studio CMake / add cmake to PATH."
}

function Resolve-VcpkgToolchain {
    param([string]$Override)
    if ($Override -and (Test-Path $Override)) { return $Override }

    if ($env:VCPKG_ROOT) {
        $candidate = Join-Path $env:VCPKG_ROOT "scripts\buildsystems\vcpkg.cmake"
        if (Test-Path $candidate) { return ($candidate -replace '\\', '/') }
    }

    $fallback = "H:/source/repos/vcpkg/scripts/buildsystems/vcpkg.cmake"
    if (Test-Path $fallback) { return $fallback }

    throw "vcpkg.cmake not found. Set VCPKG_ROOT or pass -VcpkgToolchain."
}

$CMAKE_EXE = Resolve-CMakeExecutable -Override $CMakeExe
$VCPKG_TOOLCHAIN = Resolve-VcpkgToolchain -Override $VcpkgToolchain
Write-Host "Using CMake: $CMAKE_EXE"
Write-Host "Using vcpkg toolchain: $VCPKG_TOOLCHAIN"

function Invoke-CMakeBuild {
    param(
        [string]$BuildDir,
        [string]$Arch,
        [string]$Triplet,
        [string]$Experimental,
        [string[]]$Targets
    )

    if ($Clean -and (Test-Path $BuildDir)) {
        Remove-Item -Recurse -Force $BuildDir
    } elseif (Test-Path "$BuildDir/CMakeFiles") {
        $compilerFiles = Get-ChildItem -Path "$BuildDir/CMakeFiles" -Recurse -Filter "CMake*Compiler.cmake" -ErrorAction SilentlyContinue
        foreach ($cf in $compilerFiles) {
            $content = Get-Content $cf.FullName -Raw -ErrorAction SilentlyContinue
            if ($content -match 'set\(CMAKE_C(?:XX)?_COMPILER\s+"([^"]+)"\)') {
                if (-not (Test-Path $Matches[1])) {
                    Write-Host "Detected stale compiler cache ($($Matches[1])) after Visual Studio update; resetting $BuildDir..."
                    Remove-Item -Recurse -Force $BuildDir
                    break
                }
            }
        }
    }

    if (-not (Test-Path "$BuildDir/CMakeCache.txt")) {
        Write-Host "Configuring $BuildDir ($Arch, Experimental=$Experimental)..."
        & $CMAKE_EXE -B $BuildDir -S . "-DCMAKE_TOOLCHAIN_FILE=$VCPKG_TOOLCHAIN" "-DVCPKG_TARGET_TRIPLET=$Triplet" -DCMAKE_BUILD_TYPE=Release -A $Arch "-DEMU_EXPERIMENTAL_BUILD=$Experimental"
        if ($LASTEXITCODE -ne 0) { throw "CMake configure failed for $BuildDir (exit code $LASTEXITCODE)" }
    }

    Write-Host "Building $BuildDir targets ($($Targets -join ', ')) in parallel..."
    $buildArgs = @("--build", $BuildDir, "--config", "Release", "--parallel", "--target") + $Targets
    & $CMAKE_EXE @buildArgs
    if ($LASTEXITCODE -ne 0) { throw "CMake build failed for $BuildDir (exit code $LASTEXITCODE)" }
}

# Ensure output directories exist
New-Item -ItemType Directory -Force "release" | Out-Null
New-Item -ItemType Directory -Force "release/experimental" | Out-Null

# 1. Build x86 Regular
Invoke-CMakeBuild -BuildDir "build_cmake_x86_regular" -Arch "Win32" -Triplet "x86-windows-static" -Experimental "OFF" -Targets @("steam_api")
Copy-Item "build_cmake_x86_regular/Release/steam_api.dll" "release/" -Force

# 2. Build x64 Regular
Invoke-CMakeBuild -BuildDir "build_cmake_x64_regular" -Arch "x64" -Triplet "x64-windows-static" -Experimental "OFF" -Targets @("steam_api64")
Copy-Item "build_cmake_x64_regular/Release/steam_api64.dll" "release/" -Force

# 3. Build x86 Experimental
Invoke-CMakeBuild -BuildDir "build_cmake_x86_experimental" -Arch "Win32" -Triplet "x86-windows-static" -Experimental "ON" -Targets @("steam_api", "steamclient", "steamnetworkingsockets")
Copy-Item "build_cmake_x86_experimental/Release/steam_api.dll" "release/experimental/" -Force
Copy-Item "build_cmake_x86_experimental/Release/steamclient.dll" "release/experimental/" -Force
Copy-Item "build_cmake_x86_experimental/Release/steamnetworkingsockets.dll" "release/experimental/" -Force

# 4. Build x64 Experimental
Invoke-CMakeBuild -BuildDir "build_cmake_x64_experimental" -Arch "x64" -Triplet "x64-windows-static" -Experimental "ON" -Targets @("steam_api64", "steamclient64", "steamnetworkingsockets64")
Copy-Item "build_cmake_x64_experimental/Release/steam_api64.dll" "release/experimental/" -Force
Copy-Item "build_cmake_x64_experimental/Release/steamclient64.dll" "release/experimental/" -Force
Copy-Item "build_cmake_x64_experimental/Release/steamnetworkingsockets64.dll" "release/experimental/" -Force

Write-Host "All builds completed successfully!"

if ($Package) {
    Write-Host "Packaging release archive..."
    Compress-Archive -Path "release\*" -DestinationPath "Goldberg_Emulator_Preservation_Build.zip" -Force
    Write-Host "Created Goldberg_Emulator_Preservation_Build.zip"
}
