# Goldberg Steam Emulator (골드버그 스팀 에뮬레이터)

이 프로그램은 로컬 네트워크(LAN) 상에서 스팀의 온라인 기능을 에뮬레이트하는 스팀 에뮬레이터입니다. 리눅스와 윈도우 모두에서 작동합니다. 사용법에 대한 자세한 안내는 [릴리즈 리드미](Readme_release.txt)를 참조하세요.

게임의 원래 `steam_api.dll` 또는 `steam_api64.dll` (`libsteam_api.so` on 리눅스) 파일을 이 에뮬레이터 파일로 교체하면 (자세한 단계는 [릴리즈 리드미](Readme_release.txt) 참조) 스팀 없이도 로컬 네트워크나 싱글 플레이어로 게임을 즐길 수 있습니다. (단, 게임에 스팀 이외의 다른 DRM이 없고 멀티플레이어 등에 스팀 API를 사용하는 경우에 한함)

게임 개발자 중에서 스팀 API에 너무 많이 의존하여 개발했고 스팀 없이 독립된 버전을 출시하고 싶으나 코드를 재작성하고 싶지 않은 경우, 이 에뮬레이터가 유용할 것입니다. 이 프로그램은 LGPLv3+ 라이선스를 따르므로, 에뮬레이터 소스 코드를 수정하지 않는 한 게임의 소스 코드를 공개할 필요는 없습니다. (이 에뮬레이터의 소스 코드를 수정하는 경우에만 수정한 소스 코드를 공개해야 합니다.)

## 사용 방법

1. 게임 폴더 내의 기존 `steam_api.dll` (또는 `steam_api64.dll`, 리눅스의 경우 `libsteam_api.so`) 파일을 이 에뮬레이터로 교체합니다. 리눅스의 경우 기존 API가 32비트이면 32비트 빌드를, 64비트이면 64비트 빌드를 사용해야 합니다.
2. 에뮬레이터 라이브러리 바로 옆에 게임의 AppID가 적힌 `steam_appid.txt` 파일을 배치합니다. (이미 존재한다면 그대로 둡니다.)
3. 만약 게임의 원본 `steam_api.dll` 파일이 2016년 5월 이전 파일인 경우(윈도우 속성 -> 디지털 서명 -> 타임스탬프에서 확인 가능), 게임이 작동하지 않으면 에뮬레이터 라이브러리 옆에 `steam_interfaces.txt` 파일을 추가해야 할 수 있습니다. 이 파일은 레포지토리의 `scripts` 폴더 내 리눅스 스크립트를 사용하여 생성할 수 있습니다.

자세한 내용은 [릴리즈 리드미](Readme_release.txt)를 확인하세요.

## 바이너리 다운로드

리눅스 및 윈도우용 최신 git 빌드는 [Gitlab 페이지 웹사이트](https://mr_goldberg.gitlab.io/goldberg_emulator/)에서 다운로드할 수 있으며, 안정 릴리즈는 본 레포지토리의 [릴리즈 섹션](https://gitlab.com/Mr_Goldberg/goldberg_emulator/releases)에서 다운로드할 수 있습니다.

## 기여 (Contributions)

이 코드를 오픈 소스로 공개한 가장 큰 이유 중 하나는 기여를 받기 위해서입니다. 실험적인(experimental) 기능과 관련된 코드가 아니라면 리눅스와 윈도우 모두에서 작동해야 합니다. 

에뮬레이터에서는 특정 게임을 실행하기 위해 예외 처리를 하는 것보다 실제 스팀의 동작과 동일하게 정밀하게 구현하는 것이 더 중요합니다. 부정확한 동작은 일시적으로 한 게임을 고칠 수는 있으나 다른 많은 게임들을 고장 나게 만들 수 있기 때문입니다.

## 매트릭스 채널

[#goldberg:matrix.org](https://matrix.to/#/#goldberg:matrix.org)

## 빌드 방법

의존성: protobuf-lite

### 리눅스 (Linux)
패키지 관리자를 사용하여 `protobuf-lite` (개발용 dev 패키지)와 `protoc` (또는 `protobuf-compiler`)를 설치합니다.

그 후 터미널에서 다음 명령을 실행합니다:
```bash
make
```
이 명령은 릴리즈 빌드를 생성합니다. (더 빠른 빌드를 위해 CPU 스레드 수에 맞게 `-j8` 등과 같은 옵션을 추가하는 것을 권장합니다.)

디버그 빌드를 생성하려면 다음 명령을 실행합니다:
```bash
make debug
```
이 레포지토리의 Makefile이 단순하므로, 릴리즈 빌드 후 디버그 빌드를 하거나 그 반대의 경우 `make clean`을 먼저 해주는 것이 좋습니다.

공식 릴리즈 빌드는 SteamOS에서 `build_steamos.sh` 스크립트를 사용하여 빌드됩니다. 빌드를 진행하려면 32비트(x86) 버전의 protobuf가 `../protobuf/prefix_x86/`에, 64비트(x64) 버전이 `../protobuf/prefix/`에 설치되어 있어야 합니다.

### 윈도우 (Windows)

1. 먼저 윈도우용 Git을 설치합니다. [Git for Windows](https://git-scm.com/download/win)
2. 비주얼 스튜디오 빌드 도구를 설치합니다: [Microsoft Build tools](https://visualstudio.microsoft.com/thank-you-downloading-visual-studio/?sku=BuildTools&rel=16) (C++ 빌드 도구를 선택하고 설치해야 합니다.)
3. 컴퓨터의 임의의 위치에 새 폴더를 만듭니다.
4. 해당 폴더에서 마우스 우클릭을 하고 `Git Bash Here`를 클릭하여 터미널을 엽니다.
5. 다음 명령을 실행합니다:

```bash
git clone https://github.com/Microsoft/vcpkg
cd vcpkg
./bootstrap-vcpkg.bat
./vcpkg install protobuf --triplet x86-windows-static
./vcpkg install protobuf --triplet x64-windows-static
cd ..
git clone https://gitlab.com/Mr_Goldberg/goldberg_emulator.git
cd goldberg_emulator
```

이 과정은 의존성을 빌드 및 설치하고 에뮬레이터 저장소를 클론합니다. `bootstrap-vcpkg.bat`과 `vcpkg install` 명령은 시간이 다소 걸릴 수 있습니다.

- 실험적인 기능을 포함한 디버그 빌드를 하려면 `build_win_debug_experimental.bat`을 실행합니다.
- 일반 릴리즈 버전을 빌드하려면 `build_win_release.bat`을 실행합니다.

만약 protobuf 디렉터리를 변경하고 싶다면 `build_set_protobuf_directories.bat` 파일을 편집할 수 있습니다.

#### 최신 코드로 업데이트하기
저장소 폴더에서 터미널을 열고 다음 명령을 실행합니다:
```bash
git pull
```

---

## CMake를 사용한 빌드

CMake 구성에는 다음과 같은 타겟들이 포함되어 있습니다:
- 공유 라이브러리(Shared Libraries):
  - `steam_api`
  - `steamclient`
  - `steamnetworkingsockets`
- 실행 파일(Executables):
  - `lobby_connect`
  - `generate_interfaces`

참고 사항:
- 모든 타겟은 윈도우 플랫폼(x64, x86) 및 모든 빌드 설정에서 빌드할 수 있습니다.
- 리눅스/WSL 환경에서는 `steamclient`와 `steamnetworkingsockets` 타겟 빌드가 기본적으로 비활성화되어 있습니다. (해당 플랫폼의 코드 지원 미비)
- 리눅스/WSL 환경에서는 실험적인 `steam_api` 타겟 빌드가 실패할 수 있습니다. (마찬가지로 리눅스 지원 미비)

CMake를 이용하여 설치(`install`)를 진행하면 빌드 원본 파일보다 정리된 출력물을 얻을 수 있고, 게임 폴더에 바로 적용할 수 있는 리드미, 도구, 예제 파일 등이 함께 복사됩니다.
설치 구조는 다음과 같습니다:
```
+ install-folder
|- (lib)steam_api(64).[dll|so]
|- (lib)steamclient(64).[dll|so]
|- (lib)steamnetworkingsockets(64).[dll|so]
|- Readme_release.txt
|- Readme_debug.txt // 디버그 빌드 시에만 포함
|- Readme_experimental.txt // 실험적 빌드 시에만 포함
|- steam_appid.EDIT_AND_RENAME.txt
|- steam_interfaces.EXAMPLE.txt
|+ lobby_connect
 |- lobby_connect(64)(.exe)
 |- Readme_lobby_connect.txt
|+ tools
 |- generate_interfaces(64)(.exe)
 |- find_interfaces.ps1
 |- find_interfaces.sh
 |- Readme_generate_interfaces.txt
|+ steam_settings.EXAMPLE
 |- ... // steam_settings 예제 파일들
```
만약 CMake 생성 시 `CMAKE_INSTALL_PREFIX` 경로를 지정하지 않으면, OS 기본 디렉터리에 복사됩니다:
- 윈도우: `c:/Program Files/${PROJECT_NAME}`
- 리눅스: `/usr/local`

자세한 내용은 [설치 디렉터리 변경](#설치-디렉터리-변경) 섹션을 참조하십시오.

### 윈도우 (Windows)

#### 사전 요구사항 (Prerequisites)
- Visual Studio 2019 이상 (또는 Build Tools for Visual Studio 2019/2022/2026)
  - 다운로드: https://visualstudio.microsoft.com/downloads/
  - 비주얼 스튜디오 설치 시 반드시 포함되어야 할 워크로드:
    - 'C++를 사용한 데스크톱 개발' (Desktop Development with C++)
    - '윈도우용 C++ CMake 도구' (C++ CMake tools for Windows)
- CMake 3.6 이상
  - 다운로드: https://cmake.org/download/
- VCPKG
  - 다운로드: https://github.com/microsoft/vcpkg/archive/master.zip
  - 압축을 풀어 `goldberg_emulator` 폴더 바로 옆에 `vcpkg`라는 이름으로 폴더를 배치하는 것이 편합니다.
  ```
  + 상위 폴더
  |- vcpkg
  |- goldberg_emulator
  ```
  - 폴더에서 `bootstrap-vcpkg.bat`을 실행하여 설치합니다.
- protobuf 3.1 이상 및 protobuf compiler
  - vcpkg에서 다음 명령을 실행하여 설치합니다:
    `vcpkg install protobuf --triplet x64-windows-static && vcpkg install protobuf --triplet x86-windows-static`

#### Visual Studio를 이용한 빌드
본 저장소에는 다양한 타겟 플랫폼 및 빌드 변형을 포함하는 `CMakeSettings.json` 파일이 포함되어 있습니다. Visual Studio에서 `goldberg_emulator` 폴더를 열면 해당 구성들이 자동으로 감지 및 로드됩니다.

상세한 이용 방법은 Microsoft 가이드를 참조하세요:
https://docs.microsoft.com/ko-kr/cpp/build/cmake-projects-in-visual-studio?view=vs-2019

빌드 출력물은 다음 폴더에 생성됩니다:
`${projectDir}\out\${workspaceHash}\build\<설정 이름>`

Visual Studio 내에서 다이렉트로 설치(Install)를 진행하는 경우 출력 위치는 다음과 같습니다:
`${projectDir}\out\install\<설정 이름>`

#### 명령줄(CLI)에서 생성 및 빌드 (NMake/Ninja)

##### x64 생성
```cmd
call "<비주얼 스튜디오 설치 경로>\VC\Auxiliary\Build\vcvars64.bat"
cd "<빌드 폴더>"
cmake "<저장소 소스 경로>" -DVCPKG_TARGET_TRIPLET:STRING="x64-windows-static" -DCMAKE_TOOLCHAIN_FILE:STRING="<vcpkg 설치 경로>\scripts\buildsystems\vcpkg.cmake"
```

##### x64 빌드
```cmd
cd "<빌드 폴더>"
nmake
```

##### x64 설치
```cmd
cd "<빌드 폴더>"
nmake install
```

##### x86 생성
```cmd
call "<비주얼 스튜디오 설치 경로>\VC\Auxiliary\Build\vcvars86.bat" (또는 vcvars32.bat)
cd "<빌드 폴더>"
cmake "<저장소 소스 경로>" -DVCPKG_TARGET_TRIPLET:STRING="x86-windows-static" -DCMAKE_TOOLCHAIN_FILE:STRING="<vcpkg 설치 경로>\scripts\buildsystems\vcpkg.cmake"
```

##### x86 빌드 및 설치
```cmd
nmake
nmake install
```

---

### 리눅스 (Linux)

#### 사전 요구사항
- 컴파일 도구 (우분투 예시: `sudo apt install build-essential`)
- CMake 3.6 이상 (우분투 예시: `sudo apt install cmake`)
- protobuf 3.1 이상 및 protoc 컴파일러 (우분투 예시: `sudo apt install libprotobuf-dev protobuf-compiler`)

#### 생성 및 빌드
```bash
cd "<빌드 폴더>"
cmake "<저장소 소스 경로>"
make
make install
```

---

### 추가 CMake 관련 옵션

#### 타겟 빌드 시스템 변경 (Generator)
기본 생성기 이외에 Ninja 등을 사용하려면 `-G "<생성기 이름>"` 옵션을 추가합니다.
```bash
cmake .. -G "Ninja" -DVCPKG_TARGET_TRIPLET:STRING="x64-windows-static" -DCMAKE_TOOLCHAIN_FILE:STRING="..\vcpkg\scripts\buildsystems\vcpkg.cmake"
```

#### 빌드 타입 변경
빌드 구성을 설정하려면 `-DCMAKE_BUILD_TYPE:STRING="<빌드 타입>"` 옵션을 추가합니다.
```bash
cmake .. -DVCPKG_TARGET_TRIPLET:STRING="x64-windows-static" -DCMAKE_TOOLCHAIN_FILE:STRING="..\vcpkg\scripts\buildsystems\vcpkg.cmake" -DCMAKE_BUILD_TYPE:STRING="RelWithDebInfo"
```

#### 실험적 빌드 활성화
실험적 에뮬레이터 빌드를 진행하려면 `-DEMU_EXPERIMENTAL_BUILD:BOOL=ON` 옵션을 추가합니다.
```bash
cmake .. -DVCPKG_TARGET_TRIPLET:STRING="x64-windows-static" -DCMAKE_TOOLCHAIN_FILE:STRING="..\vcpkg\scripts\buildsystems\vcpkg.cmake" -DEMU_EXPERIMENTAL_BUILD:BOOL=ON
```

#### Ninja 빌드 시스템 사용
Ninja 생성기로 만들어진 설정을 빌드하려면 다음을 입력합니다:
```bash
cd "<빌드 폴더>"
ninja
```

#### 설치 디렉터리 변경
출력 및 패키징 설치 경로를 임의로 설정하려면 `-DCMAKE_INSTALL_PREFIX:STRING="<설정 경로>"` 옵션을 추가합니다.
```bash
cmake .. -DCMAKE_INSTALL_PREFIX:STRING="./install/" -DVCPKG_TARGET_TRIPLET:STRING="x64-windows-static" -DCMAKE_TOOLCHAIN_FILE:STRING="..\vcpkg\scripts\buildsystems\vcpkg.cmake" -DCMAKE_BUILD_TYPE:STRING="RelWithDebInfo"
```
명령줄 생성이 아닌 빌드 도구 자체에서 덮어쓰고 싶다면 다음 명령을 사용합니다:
- 윈도우: `nmake install prefix="<설정 경로>"`
- 리눅스: `make DESTDIR="<설정 경로>" install`

---

## 디자인 선택 / 자주 묻는 질문 (FAQ)

##### 왜 다른 스팀 에뮬레이터처럼 ini 파일이 없나요?
기존 스팀 에뮬레이터들이 모든 설정을 게임별로 하나의 ini 파일에 욱여넣는 방식을 저는 그다지 좋아하지 않습니다. 게임별로 다르게 설정해야 하는 항목은 오직 AppID, DLC, 모드 정보, 인터페이스 버전 등 해당 게임에 종속된 스펙뿐이어야 합니다.

대신 플레이어의 닉네임(Name) 같은 개인 설정은 시스템 전체의 공통 경로에 저장되어야 합니다. 친구들과 로컬 랜(LAN)으로 멀티를 하기 위해 매번 복사해 주는 모든 게임 폴더 내 ini 마다 일일이 이름을 변경해 줘야 하는 것은 지독하게 귀찮은 일입니다.

이 에뮬레이터는 한 번 설정해 두고 게임을 다른 사람에게 복사해도, 복사받은 사람이 어떠한 세팅도 바꿀 필요가 없도록 개발되었습니다.

설정 항목마다 개별적인 파일로 분리되어 있는 점이 난잡해 보일 수 있으나, 컴퓨터 파일 시스템 자체가 하나의 훌륭한 계층적 데이터베이스 역할을 하기 때문에 이것이 코드 관리와 수동 설정 및 스크립팅에 있어 훨씬 직관적이고 다루기 쉽습니다.

##### 윈도우 버전과 리눅스 버전 사이에 차이가 있나요?
일반적인 기능과 동작 방식에 있어서는 윈도우와 리눅스 버전의 차이가 없습니다. 다만 윈도우 버전은 윈도우 OS의 특수성에 맞춤화된 일부 실험적 기능(예: 오버레이 훅 등)이 추가된 실험적 빌드를 추가로 지원합니다.

##### 실험적(experimental) 버전은 무엇인가요?
실험적 버전에서 추가로 구현하고 시도하는 부분에 대해서는 [실험적 리드미](Readme_experimental.txt)를 참조해 주세요.

##### 이것은 불법인가요?
이 프로그램은 Wine이나 일반적인 콘솔 에뮬레이터들과 동일한 법적 위치에 있습니다. 이 에뮬레이터가 수행하는 일은 게임에서 단순한 스팀 API에 대한 의존성(스팀 접속 여부 등)을 격리하고 모의 동작하게 만드는 것뿐입니다.

##### 스팀 DRM을 우회하나요?
이 에뮬레이터는 실질적인 암호화나 보안 DRM을 해제하지 않습니다. 만약 게임에 스팀 API 개변을 감지하는 무결성 보호 처리가 걸려있거나 별도의 상용 DRM(예: Denuvo 등)이 적용되어 있다면, 에뮬레이터를 적용하기 전에 먼저 크랙 가공(Steamless 등을 활용한 스팀스텁 DRM 언팩 등)을 선행해야 합니다. 스팀 자체는 API를 제공할 뿐 그 자체로 우회 불가능한 철옹성 DRM은 아닙니다. Valve가 제공하는 별도의 래퍼 DRM인 SteamStub 등은 이 에뮬레이터가 스스로 뚫어주지 않으므로 사전에 별도 처리가 필요합니다.

##### Will you support CS:GO or Dota 2?
아니요. 이 게임들은 일반적인 게임들은 거의 쓰지 않는 게임 코디네이터(Game Coordinator) 등의 스팀 백엔드 API를 과도하게 사용하고 밸브가 수시로 프로토콜을 변경하므로 개인적으로 지원할 의사가 없습니다.

다만 다른 누군가가 시간을 들여 작동하도록 개발하고 기여를 해주신다면 기꺼이 합칠 의향은 있습니다.
