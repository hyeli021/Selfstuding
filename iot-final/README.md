# 사물인터넷과 센서제어

Arduino UNO R4 WiFi 실습 17개와 1~7차시 복습 문제를 모았다. [시험 직전 50제의 코드 해설](quizzes/final50/README.md)에서 문제 번호별로 코드를 찾아볼 수 있다.

## 실습 코드

Arduino IDE에서 폴더와 이름이 같은 `.ino` 파일을 열고 보드를 **Arduino UNO R4 WiFi**로 선택한다. 한 번에 한 예제씩 업로드한다. 시리얼 모니터를 쓰는 예제는 두 R4 무선 실습에서 115200 bps, 그 외에는 9600 bps로 맞춘다. 외부 LED에는 각각 전류 제한 저항을 직렬로 연결한다.

| 예제 | 내용 | 연결 |
| --- | --- | --- |
| [Blink](sketches/Blink/Blink.ino) | 내장 LED 1초 간격 점멸 | LED_BUILTIN을 사용해 외부 배선이 필요 없습니다. |
| [KnobThreshold](sketches/KnobThreshold/KnobThreshold.ino) | 가변저항 입력값 500으로 LED 제어 | 가변저항의 양 끝은 5V와 GND, 가운데는 A0, LED는 D11 |
| [DualPwm](sketches/DualPwm/DualPwm.ino) | 가변저항으로 두 LED 밝기를 반대로 조절 | A0 가변저항, D9와 D11에 각각 전류 제한 저항과 LED 연결 |
| [LightSwitch](sketches/LightSwitch/LightSwitch.ino) | 조도에 따라 상태를 유지하는 자동 조명 | 5V에서 CdS, A0, 10 kΩ, GND 순으로 연결합니다. LED는 D9입니다. |
| [EchoDistance](sketches/EchoDistance/EchoDistance.ino) | 초음파 왕복 시간으로 거리 계산 | TRIG D6, ECHO D7, 표시 LED D9 |
| [ButtonPullDown](sketches/ButtonPullDown/ButtonPullDown.ino) | 외부 풀다운 버튼으로 LED 켜기 | 5V와 D2 사이에 버튼, D2와 GND 사이에 10 kΩ |
| [ButtonPullUp](sketches/ButtonPullUp/ButtonPullUp.ino) | 내부 풀업 버튼으로 LED 켜기 | D2와 GND 사이에 버튼 연결 |
| [ButtonToggle](sketches/ButtonToggle/ButtonToggle.ino) | 버튼 상태 변화와 디바운싱으로 한 번씩 반전 | D2와 GND 사이에 버튼 연결 |
| [ButtonPair](sketches/ButtonPair/ButtonPair.ino) | 외부 풀다운과 풀업 버튼의 입력 비교 | D2는 외부 풀다운, D3는 외부 풀업으로 구성합니다. |
| [MotionLed](sketches/MotionLed/MotionLed.ino) | PIR 움직임 신호를 LED에 표시 | PIR OUT D7, 출력은 내장 LED |
| [MotionGate](sketches/MotionGate/MotionGate.ino) | 버튼을 누른 동안만 PIR 신호 표시 | D2는 내부 풀업 버튼, D7은 PIR OUT |
| [LinePair](sketches/LinePair/LinePair.ino) | 두 라인 센서의 흑백 조합 판독 | 왼쪽 D8, 오른쪽 D7. 검정이 HIGH인 모듈은 black을 HIGH로 변경합니다. |
| [DhtAlarm](sketches/DhtAlarm/DhtAlarm.ino) | DHT11 온습도 측정과 조건부 점멸 | DHT11 DATA D2, LED D10 |
| [TemperatureColors](sketches/TemperatureColors/TemperatureColors.ino) | 온도 구간에 따라 LED 색 선택 | DHT11 DATA D2, 파랑 D9, 초록 D10, 빨강 D11 |
| [SerialCommands](sketches/SerialCommands/SerialCommands.ino) | 시리얼 모니터로 LED 명령과 응답 확인 | 내장 LED와 외부 LED D9. 줄 바꿈을 포함하여 전송합니다. |
| [R4_Receiver](sketches/R4_Receiver/R4_Receiver.ino) | UDP 명령 수신과 LED 제어 | 보드 A · 내장 LED D13, 외부 LED D9, AP 수신 포트 4210 |
| [R4_Controller](sketches/R4_Controller/R4_Controller.ino) | 버튼과 가변저항으로 UDP 명령 전송 | 보드 B · D2 버튼을 GND에 연결, 가변저항 A0, 응답 포트 4211 |

### 온습도 측정

Arduino IDE의 라이브러리 관리자에서 Adafruit의 **DHT sensor library**와 **Adafruit Unified Sensor**를 설치한다. DHT11 단품은 DATA와 VCC 사이에 풀업 저항을 연결한다. 모듈을 쓸 때는 핀 순서와 풀업 저항이 내장되어 있는지 확인한다.

### 두 보드로 무선 LED 제어

1. `R4_Receiver`와 `R4_Controller` 폴더 각각에서 `arduino_secrets.h.example`을 `arduino_secrets.h`로 복사한다.
2. 두 설정 파일에 동일한 실습용 SSID와 8자 이상의 새 비밀번호를 입력한다. 실제 설정 파일은 Git에서 제외된다.
3. 보드 A에 수신기를 먼저 업로드하고, 보드 B에 제어기를 업로드한다. B는 A가 만든 네트워크에 접속한다.
4. B의 시리얼 모니터에서 줄바꿈을 켜고 `PING`을 보내 `OK:PONG`을 확인한다. `LED_ON`, `LED_OFF`, `TOGGLE`은 내장 LED를, `PWM:128`은 D9의 밝기를 제어한다.

보드가 한 대일 때는 [SerialCommands](sketches/SerialCommands/SerialCommands.ino)로 같은 명령을 실습할 수 있다.

## 문제별 코드

코드 문항은 빈칸과 디버깅 과제를 그대로 두었다. 실행하려면 위 표에서 해당 실습 파일을 연다. 퀴즈 전체를 풀려면 HTML 파일을 다운로드해 브라우저에서 연다. 오프라인에서도 사용할 수 있다.

| 문제집 | 코드 해설 | 퀴즈 |
| --- | --- | --- |
| 40문제 바로채점 | [코드 보기 · 12문항](quizzes/basic/README.md) | [HTML](quizzes/basic/quiz.html) |
| 중급 40문제 | [코드 보기 · 17문항](quizzes/intermediate/README.md) | [HTML](quizzes/intermediate/quiz.html) |
| 5지선다 모의고사 | [코드 보기 · 22문항](quizzes/mock/README.md) | [HTML](quizzes/mock/quiz.html) |
| 7차시 오답해설 20문제 | [코드 보기 · 18문항](quizzes/wifi/README.md) | [HTML](quizzes/wifi/quiz.html) |
| 전 범위 실전 20문제 | [코드 보기 · 8문항](quizzes/practice/README.md) | [HTML](quizzes/practice/quiz.html) |
| 전 범위 응용 20문제 | [코드 보기 · 11문항](quizzes/applied/README.md) | [HTML](quizzes/applied/quiz.html) |
| 시험 직전 10문제 | [코드 보기 · 3문항](quizzes/quick10/README.md) | [HTML](quizzes/quick10/quiz.html) |
| 시험 직전 50문제 | [코드 보기 · 19문항](quizzes/final50/README.md) | [HTML](quizzes/final50/quiz.html) |

[40문제 문제지의 코드 11개와 빈칸 풀이](quizzes/worksheet.md)
