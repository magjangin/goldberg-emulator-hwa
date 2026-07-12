# Goldberg Emulator (Preservation Edition)

이 프로젝트는 스팀(Steam) 게임의 영구 오프라인 소장 및 장기 보존(Preservation & Archive)을 목적으로 빌드 환경을 정돈하고 소스를 정비한 **보존용 골드버그 에뮬레이터**입니다.

스팀 서비스 종료나 판매 중단(Abandonware) 등의 리스크에 대비하여, 외부 스팀 클라이언트나 인터넷 연결 없이도 오프라인 및 LAN 환경에서 게임을 안정적으로 무기한 구동할 수 있도록 돕습니다.

---

## 🌟 핵심 특징 (Key Features)

* **보존 최적화 (Preservation Focus)**: 릴리즈 패키지 내부의 개발 블로그, 웹사이트 템플릿 등 실제 컴파일 및 에뮬레이터 동작과 관련 없는 부산물을 모두 제거하여 소스 용량을 경량화했습니다.
* **최신 개발 툴체인 호환**: **Visual Studio Community 2026** (MSVC v145 / Compiler 19.51) 환경에서 즉시 컴파일이 가능하도록 환경 스크립트를 보강했습니다.
* **현대적인 CMake 빌드 전환**: Abseil 및 최신 Protobuf 정적 의존성으로 인한 명령행 길이 초과 오류(8191자 제한)를 예방하기 위해, 내부 `CMake` 빌드 파이프라인으로 전환하고 **C++17** 컴파일 사양을 적용했습니다.

---

## 🛠️ 빌드 방법 (How to Build)

본 프로젝트는 `vcpkg`를 통해 빌드된 `protobuf:x86-windows-static` 및 `protobuf:x64-windows-static` 라이브러리를 종속성으로 사용합니다.

### 1. 32비트 (x86) 버전 빌드
PowerShell 터미널에서 다음 명령어를 실행합니다.
```powershell
# 빌드 구성
& "vcpkg_경로\cmake.exe" -B build_x86 -A Win32 -DCMAKE_TOOLCHAIN_FILE="vcpkg_경로\scripts\buildsystems\vcpkg.cmake" -DVCPKG_TARGET_TRIPLET=x86-windows-static -DCMAKE_BUILD_TYPE=Release

# 컴파일 실행
& "vcpkg_경로\cmake.exe" --build build_x86 --config Release
```

### 2. 64비트 (x64) 버전 빌드
```powershell
# 빌드 구성
& "vcpkg_경로\cmake.exe" -B build_x64 -A x64 -DCMAKE_TOOLCHAIN_FILE="vcpkg_경로\scripts\buildsystems\vcpkg.cmake" -DVCPKG_TARGET_TRIPLET=x64-windows-static -DCMAKE_BUILD_TYPE=Release

# 컴파일 실행
& "vcpkg_경로\cmake.exe" --build build_x64 --config Release
```

빌드가 성공하면 각각 `build_x86/Release/` 및 `build_x64/Release/` 폴더 내부에 `steam_api.dll` 및 `steam_api64.dll` 등이 생성됩니다.

---

## ⚖️ 라이선스 (License)

본 프로젝트는 원작자 Mr_Goldberg의 릴리즈 가이드라인에 따라 **GNU Lesser General Public License v3.0 (LGPL-3.0)**을 따릅니다.
