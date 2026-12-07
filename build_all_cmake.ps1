param(
    [switch]$Clean,
    [switch]$Package
)

$ErrorActionPreference = "Stop"

$CMAKE_EXE = "C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
$VCPKG_TOOLCHAIN = "H:/source/repos/vcpkg/scripts/buildsystems/vcpkg.cmake"

function Invoke-CMakeBuild {
    param(
        [string]$BuildDir,
        [string]$Arch,
        [string]$Triplet,
        [string]$Experimental
    )

    if ($Clean -and (Test-Path $BuildDir)) {
        Remove-Item -Recurse -Force $BuildDir
    }

    if (-not (Test-Path "$BuildDir/CMakeCache.txt")) {
        Write-Host "Configuring $BuildDir ($Arch, Experimental=$Experimental)..."
        & $CMAKE_EXE -B $BuildDir -S . "-DCMAKE_TOOLCHAIN_FILE=$VCPKG_TOOLCHAIN" "-DVCPKG_TARGET_TRIPLET=$Triplet" -DCMAKE_BUILD_TYPE=Release -A $Arch "-DEMU_EXPERIMENTAL_BUILD=$Experimental"
        if ($LASTEXITCODE -ne 0) { throw "CMake configure failed for $BuildDir (exit code $LASTEXITCODE)" }
    }

    Write-Host "Building $BuildDir (parallel)..."
    & $CMAKE_EXE --build $BuildDir --config Release --parallel
    if ($LASTEXITCODE -ne 0) { throw "CMake build failed for $BuildDir (exit code $LASTEXITCODE)" }
}

# Ensure output directories exist
New-Item -ItemType Directory -Force "release" | Out-Null
New-Item -ItemType Directory -Force "release/experimental" | Out-Null

# 1. Build x86 Regular
Invoke-CMakeBuild -BuildDir "build_cmake_x86_regular" -Arch "Win32" -Triplet "x86-windows-static" -Experimental "OFF"
Copy-Item "build_cmake_x86_regular/Release/steam_api.dll" "release/" -Force

# 2. Build x64 Regular
Invoke-CMakeBuild -BuildDir "build_cmake_x64_regular" -Arch "x64" -Triplet "x64-windows-static" -Experimental "OFF"
Copy-Item "build_cmake_x64_regular/Release/steam_api64.dll" "release/" -Force

# 3. Build x86 Experimental
Invoke-CMakeBuild -BuildDir "build_cmake_x86_experimental" -Arch "Win32" -Triplet "x86-windows-static" -Experimental "ON"
Copy-Item "build_cmake_x86_experimental/Release/steam_api.dll" "release/experimental/" -Force
Copy-Item "build_cmake_x86_experimental/Release/steamclient.dll" "release/experimental/" -Force
Copy-Item "build_cmake_x86_experimental/Release/steamnetworkingsockets.dll" "release/experimental/" -Force

# 4. Build x64 Experimental
Invoke-CMakeBuild -BuildDir "build_cmake_x64_experimental" -Arch "x64" -Triplet "x64-windows-static" -Experimental "ON"
Copy-Item "build_cmake_x64_experimental/Release/steam_api64.dll" "release/experimental/" -Force
Copy-Item "build_cmake_x64_experimental/Release/steamclient64.dll" "release/experimental/" -Force
Copy-Item "build_cmake_x64_experimental/Release/steamnetworkingsockets64.dll" "release/experimental/" -Force

Write-Host "All builds completed successfully!"

if ($Package) {
    Write-Host "Packaging release archive..."
    Compress-Archive -Path "release\*" -DestinationPath "Goldberg_Emulator_Preservation_Build.zip" -Force
    Write-Host "Created Goldberg_Emulator_Preservation_Build.zip"
}
