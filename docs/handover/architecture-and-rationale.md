# 아키텍처 및 설계 의도 (Architecture & Rationale)

> 기준 버전: **v1.0.17** (최종 갱신일: 2026-12-14) · 기반: Goldberg Steam Emulator 0.2.5 (upstream `475342f0`)

## 1. 프로젝트 상세 개요

- **목적:** Goldberg Steam Emulator 0.2.5 (upstream `475342f0` 기반) 소스를 오프라인 보존(Preservation) 목적으로 패치·유지보수하는 빌드.
- **성격:** 특정 게임 전용 모드가 아닌 범용 스팀 에뮬레이터(앱/도구).
- **기술 스택:** C++17 (MSVC) / CMake 3.15+ / vcpkg (`protobuf:x86-windows-static`, `protobuf:x64-windows-static`).
- **Git 원격 저장소:**
  - `origin`: `https://github.com/magjangin/goldberg-emulator-hwa.git`
  - `local`: `H:\local-repos\goldberg_emulator-0.2.5.git`
- **함께 읽을 저장소 기존 문서:**
  - [README.md](../../README.md) — 사용법, 빌드 방법, FAQ, LGPL-3.0-or-later 라이선스
  - [Readme_release.txt](../../Readme_release.txt) — `steam_settings` 상세 설정 가이드 (`unlock_all_dlc.txt` 포함)
  - [blog/1_year.md](../../blog/1_year.md) — 원작자의 스팀 에뮬레이션 설계 배경 및 주의사항

### v1.0.17 주요 반영 사항 요약

- Steamworks SDK 1.58~1.62+ 및 향후 버전 Flat Accessor 35종(`SteamFriends_v018/v019`, `SteamUserStats_v013/v014`, `SteamUGC_v018..v021`, `SteamRemotePlay_v002..v004`, `SteamUser_v024` 등)과 `SteamAPI_InitEx` 내보내기 추가
- `steam_interfaces.txt` 전 최신 인터페이스 버전 로딩 및 `ISteamTimeline` 접두사 완화
- `steam_settings` 대소문자 무시·`local_save.txt` 폴백·단일값 파일 주석/공백 파싱
- `SteamCallResults` $O(1)$ 해시 조회 및 `remove_if` $O(N)$ 컴팩션·`sprintf`→`snprintf` 안전화
- `build_all_cmake.ps1` 소스/툴체인 경로 변경 캐시 자동 리셋·VS 프리릴리즈 탐지·4종 DLL 핵심 Export 자동 검증

---

## 2. 설계 의도와 우회 사유 (Rationale)

### 2.1 DLC 목록 제공 + 전체 잠금 해제 동시 지원 (`unlock_all_dlc.txt`)
- 일부 게임은 `BGetDLCDataByIndex` / `GetDLCCount`로 DLC 목록을 조회하면서 `BIsDlcInstalled` / `BIsSubscribedApp`으로 소유 여부를 검사한다.
- `DLC.txt`로 목록을 제공하면서 `steam_settings/unlock_all_dlc.txt`로 전체 해제를 강제할 수 있도록 `dll/settings_parser.cpp` 및 `dll/steam_apps.cpp`를 패치했다.

### 2.2 실제 실행 인자 전달 (`Steam_Apps::GetLaunchCommandLine`, `GetLaunchQueryParam`)
- Windows에서 `GetCommandLineA()`를 반환하고 `?key=val` 및 `-key=val`/`+key val` 형식의 실행 쿼리 파라미터를 파싱해 최신 런처/게임 호환성을 확보했다 (`dll/steam_apps.cpp`).

### 2.3 언어/베타 이름 동적 로드 (`GetAvailableGameLanguages`, `GetCurrentBetaName`)
- `settings/available_languages.txt`, `settings/beta_name.txt`에서 UTF-8 BOM 및 `#` 주석을 자동 제거하고 `global_mutex` 락으로 멀티스레드 데이터 레이스를 방지한다.

### 2.4 $O(1)$ 인덱스, RemoteStorage 캐시, TCP/UDP 버퍼 및 CallResults 수명 최적화
(`dll/settings.h`, `dll/steam_user_stats.h`, `dll/local_storage.cpp`, `dll/network.cpp`, `dll/base.h`)
- **해시 인덱스 및 참조 반환:** 기존 `std::vector` 선형 탐색(`std::find_if`)은 DLC·도전과제·리더보드가 많은 게임에서 $O(N^2)$ 병목을 유발했다. `dlc_index_by_appid`, `mod_index_by_id`, `achievement_index_by_name`, `leaderboard_index_by_name` 해시 인덱스를 추가해 $O(1)$로 최적화하고, `Settings::getStats()`/`getLeaderboards()`를 `const` 참조 반환으로 전환해 매 조회 시 전체 `std::map` 복사를 제거했다.
- **폴더별 파일 목록 캐시:** `Local_Storage::iterate_file()`가 매 인덱스마다 전체 세이브 폴더를 재귀 스캔하던 $O(N^2)$ 병목을 폴더별 파일 목록 캐시(`cached_files_by_folder`, 쓰기/삭제 시 무효화)로 해결했다.
- **네트워크 버퍼 최적화:** `Networking`에서 패킷당 `recv_buffer.erase`/`send_buffer.erase`로 최대 32MB를 `memmove`하던 병목을 오프셋 커서(`recv_offset`, `send_offset`) 지연 압축으로 해결하고, 매 UDP 브로드캐스트/송신마다 발생하던 `new char[]`/`delete[]` 힙 할당을 재사용 버퍼(`udp_send_buffer`)로 제거했다.
- **CallResults $O(1)$ 조회 및 컴팩션:** `SteamCallResults`에 `api_call_index` 해시 맵을 도입해 `addCallBack`/`exists`/`callback_result`/`rmCallBack`/`addCallResult` 조회를 $O(1)$로 최적화하고, `runCallResults()`에서 일반 브로드캐스트 콜백(`!keep_for_api_result`)과 이미 `GetAPICallResult`로 소비된 비동기 결과(`consumed`)를 `std::remove_if` $O(N)$ 컴팩션으로 즉시 해제하도록 개선했다.

### 2.5 업데이트 내성 강화 (`CMakeLists.txt`, `build_all_cmake.ps1`, `dll/settings_parser.cpp`, `dll/steam_client.cpp`)
- **CMake/컴파일러 호환:** CMake 3.15+ / CMP0091(`CMAKE_MSVC_RUNTIME_LIBRARY`) 정적 런타임 설정으로 CMake 4.x 및 MSVC 업데이트 호환성을 확보했다.
- **빌드 자동화·검증:** `build_all_cmake.ps1`에서 `vswhere.exe`(-prerelease 폴백 포함)·`PATH`·`$env:VCPKG_ROOT` 동적 탐지, Visual Studio 업데이트·소스 폴더 이동·vcpkg 툴체인 변경으로 발생한 스테일 CMake 캐시 자동 감지·재구성, 유틸리티 도구(`generate_interfaces_file*`, `lobby_connect*`) 동시 빌드·스테이징, 4종 `steam_api*.dll` 핵심 SDK Export 심볼 자동 검증, `-CleanBuildDirsAfter` 임시 폴더 자동 청소 및 SHA256 해시 출력을 적용했다.
- **설정 파일 파싱 및 인터페이스 추출 동기화:**
  - 모든 설정 파일(`DLC.txt`, `controller/*.txt`, `stats.txt`, `leaderboards.txt`, `app_paths.txt`, `depots.txt`, `subscribed_groups.txt`, `supported_languages.txt`, `custom_broadcasts.txt`)의 UTF-8 BOM 자동 제거, `#` 주석·빈 줄 무시 및 `=` 주변 공백 자동 트림(`clean_config_line`/`trim_ascii_whitespace`)
  - 단일값 설정(`steam_appid.txt`, `force_steamid.txt`, `force_listen_port.txt`, `build_id.txt`, `local_save.txt`)의 주석/공백 정규화 및 `steam_settings` 파일명 대소문자 무시·`local_save.txt` `steam_settings/` 폴백 탐색
  - `ISteamTV`/`ISteamTimeline` 접두사 매칭
  - 최신 Steam 인터페이스(`SteamInput`, `SteamNetworkingSockets/SocketsSerialized/Utils/Messages`, `SteamGameCoordinator`, `SteamParties`, `SteamMatchGameSearch`, `SteamRemotePlay`, `SteamParentalSettings`, `SteamTV`, `SteamTimeline`) 3종 추출 도구(`generate_interfaces_file.cpp`, `find_interfaces.ps1`, `find_interfaces.sh`) 및 `dll/dll.cpp` 로더 완전 동기화

### 2.6 최신 SDK(1.58~1.62+ 및 향후 버전) Flat 초기화·버전별 Accessor·Timeline 인터페이스 및 폴백
(`dll/dll.cpp`, `dll/steam_timeline.h`, `dll/steam_client.cpp`, `dll/flat.cpp`, `CMakeLists.txt`)
- `SteamAPI_InitFlat`/`SteamAPI_InitEx`(래핑 크랙 DLL 폴백 포함), `SteamInternal_GameServer_Init_V2` 구현
- `ISteamTimeline`(`STEAMTIMELINE_INTERFACE_V001`~`V005` 및 전체 `SteamAPI_ISteamTimeline_*` Flat 심볼) 구현
- 최신/향후 버전별 Flat Accessor 35종 이상 구현: `SteamUser_v024`, `SteamFriends_v018..v019`, `SteamUtils_v011`, `SteamMatchmaking_v010`, `SteamParties_v003`, `SteamRemoteStorage_v015/v017`, `SteamUserStats_v013..v014`, `SteamApps_v009`, `SteamScreenshots_v004`, `SteamInput_v003/v004/v007`, `SteamUGC_v018..v021`, `SteamHTMLSurface_v004/v006`, `SteamRemotePlay_v002..v004`, `SteamNetworkingSockets_SteamAPI_v010/v013`, `SteamNetworkingUtils_SteamAPI_v005`, `SteamGameServer_v016` 및 GameServer 변형
- `create_client_interface`의 전용 서버 파이프(`server_steam_pipe`) 폴백 라우팅 및 전 `GetISteam*` `pchVersion` NULL 방어
- `CMP0177` 정책 및 `CONFIGURE_DEPENDS` 적용

### 2.7 오프라인 DRM 및 콜백 타이밍 정책
- **오프라인 DRM 주의사항 (`README.md:59`):** Goldberg 에뮬레이터는 SteamStub/Denuvo 등 암호화 DRM을 직접 해제하지 않으므로 필요 시 Steamless 등으로 언팩 후 적용한다.
- **콜백 인위적 지연 (`blog\1_year.md:17-27`):** 일부 게임이 즉시 반환되는 네트워크/로비 콜백에서 오작동하므로 원작자가 의도적으로 추가한 미세 지연을 유지한다.
