# goldberg_emulator-0.2.5 — 인수인계 문서 (AGENTS.md)

> 최종 갱신일: 2026-12-14. v1.0.17 — Steamworks SDK 1.58~1.62+ 및 향후 버전 Flat Accessor 35종(`SteamFriends_v018/v019`, `SteamUserStats_v013/v014`, `SteamUGC_v018..v021`, `SteamRemotePlay_v002..v004`, `SteamUser_v024` 등)과 `SteamAPI_InitEx` 내보내기 추가, `steam_interfaces.txt` 전 최신 인터페이스 버전 로딩 및 `ISteamTimeline` 접두사 완화, `steam_settings` 대소문자 무시·`local_save.txt` 폴백·단일값 파일 주석/공백 파싱, `SteamCallResults` $O(1)$ 해시 조회 및 `remove_if` $O(N)$ 컴팩션·`sprintf`→`snprintf` 안전화, `build_all_cmake.ps1` 소스/툴체인 경로 변경 캐시 자동 리셋·VS 프리릴리즈 탐지·4종 DLL 핵심 Export 자동 검증을 반영했다.

## 0. 프로젝트 개요

- **무엇인가:** Goldberg Steam Emulator 0.2.5 (upstream `475342f0` 기반) 소스를 오프라인 보존(Preservation) 목적으로 패치·유지보수하는 빌드.
- **종류:** 게임 모드가 아닌 앱/도구 (C++17 / CMake / vcpkg `protobuf:x86-windows-static`, `protobuf:x64-windows-static`)
- **git 원격:**
  - `origin`: `https://github.com/magjangin/goldberg-emulator-hwa.git`
  - `local`: `H:\local-repos\goldberg_emulator-0.2.5.git`
- **먼저 읽을 기존 문서:**
  - [README.md](README.md) — 사용법, 빌드 방법, FAQ, LGPL-3.0-or-later 라이선스
  - [Readme_release.txt](Readme_release.txt) — `steam_settings` 상세 설정 가이드 (`unlock_all_dlc.txt` 포함)
  - [blog\1_year.md](blog/1_year.md) — 원작자의 스팀 에뮬레이션 설계 배경 및 주의사항

## 1. 게임 버전 및 고정 여부

- 특정 게임 모드가 아닌 범용 스팀 에뮬레이터이므로 해당 없음.

## 2. 런타임 백엔드 및 디컴파일 경로

- 런타임/언어: C++17 (MSVC / CMake + vcpkg 정적 `protobuf`)
- 주요 출력 바이너리:
  - 일반 빌드 (`release/`): `steam_api.dll`, `steam_api64.dll`
  - 실험적 빌드 (`release/experimental/`): `steam_api.dll`, `steamclient.dll`, `steamnetworkingsockets.dll` (x86) / `steam_api64.dll`, `steamclient64.dll`, `steamnetworkingsockets64.dll` (x64)
  - 유틸리티 도구 (`release/tools/`, `release/lobby_connect/`): `generate_interfaces_file.exe`, `generate_interfaces_file64.exe`, `find_interfaces.ps1`, `find_interfaces.sh`, `lobby_connect.exe`, `lobby_connect64.exe`

## 3. 설계 의도와 우회 사유 (Rationale)

- **DLC 목록 제공 + 전체 잠금 해제 동시 지원 (`unlock_all_dlc.txt`):**
  - 일부 게임은 `BGetDLCDataByIndex` / `GetDLCCount`로 DLC 목록을 조회하면서 `BIsDlcInstalled` / `BIsSubscribedApp`으로 소유 여부를 검사한다. `DLC.txt`로 목록을 제공하면서 `steam_settings/unlock_all_dlc.txt`로 전체 해제를 강제할 수 있도록 `dll/settings_parser.cpp` 및 `dll/steam_apps.cpp`를 패치했다.
- **실제 실행 인자 전달 (`Steam_Apps::GetLaunchCommandLine`, `GetLaunchQueryParam`):**
  - Windows에서 `GetCommandLineA()`를 반환하고 `?key=val` 및 `-key=val`/`+key val` 형식의 실행 쿼리 파라미터를 파싱해 최신 런처/게임 호환성을 확보했다 (`dll/steam_apps.cpp`).
- **언어/베타 이름 동적 로드 (`GetAvailableGameLanguages`, `GetCurrentBetaName`):**
  - `settings/available_languages.txt`, `settings/beta_name.txt`에서 UTF-8 BOM 및 `#` 주석을 자동 제거하고 `global_mutex` 락으로 멀티스레드 데이터 레이스를 방지한다.
- **O(1) DLC·Mod·도전과제·리더보드 조회, RemoteStorage 캐시, TCP/UDP 버퍼 및 CallResults 수명 최적화 (`dll/settings.h`, `dll/steam_user_stats.h`, `dll/local_storage.cpp`, `dll/network.cpp`, `dll/base.h`):**
  - 기존 `std::vector` 선형 탐색(`std::find_if`)은 DLC·도전과제·리더보드가 많은 게임에서 $O(N^2)$ 병목을 유발했다. `dlc_index_by_appid`, `mod_index_by_id`, `achievement_index_by_name`, `leaderboard_index_by_name` 해시 인덱스를 추가해 $O(1)$로 최적화하고, `Settings::getStats()`/`getLeaderboards()`를 `const` 참조 반환으로 전환해 매 조회 시 전체 `std::map` 복사를 제거했다.
  - `Local_Storage::iterate_file()`가 매 인덱스마다 전체 세이브 폴더를 재귀 스캔하던 $O(N^2)$ 병목을 폴더별 파일 목록 캐시(`cached_files_by_folder`, 쓰기/삭제 시 무효화)로 해결했다.
  - `Networking`에서 패킷당 `recv_buffer.erase`/`send_buffer.erase`로 최대 32MB를 `memmove`하던 병목을 오프셋 커서(`recv_offset`, `send_offset`) 지연 압축으로 해결하고, 매 UDP 브로드캐스트/송신마다 발생하던 `new char[]`/`delete[]` 힙 할당을 재사용 버퍼(`udp_send_buffer`)로 제거했다.
  - `SteamCallResults`에 `api_call_index` 해시 맵을 도입해 `addCallBack`/`exists`/`callback_result`/`rmCallBack`/`addCallResult` 조회를 $O(1)$로 최적화하고, `runCallResults()`에서 일반 브로드캐스트 콜백(`!keep_for_api_result`)과 이미 `GetAPICallResult`로 소비된 비동기 결과(`consumed`)를 `std::remove_if` $O(N)$ 컴팩션으로 즉시 해제하도록 개선했다.
- **업데이트 내성 강화 (`CMakeLists.txt`, `build_all_cmake.ps1`, `dll/settings_parser.cpp`, `dll/steam_client.cpp`):**
  - CMake 3.15+ / CMP0091(`CMAKE_MSVC_RUNTIME_LIBRARY`) 정적 런타임 설정으로 CMake 4.x 및 MSVC 업데이트 호환성을 확보했다.
  - `build_all_cmake.ps1`에서 `vswhere.exe`(-prerelease 폴백 포함)·`PATH`·`$env:VCPKG_ROOT` 동적 탐지, Visual Studio 업데이트·소스 폴더 이동·vcpkg 툴체인 변경으로 발생한 스테일 CMake 캐시 자동 감지·재구성, 유틸리티 도구(`generate_interfaces_file*`, `lobby_connect*`) 동시 빌드·스테이징, 4종 `steam_api*.dll` 핵심 SDK Export 심볼 자동 검증, `-CleanBuildDirsAfter` 임시 폴더 자동 청소 및 SHA256 해시 출력을 적용했다.
  - 모든 설정 파일(`DLC.txt`, `controller/*.txt`, `stats.txt`, `leaderboards.txt`, `app_paths.txt`, `depots.txt`, `subscribed_groups.txt`, `supported_languages.txt`, `custom_broadcasts.txt`)의 UTF-8 BOM 자동 제거, `#` 주석·빈 줄 무시 및 `=` 주변 공백 자동 트림(`clean_config_line`/`trim_ascii_whitespace`), 단일값 설정(`steam_appid.txt`, `force_steamid.txt`, `force_listen_port.txt`, `build_id.txt`, `local_save.txt`)의 주석/공백 정규화 및 `steam_settings` 파일명 대소문자 무시·`local_save.txt` `steam_settings/` 폴백 탐색, `ISteamTV`/`ISteamTimeline` 접두사 매칭, 최신 Steam 인터페이스(`SteamInput`, `SteamNetworkingSockets/SocketsSerialized/Utils/Messages`, `SteamGameCoordinator`, `SteamParties`, `SteamMatchGameSearch`, `SteamRemotePlay`, `SteamParentalSettings`, `SteamTV`, `SteamTimeline`) 3종 추출 도구(`generate_interfaces_file.cpp`, `find_interfaces.ps1`, `find_interfaces.sh`) 및 `dll/dll.cpp` 로더 완전 동기화를 보강했다.
  - **최신 SDK(1.58~1.62+ 및 향후 버전) Flat 초기화·버전별 Accessor·Timeline 인터페이스 및 폴백 (`dll/dll.cpp`, `dll/steam_timeline.h`, `dll/steam_client.cpp`, `dll/flat.cpp`, `CMakeLists.txt`):** `SteamAPI_InitFlat`/`SteamAPI_InitEx`(래핑 크랙 DLL 폴백 포함), `SteamInternal_GameServer_Init_V2`, `ISteamTimeline`(`STEAMTIMELINE_INTERFACE_V001`~`V005` 및 전체 `SteamAPI_ISteamTimeline_*` Flat 심볼), 최신/향후 버전별 Flat Accessor(`SteamUser_v024`, `SteamFriends_v018..v019`, `SteamUtils_v011`, `SteamMatchmaking_v010`, `SteamParties_v003`, `SteamRemoteStorage_v015/v017`, `SteamUserStats_v013..v014`, `SteamApps_v009`, `SteamScreenshots_v004`, `SteamInput_v003/v004/v007`, `SteamUGC_v018..v021`, `SteamHTMLSurface_v004/v006`, `SteamRemotePlay_v002..v004`, `SteamNetworkingSockets_SteamAPI_v010/v013`, `SteamNetworkingUtils_SteamAPI_v005`, `SteamGameServer_v016` 및 GameServer 변형)을 구현하고 `create_client_interface`의 전용 서버 파이프(`server_steam_pipe`) 폴백 라우팅 및 전 `GetISteam*` `pchVersion` NULL 방어, `CMP0177` 정책 및 `CONFIGURE_DEPENDS`를 적용했다.
- **오프라인 DRM 주의사항 (`README.md:59`):**
  - Goldberg 에뮬레이터는 SteamStub/Denuvo 등 암호화 DRM을 직접 해제하지 않으므로 필요 시 Steamless 등으로 언팩 후 적용한다.
- **콜백 인위적 지연 (`blog\1_year.md:17-27`):**
  - 일부 게임이 즉시 반환되는 네트워크/로비 콜백에서 오작동하므로 원작자가 의도적으로 추가한 미세 지연을 유지한다.

## 4. 핵심 수정 파일 및 파이프라인

- `dll/base.h`, `dll/base.cpp`, `dll/dll.cpp`, `dll/flat.cpp`, `dll/steam_timeline.h`: `ISteamTimeline`(`V001`~`V004`) 가상 테이블·Flat 내보내기 구현, `SteamCallResults` 브로드캐스트/소비 완료 항목 즉시 정리, `get_full_lib_path` 32768자 긴 경로 동적 버퍼 확장, `DllMain` 이중 역슬래시 수정 및 `GetModuleHandleW` 전환, `SteamAPI_RegisterCallback` 널 역참조 크래시 방어, `ManualDispatch` 초기화 락·종료 시 큐 초기화, `steam_interfaces.txt` UTF-8 BOM·인라인 `#` 주석 제거, `server_steam_pipe` 폴백, `SteamAPI_SteamTV_v001` 내보내기 복구
- `dll/local_storage.h`, `dll/local_storage.cpp`, `dll/settings.h`, `dll/settings.cpp`, `dll/settings_parser.cpp`, `dll/wrap.cpp`: `DLCs`/`mods` $O(1)$ 해시 인덱스 조회, `iterate_file` 폴더 캐시로 $O(N^2)$ 스캔 병목 제거, 전 `.txt` 설정 파서 공백 트림·`#` 주석·빈 줄·CRLF 정규화, `consume_bom` 3바이트 미만 `clear()` 수정 및 단일값 파일 UTF-8 BOM 제거, `sanitize_file_name` 선행 구분자·후행 `..` 경로 이탈 방어, 리눅스 `wrap.cpp` `HOME` 미설정 널 크래시 방어 및 `__wrap_unlink`/`__wrap_mkfifo` 소문자 변환 경로 적용
- `dll/steam_gameserver.h`, `dll/steam_gameserver.cpp`, `dll/steam_utils.h`, `dll/steam_remote_storage.h`, `dll/steam_http.cpp`, `dll/steam_client.cpp`, `dll/steam_apps.cpp`, `dll/steam_screenshots.cpp`, `dll/steam_music.cpp`, `dll/steam_HTMLsurface.h`, `dll/steam_game_coordinator.h`: 동초 스크린샷 덮어쓰기 방지(핸들 접미사) 및 `ScreenshotReady_t` 콜백 발행, `GetImageRGBA` 음수·복사 크기 수정, `Steam_HTTP`/`Steam_Remote_Storage`/`Steam_Screenshots`/`Steam_Music`/`Steam_Game_Coordinator`/`Steam_Apps` `global_mutex` 및 입력 검증 보강, `~Steam_Client()` 스레드 안전 종료·`settings`/`local_storage` 누수 수정 및 `kill_background_thread` 리셋, `ISteamTV` 접두사 매칭
- `dll/network.h`, `dll/network.cpp`: TCP 송수신 오프셋 커서(`recv_offset`, `send_offset`) 지연 압축으로 패킷당 `memmove` 제거, `udp_send_buffer` 재사용으로 힙 할당 제거, `create_announce` 빈 `conn.ids` 역참조 OOB 수정, `get_broadcast_info` 및 `resolve_ip`(`freeaddrinfo`) 메모리 누수 수정, `recv_tcp` 32MB 상한·EOF 처리, `sendToIPPort` 빈 `ids` 방어
- `dll/appticket.h`, `dll/steam_user.h`, `dll/steam_user_stats.h`, `dll/steam_ugc.h`, `dll/steam_inventory.h`: 도전과제·리더보드 $O(1)$ 해시 인덱스 조회 및 `tolower` UB 제거, `GetUserStat`·`DownloadLeaderboardEntriesForUsers`·`GetDownloadedLeaderboardEntry`(`m_cDetails` 설정)·`UploadLeaderboardScore` 널/경계 방어, `ResetAllStats` 캐시 초기화·디스크 영구 저장, `Steam_UGC::set_details` 타이틀 버퍼 오버플로우 수정, `GetItemDefinitionProperty` 0크기 언더플로우 수정
- `dll/steam_networking.h`, `dll/steam_networking_sockets.h`, `dll/steam_networking_messages.h`, `dll/steam_networking_utils.h`, `dll/steam_matchmaking.h`, `dll/steam_matchmaking_servers.cpp`, `dll/steam_friends.h`, `dll/steam_controller.h`: `TriggerHapticPulse(uint32, ...)` 무한 재귀 크래시 수정 및 `GetDigitalActionOrigins`/`GetAnalogActionOrigins` 널 방어, `GetFriendByIndex` 음수 인덱스 OOB 및 `SetRichPresence`·`GetFriendRichPresence`·`InviteUserToGame` 널 방어, `AddRequestLobbyList*Filter` 널 방어 및 `DeleteLobbyData` 대소문자 무시 삭제, `ReadP2PPacket`/`SendP2PPacket`/`RetrieveData*`/`CreateListenSocketIP`/`ConnectByIPAddress`/`ConnectP2P`/`GetHostedDedicatedServerAddress`/`ReceiveMessagesOnChannel` 널·0바이트 방어, 64비트 포인터 캐스트(`uintptr_t`) 정리
- `overlay_experimental/steam_overlay.h`, `overlay_experimental/Renderer_Detector.cpp`, `overlay_experimental/windows/Windows_Hook.cpp`, `controller/gamepad.c`: `#else` 스텁 반환값 추가, `Direct3DCreate9(Ex)` 널·누수 및 `infinite_timeout` 수정, `Windows_Hook` `*entry.func_ptr` 널 검사 오타 및 RawInput 안전 처리
- `steamclient.cpp`, `steamnetworkingsockets.cpp`, `lobby_connect.cpp`, `generate_interfaces_file.cpp`, `steamclient_loader/ColdClientLoader.cpp`: `GetModuleHandleA` 우선 확인, `steamnetworkingsockets` 널/누수 방어, `lobby_connect` EOF/널/`exe` 확장자 수정, `generate_interfaces_file` 전체 최신 인터페이스 지원, `ColdClientLoader` `hProcess` 대기 전환·경로 길이 검증·`pid`/`ActiveUser` 포함 레지스트리 원상 복원
- `scripts/generate_emu_config.py`, `scripts/find_interfaces.ps1`, `scripts/find_interfaces.sh`, `scripts/controller_config_generator/parse_controller_vdf.py`, `scripts/stats_schema_achievement_gen/achievements_gen.py`, `CMakeLists.txt`, `build_all_cmake.ps1`, `.gitignore`: 전 Python 스크립트 UTF-8 인코딩 명시 및 `KeyError`/JSON 예외 방어, `find_interfaces.ps1`/`find_interfaces.sh`/`generate_interfaces_file.cpp` 3종 추출기 완전 동기화, CMake 3.15+/CMP0091/CMP0177, `build_all_cmake.ps1` 동적 탐지·VS 업데이트 스테일 캐시 자동 복구·도구 패키징·SHA256 출력·`-CleanBuildDirsAfter` 지원, `.gitignore` 민감/임시 폴더 추가

## 5. 시도했다가 실패한 것들 및 주의사항 (Dead Ends)

- `blog\1_year.md:15`: 일부 게임(Nioh, Senran Kagura Estival Versus)은 64비트 SteamID의 하위 32비트를 부호 있는 정수로 취급한다.
- `blog\1_year.md:27`: 로비 퇴장 직후 해당 로비 함수를 호출하는 게임이 있어 즉각 무효화 시 문제가 발생할 수 있다.
- `build_win_*.bat` 구형 배치 스크립트보다 CMake + vcpkg 기반 `build_all_cmake.ps1`을 표준 빌드 경로로 사용한다.

## 6. 빌드 명령 및 배포 경로

- **통합 빌드 (권장):**
  ```powershell
  powershell -ExecutionPolicy Bypass -File .\build_all_cmake.ps1
  ```
  - 기본 실행은 증분 병렬 빌드(`--parallel`, 타겟 지정), 클린 빌드가 필요하면 `-Clean`, 릴리즈 zip 아카이브(`Goldberg_Emulator_Preservation_Build.zip`, SHA256 체크섬 출력)까지 생성하려면 `-Package`, 빌드 완료 후 임시 `build_cmake_*` 디렉터리를 정리하려면 `-CleanBuildDirsAfter` 스위치를 추가한다.
  - `vswhere.exe`·`PATH`·`$env:VCPKG_ROOT`로 CMake와 vcpkg를 자동 탐지하며(Visual Studio 업데이트 후 구버전 컴파일러 캐시도 자동 감지·재구성), 필요 시 `-CMakeExe` / `-VcpkgToolchain`으로 직접 지정할 수 있다(`protobuf:x86-windows-static`, `protobuf:x64-windows-static` 필요).
  - CMake 기본 실험적 빌드(`EMU_EXPERIMENTAL_BUILD=ON`)는 `EMU_OVERLAY=OFF`로 빌드된다.
- **출력 경로:**
  - `release/` (`steam_api.dll`, `steam_api64.dll`, `Readme.txt`, `LICENSE`, 예제 설정 파일)
  - `release/experimental/` (`steam_api*.dll`, `steamclient*.dll`, `steamnetworkingsockets*.dll`)
  - `release/tools/` (`generate_interfaces_file.exe`, `generate_interfaces_file64.exe`, `find_interfaces.ps1`, `find_interfaces.sh`, `Readme_generate_interfaces.txt`)
  - `release/lobby_connect/` (`lobby_connect.exe`, `lobby_connect64.exe`, `Readme.txt`)

## 7. 다음 작업자에게

- 작업 전 [README.md](README.md)와 본 문서를 먼저 확인한다.
- 빌드 후 루트 디렉터리에 남은 구형 `.obj`/`.lib`/`.exp`나 `build_*` 임시 디렉터리는 커밋하지 않는다(`.gitignore`에 포함).
