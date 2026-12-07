# goldberg_emulator-0.2.5 — 인수인계 문서 (AGENTS.md)

> 최종 갱신일: 2026-12-07. v1.0.2 ~ v1.0.11 10단계 전수 감사·안전성/병목 개선·CMake 4타겟(x86/x64 일반·실험적) 빌드 검증 및 릴리즈 배포를 완료한 뒤 최신화했다.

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

## 3. 설계 의도와 우회 사유 (Rationale)

- **DLC 목록 제공 + 전체 잠금 해제 동시 지원 (`unlock_all_dlc.txt`):**
  - 일부 게임은 `BGetDLCDataByIndex` / `GetDLCCount`로 DLC 목록을 조회하면서 `BIsDlcInstalled` / `BIsSubscribedApp`으로 소유 여부를 검사한다. `DLC.txt`로 목록을 제공하면서 `steam_settings/unlock_all_dlc.txt`로 전체 해제를 강제할 수 있도록 `dll/settings_parser.cpp` 및 `dll/steam_apps.cpp`를 패치했다.
- **실제 실행 인자 전달 (`Steam_Apps::GetLaunchCommandLine`):**
  - Windows에서 `GetCommandLineA()`를 반환해 커맨드라인 기반 런처/게임 호환성을 확보했다 (`dll/steam_apps.cpp`).
- **언어/베타 이름 동적 로드 (`GetAvailableGameLanguages`, `GetCurrentBetaName`):**
  - `settings/available_languages.txt`, `settings/beta_name.txt` 지원 및 `global_mutex` 락으로 멀티스레드 데이터 레이스를 방지한다.
- **O(1) DLC·Mod 조회 최적화 (`dll/settings.h`, `dll/settings.cpp`):**
  - 기존 `std::vector` 선형 탐색(`std::find_if`)은 DLC가 많은 게임에서 초기화 및 `BGetDLCDataByIndex` 순회 시 $O(N^2)$ 병목을 유발했다. `dlc_index_by_appid` 및 `mod_index_by_id` 해시 인덱스를 추가해 삽입/조회를 $O(1)$로 최적화했다.
- **오프라인 DRM 주의사항 (`README.md:59`):**
  - Goldberg 에뮬레이터는 SteamStub/Denuvo 등 암호화 DRM을 직접 해제하지 않으므로 필요 시 Steamless 등으로 언팩 후 적용한다.
- **콜백 인위적 지연 (`blog\1_year.md:17-27`):**
  - 일부 게임이 즉시 반환되는 네트워크/로비 콜백에서 오작동하므로 원작자가 의도적으로 추가한 미세 지연을 유지한다.

## 4. 핵심 수정 파일 및 파이프라인

- `dll/base.h`, `dll/base.cpp`, `dll/dll.cpp`: `CCallbackMgr::SetUnregister` 비트 NOT(`~`) 수정, 빈 콜백 벡터 역참조 방어, `get_env_variable` 동적 재할당, `generate_account_id` UB 제거, `SteamAPI_GetSteamInstallPath` 버퍼/빈 경로 방어, `steam_interfaces.txt` 빈 줄 및 `#` 주석 줄 무시 처리
- `dll/local_storage.cpp`, `dll/settings.h`, `dll/settings.cpp`, `dll/settings_parser.cpp`: `DLCs`/`mods` $O(1)$ 해시 인덱스 조회, UTF-8 다국어 닉네임 보존(`sanitize`), 빈 경로/문자열 `.back()`/`[0]` UB 제거, `load_json` 바이너리 모드 및 `tellg()` 실패 방어, `unlock_all_dlc.txt` 및 숫자 파싱 예외 안전성 확보
- `dll/network.cpp`: `get_broadcast_info` 어댑터 초과 시 메모리 누수 수정, `recv_tcp` 실제 수신 길이 반영, `peek_buffer_tcp` 크기 오버플로우 및 16MB 초과 프레임 방어
- `dll/appticket.h`, `dll/steam_user.h`, `dll/steam_user_stats.h`: `AppTicketV1::Deserialize` 오버플로우 방지, `RequestEncryptedAppTicket`/`GetEncryptedAppTicket` 음수/뮤텍스 안전성, `UpdateAvgRateStat` 읽기 크기·스택 OOB·0 나눗셈 버그 수정
- `dll/steam_gameserver.cpp`, `dll/steam_matchmaking.h`, `dll/steam_utils.h`, `dll/steam_remote_storage.h`, `dll/steam_http.cpp`, `dll/steam_client.cpp`: `GetNextOutgoingPacket`/`SendLobbyChatMsg`/`FilterText`/`GetHTTPResponseBodyData` 입력·버퍼 방어, `FileReadAsyncComplete` `uint64_t` 오버플로우 방어 및 `std::vector` RAII 전환, 미사용 변수 제거
- `overlay_experimental/Renderer_Detector.cpp`, `overlay_experimental/steam_overlay.cpp`, `controller/gamepad.c`: `GetSystemDirectoryW` 동적 재할당, ImGui 빈 채팅 버퍼 방어, `adjust_values_*` 0 나눗셈 방지
- `steamclient.cpp`, `lobby_connect.cpp`, `steamclient_loader/ColdClientLoader.cpp`: `CreateInterface` 널/호출규약(`__cdecl`) 수정, `lobby_connect` 입력 복구·가변 버퍼·핸들 정리, `ColdClientLoader` 널 종료 및 실패 핸들 정리
- `scripts/generate_emu_config.py`, `scripts/find_interfaces.ps1`, `build_all_cmake.ps1`: `URLError.reason`/15초 타임아웃/`game_id` 수정, `-AllMatches` 다중 매치·폴백 지원, `-Package` 아카이브 패키징 스위치 추가

## 5. 시도했다가 실패한 것들 및 주의사항 (Dead Ends)

- `blog\1_year.md:15`: 일부 게임(Nioh, Senran Kagura Estival Versus)은 64비트 SteamID의 하위 32비트를 부호 있는 정수로 취급한다.
- `blog\1_year.md:27`: 로비 퇴장 직후 해당 로비 함수를 호출하는 게임이 있어 즉각 무효화 시 문제가 발생할 수 있다.
- `build_win_*.bat` 구형 배치 스크립트보다 CMake + vcpkg 기반 `build_all_cmake.ps1`을 표준 빌드 경로로 사용한다.

## 6. 빌드 명령 및 배포 경로

- **통합 빌드 (권장):**
  ```powershell
  powershell -ExecutionPolicy Bypass -File .\build_all_cmake.ps1
  ```
  - 기본 실행은 증분 병렬 빌드(`--parallel`), 클린 빌드가 필요하면 `-Clean`, 릴리즈 zip 아카이브(`Goldberg_Emulator_Preservation_Build.zip`)까지 생성하려면 `-Package` 스위치를 추가한다.
  - 빌드 전제: Visual Studio CMake (`CMAKE_EXE`) 및 `H:/source/repos/vcpkg/scripts/buildsystems/vcpkg.cmake` (`protobuf:x86-windows-static`, `protobuf:x64-windows-static`).
- **출력 경로:**
  - `release/` (`steam_api.dll`, `steam_api64.dll`)
  - `release/experimental/` (`steam_api*.dll`, `steamclient*.dll`, `steamnetworkingsockets*.dll`)

## 7. 다음 작업자에게

- 작업 전 [README.md](README.md)와 본 문서를 먼저 확인한다.
- 빌드 후 루트 디렉터리에 남은 구형 `.obj`/`.lib`/`.exp`나 `build_*` 임시 디렉터리는 커밋하지 않는다(`.gitignore`에 포함).
