[한국어](README.md) · [English](README.en.md) · [日本語](README.ja.md) · [简体中文](README.zh-CN.md)

> 本文是韩文 README 的翻译。链接的文档均为韩文。

# Goldberg Steam Emulator（Goldberg Steam 模拟器）

一款在局域网（LAN）上模拟 Steam 在线功能的开源 Steam 模拟器。（支持 Windows 和 Linux）

更具体的使用方法请参阅[发布版说明文档](Readme_release.txt)。

---

## 🚀 使用方法

1. **替换模拟器**
   将游戏文件夹中原有的 `steam_api.dll`（或 `steam_api64.dll`，Linux 下为 `libsteam_api.so`）文件替换为本模拟器的构建文件。
2. **设置 AppID**
   在模拟器库文件旁边放置写有游戏 AppID 的 `steam_appid.txt` 文件。
3. **接口兼容性（旧版游戏）**
   对于 2016 年 5 月之前的旧版游戏，模拟器旁边可能需要 `steam_interfaces.txt` 文件。（可用仓库 `scripts` 文件夹中的工具生成）

---

## 📦 二进制文件下载

* **Hwa Preservation 构建（推荐）：** [GitHub Releases](https://github.com/magjangin/goldberg-emulator-hwa/releases)
* **上游最新 Git 构建：** [Gitlab Pages 网站](https://mr_goldberg.gitlab.io/goldberg_emulator/)
* **上游稳定版发布：** [Gitlab Releases](https://gitlab.com/Mr_Goldberg/goldberg_emulator/-/releases)

---

## 🛠️ 构建方法（依赖：protobuf-lite）

### Linux
安装 `protobuf-lite` 和 `protoc` 软件包后，在根目录下执行。
```bash
make       # 发布构建
make debug # 调试构建
```

### Windows
1. 通过 `vcpkg` 安装静态 `protobuf` 依赖：
   ```bash
   ./vcpkg install protobuf:x64-windows-static protobuf:x86-windows-static
   ```
2. 根据需要运行相应的批处理文件进行构建：
   * 普通发布构建：`build_win_release.bat`
   * 实验性发布构建：`build_win_release_experimental.bat`
   * 实验性调试构建：`build_win_debug_experimental.bat`

### CMake 构建
支持 CMake 3.15+（Windows 静态运行时 `/MT` 通过 `CMAKE_MSVC_RUNTIME_LIBRARY` 自动设置），执行安装（`install`）目标时，会打包成可直接应用到游戏文件夹的形式：
```bash
cmake -B build -S . -A x64 -DCMAKE_TOOLCHAIN_FILE=<vcpkg 路径>/scripts/buildsystems/vcpkg.cmake -DVCPKG_TARGET_TRIPLET=x64-windows-static
cmake --build build --config Release --target install
```

在 Windows 环境下，可以用根目录中的统一构建脚本一次性并行构建 x86/x64 的普通和实验性 DLL 以及实用工具（`generate_interfaces_file*`、`lobby_connect*`）（输出到 `release/`、`release/experimental/`、`release/tools/`、`release/lobby_connect/`）。脚本会自动检测 `vswhere.exe`（包括 -prerelease）、`PATH` 和 `$env:VCPKG_ROOT`，自动重新生成因 Visual Studio 更新、源码文件夹移动或 vcpkg 工具链变更而失效的 CMake 缓存，并在构建完成后立即校验 4 种 `steam_api*.dll` 中核心 SDK Export 符号的完整性：
```powershell
powershell -ExecutionPolicy Bypass -File .\build_all_cmake.ps1
# 如需同时执行清理构建、发布 zip 打包（输出 SHA256）以及自动清理临时构建目录：
powershell -ExecutionPolicy Bypass -File .\build_all_cmake.ps1 -Clean -Package -CleanBuildDirsAfter
```

---

## ✨ Hwa Preservation 构建的主要改进

* **兼容最新 Steamworks SDK：** 内置支持 SDK 1.58～1.62+ 并为今后的版本做好准备，包括 `SteamAPI_InitFlat`/`SteamAPI_InitEx`、`SteamInternal_GameServer_Init_V2`、`ISteamTimeline`（`V001`～`V005` 及全部 Flat API），以及 35 种按最新版本区分的 Flat Accessor（`SteamFriends_v018/v019`、`SteamUserStats_v013/v014`、`SteamUGC_v018..v021`、`SteamRemotePlay_v002..v004`、`SteamUser_v024` 等）。
* **专为离线保存优化的设置：** 支持 `steam_settings/unlock_all_dlc.txt`（在通过 `DLC.txt` 向游戏提供 DLC 列表的同时强制解锁全部 DLC）、测试版分支（`settings/beta_name.txt`）、支持的语言（`settings/available_languages.txt`）以及启动参数解析（`GetLaunchCommandLine` / `GetLaunchQueryParam`）。
* **增强设置解析器的容错性：** 在所有 `steam_settings/*.txt` 和 `steam_interfaces.txt` 文件中规范化 UTF-8 BOM、空行、`#` 注释、`=` 两侧的空格以及 CRLF 换行，`steam_settings` 文件名不区分大小写，并支持 `steam_settings/local_save.txt` 的回退查找。
* **消除大型游戏的性能瓶颈：** 对 DLC、创意工坊模组、成就、排行榜和 `SteamCallResults` 采用 $O(1)$ 哈希索引，对 `SteamCallResults` 采用 $O(N)$ `remove_if` 压缩并立即释放已消费的回调，加入 RemoteStorage 文件夹缓存、TCP 偏移延迟压缩以及 UDP 发送缓冲区复用。

---

## ❓ 常见问题（FAQ）

#### Q. 为什么不像其他模拟器那样只有一个 `ini` 设置文件？
本模拟器将每个游戏的设置（AppID、DLC 等）与用户的个人设置（昵称等）分开管理。个人设置只在系统公共路径中保存一次，因此复制多个游戏来玩时，不必每次都逐一修改游戏文件夹中的昵称。

#### Q. 它会绕过 Steam DRM 吗？
本模拟器不会强行解除加密或安全 DRM。对于带有 SteamStub 或 Denuvo 等外部保护的游戏，在应用模拟器之前，需要先进行破解/脱壳（例如使用 Steamless）。

#### Q. Windows 版和 Linux 版在功能上有区别吗？
核心模拟逻辑相同。不过 Windows 版额外搭载了覆盖层 Hook 等部分平台专用的实验性功能。

#### Q. 支持 CS:GO 或 Dota 2 吗？
不支持。这些游戏大量使用 Valve 的后端服务（游戏协调器，Game Coordinator），而且协议经常变更，因此默认不提供支持。

---

## 📄 许可证（License）

本项目采用 **GNU Lesser General Public License v3.0 or later (LGPL-3.0-or-later)** 许可证。

> [!NOTE]
> **许可证摘要：**
> * 如果不修改模拟器源代码，而是以库（DLL/SO）的形式链接使用，则无需公开游戏的源代码。
> * 只有在修改并分发本模拟器自身的源代码时，才需要公开修改后的模拟器源代码。

完整的许可证文本请参阅根目录中的 [LICENSE](LICENSE) 文件。
