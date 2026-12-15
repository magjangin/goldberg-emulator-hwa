# goldberg_emulator-0.2.5 (AGENTS.md)

Goldberg Steam Emulator 0.2.5 (upstream `475342f0` 기반) 오프라인 보존(Preservation) 패치 빌드 (v1.0.17, 2026-12-14).
C++17 / CMake 3.15+ / vcpkg 정적 `protobuf`(`x86`/`x64-windows-static`) 기반 범용 스팀 에뮬레이터(앱/도구)이며, Steamworks SDK 1.58~1.62+ Flat Accessor 35종·`SteamAPI_InitEx`·`ISteamTimeline`·$O(1)$ 인덱스 및 4종 DLL Export 자동 검증까지 반영되어 있다.
원격 저장소: `origin` (`https://github.com/magjangin/goldberg-emulator-hwa.git`), `local` (`H:\local-repos\goldberg_emulator-0.2.5.git`).

## 핵심 불변 규칙 (Always-On Invariants)

1. **DLC 목록과 전체 해금 동시 보장:** `DLC.txt`로 목록을 제공하고 `steam_settings/unlock_all_dlc.txt`로 전체 해제를 강제하는 패치를 유지한다 (`dll/settings_parser.cpp`, `dll/steam_apps.cpp`).
2. **성능 병목 재도입 금지:** DLC/Mod/도전과제/리더보드·`SteamCallResults`의 $O(1)$ 해시 인덱스, `Local_Storage` 폴더 캐시, `Networking` 오프셋 커서·재사용 버퍼, `Settings::getStats()`/`getLeaderboards()` `const` 참조 반환을 유지한다.
3. **설정 파싱·인터페이스 추출기 동기화:** 3종 추출기(`generate_interfaces_file.cpp`, `find_interfaces.ps1`, `find_interfaces.sh`)와 `dll/dll.cpp` 로더를 항상 일치시키고, UTF-8 BOM 제거·대소문자 무시·`local_save.txt` 폴백·주석/공백 정규화를 유지한다.
4. **SDK 1.58~1.62+ Flat & `ISteamTimeline` 호환 유지:** `SteamAPI_InitFlat`/`SteamAPI_InitEx`, `ISteamTimeline`(`V001`~`V005`), Flat Accessor 35종 및 `server_steam_pipe` 폴백·`pchVersion` NULL 방어를 유지한다.
5. **원작자 타이밍·DRM 경계 준수:** 네트워크/로비 콜백의 인위적 미세 지연 및 로비 퇴장 직후 비무효화 정책을 유지하며, SteamStub/Denuvo DRM은 Steamless 등으로 언팩 후 적용한다.
6. **표준 빌드 및 클린 커밋:** 구형 `build_win_*.bat` 대신 `build_all_cmake.ps1`을 사용하고, 루트에 남은 `.obj`/`.lib`/`.exp`나 `build_*` 임시 디렉터리는 커밋하지 않는다.

## 빌드 · 테스트 · 실행

- **통합 빌드 (권장):** `powershell -ExecutionPolicy Bypass -File .\build_all_cmake.ps1`
  - 옵션: `-Clean`(클린 빌드), `-Package`(zip 및 SHA256), `-CleanBuildDirsAfter`(임시 폴더 정리), `-CMakeExe`, `-VcpkgToolchain`
  - 자동 검증: 4종 `steam_api*.dll` 핵심 SDK Export 심볼 자동 검증 및 스테일 CMake 캐시 자동 복구
- **주요 출력 경로:**
  - `release/` (`steam_api.dll`, `steam_api64.dll`), `release/experimental/` (`steam_api*.dll`, `steamclient*.dll`, `steamnetworkingsockets*.dll`)
  - `release/tools/` (`generate_interfaces_file*.exe`, `find_interfaces.ps1/.sh`), `release/lobby_connect/` (`lobby_connect*.exe`)

## 상세 문서 라우팅 (docs/handover/)

| 문서 | 내용 |
| --- | --- |
| [architecture-and-rationale.md](docs/handover/architecture-and-rationale.md) | 프로젝트 개요, v1.0.17 변경 요약, 설계 의도 및 우회 사유(Rationale) 전체 |
| [modified-files-and-pipeline.md](docs/handover/modified-files-and-pipeline.md) | 코어 DLL·스토리지·네트워크·유틸리티·스크립트 등 9개 영역 수정 파일 및 파이프라인 상세 |
| [environment-and-build.md](docs/handover/environment-and-build.md) | CMake/vcpkg 환경, `build_all_cmake.ps1` 스위치·자동 검증, 출력 경로 및 작업자 유의사항 |
| [dead-ends.md](docs/handover/dead-ends.md) | SteamID 부호 문제(Nioh 등), 로비/콜백 타이밍 주의, 구형 배치 스크립트·DRM 제약 |
| [README.md](README.md) | 사용법, 수동 빌드 방법, FAQ, LGPL-3.0-or-later 라이선스 |
| [Readme_release.txt](Readme_release.txt) | `steam_settings` 상세 설정 가이드 (`unlock_all_dlc.txt` 포함) |
| [blog/1_year.md](blog/1_year.md) | 원작자의 스팀 에뮬레이션 설계 배경 및 주의사항 |
