# goldberg_emulator-0.2.5 — 인수인계 문서 (AGENTS.md)

> 작성일 2026-11-15. 폴더의 코드·프로젝트 파일·기존 문서와 실제 게임 설치 폴더(Steam `.acf`, `UnityPlayer.dll`, `MelonLoader.dll`)를 읽어 정리했다.
> 이 문서 작성 시점에 인게임 재검증은 하지 않았다. **"실측"** 표시는 디스크에서 직접 읽은 값, **"미확인"**은 다음 세션에서 확인할 항목이다.

## 0. 프로젝트 개요

- **무엇인가:** Goldberg Steam Emulator 0.2.5 소스를 보존(Preservation) 목적으로 수정한 빌드. 로컬 git(`H:\local-repos\goldberg_emulator-0.2.5.git`)에 연결되어 있고 `dll/settings_parser.cpp`, `dll/steam_apps.cpp`, `Readme_release.txt`가 수정 상태. 빌드 결과물은 `Goldberg_*Preservation_Build.zip`.
- **종류:** 게임 모드가 아닌 앱/도구
- **최근 수정일(파일 기준):** 2026-11-05
- **git 원격:** `H:\local-repos\goldberg_emulator-0.2.5.git`
- **최근 커밋:**
  - `47d9451 Add GitHub Sponsors funding configuration`
  - `2ddadfb docs: 리드미 커뮤니티 섹션 제거`
  - `308d5d1 docs: 리드미 정리 및 라이선스(LGPLv3+) 명시 추가`
  - `7e9e949 Translate all Readme text files to Korean`
  - `33a40bd Fix core bugs, update build scripts, and translate README.md to Korean`
- **먼저 읽을 기존 문서:**
  - [README.md](README.md)
  - [blog\1_year.md](blog/1_year.md)

## 1. 게임 버전 및 고정 여부

- 게임 모드가 아니므로 해당 없음.

## 2. 런타임 백엔드 및 디컴파일 경로

- 게임 모드가 아님. 런타임/언어: C/C++ (CMake)

## 3. 설계 의도와 우회 사유 (Rationale)

코드 주석과 기존 문서에서 작성자가 남긴 의도·주의 문장을 그대로 옮겼다(파일:줄).

- `README.md:59` — Q. 스팀 DRM을 우회하나요?
- `README.md:63` — 핵심 에뮬레이션 로직은 동일합니다. 다만 윈도우 버전의 경우 오버레이 훅 등 일부 플랫폼 전용 실험적 기능이 추가로 탑재되어 있습니다.
- `blog\1_year.md:17` — If you look at the emulator code, you might see a lot of callbacks and behaviours have artificial delays added in. This is because many games depend on those delays and some depend on some operations being always faster 
- `blog\1_year.md:21` — In the beginning I made the networking functions to have as little delay as possible but that was a mistake because many games (like Age of Empires 2 HD) expect at least some delay.

## 4. 핵심 훅 시그니처와 주입 파이프라인

- **주요 소스 파일(큰 순):**
  - `build_x64\net.pb.h`
  - `build_x64_debug_experimental\net.pb.h`
  - `build_x64_experimental\net.pb.h`
  - `build_x86\net.pb.h`
  - `build_x86_debug_experimental\net.pb.h`
  - `build_x86_experimental\net.pb.h`
  - `dll\net.pb.h`
  - `dll\flat.cpp`
  - `stb\stb_image.h`

## 5. 시도했다가 실패한 것들 (Dead Ends)

코드 주석과 기존 문서에서 실패·크래시·금지 관련 문장을 그대로 옮겼다(파일:줄). 같은 방법을 다시 시도하기 전에 해당 위치를 읽을 것.

- `README.md:1` — Goldberg Steam Emulator (골드버그 스팀 에뮬레이터)
- `README.md:43` — 실험적 디버그 빌드: `build_win_debug_experimental.bat`
- `blog\1_year.md:5` — For those that don't know what this is, this is a steam api replacement that lets you play games that use the steam multiplayer apis on LAN without needing steam installed.
- `blog\1_year.md:15` — Steam userids are stored as a 64bit integer but the part that represents the actual id of the user is a 32bit unsigned integer. However some games (Nioh, Senran Kagura Estival Versus) treat this as a signed int and assum
- `blog\1_year.md:25` — An example of something weird I have had to do is add a microsecond sleep in the SteamAPI_RunCallbacks() function. This function is usually called by the game during every game frame. When I was testing the game, I notic
- `blog\1_year.md:27` — In some games like Senran Kagura Peach Beach Splash when the user leaves a lobby, the game leaves the lobby then right away call some functions on that lobby. If the lobby function returns as if the lobby doesn't exist a
- `blog\1_year.md:33` — An advice if you are a game dev. If you think doing a hash/signature check on the steam api dll will prevent your game from being pirated you are an idiot. The steam emulators made specifically for piracy bypass that eas
- `blog\1_year.md:35` — If you love puzzles which are a real pain in the ass to solve and if you like being frustrated while debugging why some of the most shitty game code ever written by man doesn't work then steam emu development is for you.

## 6. 빌드 명령 및 배포 경로

- `CMakeLists.txt`: CMake 빌드
- 빌드/배포 스크립트: `build_all_cmake.ps1`, `build_env_x64.bat`, `build_env_x86.bat`, `build_linux.sh`

## 7. 다음 작업자에게

- 작업 전 기존 문서(0절)부터 읽는다.
- 인게임 동작을 확인하면 3·5절의 **미확인** 항목을 실제 내용으로 바꾼다.
