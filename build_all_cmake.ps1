$CMAKE_EXE = "C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
$VCPKG_TOOLCHAIN = "H:/source/repos/vcpkg/scripts/buildsystems/vcpkg.cmake"

# Ensure output directories exist
New-Item -ItemType Directory -Force "release"
New-Item -ItemType Directory -Force "release/experimental"

# 1. Build x86 Regular
Write-Host "Configuring x86 Regular..."
if (Test-Path "build_cmake_x86_regular") { Remove-Item -Recurse -Force "build_cmake_x86_regular" }
& $CMAKE_EXE -B "build_cmake_x86_regular" -S . "-DCMAKE_TOOLCHAIN_FILE=$VCPKG_TOOLCHAIN" -DVCPKG_TARGET_TRIPLET=x86-windows-static -DCMAKE_BUILD_TYPE=Release -A Win32 -DEMU_EXPERIMENTAL_BUILD=OFF
Write-Host "Building x86 Regular..."
& $CMAKE_EXE --build "build_cmake_x86_regular" --config Release
Copy-Item "build_cmake_x86_regular/Release/steam_api.dll" "release/"

# 2. Build x64 Regular
Write-Host "Configuring x64 Regular..."
if (Test-Path "build_cmake_x64_regular") { Remove-Item -Recurse -Force "build_cmake_x64_regular" }
& $CMAKE_EXE -B "build_cmake_x64_regular" -S . "-DCMAKE_TOOLCHAIN_FILE=$VCPKG_TOOLCHAIN" -DVCPKG_TARGET_TRIPLET=x64-windows-static -DCMAKE_BUILD_TYPE=Release -A x64 -DEMU_EXPERIMENTAL_BUILD=OFF
Write-Host "Building x64 Regular..."
& $CMAKE_EXE --build "build_cmake_x64_regular" --config Release
Copy-Item "build_cmake_x64_regular/Release/steam_api64.dll" "release/"

# 3. Build x86 Experimental
Write-Host "Configuring x86 Experimental..."
if (Test-Path "build_cmake_x86_experimental") { Remove-Item -Recurse -Force "build_cmake_x86_experimental" }
& $CMAKE_EXE -B "build_cmake_x86_experimental" -S . "-DCMAKE_TOOLCHAIN_FILE=$VCPKG_TOOLCHAIN" -DVCPKG_TARGET_TRIPLET=x86-windows-static -DCMAKE_BUILD_TYPE=Release -A Win32 -DEMU_EXPERIMENTAL_BUILD=ON
Write-Host "Building x86 Experimental..."
& $CMAKE_EXE --build "build_cmake_x86_experimental" --config Release
Copy-Item "build_cmake_x86_experimental/Release/steam_api.dll" "release/experimental/"
Copy-Item "build_cmake_x86_experimental/Release/steamclient.dll" "release/experimental/"
Copy-Item "build_cmake_x86_experimental/Release/steamnetworkingsockets.dll" "release/experimental/"

# 4. Build x64 Experimental
Write-Host "Configuring x64 Experimental..."
if (Test-Path "build_cmake_x64_experimental") { Remove-Item -Recurse -Force "build_cmake_x64_experimental" }
& $CMAKE_EXE -B "build_cmake_x64_experimental" -S . "-DCMAKE_TOOLCHAIN_FILE=$VCPKG_TOOLCHAIN" -DVCPKG_TARGET_TRIPLET=x64-windows-static -DCMAKE_BUILD_TYPE=Release -A x64 -DEMU_EXPERIMENTAL_BUILD=ON
Write-Host "Building x64 Experimental..."
& $CMAKE_EXE --build "build_cmake_x64_experimental" --config Release
Copy-Item "build_cmake_x64_experimental/Release/steam_api64.dll" "release/experimental/"
Copy-Item "build_cmake_x64_experimental/Release/steamclient64.dll" "release/experimental/"
Copy-Item "build_cmake_x64_experimental/Release/steamnetworkingsockets64.dll" "release/experimental/"

Write-Host "All builds completed successfully!"
