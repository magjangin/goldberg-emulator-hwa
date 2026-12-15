# 빌드 환경, 명령 및 배포 경로 (Environment & Build)

## 1. 런타임 및 빌드 환경

- **언어 / 런타임:** C++17 (MSVC / CMake 3.15+ / CMP0091 `CMAKE_MSVC_RUNTIME_LIBRARY` 정적 런타임 / CMP0177 / `CONFIGURE_DEPENDS`)
- **의존성:** vcpkg 정적 `protobuf`
  - `protobuf:x86-windows-static`
  - `protobuf:x64-windows-static`
- **특정 게임 버전 고정 여부:** 특정 게임 모드가 아닌 범용 스팀 에뮬레이터이므로 해당 없음.

---

## 2. 표준 빌드 명령 (`build_all_cmake.ps1`)

통합 빌드(권장):
```powershell
powershell -ExecutionPolicy Bypass -File .\build_all_cmake.ps1
```

### 주요 동작 및 스위치
- **기본 실행:** 증분 병렬 빌드(`--parallel`, 타겟 지정)
- **`-Clean`:** 클린 빌드 수행
- **`-Package`:** 릴리즈 zip 아카이브(`Goldberg_Emulator_Preservation_Build.zip`) 생성 및 SHA256 체크섬 출력
- **`-CleanBuildDirsAfter`:** 빌드 완료 후 임시 `build_cmake_*` 디렉터리 자동 정리
- **`-CMakeExe` / `-VcpkgToolchain`:** 필요 시 CMake 실행 파일 또는 vcpkg 툴체인 경로 직접 지정
- **자동 탐지 및 검증 기능:**
  - `vswhere.exe`(-prerelease 폴백 포함)·`PATH`·`$env:VCPKG_ROOT`로 CMake와 vcpkg 자동 탐지
  - Visual Studio 업데이트·소스 폴더 이동·vcpkg 툴체인 변경으로 발생한 스테일 CMake 캐시 자동 감지 및 재구성
  - 유틸리티 도구(`generate_interfaces_file*`, `lobby_connect*`) 동시 빌드 및 스테이징
  - 4종 `steam_api*.dll` 핵심 SDK Export 심볼 자동 검증
- **CMake 기본 실험적 빌드 옵션:** `EMU_EXPERIMENTAL_BUILD=ON` 시 기본값으로 `EMU_OVERLAY=OFF`로 빌드된다.

---

## 3. 출력 및 배포 경로

| 출력 디렉터리 | 포함 바이너리 및 파일 |
| --- | --- |
| `release/` (일반 빌드) | `steam_api.dll`, `steam_api64.dll`, `Readme.txt`, `LICENSE`, 예제 설정 파일 |
| `release/experimental/` (실험적 빌드) | `steam_api.dll`, `steamclient.dll`, `steamnetworkingsockets.dll` (x86) / `steam_api64.dll`, `steamclient64.dll`, `steamnetworkingsockets64.dll` (x64) |
| `release/tools/` (인터페이스 도구) | `generate_interfaces_file.exe`, `generate_interfaces_file64.exe`, `find_interfaces.ps1`, `find_interfaces.sh`, `Readme_generate_interfaces.txt` |
| `release/lobby_connect/` (로비 도구) | `lobby_connect.exe`, `lobby_connect64.exe`, `Readme.txt` |

---

## 4. 다음 작업자 유의사항

- 작업 전 [README.md](../../README.md)와 본 인수인계 문서를 먼저 확인한다.
- 빌드 후 루트 디렉터리에 남은 구형 `.obj`/`.lib`/`.exp`나 `build_*` 임시 디렉터리는 커밋하지 않는다(`.gitignore`에 포함).
