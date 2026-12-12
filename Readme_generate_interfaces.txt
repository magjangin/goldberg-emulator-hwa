사용하고 계신 원본 steam_api.dll 또는 steam_api64.dll (리눅스는 libsteam_api.so) 파일을 generate_interfaces_file.exe (또는 64비트용 generate_interfaces_file64.exe) 위로 드래그 앤 드롭하시면 현재 폴더에 중복이 제거된 steam_interfaces.txt 파일이 자동으로 생성됩니다.

만약 드래그 앤 드롭이 작동하지 않는다면, 원본 steam_api(64).dll 파일을 도구와 같은 폴더로 복사한 뒤 명령 프롬프트(cmd) 또는 PowerShell에서 직접 실행해 주세요:
- C++ 실행 파일 사용 (권장):
  generate_interfaces_file64.exe steam_api64.dll
- PowerShell 스크립트 사용 (Windows):
  powershell -ExecutionPolicy Bypass -File .\find_interfaces.ps1 steam_api64.dll
- Bash 스크립트 사용 (Linux):
  sh ./find_interfaces.sh libsteam_api.so > steam_interfaces.txt

참고: 2016년 5월 이후 빌드된 대부분의 최신 게임(Steamworks SDK 1.37 이상 및 SDK 1.59~1.61+ Flat/Timeline 포함)은 steam_interfaces.txt 없이도 자동 인식되며, 구버전 SDK 게임에서 인터페이스 초기화가 실패할 때만 생성된 steam_interfaces.txt를 에뮬레이터 DLL 옆(또는 steam_settings 폴더 안)에 배치하시면 됩니다.
