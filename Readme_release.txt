====골드버그 스팀 에뮬레이터 (Goldberg Steam Emulator)====

스팀 없이 LAN 멀티플레이를 지원하는 에뮬레이터입니다.

사용법: 게임 폴더 내 기존 steam_api.dll 또는 steam_api64.dll (리눅스는 libsteam_api.so)을 이 에뮬레이터 파일로 교체합니다. (리눅스의 경우 알맞은 빌드를 사용해 주세요.)
에뮬레이터 옆에 게임의 AppID가 적힌 steam_appid.txt 파일을 생성해 배치합니다. (이미 존재한다면 그대로 둡니다.)

만약 게임에 적용된 기존 오리지널 스팀 API 파일이 2016년 5월 이전 버전이고(파일 속성 -> 디지털 서명 -> 타임스탬프에서 확인 가능) 에뮬레이터를 적용했을 때 게임이 정상 작동하지 않는다면, 에뮬레이터 바로 옆에 steam_interfaces.txt 파일을 추가해야 할 수 있습니다. 
이 파일은 에뮬레이터가 사용할 각 스팀 인터페이스의 버전을 설정합니다. (레지던트 이블 5용 예시 파일이 제공되어 있으며, UTF-8 BOM, 빈 줄, 인라인 `#` 주석은 자동으로 무시됩니다. 최신 Steamworks SDK 1.59~1.61+의 `SteamAPI_InitFlat` 및 `STEAMTIMELINE_INTERFACE_V001`~`V004`도 기본 내장되어 있습니다.)
- 윈도우 사용자의 경우: tools 폴더에 있는 `generate_interfaces_file.exe`(또는 `generate_interfaces_file64.exe`, `find_interfaces.ps1`) 도구를 사용해 `steam_interfaces.txt`를 자동 생성할 수 있습니다.
- 리눅스 사용자의 경우: `tools/find_interfaces.sh` 또는 소스 저장소의 `scripts/find_interfaces.sh` 스크립트를 사용하여 생성할 수 있습니다.
- 또는 헥스 에디터로 오리지널 DLL 파일을 열어 "SteamUser0" 과 같은 문자열을 직접 찾아서 버전을 적거나, 해당 게임에서 작동하는 타 크랙의 설정 파일을 참조하여 직접 작성할 수도 있습니다.

게임에 스팀웍스(Steamworks) 이외의 다른 외부 DRM이 걸려 있는 경우, 에뮬레이터를 사용하기 전에 먼저 해당 DRM을 해제(크랙)해야 합니다.

기본 세이브 저장 경로:
윈도우: C:\Users\<사용자 이름>\AppData\Roaming\Goldberg SteamEmu Saves\
리눅스: $XDG_DATA_HOME/Goldberg SteamEmu Saves/ 또는 미정의 시 $HOME/.local/share/Goldberg SteamEmu Saves/

에뮬레이터를 최소 한 번 이상 구동하면 세이브 폴더 하위의 settings 폴더 내에 다음 파일들이 자동으로 생성됩니다:
* account_name.txt (이 파일을 편집하여 자신의 게임 닉네임을 변경할 수 있습니다.)
* listen_port.txt (에뮬레이터가 네트워크 통신에 사용할 UDP/TCP 포트를 설정합니다. 동일 로컬망 유저끼리는 같은 포트를 사용해야 탐색되므로 기본값 유지를 권장합니다.)
* user_steam_id.txt (자신의 스팀 ID가 설정되어 있습니다. 올바른 형식의 SteamID로 변경이 가능합니다. 특정 게임의 세이브가 특정 스팀 ID에 종속되어 있어 게임별로 다르게 가짜 스팀 ID를 사용해야 하는 경우 하단을 참조하세요.)
* language.txt (에뮬레이터가 게임에 보고할 언어를 설정합니다. 기본값은 english입니다. 스팀 공식 언어 문자열명을 사용해야 오류가 발생하지 않습니다. 사용 가능한 언어 목록은 본 설명서 끝부분을 참조하세요.)

위 설정들은 글로벌(전역)로 적용되므로 게임마다 매번 바꿀 필요가 없습니다. 각 게임 고유의 데이터(통계, 원격 세이브 등)는 게임의 AppID 이름으로 생성된 개별 하위 폴더에 저장됩니다.
게임별로 고유한 Steam ID를 사용하고 싶다면, 게임 전용 세이브 경로 내에 settings 폴더를 생성하고 user_steam_id.txt 파일을 넣어주면 됩니다:
경로 예시: C:\Users\<사용자 이름>\AppData\Roaming\Goldberg SteamEmu Saves\<appid>\settings\user_steam_id.txt

글로벌 세이브 설정을 따르지 않고 강제적인 설정을 적용하려면, 에뮬레이터 dll이 위치한 폴더의 `steam_settings` 폴더 안에 force_account_name.txt, force_language.txt, force_listen_port.txt, force_steamid.txt 파일을 만들어 넣어주시면 됩니다.
자세한 내용은 steam_settings.EXAMPLE 폴더 예제를 참고하세요.

세이브 데이터를 내 문서나 전역 경로가 아닌 게임 실행 폴더 내에 생성하고 싶은 경우, steam_api(64).dll (또는 libsteam_api.so) 바로 옆에 local_save.txt 파일을 생성해 줍니다.
이 파일 안에는 세이브 폴더로 지정할 폴더 이름만 작성해 주시면 됩니다. 이를 통해 특정 게임 실행 폴더 내에 고유한 닉네임이나 스팀 ID 세팅을 독립적으로 구성하기 수월해집니다.
(단, 세이브 폴더는 게임 실행 경로가 아닌 에뮬레이터 dll 파일 위치 기준으로 생성된다는 점에 주의하십시오.)

DLC:
기본적으로 에뮬레이터는 모든 DLC를 잠금 해제(게임이 BIsDlcInstalled 함수를 호출할 때 true 반환)하려고 시도합니다. 만약 게임이 다른 방식으로 DLC 여부를 쿼리하여 잠금이 해제되지 않는다면 에뮬레이터에 수동으로 DLC 목록을 입력해 주어야 합니다.
이를 위해 에뮬레이터 dll 파일 바로 옆에 steam_settings 폴더를 생성합니다.
그 안에 DLC.txt 파일을 작성해 넣습니다. (경로: steam_settings\DLC.txt)
DLC.txt 파일이 생성되어 있는 경우, 에뮬레이터는 오직 해당 파일 내에 기재된 DLC만 잠금 해제합니다. (파일이 비어있다면 모든 DLC가 잠깁니다.)
작성 포맷: appid=DLC 이름 (한 줄에 하나씩 작성, `#`으로 시작하는 주석 줄과 빈 줄은 자동 무시되며 `=` 좌우 공백도 자동 정리됩니다.)
만약 DLC.txt 파일로 게임에 DLC 목록을 제공하면서도 모든 DLC를 강제로 잠금 해제하고 싶다면, steam_settings\unlock_all_dlc.txt 파일을 생성해 주시면 됩니다. (파일이 비어 있거나 1/true 등을 적으면 전체 DLC 강제 해제, 0/false/disable을 적으면 전체 해제를 비활성화하고 DLC.txt 목록만 적용합니다. 모든 텍스트 설정 파일은 UTF-8 BOM, 빈 줄, `#` 주석을 자동으로 무시합니다.)
예시 형식은 steam_settings.EXAMPLE 폴더를 참고해 주세요.

언어 지원 (Languages):
게임이 지원하는 언어 목록을 적어 둔 steam_settings\supported_languages.txt 파일을 구성할 수 있습니다. 에뮬레이터에 전역 설정된 언어가 이 목록에 지원되지 않는 언어일 경우, 자동으로 이 목록의 첫 번째 언어로 대체되어 적용됩니다.
또한 GetAvailableGameLanguages() 반환값을 직접 지정하려면 steam_settings\settings\available_languages.txt 파일(한 줄에 언어 하나)을 작성할 수 있습니다.
예시 형식은 steam_settings.EXAMPLE 폴더를 참고해 주세요.

디포 (Depots):
드물지만 어떤 게임들은 설치된 디포(Depot) ID를 조회해 DLC 여부를 판정하기도 합니다. 이 경우 steam_settings\depots.txt 파일을 만들어 인식시킬 수 있습니다.
예시 형식은 steam_settings.EXAMPLE 폴더를 참고해 주세요.

가입 그룹 (Subscribed Groups):
페이데이 2(Payday 2)와 같은 게임들은 사용자가 특정 스팀 그룹에 가입되어 있는지 확인하고 인게임 요소를 해금합니다. 이 경우 steam_settings\subscribed_groups.txt 파일을 사용해 설정할 수 있습니다.
예시는 steam_settings.EXAMPLE\subscribed_groups.EXAMPLE.txt 파일을 참고해 주세요.

앱 경로 (App paths):
극히 일부 게임은 에뮬레이터가 특정 AppID가 설치된 물리적인 절대/상대 경로를 제공해 주어야 정상 동작할 때가 있습니다. (예: 추가 DLC 설치 위치 탐색 등) 이는 Steam_Apps::GetAppInstallDir 함수가 호출될 때 값을 반환합니다.
자세한 정보는 steam_settings.EXAMPLE\app_paths.EXAMPLE.txt 파일을 참고하세요.
이 파일의 위치: steam_settings\app_paths.txt (경로는 steam_api.dll이 위치한 경로 기준의 상대 경로로 계산됩니다.)

모드 (Mods):
모드 데이터는 steam_settings\mods\ 폴더 안에 위치시킵니다. steam_settings 폴더는 에뮬레이터 dll 바로 옆에 있어야 합니다.
각 모드 폴더의 이름은 해당 모드의 스팀 창작마당 파일 ID(숫자)로 설정되어야 합니다.
예시 형식은 steam_settings.EXAMPLE 폴더를 참고해 주세요.

스팀 AppID 설정:
steam_appid.txt 파일을 배치하기 가장 좋은 위치는 에뮬레이터가 가장 먼저 탐색하는 `steam_settings` 폴더 안입니다.
만약 `steam_settings` 폴더 안에 없다면 게임이 실행되는 런타임 경로를 확인하며, 그곳에도 없다면 에뮬레이터 dll 바로 옆을 찾아보게 됩니다.
또한 시스템 환경 변수인 `SteamAppId` 또는 `SteamGameId`를 통해서도 AppID 지정이 가능합니다.

오프라인 모드 (Offline mode):
외부 스팀 서버 접속을 지속적으로 요구하는 특정 게임들의 경우, 스팀이 오프라인 모드로 설정되어 작동할 때만 정상 구동되는 경우가 있습니다. 이 경우 steam_settings 폴더 내부에 offline.txt 파일을 만들어 줍니다.

네트워크 비활성화 (Disable networking):
어떤 이유로든 에뮬레이터의 모든 로컬 네트워크 멀티플레이 통신 기능을 차단하고 싱글용으로만 쓰고 싶다면 steam_settings 폴더 내부에 disable_networking.txt 파일을 만들어 줍니다. 이 경우 백엔드에서 통신용 서버를 구동하거나 멀티 로비를 생성하는 로직이 작동하지 않게 됩니다.

커스텀 브로드캐스트 IP (Custom Broadcast ips):
에뮬레이터가 멀티플레이어 유저 탐색을 위해 패킷을 전송할 커스텀 IP(또는 도메인)를 직접 지정하고 싶다면, Goldberg SteamEmu Saves\settings\custom_broadcasts.txt 파일 내부에 한 줄당 하나씩 IP/도메인을 작성해 줍니다.
특정 게임에만 고유하게 커스텀 IP를 쓰려면 steam_settings\custom_broadcasts.txt 경로에 넣어주시면 됩니다.
예시: steam_settings.EXAMPLE\custom_broadcasts.EXAMPLE.txt

도전과제 및 인벤토리 아이템 (Achievements, Items or Inventory):
에뮬레이터 dll 옆 steam_settings 폴더 내에 items.json 및 achievements.json 파일을 생성해 줍니다. 이 파일들은 인게임에서 본인이 소유하고 싶은 아이템이나 달성할 도전과제를 정의합니다.
킬링 플로어 2(Killing Floor 2)에서 작동하는 설정 예시가 steam_settings.EXAMPLE 폴더에 포함되어 있습니다.
items.json 파일의 문법은 매우 중요하며 구동 전에 문법 오류가 없는지 json validator 도구 등을 통해 검증하는 것이 좋습니다. 세부 데이터 양식은 https://steamdb.info/ 등의 사이트를 활용해 속성을 가져올 수 있습니다.
페이데이 2 같은 게임은 item_id가 50000 이하인 경우 충돌이 발생할 수 있으므로 주의해야 합니다.
items.json은 게임 내 전체 아이템 목록 정의를 의미하고, default_items.json은 사용자가 처음 인벤토리에 지급받길 원하는 수량 설정입니다. 기본적으로는 비어있습니다.

소스 저장소의 `scripts\stats_schema_achievement_gen\achievements_gen.py` 파이썬 스크립트를 사용하여, 스팀의 실제 경로인 `appcache\stats\UserGameStatsSchema_{appid}.bin` 파일을 스키마로 가공해 도전과제 구성을 자동 추출할 수 있습니다.

리더보드 (Leaderboards):
기본적으로 에뮬레이터는 게임이 조회하는 모든 리더보드(FindLeaderboard() 호출)가 실재한다고 가정하고 가장 범용적인 형태(정렬 방식: 내림차순, 표시 유형: 숫자형)로 동적 생성합니다.
일부 게임에서는 이 기본 리더보드 처리가 충돌을 일으킬 수 있으며, 이 경우 어떤 리더보드가 보이게 할지 수동 제어가 필요합니다.
이를 위해 steam_settings 폴더 안에 leaderboards.txt 파일을 생성해 줄 수 있습니다.
이 파일을 빈 파일로 두면, 게임이 조회하는 모든 리더보드가 실재하지 않는 것처럼 에뮬레이터가 응답하게 됩니다.
작성 규칙: 리더보드명=정렬방식=표시유형
- 정렬 방식: 0 = 없음(none), 1 = 오름차순(ascending), 2 = 내림차순(descending)
- 표시 유형: 0 = 없음(none), 1 = 수치형(numeric), 2 = 초 시간단위(time seconds), 3 = 밀리초 단위(milliseconds)
예시가 steam_settings.EXAMPLE 폴더에 동봉되어 있습니다.

인게임 통계 (Stats):
에뮬레이터는 기본적으로 게임이 한 번이라도 값을 기록하기 전까지는 통계 항목이 존재하지 않는다고 간주합니다. 대다수 게임에서는 문제가 없으나, 일부 게임은 처음 통계를 조회할 때 무조건 초기화된 디폴트 값이 읽히길 기대합니다.
이 경우 steam_settings/stats.txt 파일을 만들어 각 통계의 자료형과 디폴트 값을 인식시켜 줍니다.
작성 규칙: STAT_NAME=자료형=디폴트값
- 자료형 종류: int, float, avgrate
- 디폴트값: 통계에 지정할 수치 형태의 기본값
`scripts\stats_schema_achievement_gen\achievements_gen.py` 스크립트를 사용하면 스팀의 stats bin 파일에서 통계 초기 설정을 자동 추출할 수도 있습니다.

빌드 ID 및 베타 브랜치 (Build id / Beta name):
게임이 식별용 빌드 ID를 올바르게 보지 못할 경우, 직접 지정할 수 있도록 steam_settings\build_id.txt 파일을 작성해 넣습니다.
현재 베타 브랜치 이름(GetCurrentBetaName, 기본값 `public`)을 지정하려면 steam_settings\settings\beta_name.txt 파일을 작성해 넣습니다.
예시가 steam_settings.EXAMPLE 폴더에 동봉되어 있습니다.

SteamHTTP 통신 모의:
steam_settings\http 폴더를 생성합니다. 폴더 내부에 게임이 http API를 통해 조회를 시도할 도메인 주소명과 실제 하위 주소의 경로를 폴더 트리 형태로 구성하고 결과로 반환할 결과 파일을 배치해 둡니다.
예: https://en.wikipedia.org/wiki/Main_Page 주소를 호출하도록 하려면
경로: steam_settings\http\en.wikipedia.org\wiki\Main_Page
Main_Page 파일 내부에는 해당 주소를 호출했을 때 반환될 원본 데이터를 넣어둡니다.
페이데이 2용으로 작성된 예시가 steam_settings.EXAMPLE 폴더에 포함되어 있습니다.

CPY steam_api(64).dll 크랙 호환 기능: experimental 폴더 빌드를 참조해 주세요.

주의 사항:
* 정상적인 멀티플레이 작동을 위해 모두 동일한 로컬 네트워크(LAN) 상에 연결되어 있어야 합니다.
* 중요: 동일한 컴퓨터에서 본 에뮬레이터를 사용하여 동일한 AppID의 게임을 두 개 이상 동시에 실행하지 마십시오. 네트워크 충돌을 유발할 수 있습니다. (전용 데디케이트 서버 구동은 예외적으로 괜찮습니다.)

게임 오버레이 (Overlay) (참고: 현재 오버레이 기능은 윈도우 실험적 빌드에서만 활성화됩니다):
steam_settings 폴더 내부에 disable_overlay.txt 파일을 생성해 넣으면 오버레이를 강제 비활성화할 수 있습니다. 이 오버레이는 주로 인게임에서 친구들의 멀티플레이어 참여를 돕기 위해 스팀 오버레이 창이 필수적으로 구현된 게임들을 위해 설계되었습니다.
게임 중 SHIFT-TAB 키를 누르면 오버레이 창이 열립니다.

스팀 컨트롤러 / 스팀인풋 (Controller/SteamInput) (참고: 현재 이 기능은 윈도우 실험적 빌드 및 리눅스 빌드에서만 활성화됩니다):
컨트롤러 지원은 기본적으로 XInput 컨트롤러로 제한됩니다. XInput 컨트롤러가 아닌 일반 다이렉트인풋 컨트롤러 등을 사용하는 경우, 인터넷에 배포된 수많은 에뮬레이션 도구(예: x360ce 등)를 병용하여 XInput 장치로 변환해 주십시오.
스팀은 컨트롤러 할당을 위해 '액션 세트(action set)'라는 개념을 사용합니다. 액션 세트는 액션 이름들의 그룹이며, 버튼/트리거/조이스틱 등 물리 기기에 매핑됩니다.
에뮬레이터는 각 액션 세트에 대해 어떤 실제 버튼이 액션 명칭에 연결되는지 알아야 합니다. 게임이 사용하는 액션 세트마다 steam_settings\controller 폴더 내부에 ACTION_SET_NAME.txt 파일을 만들어 주어야 합니다.
게임 크라이스타(Crystar)용 모범 예시가 steam_settings.EXAMPLE\controller.EXAMPLE 폴더에 동봉되어 있습니다.
작성 규칙:
- 디지털 입력 (일반 버튼): ACTION_NAME=BUTTON_NAME
- 아날로그 입력 (조이스틱/트리거 등): ACTION_NAME=ANALOG_NAME=input source mode
쉼표(,)를 사용해 한 액션에 여러 버튼을 매핑할 수 있습니다: ACTION_NAME=A,B

수동 구성을 원하신다면, 해당 게임의 xbox360용 혹은 xbox one용 vdf 설정을 찾아보면 이해하기 쉽습니다. 소스 코드의 `scripts\controller_config_generator\parse_controller_vdf.py` 스크립트를 돌려볼 수도 있습니다.
(예시: 크라이스타(Crystar) vdf 구성은 https://steamdb.info/app/981750/config/ 등에서 확인할 수 있습니다.)

glyphs 디렉터리에는 GetGlyphForActionOrigin 함수를 호출하는 게임들을 위한 컨트롤러 버튼 그래픽(글리프 이미지) 리소스들이 담겨 있습니다. 만약 기본 이미지 대신 실제 스팀이 쓰는 고품질 오리지널 이미지를 사용하고 싶다면 스팀이 설치된 실제 경로 `<스팀 설치 폴더>\tenfoot\resource\images\library\controller\api` 에서 직접 그래픽 리소스를 복사해 오시면 됩니다.

사용 가능한 디지털 버튼 명칭:
DUP
DDOWN
DLEFT
DRIGHT
START
BACK
LSTICK
RSTICK
LBUMPER
RBUMPER
A
B
X
Y
DLTRIGGER
DRTRIGGER
DLJOYUP
DLJOYDOWN
DLJOYLEFT
DLJOYRIGHT
DRJOYUP
DRJOYDOWN
DRJOYLEFT
DRJOYRIGHT

사용 가능한 아날로그 명칭:
LTRIGGER
RTRIGGER
LJOY
RJOY
DPAD

사용 가능한 공식 스팀 언어명 목록:
arabic (아랍어)
bulgarian (불가리아어)
schinese (간체 중국어)
tchinese (번체 중국어)
czech (체코어)
danish (덴마크어)
dutch (네덜란드어)
english (영어)
finnish (핀란드어)
french (프랑스어)
german (독일어)
greek (그리스어)
hungarian (헝가리어)
italian (이탈리아어)
japanese (일본어)
koreana (한국어)
norwegian (노르웨이어)
polish (폴란드어)
portuguese (포르투갈어)
brazilian (브라질 포르투갈어)
romanian (루마니아어)
russian (러시아어)
spanish (스페인어)
latam (남미 스페인어)
swedish (스웨덴어)
thai (태국어)
turkish (터키어)
ukrainian (우크라이나어)
vietnamese (베트남어)
