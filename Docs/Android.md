# Arena Ascend 안드로이드 실행 가이드

Windows에서 ARM64 안드로이드 휴대폰용 Development APK를 만들어 직접 설치하는 절차입니다. 앱 이름은 **Arena Ascend**, 테스트 패키지 ID는 `com.arenaascend.game`입니다. 가로 화면으로 실행하며 게임 데이터가 APK에 포함됩니다.

프로젝트의 최소 Android 버전 설정은 Android 8.0(API 26), 대상 SDK는 API 36입니다. 기기는 [언리얼 엔진의 모바일 GPU 요구 사항](https://dev.epicgames.com/documentation/en-us/unreal-engine/android-development-requirements-for-unreal-engine)도 충족해야 합니다.

**조작** · 로비에서 시작을 누른 뒤 왼쪽 아래 스틱을 드래그해 이동합니다. 오른쪽 아래 **JUMP**를 누르면 점프합니다. 두 조작 영역 밖의 적이나 지점을 탭하면 그 방향으로 한 발 발사합니다. 이동 중에도 다른 손가락으로 탭할 수 있습니다.

## 1. 처음 한 번만 개발 환경 준비

이 저장소는 옆 폴더의 UE 5.9 소스 엔진을 사용합니다. 변경 사항을 저장하고 언리얼 에디터를 종료합니다. `ArenaAscend.uproject`가 있는 폴더에서 PowerShell을 열어 아래 명령을 실행합니다. 첫 명령은 필요한 개발 도구를 내려받아 설치할 수 있습니다.

```powershell
& ..\UnrealEngine\Engine\Build\BatchFiles\RunUAT.bat Turnkey -command=VerifySdk -platform=Android -UpdateIfNeeded
```

설치 창이 뜨면 기본 경로로 Android Studio 초기 설정을 마치고 라이선스 내용을 검토합니다. 명령줄 도구를 요구하면 Android Studio의 **SDK Manager → SDK Tools → Android SDK Command-line Tools (latest)**를 설치합니다. Android Studio를 닫고 Turnkey가 끝날 때까지 기다립니다.

같은 프로젝트 폴더에서 **새 PowerShell**을 열어 다음 명령의 Android 결과가 `Status=Valid`인지 확인합니다.

```powershell
& ..\UnrealEngine\Engine\Build\BatchFiles\RunUAT.bat Turnkey -command=VerifySdk -platform=Android
```

`Invalid`가 계속되면 SDK Manager에서 **Show Package Details**를 켜고 다음 항목을 확인합니다. 버전은 이 엔진의 `Engine/Config/Android/Android_SDK.json` 기준입니다.

| 항목 | 버전 |
| --- | --- |
| Android SDK Platform | API 36 (`android-36`) |
| Android SDK Build-Tools | 36.0.0 |
| NDK (Side by side) | 27.2.12479018 (r27c) |
| CMake | 3.22.1 |
| Android SDK Platform-Tools | `adb.exe` 포함 |

Android Studio 설치 경로와 SDK 경로가 다를 수 있습니다. `JAVA_HOME`은 Studio의 `jbr`, `ANDROID_HOME`은 SDK 루트, `NDKROOT`는 SDK 아래의 `ndk\27.2.12479018`을 가리키는지 확인합니다. 도구 설치와 라이선스 확인은 [Android SDK 관리 문서](https://developer.android.com/tools/sdkmanager)도 참고할 수 있습니다.

## 2. APK 만들기

아래 명령은 C++ 빌드부터 콘텐츠 쿠킹, APK 패키징까지 실행합니다. 텍스처 형식은 호환 범위가 넓은 [ETC2](https://dev.epicgames.com/documentation/en-us/unreal-engine/packaging-android-projects-in-unreal-engine)를 사용합니다.

```powershell
& ..\UnrealEngine\Engine\Build\BatchFiles\RunUAT.bat BuildCookRun `
    "-project=$PWD\ArenaAscend.uproject" -noP4 -platform=Android -clientconfig=Development `
    -cookflavor=ETC2 -build -cook -stage -pak -iostore -compressed -package `
    -archive "-archivedirectory=$PWD\Saved\AndroidBuild"
```

`BUILD SUCCESSFUL`과 종료 코드 0을 확인합니다. 결과물은 `Saved\AndroidBuild` 아래의 `ArenaAscend*.apk`입니다. 빌드가 실패했다면 이전 APK가 남아 있을 수 있습니다.

## 3. 휴대폰에 설치하고 플레이

휴대폰의 개발자 옵션에서 **USB 디버깅**을 켭니다. 데이터 전송이 가능한 USB 케이블로 PC에 연결하고 휴대폰에서 이 PC의 디버깅 요청을 허용합니다.

```powershell
$adb = Join-Path $env:ANDROID_HOME 'platform-tools\adb.exe'
& $adb devices
```

대상 한 대의 상태가 `device`이면 같은 창에서 아래 명령을 실행합니다. `unauthorized`라면 휴대폰 잠금을 풀고 승인 창을 확인합니다. 여러 대가 연결돼 있으면 `& $adb install`을 `& $adb -s 기기일련번호 install`로 바꿉니다.

```powershell
$apk = Get-ChildItem .\Saved\AndroidBuild -Recurse -File -Filter 'ArenaAscend*.apk' |
    Sort-Object LastWriteTime -Descending | Select-Object -First 1
if (!$apk) { throw 'Arena Ascend APK 파일을 찾을 수 없습니다.' }
& $adb install -r $apk.FullName
```

`Success`가 나오면 휴대폰에서 **Arena Ascend**를 엽니다. [adb의 `-r` 옵션](https://developer.android.com/tools/adb)은 같은 서명의 앱을 업데이트할 때 기존 데이터를 유지합니다. UE가 생성하는 `Install_*.bat`는 기존 앱을 먼저 삭제할 수 있습니다.

## 첫 플레이 확인

- 로비에서 이동 스틱이 숨겨져 있고 옵션 창의 적용과 취소가 동작하는지 확인합니다.
- 시작을 눌러 게임에 진입한 직후 의도하지 않은 점프나 발사가 없는지 확인합니다.
- 스틱을 누른 상태로 다른 손가락으로 적을 탭합니다. 적을 처치하면 **SCORE**가 100점 올라야 합니다.
- **JUMP**를 짧게 눌러 점프만 발생하는지 확인합니다. 휴대폰을 반대 가로 방향으로 돌린 뒤에도 버튼 위치와 터치 판정이 일치해야 합니다.
