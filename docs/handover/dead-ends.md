# 실패 이력 및 주의사항 (Dead Ends & Caveats)

이 문서는 과거 시도에서 드러난 호환성 제약, 실패 이력 및 작업 시 반드시 지켜야 할 주의사항을 정리한다.

## 1. SteamID 하위 32비트 부호 있는 정수 취급 문제
- **근거:** [blog/1_year.md:15](../../blog/1_year.md)
- 일부 게임(예: *Nioh*, *Senran Kagura Estival Versus*)은 64비트 SteamID의 하위 32비트를 부호 있는 정수(signed int)로 취급한다. ID 생성·강제 설정 시 이로 인한 호환성 문제를 유념해야 한다.

## 2. 로비 퇴장 직후 즉각 무효화 금지
- **근거:** [blog/1_year.md:27](../../blog/1_year.md)
- 로비 퇴장 직후에도 해당 로비 함수를 호출하는 게임이 존재하므로, 퇴장 시 로비 핸들/데이터를 즉각 무효화하면 오작동이나 크래시가 발생할 수 있다.

## 3. 콜백 인위적 미세 지연 유지
- **근거:** [blog/1_year.md:17-27](../../blog/1_year.md)
- 일부 게임이 즉시 반환되는 네트워크/로비 콜백에서 오작동하므로, 원작자가 의도적으로 추가한 미세 지연을 제거하지 않고 유지한다.

## 4. 구형 배치 스크립트(`build_win_*.bat`) 비권장
- 구형 `build_win_*.bat` 배치 스크립트보다 CMake + vcpkg 기반 통합 스크립트인 `build_all_cmake.ps1`을 표준 빌드 경로로 사용한다.

## 5. 오프라인 암호화 DRM 미해제 (`README.md:59`)
- **근거:** [README.md:59](../../README.md)
- Goldberg 에뮬레이터는 SteamStub/Denuvo 등 암호화 DRM을 직접 해제하지 않으므로, 필요 시 Steamless 등으로 언팩 후 적용해야 한다.
