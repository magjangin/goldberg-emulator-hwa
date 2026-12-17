[한국어](README.md) · [English](README.en.md) · [日本語](README.ja.md) · [简体中文](README.zh-CN.md)

> This is a translation of the Korean README. Linked documents are written in Korean.

# Goldberg Steam Emulator

An open-source Steam emulator that emulates Steam's online features over a local network (LAN). (Supports Windows and Linux.)

For more detailed usage information, please refer to the [release readme](Readme_release.txt).

---

## 🚀 How to use

1. **Replace the emulator**
   Replace the existing `steam_api.dll` (or `steam_api64.dll`, or `libsteam_api.so` on Linux) in the game folder with this emulator's build file.
2. **Set the AppID**
   Place a `steam_appid.txt` file containing the game's AppID next to the emulator library.
3. **Interface compatibility (older games)**
   Older games from before May 2016 may need a `steam_interfaces.txt` file next to the emulator. (It can be generated with the tools in the repository's `scripts` folder.)

---

## 📦 Binary downloads

* **Hwa Preservation build (recommended):** [GitHub Releases](https://github.com/magjangin/goldberg-emulator-hwa/releases)
* **Latest upstream Git build:** [Gitlab Pages website](https://mr_goldberg.gitlab.io/goldberg_emulator/)
* **Upstream stable release:** [Gitlab Releases](https://gitlab.com/Mr_Goldberg/goldberg_emulator/-/releases)

---

## 🛠️ How to build (dependency: protobuf-lite)

### Linux
Install the `protobuf-lite` and `protoc` packages, then run the following in the root directory.
```bash
make       # release build
make debug # debug build
```

### Windows
1. Install the static `protobuf` dependency with `vcpkg`:
   ```bash
   ./vcpkg install protobuf:x64-windows-static protobuf:x86-windows-static
   ```
2. Run the batch file that fits your needs to build:
   * Standard release build: `build_win_release.bat`
   * Experimental release build: `build_win_release_experimental.bat`
   * Experimental debug build: `build_win_debug_experimental.bat`

### CMake build
CMake 3.15+ is supported (the Windows static runtime `/MT` is set automatically via `CMAKE_MSVC_RUNTIME_LIBRARY`), and running the install (`install`) target packages the output in a form that can be applied directly to a game folder:
```bash
cmake -B build -S . -A x64 -DCMAKE_TOOLCHAIN_FILE=<vcpkg path>/scripts/buildsystems/vcpkg.cmake -DVCPKG_TARGET_TRIPLET=x64-windows-static
cmake --build build --config Release --target install
```

On Windows, the unified build script in the root directory can build the x86/x64 standard and experimental DLLs and the utility tools (`generate_interfaces_file*`, `lobby_connect*`) all at once in parallel (output to `release/`, `release/experimental/`, `release/tools/`, `release/lobby_connect/`). It automatically detects `vswhere.exe` (including -prerelease), `PATH` and `$env:VCPKG_ROOT`, automatically regenerates CMake caches invalidated by Visual Studio updates, moving the source folder or changing the vcpkg toolchain, and right after the build verifies the integrity of the core SDK export symbols in all four `steam_api*.dll` files:
```powershell
powershell -ExecutionPolicy Bypass -File .\build_all_cmake.ps1
# To also do a clean build, release zip packaging (with SHA256 output) and automatic cleanup of temporary build directories:
powershell -ExecutionPolicy Bypass -File .\build_all_cmake.ps1 -Clean -Package -CleanBuildDirsAfter
```

---

## ✨ Main improvements in the Hwa Preservation build

* **Compatibility with the latest Steamworks SDK:** Built-in support for SDK 1.58–1.62+ and future versions: `SteamAPI_InitFlat`/`SteamAPI_InitEx`, `SteamInternal_GameServer_Init_V2`, `ISteamTimeline` (`V001`–`V005` and the full Flat API), and 35 Flat Accessors for the latest versions (`SteamFriends_v018/v019`, `SteamUserStats_v013/v014`, `SteamUGC_v018..v021`, `SteamRemotePlay_v002..v004`, `SteamUser_v024`, etc.).
* **Settings tailored for offline preservation:** Supports `steam_settings/unlock_all_dlc.txt`, which forces every DLC to be unlocked while still providing the DLC list to the game through `DLC.txt`, beta branches (`settings/beta_name.txt`), supported languages (`settings/available_languages.txt`), and launch argument parsing (`GetLaunchCommandLine` / `GetLaunchQueryParam`).
* **More robust settings parser:** Normalizes UTF-8 BOMs, blank lines, `#` comments, whitespace around `=` and CRLF line endings in all `steam_settings/*.txt` files and `steam_interfaces.txt`, ignores case in `steam_settings` file names, and supports fallback lookup of `steam_settings/local_save.txt`.
* **Removed performance bottlenecks in large games:** $O(1)$ hash indexing for DLC, Workshop mods, achievements, leaderboards and `SteamCallResults`; $O(N)$ `remove_if` compaction of `SteamCallResults` with immediate release of consumed callbacks; a RemoteStorage folder cache; deferred compaction of TCP offsets; and reuse of UDP send buffers.

---

## ❓ Frequently asked questions (FAQ)

#### Q. Why is there no single `ini` settings file like other emulators have?
This emulator manages per-game settings (AppID, DLC, etc.) separately from the user's personal settings (nickname, etc.). Personal settings are stored only once in a system-wide location, so when you copy several games around to play them, you do not have to edit the nickname inside each game folder every time.

#### Q. Does it bypass Steam DRM?
This emulator does not forcibly remove encryption or security DRM. Games protected by external protections such as SteamStub or Denuvo must first be cracked/unpacked (e.g. with Steamless) before the emulator is applied.

#### Q. Are there feature differences between the Windows and Linux versions?
The core emulation logic is the same. However, the Windows version additionally includes some platform-specific experimental features such as the overlay hook.

#### Q. Does it support CS:GO or Dota 2?
No. Those games rely heavily on Valve's backend services (the Game Coordinator) and their protocols change often, so they are not supported by default.

---

## 📄 License

This project is licensed under the **GNU Lesser General Public License v3.0 or later (LGPL-3.0-or-later)**.

> [!NOTE]
> **License summary:**
> * If you link and use the emulator as a library (DLL/SO) without modifying its source code, you do not need to publish the game's source code.
> * Only if you modify and distribute the source code of this emulator itself must you publish the source code of the modified emulator.

For the full license text, see the [LICENSE](LICENSE) file in the root directory.
