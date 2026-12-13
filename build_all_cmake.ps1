param(
    [switch]$Clean,
    [switch]$Package,
    [switch]$CleanBuildDirsAfter,
    [string]$CMakeExe = "",
    [string]$VcpkgToolchain = ""
)

$ErrorActionPreference = "Stop"

function Resolve-CMakeExecutable {
    param([string]$Override)
    if ($Override -and (Test-Path $Override)) { return $Override }

    $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    if (Test-Path $vswhere) {
        foreach ($extraArgs in @(@(), @("-prerelease"))) {
            $vsPath = & $vswhere -latest -products * @extraArgs -requires Microsoft.Component.MSBuild -property installationPath 2>$null
            if ($vsPath) {
                $candidate = Join-Path $vsPath "Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
                if (Test-Path $candidate) { return $candidate }
            }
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

$script:ResolvedCMakeExe = Resolve-CMakeExecutable -Override $CMakeExe
$script:ResolvedVcpkgToolchain = Resolve-VcpkgToolchain -Override $VcpkgToolchain
Write-Host "Using CMake: $script:ResolvedCMakeExe"
Write-Host "Using vcpkg toolchain: $script:ResolvedVcpkgToolchain"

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
    } elseif (Test-Path "$BuildDir/CMakeCache.txt") {
        $needsReset = $false
        $resetReason = ""
        $cacheContent = Get-Content "$BuildDir/CMakeCache.txt" -Raw -ErrorAction SilentlyContinue
        $normalizedSource = ((Get-Location).Path -replace '\\', '/').TrimEnd('/')
        $normalizedToolchain = ($script:ResolvedVcpkgToolchain -replace '\\', '/')

        if ($cacheContent -match '(?m)^CMAKE_HOME_DIRECTORY:INTERNAL=(.+)$') {
            $cachedSource = ($Matches[1].Trim() -replace '\\', '/').TrimEnd('/')
            if ($cachedSource -ine $normalizedSource) {
                $needsReset = $true
                $resetReason = "source path moved ($cachedSource -> $normalizedSource)"
            }
        }
        if (-not $needsReset -and $cacheContent -match '(?m)^CMAKE_TOOLCHAIN_FILE:FILEPATH=(.+)$') {
            $cachedToolchain = ($Matches[1].Trim() -replace '\\', '/')
            if ($cachedToolchain -ine $normalizedToolchain) {
                $needsReset = $true
                $resetReason = "vcpkg toolchain changed ($cachedToolchain -> $normalizedToolchain)"
            }
        }
        if (-not $needsReset -and (Test-Path "$BuildDir/CMakeFiles")) {
            $compilerFiles = Get-ChildItem -Path "$BuildDir/CMakeFiles" -Recurse -Filter "CMake*Compiler.cmake" -ErrorAction SilentlyContinue
            foreach ($cf in $compilerFiles) {
                $content = Get-Content $cf.FullName -Raw -ErrorAction SilentlyContinue
                if ($content -match 'set\(CMAKE_C(?:XX)?_COMPILER\s+"([^"]+)"\)') {
                    if (-not (Test-Path $Matches[1])) {
                        $needsReset = $true
                        $resetReason = "stale compiler path ($($Matches[1])) after Visual Studio update"
                        break
                    }
                }
            }
        }
        if ($needsReset) {
            Write-Host "Detected $resetReason; resetting $BuildDir..."
            Remove-Item -Recurse -Force $BuildDir
        }
    }

    if (-not (Test-Path "$BuildDir/CMakeCache.txt")) {
        Write-Host "Configuring $BuildDir ($Arch, Experimental=$Experimental)..."
        & $script:ResolvedCMakeExe -B $BuildDir -S . "-DCMAKE_TOOLCHAIN_FILE=$script:ResolvedVcpkgToolchain" "-DVCPKG_TARGET_TRIPLET=$Triplet" -DCMAKE_BUILD_TYPE=Release -A $Arch "-DEMU_EXPERIMENTAL_BUILD=$Experimental"
        if ($LASTEXITCODE -ne 0) { throw "CMake configure failed for $BuildDir (exit code $LASTEXITCODE)" }
    }

    Write-Host "Building $BuildDir targets ($($Targets -join ', ')) in parallel..."
    $buildArgs = @("--build", $BuildDir, "--config", "Release", "--parallel", "--target") + $Targets
    & $script:ResolvedCMakeExe @buildArgs
    if ($LASTEXITCODE -ne 0) { throw "CMake build failed for $BuildDir (exit code $LASTEXITCODE)" }
}

# Ensure output directories exist
New-Item -ItemType Directory -Force "release" | Out-Null
New-Item -ItemType Directory -Force "release/experimental" | Out-Null
New-Item -ItemType Directory -Force "release/tools" | Out-Null
New-Item -ItemType Directory -Force "release/lobby_connect" | Out-Null

# 1. Build x86 Regular + Helper Tools
Invoke-CMakeBuild -BuildDir "build_cmake_x86_regular" -Arch "Win32" -Triplet "x86-windows-static" -Experimental "OFF" -Targets @("steam_api", "generate_interfaces_file", "lobby_connect")
Copy-Item "build_cmake_x86_regular/Release/steam_api.dll" "release/" -Force
Copy-Item "build_cmake_x86_regular/Release/generate_interfaces_file.exe" "release/tools/" -Force
Copy-Item "build_cmake_x86_regular/Release/lobby_connect.exe" "release/lobby_connect/" -Force

# 2. Build x64 Regular + 64-bit Helper Tools
Invoke-CMakeBuild -BuildDir "build_cmake_x64_regular" -Arch "x64" -Triplet "x64-windows-static" -Experimental "OFF" -Targets @("steam_api64", "generate_interfaces_file64", "lobby_connect64")
Copy-Item "build_cmake_x64_regular/Release/steam_api64.dll" "release/" -Force
Copy-Item "build_cmake_x64_regular/Release/generate_interfaces_file64.exe" "release/tools/" -Force
Copy-Item "build_cmake_x64_regular/Release/lobby_connect64.exe" "release/lobby_connect/" -Force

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

# Stage documentation, scripts, and example files into release/
Copy-Item "Readme_release.txt" "release/Readme.txt" -Force
if (Test-Path "LICENSE") { Copy-Item "LICENSE" "release/LICENSE" -Force }
Copy-Item "Readme_generate_interfaces.txt" "release/tools/Readme_generate_interfaces.txt" -Force
Copy-Item "scripts/find_interfaces.ps1" "release/tools/find_interfaces.ps1" -Force
Copy-Item "scripts/find_interfaces.sh" "release/tools/find_interfaces.sh" -Force
if (Test-Path "files_example/steam_appid.EDIT_AND_RENAME.txt") { Copy-Item "files_example/steam_appid.EDIT_AND_RENAME.txt" "release/" -Force }
if (Test-Path "files_example/steam_interfaces.EXAMPLE.txt") { Copy-Item "files_example/steam_interfaces.EXAMPLE.txt" "release/" -Force }
if (Test-Path "files_example/steam_settings.EXAMPLE") { Copy-Item "files_example/steam_settings.EXAMPLE" "release/" -Recurse -Force }

Write-Host "All builds completed successfully!"

# Verify critical SDK update-resilience exports exist in staged DLLs
$requiredExports = @(
    "SteamAPI_InitFlat",
    "SteamAPI_InitEx",
    "SteamInternal_GameServer_Init_V2",
    "SteamAPI_SteamFriends_v018",
    "SteamAPI_SteamUserStats_v013",
    "SteamAPI_SteamUGC_v021",
    "SteamAPI_SteamRemotePlay_v003",
    "SteamAPI_SteamTimeline_v004"
)
foreach ($dllPath in @("release/steam_api.dll", "release/steam_api64.dll", "release/experimental/steam_api.dll", "release/experimental/steam_api64.dll")) {
    $rawText = [System.Text.Encoding]::ASCII.GetString([System.IO.File]::ReadAllBytes($dllPath))
    foreach ($sym in $requiredExports) {
        if (-not $rawText.Contains($sym)) {
            throw "Missing required export '$sym' in $dllPath"
        }
    }
}
Write-Host "Verified $($requiredExports.Count) critical SDK exports across all 4 steam_api DLLs."

if ($Package) {
    Write-Host "Packaging release archive..."
    $zipPath = "Goldberg_Emulator_Preservation_Build.zip"
    Compress-Archive -Path "release\*" -DestinationPath $zipPath -Force
    $zipInfo = Get-Item $zipPath
    $zipHash = (Get-FileHash -Path $zipPath -Algorithm SHA256).Hash
    Write-Host ("Created {0} ({1:N0} bytes, SHA256: {2})" -f $zipPath, $zipInfo.Length, $zipHash)
}

if ($CleanBuildDirsAfter) {
    foreach ($dir in @("build_cmake_x86_regular", "build_cmake_x64_regular", "build_cmake_x86_experimental", "build_cmake_x64_experimental")) {
        if (Test-Path $dir) {
            Write-Host "Cleaning intermediate build directory $dir..."
            Remove-Item -Recurse -Force $dir
        }
    }
}
