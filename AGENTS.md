# goldberg_emulator-0.2.5 — 인수인계 문서 (AGENTS.md)

> 최종 갱신일: 2026-12-06. 저장소 전수 감사·병목 개선·CMake 4타겟(x86/x64 일반·실험적) 빌드 검증을 완료한 뒤 최신화했다.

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

- `dll/settings.h`, `dll/settings.cpp`: `DLCs`/`mods` 해시 인덱스(`unordered_map`) 기반 $O(1)$ 조회, `getAppInstallPath` 미존재 키 삽입 방지
- `dll/settings_parser.cpp`: `unlock_all_dlc.txt` 파싱(UTF-8 BOM 처리 포함) 및 `DLC.txt`, `app_paths.txt`, `leaderboards.txt`, `listen_port.txt`, `force_listen_port.txt`, `build_id.txt` 숫자 파싱 예외 안전성 확보
- `dll/steam_apps.cpp`: `BIsSubscribedApp`, `BIsDlcInstalled`, `BGetDLCDataByIndex`(널 종료 보장), `GetAvailableGameLanguages`/`GetCurrentBetaName` 스레드 안전성, `GetLaunchCommandLine`
- `dll/steam_user.h`: `RequestEncryptedAppTicket` 내 `getDLC(i, ...)` 인덱스 버그 수정
- `dll/dll.cpp`: `steam_interfaces.txt` 빈 줄 및 `#` 주석 줄 무시 처리
- `steamclient_loader/ColdClientLoader.cpp`: `GetPrivateProfileStringW` 버퍼 길이, 레지스트리 크기, `GetModuleFileNameW` `_countof` 버퍼 안전성 수정
- `scripts/generate_emu_config.py`: 설정 생성 시 `unlock_all_dlc.txt` 자동 생성

## 5. 시도했다가 실패한 것들 및 주의사항 (Dead Ends)

- `blog\1_year.md:15`: 일부 게임(Nioh, Senran Kagura Estival Versus)은 64비트 SteamID의 하위 32비트를 부호 있는 정수로 취급한다.
- `blog\1_year.md:27`: 로비 퇴장 직후 해당 로비 함수를 호출하는 게임이 있어 즉각 무효화 시 문제가 발생할 수 있다.
- `build_win_*.bat` 구형 배치 스크립트보다 CMake + vcpkg 기반 `build_all_cmake.ps1`을 표준 빌드 경로로 사용한다.

## 6. 빌드 명령 및 배포 경로

- **통합 빌드 (권장):**
  ```powershell
  powershell -ExecutionPolicy Bypass -File .\build_all_cmake.ps1
  ```
  - 기본 실행은 증분 병렬 빌드(`--parallel`), 클린 빌드가 필요하면 `-Clean` 스위치를 추가한다.
  - 빌드 전제: Visual Studio CMake (`CMAKE_EXE`) 및 `H:/source/repos/vcpkg/scripts/buildsystems/vcpkg.cmake` (`protobuf:x86-windows-static`, `protobuf:x64-windows-static`).
- **출력 경로:**
  - `release/` (`steam_api.dll`, `steam_api64.dll`)
  - `release/experimental/` (`steam_api*.dll`, `steamclient*.dll`, `steamnetworkingsockets*.dll`)

## 7. 다음 작업자에게

- 작업 전 [README.md](README.md)와 본 문서를 먼저 확인한다.
- 빌드 후 루트 디렉터리에 남은 구형 `.obj`/`.lib`/`.exp`나 `build_*` 임시 디렉터리는 커밋하지 않는다(`.gitignore`에 포함).
