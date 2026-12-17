[한국어](README.md) · [English](README.en.md) · [日本語](README.ja.md) · [简体中文](README.zh-CN.md)

# Goldberg Steam Emulator (골드버그 스팀 에뮬레이터)

로컬 네트워크(LAN) 상에서 스팀의 온라인 기능을 에뮬레이트하는 오픈 소스 스팀 에뮬레이터입니다. (윈도우 및 리눅스 지원)

사용법에 대한 더 구체적인 내용은 [릴리즈 리드미](Readme_release.txt)를 참고하시기 바랍니다.

---

## 🚀 사용 방법

1. **에뮬레이터 교체**
   게임 폴더 내의 기존 `steam_api.dll` (또는 `steam_api64.dll`, 리눅스의 경우 `libsteam_api.so`) 파일을 이 에뮬레이터 빌드 파일로 교체합니다.
2. **AppID 설정**
   에뮬레이터 라이브러리 옆에 게임의 AppID가 입력된 `steam_appid.txt` 파일을 배치합니다.
3. **인터페이스 호환성 (구버전 게임)**
   2016년 5월 이전의 구버전 게임의 경우, 에뮬레이터 옆에 `steam_interfaces.txt` 파일이 필요할 수 있습니다. (레포지토리의 `scripts` 폴더 내 도구로 생성 가능)

---

## 📦 바이너리 다운로드

* **Hwa Preservation 빌드 (권장):** [GitHub Releases](https://github.com/magjangin/goldberg-emulator-hwa/releases)
* **업스트림 최신 Git 빌드:** [Gitlab Pages 웹사이트](https://mr_goldberg.gitlab.io/goldberg_emulator/)
* **업스트림 안정 릴리즈:** [Gitlab Releases](https://gitlab.com/Mr_Goldberg/goldberg_emulator/-/releases)

---

## 🛠️ 빌드 방법 (의존성: protobuf-lite)

### 리눅스 (Linux)
`protobuf-lite` 및 `protoc` 패키지를 설치한 후, 루트 디렉터리에서 실행합니다.
```bash
make       # 릴리즈 빌드
make debug # 디버그 빌드
```

### 윈도우 (Windows)
1. `vcpkg`를 통해 정적 `protobuf` 의존성을 설치합니다:
   ```bash
   ./vcpkg install protobuf:x64-windows-static protobuf:x86-windows-static
   ```
2. 필요에 맞는 배치 파일을 실행하여 빌드합니다:
   * 일반 릴리즈 빌드: `build_win_release.bat`
   * 실험적 릴리즈 빌드: `build_win_release_experimental.bat`
   * 실험적 디버그 빌드: `build_win_debug_experimental.bat`

### CMake 빌드
CMake 3.15+를 지원하며(Windows 정적 런타임 `/MT`는 `CMAKE_MSVC_RUNTIME_LIBRARY`로 자동 설정), 설치(`install`) 타겟 실행 시 게임 폴더에 바로 적용할 수 있는 형태로 패키징됩니다:
```bash
cmake -B build -S . -A x64 -DCMAKE_TOOLCHAIN_FILE=<vcpkg 경로>/scripts/buildsystems/vcpkg.cmake -DVCPKG_TARGET_TRIPLET=x64-windows-static
cmake --build build --config Release --target install
```

Windows 환경에서는 루트 디렉터리의 통합 빌드 스크립트로 x86/x64 일반·실험적 DLL 및 유틸리티 도구(`generate_interfaces_file*`, `lobby_connect*`)를 한 번에 병렬 빌드(`release/`, `release/experimental/`, `release/tools/`, `release/lobby_connect/` 출력)할 수 있습니다. `vswhere.exe`(-prerelease 포함)·`PATH`·`$env:VCPKG_ROOT`를 자동 탐지하며 Visual Studio 업데이트·소스 폴더 이동·vcpkg 툴체인 변경으로 무효화된 CMake 캐시를 자동 재구성하고, 빌드 직후 4종 `steam_api*.dll`의 핵심 SDK Export 심볼 무결성을 검증합니다:
```powershell
powershell -ExecutionPolicy Bypass -File .\build_all_cmake.ps1
# 클린 빌드, 릴리즈 zip 패키징(SHA256 출력) 및 임시 빌드 디렉터리 자동 정리까지 수행하는 경우:
powershell -ExecutionPolicy Bypass -File .\build_all_cmake.ps1 -Clean -Package -CleanBuildDirsAfter
```

---

## ✨ Hwa Preservation 빌드 주요 개선 사항

* **최신 Steamworks SDK 호환성:** SDK 1.58~1.62+ 및 향후 버전 대비 `SteamAPI_InitFlat`/`SteamAPI_InitEx`, `SteamInternal_GameServer_Init_V2`, `ISteamTimeline` (`V001`~`V005` 및 전체 Flat API), 최신 버전별 Flat Accessor 35종(`SteamFriends_v018/v019`, `SteamUserStats_v013/v014`, `SteamUGC_v018..v021`, `SteamRemotePlay_v002..v004`, `SteamUser_v024` 등) 내장 지원.
* **오프라인 보존 특화 설정:** `DLC.txt`로 DLC 목록을 게임에 제공하면서 동시에 전체 DLC 잠금 해제를 강제하는 `steam_settings/unlock_all_dlc.txt`, 베타 브랜치(`settings/beta_name.txt`), 지원 언어(`settings/available_languages.txt`), 실행 인자 파싱(`GetLaunchCommandLine` / `GetLaunchQueryParam`) 지원.
* **설정 파서 내성 강화:** 모든 `steam_settings/*.txt` 및 `steam_interfaces.txt` 파일에서 UTF-8 BOM, 빈 줄, `#` 주석, `=` 주변 공백 및 CRLF 줄바꿈을 정규화하며, `steam_settings` 파일명 대소문자 무시 및 `steam_settings/local_save.txt` 폴백 탐색 지원.
* **대규모 게임 성능 병목 해소:** DLC·창작마당 모드·도전과제·리더보드·`SteamCallResults` $O(1)$ 해시 인덱싱, `SteamCallResults` $O(N)$ `remove_if` 컴팩션 및 소비 완료 콜백 즉시 해제, RemoteStorage 폴더 캐시, TCP 오프셋 지연 압축 및 UDP 송신 버퍼 재사용 적용.

---

## ❓ 자주 묻는 질문 (FAQ)

#### Q. 왜 다른 에뮬레이터처럼 단일 `ini` 설정 파일이 없나요?
이 에뮬레이터는 게임별 설정(AppID, DLC 등)과 사용자 개인 설정(닉네임 등)을 분리하여 관리합니다. 개인 설정은 시스템 공통 경로에 한 번만 저장되므로, 여러 게임을 복사해 플레이할 때 매번 게임 폴더 내부의 닉네임을 일일이 수정할 필요가 없습니다.

#### Q. 스팀 DRM을 우회하나요?
본 에뮬레이터는 암호화나 보안 DRM을 강제로 해제하지 않습니다. 스팀스텁(SteamStub)이나 데누보(Denuvo) 등 외부 보호 기능이 걸려있는 게임은, 에뮬레이터 적용 전 먼저 크랙/언팩(예: Steamless 활용)을 수행해야 합니다.

#### Q. 윈도우와 리눅스 버전의 기능 차이가 있나요?
핵심 에뮬레이션 로직은 동일합니다. 다만 윈도우 버전의 경우 오버레이 훅 등 일부 플랫폼 전용 실험적 기능이 추가로 탑재되어 있습니다.

#### Q. CS:GO나 Dota 2를 지원하나요?
아니요. 해당 게임들은 밸브의 백엔드 서비스(게임 코디네이터)를 과도하게 사용하고 프로토콜 변경이 잦아 기본적으로 지원하지 않습니다.

---

## 📄 라이선스 (License)

이 프로젝트는 **GNU Lesser General Public License v3.0 or later (LGPL-3.0-or-later)** 라이선스를 따릅니다.

> [!NOTE]
> **라이선스 요약:**
> * 에뮬레이터 소스 코드를 수정하지 않고 라이브러리(DLL/SO) 형태로 링크하여 사용할 경우, 게임의 소스 코드를 공개할 필요가 없습니다.
> * 이 에뮬레이터 자체의 소스 코드를 수정하여 배포하는 경우에만, 수정된 에뮬레이터의 소스 코드를 공개해야 합니다.

자세한 라이선스 전문은 루트 디렉터리의 [LICENSE](LICENSE) 파일을 참조하십시오.

