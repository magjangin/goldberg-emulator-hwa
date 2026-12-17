[한국어](README.md) · [English](README.en.md) · [日本語](README.ja.md) · [简体中文](README.zh-CN.md)

> この文書は韓国語 README の翻訳です。リンク先のドキュメントは韓国語で書かれています。

# Goldberg Steam Emulator（ゴールドバーグ Steam エミュレーター）

ローカルネットワーク（LAN）上で Steam のオンライン機能をエミュレートする、オープンソースの Steam エミュレーターです。（Windows と Linux に対応）

使い方のより詳しい内容は、[リリース版 README](Readme_release.txt) を参照してください。

---

## 🚀 使い方

1. **エミュレーターの差し替え**
   ゲームフォルダ内の既存の `steam_api.dll`（または `steam_api64.dll`、Linux の場合は `libsteam_api.so`）ファイルを、このエミュレーターのビルドファイルに差し替えます。
2. **AppID の設定**
   エミュレーターのライブラリの横に、ゲームの AppID を記入した `steam_appid.txt` ファイルを置きます。
3. **インターフェースの互換性（旧バージョンのゲーム）**
   2016 年 5 月より前の旧バージョンのゲームでは、エミュレーターの横に `steam_interfaces.txt` ファイルが必要になる場合があります。（リポジトリの `scripts` フォルダ内のツールで生成できます）

---

## 📦 バイナリのダウンロード

* **Hwa Preservation ビルド（推奨）：** [GitHub Releases](https://github.com/magjangin/goldberg-emulator-hwa/releases)
* **アップストリームの最新 Git ビルド：** [Gitlab Pages ウェブサイト](https://mr_goldberg.gitlab.io/goldberg_emulator/)
* **アップストリームの安定版リリース：** [Gitlab Releases](https://gitlab.com/Mr_Goldberg/goldberg_emulator/-/releases)

---

## 🛠️ ビルド方法（依存関係：protobuf-lite）

### Linux
`protobuf-lite` と `protoc` パッケージをインストールしてから、ルートディレクトリで実行します。
```bash
make       # リリースビルド
make debug # デバッグビルド
```

### Windows
1. `vcpkg` で静的な `protobuf` の依存関係をインストールします：
   ```bash
   ./vcpkg install protobuf:x64-windows-static protobuf:x86-windows-static
   ```
2. 用途に合ったバッチファイルを実行してビルドします：
   * 通常のリリースビルド：`build_win_release.bat`
   * 実験的リリースビルド：`build_win_release_experimental.bat`
   * 実験的デバッグビルド：`build_win_debug_experimental.bat`

### CMake ビルド
CMake 3.15+ に対応しており（Windows の静的ランタイム `/MT` は `CMAKE_MSVC_RUNTIME_LIBRARY` で自動設定）、インストール（`install`）ターゲットを実行すると、ゲームフォルダにそのまま適用できる形でパッケージングされます：
```bash
cmake -B build -S . -A x64 -DCMAKE_TOOLCHAIN_FILE=<vcpkg のパス>/scripts/buildsystems/vcpkg.cmake -DVCPKG_TARGET_TRIPLET=x64-windows-static
cmake --build build --config Release --target install
```

Windows 環境では、ルートディレクトリの統合ビルドスクリプトで、x86/x64 の通常・実験的 DLL とユーティリティツール（`generate_interfaces_file*`、`lobby_connect*`）を一度に並列ビルド（`release/`、`release/experimental/`、`release/tools/`、`release/lobby_connect/` に出力）できます。`vswhere.exe`（-prerelease を含む）・`PATH`・`$env:VCPKG_ROOT` を自動検出し、Visual Studio のアップデート・ソースフォルダの移動・vcpkg ツールチェーンの変更によって無効になった CMake キャッシュを自動で再構成し、ビルド直後に 4 種類の `steam_api*.dll` の主要な SDK Export シンボルの整合性を検証します：
```powershell
powershell -ExecutionPolicy Bypass -File .\build_all_cmake.ps1
# クリーンビルド、リリース zip のパッケージング（SHA256 を出力）、一時ビルドディレクトリの自動整理まで行う場合：
powershell -ExecutionPolicy Bypass -File .\build_all_cmake.ps1 -Clean -Package -CleanBuildDirsAfter
```

---

## ✨ Hwa Preservation ビルドの主な改善点

* **最新の Steamworks SDK との互換性：** SDK 1.58～1.62+ および今後のバージョンに備えて、`SteamAPI_InitFlat`/`SteamAPI_InitEx`、`SteamInternal_GameServer_Init_V2`、`ISteamTimeline`（`V001`～`V005` および Flat API 全体）、最新バージョンごとの Flat Accessor 35 種（`SteamFriends_v018/v019`、`SteamUserStats_v013/v014`、`SteamUGC_v018..v021`、`SteamRemotePlay_v002..v004`、`SteamUser_v024` など）を内蔵サポート。
* **オフライン保存に特化した設定：** `DLC.txt` で DLC リストをゲームに提供しつつ、すべての DLC のアンロックを強制する `steam_settings/unlock_all_dlc.txt`、ベータブランチ（`settings/beta_name.txt`）、対応言語（`settings/available_languages.txt`）、起動引数の解析（`GetLaunchCommandLine` / `GetLaunchQueryParam`）に対応。
* **設定パーサーの堅牢性を強化：** すべての `steam_settings/*.txt` および `steam_interfaces.txt` ファイルで UTF-8 BOM、空行、`#` コメント、`=` の前後の空白、CRLF 改行を正規化し、`steam_settings` のファイル名の大文字・小文字を区別せず、`steam_settings/local_save.txt` のフォールバック探索に対応。
* **大規模ゲームでの性能ボトルネックを解消：** DLC・ワークショップ MOD・実績・リーダーボード・`SteamCallResults` の $O(1)$ ハッシュインデックス、`SteamCallResults` の $O(N)$ `remove_if` コンパクションと消費済みコールバックの即時解放、RemoteStorage のフォルダキャッシュ、TCP オフセットの遅延圧縮、UDP 送信バッファの再利用を適用。

---

## ❓ よくある質問（FAQ）

#### Q. なぜ他のエミュレーターのように単一の `ini` 設定ファイルがないのですか？
このエミュレーターは、ゲームごとの設定（AppID、DLC など）とユーザー個人の設定（ニックネームなど）を分けて管理します。個人設定はシステム共通のパスに一度だけ保存されるため、複数のゲームをコピーしてプレイするときに、毎回ゲームフォルダ内のニックネームを一つずつ修正する必要がありません。

#### Q. Steam の DRM を回避しますか？
本エミュレーターは、暗号化やセキュリティ DRM を強制的に解除しません。SteamStub や Denuvo などの外部保護がかかっているゲームは、エミュレーターを適用する前に、まずクラック/アンパック（例：Steamless の活用）を行う必要があります。

#### Q. Windows 版と Linux 版で機能の違いはありますか？
コアとなるエミュレーションロジックは同じです。ただし Windows 版には、オーバーレイフックなど一部のプラットフォーム専用の実験的機能が追加で搭載されています。

#### Q. CS:GO や Dota 2 に対応していますか？
いいえ。これらのゲームは Valve のバックエンドサービス（ゲームコーディネーター）を多用しており、プロトコルの変更も頻繁なため、基本的にサポートしていません。

---

## 📄 ライセンス（License）

このプロジェクトは **GNU Lesser General Public License v3.0 or later (LGPL-3.0-or-later)** ライセンスに従います。

> [!NOTE]
> **ライセンスの要約：**
> * エミュレーターのソースコードを変更せずに、ライブラリ（DLL/SO）の形でリンクして使用する場合、ゲームのソースコードを公開する必要はありません。
> * このエミュレーター自体のソースコードを変更して配布する場合に限り、変更したエミュレーターのソースコードを公開する必要があります。

ライセンスの全文は、ルートディレクトリの [LICENSE](LICENSE) ファイルを参照してください。
