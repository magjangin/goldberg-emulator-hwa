# 핵심 수정 파일 및 파이프라인 (Modified Files & Pipeline)

모듈별 패치 내역과 주요 변경 파이프라인 상세 목록이다.

## 1. 코어 DLL · 초기화 · Flat Accessor · CallResults
- **대상 파일:** `dll/base.h`, `dll/base.cpp`, `dll/dll.cpp`, `dll/flat.cpp`, `dll/steam_timeline.h`
- **주요 변경:**
  - `ISteamTimeline`(`V001`~`V004` 가상 테이블 및 Flat 내보내기) 구현 및 `V005`·전체 `SteamAPI_ISteamTimeline_*` 심볼 지원
  - `SteamCallResults` $O(1)$ `api_call_index` 해시 조회, 브로드캐스트(`!keep_for_api_result`) 및 소비 완료 항목(`consumed`) `std::remove_if` $O(N)$ 컴팩션 즉시 정리, `sprintf`→`snprintf` 안전화
  - `get_full_lib_path` 32768자 긴 경로 동적 버퍼 확장
  - `DllMain` 이중 역슬래시 수정 및 `GetModuleHandleW` 전환
  - `SteamAPI_RegisterCallback` 널 역참조 크래시 방어
  - `ManualDispatch` 초기화 락·종료 시 큐 초기화
  - `steam_interfaces.txt` UTF-8 BOM·인라인 `#` 주석 제거 및 전 최신 인터페이스 버전 로딩
  - `server_steam_pipe` 폴백 라우팅 및 전 `GetISteam*` `pchVersion` NULL 방어
  - `SteamAPI_SteamTV_v001` 내보내기 복구 및 `SteamAPI_InitEx`/`SteamAPI_InitFlat`/`SteamInternal_GameServer_Init_V2`/Flat Accessor 35종 추가

## 2. 로컬 스토리지 · 설정 파서 · 리눅스 래퍼
- **대상 파일:** `dll/local_storage.h`, `dll/local_storage.cpp`, `dll/settings.h`, `dll/settings.cpp`, `dll/settings_parser.cpp`, `dll/wrap.cpp`
- **주요 변경:**
  - `DLCs`/`mods` $O(1)$ 해시 인덱스(`dlc_index_by_appid`, `mod_index_by_id`) 조회 및 `unlock_all_dlc.txt` 지원
  - `iterate_file` 폴더 캐시(`cached_files_by_folder`)로 $O(N^2)$ 스캔 병목 제거
  - 전 `.txt` 설정 파서 공백 트림·`#` 주석·빈 줄·CRLF 정규화(`clean_config_line`/`trim_ascii_whitespace`), `steam_settings` 파일명 대소문자 무시
  - `consume_bom` 3바이트 미만 `clear()` 수정 및 단일값 파일(`steam_appid.txt`, `force_steamid.txt`, `force_listen_port.txt`, `build_id.txt`, `local_save.txt`) UTF-8 BOM 제거·주석/공백 정규화·`local_save.txt` `steam_settings/` 폴백 탐색
  - `sanitize_file_name` 선행 구분자·후행 `..` 경로 이탈 방어
  - 리눅스 `wrap.cpp` `HOME` 미설정 널 크래시 방어 및 `__wrap_unlink`/`__wrap_mkfifo` 소문자 변환 경로 적용

## 3. 클라이언트 · 게임서버 · 앱 · 스크린샷 · HTTP · 음악 등
- **대상 파일:** `dll/steam_gameserver.h`, `dll/steam_gameserver.cpp`, `dll/steam_utils.h`, `dll/steam_remote_storage.h`, `dll/steam_http.cpp`, `dll/steam_client.cpp`, `dll/steam_apps.cpp`, `dll/steam_screenshots.cpp`, `dll/steam_music.cpp`, `dll/steam_HTMLsurface.h`, `dll/steam_game_coordinator.h`
- **주요 변경:**
  - 동초 스크린샷 덮어쓰기 방지(핸들 접미사) 및 `ScreenshotReady_t` 콜백 발행
  - `GetImageRGBA` 음수·복사 크기 수정
  - `Steam_HTTP`/`Steam_Remote_Storage`/`Steam_Screenshots`/`Steam_Music`/`Steam_Game_Coordinator`/`Steam_Apps` `global_mutex` 및 입력 검증 보강
  - `Steam_Apps::GetLaunchCommandLine` / `GetLaunchQueryParam` 실제 실행 인자 전달 (`GetCommandLineA()`)
  - `~Steam_Client()` 스레드 안전 종료·`settings`/`local_storage` 누수 수정 및 `kill_background_thread` 리셋
  - `ISteamTV`/`ISteamTimeline` 접두사 매칭

## 4. 네트워킹 버퍼 및 소켓 안정화
- **대상 파일:** `dll/network.h`, `dll/network.cpp`
- **주요 변경:**
  - TCP 송수신 오프셋 커서(`recv_offset`, `send_offset`) 지연 압축으로 패킷당 `memmove` 제거
  - `udp_send_buffer` 재사용으로 힙 할당 제거
  - `create_announce` 빈 `conn.ids` 역참조 OOB 수정
  - `get_broadcast_info` 및 `resolve_ip`(`freeaddrinfo`) 메모리 누수 수정
  - `recv_tcp` 32MB 상한·EOF 처리
  - `sendToIPPort` 빈 `ids` 방어

## 5. 유저 · 도전과제 · 리더보드 · UGC · 인벤토리 · 앱티켓
- **대상 파일:** `dll/appticket.h`, `dll/steam_user.h`, `dll/steam_user_stats.h`, `dll/steam_ugc.h`, `dll/steam_inventory.h`
- **주요 변경:**
  - 도전과제·리더보드 $O(1)$ 해시 인덱스(`achievement_index_by_name`, `leaderboard_index_by_name`) 조회 및 `tolower` UB 제거, `Settings::getStats()`/`getLeaderboards()` `const` 참조 반환
  - `GetUserStat`·`DownloadLeaderboardEntriesForUsers`·`GetDownloadedLeaderboardEntry`(`m_cDetails` 설정)·`UploadLeaderboardScore` 널/경계 방어
  - `ResetAllStats` 캐시 초기화·디스크 영구 저장
  - `Steam_UGC::set_details` 타이틀 버퍼 오버플로우 수정
  - `GetItemDefinitionProperty` 0크기 언더플로우 수정

## 6. 네트워킹 API · 매치메이킹 · 친구 · 컨트롤러
- **대상 파일:** `dll/steam_networking.h`, `dll/steam_networking_sockets.h`, `dll/steam_networking_messages.h`, `dll/steam_networking_utils.h`, `dll/steam_matchmaking.h`, `dll/steam_matchmaking_servers.cpp`, `dll/steam_friends.h`, `dll/steam_controller.h`
- **주요 변경:**
  - `TriggerHapticPulse(uint32, ...)` 무한 재귀 크래시 수정 및 `GetDigitalActionOrigins`/`GetAnalogActionOrigins` 널 방어
  - `GetFriendByIndex` 음수 인덱스 OOB 및 `SetRichPresence`·`GetFriendRichPresence`·`InviteUserToGame` 널 방어
  - `AddRequestLobbyList*Filter` 널 방어 및 `DeleteLobbyData` 대소문자 무시 삭제
  - `ReadP2PPacket`/`SendP2PPacket`/`RetrieveData*`/`CreateListenSocketIP`/`ConnectByIPAddress`/`ConnectP2P`/`GetHostedDedicatedServerAddress`/`ReceiveMessagesOnChannel` 널·0바이트 방어
  - 64비트 포인터 캐스트(`uintptr_t`) 정리

## 7. 오버레이 실험적 빌드 및 게임패드
- **대상 파일:** `overlay_experimental/steam_overlay.h`, `overlay_experimental/Renderer_Detector.cpp`, `overlay_experimental/windows/Windows_Hook.cpp`, `controller/gamepad.c`
- **주요 변경:**
  - `#else` 스텁 반환값 추가
  - `Direct3DCreate9(Ex)` 널·누수 및 `infinite_timeout` 수정
  - `Windows_Hook` `*entry.func_ptr` 널 검사 오타 및 RawInput 안전 처리

## 8. 독립 바이너리 · 인터페이스 생성기 · ColdClientLoader
- **대상 파일:** `steamclient.cpp`, `steamnetworkingsockets.cpp`, `lobby_connect.cpp`, `generate_interfaces_file.cpp`, `steamclient_loader/ColdClientLoader.cpp`
- **주요 변경:**
  - `GetModuleHandleA` 우선 확인
  - `steamnetworkingsockets` 널/누수 방어
  - `lobby_connect` EOF/널/`exe` 확장자 수정
  - `generate_interfaces_file` 전체 최신 인터페이스 지원
  - `ColdClientLoader` `hProcess` 대기 전환·경로 길이 검증·`pid`/`ActiveUser` 포함 레지스트리 원상 복원

## 9. 스크립트 · CMake · 빌드 오케스트레이션 · Gitignore
- **대상 파일:** `scripts/generate_emu_config.py`, `scripts/find_interfaces.ps1`, `scripts/find_interfaces.sh`, `scripts/controller_config_generator/parse_controller_vdf.py`, `scripts/stats_schema_achievement_gen/achievements_gen.py`, `CMakeLists.txt`, `build_all_cmake.ps1`, `.gitignore`
- **주요 변경:**
  - 전 Python 스크립트 UTF-8 인코딩 명시 및 `KeyError`/JSON 예외 방어
  - `find_interfaces.ps1`/`find_interfaces.sh`/`generate_interfaces_file.cpp` 3종 추출기 완전 동기화
  - CMake 3.15+/CMP0091/CMP0177 및 `CONFIGURE_DEPENDS`
  - `build_all_cmake.ps1` 동적 탐지·VS 업데이트 스테일 캐시 자동 복구·도구 패키징·4종 DLL 핵심 Export 자동 검증·SHA256 출력·`-CleanBuildDirsAfter` 지원
  - `.gitignore` 민감/임시 폴더 추가
