# 5지선다 모의고사 · 코드 문항

문제 번호는 회차를 합친 순서다. 전체 선택지와 회로도는 [퀴즈 원본](quiz.html)을 다운로드해 확인한다.

## 2번  다음 코드를 순서대로 세 번 실행하였다. LED의 상태를 차례대로 나열한 것은? 단, A0의 입력값은 499, 500, 501이며 HIGH일 때 켜진다.

```cpp
int Value = analogRead(A0);
if (Value >= 500) digitalWrite(11, HIGH);
else digitalWrite(11, LOW);
```

<details>
<summary>정답과 해설</summary>

`꺼짐 → 켜짐 → 켜짐`

499만 500보다 작다. 500은 등호가 있으므로 501과 함께 HIGH가 된다.

</details>

## 6번  두 입력 핀을 INPUT으로 설정하였다. 다음 코드에서 1이 출력되는 경우는? 단, 누른 스위치만 닫힌다.

```cpp
int a = digitalRead(2);
int b = digitalRead(3);
Serial.println(a && !b);
```

<details>
<summary>정답과 해설</summary>

`두 스위치를 모두 누른 경우`

D2는 풀다운이므로 눌러야 1이다. D3는 풀업이므로 눌러야 0이다. a와 !b가 모두 참이려면 둘 다 눌러야 한다.

</details>

## 8번  다음 코드의 실행 결과로 옳은 것은? 단, analogRead(A0)의 반환값은 512이며 map은 정수 연산을 수행한다.

```cpp
int v = map(analogRead(A0), 0, 1023, 0, 255);
Serial.print(v);
Serial.print(",");
Serial.println(255-v);
```

<details>
<summary>정답과 해설</summary>

`127,128`

512×255÷1023은 약 127.63이므로 v는 127이다. 255−127＝128을 이어 출력한다.

</details>

## 11번  다음 코드에서 LED가 점멸하는 경우만을 모두 고른 것은? 단, 온도 단위는 °C, 습도 단위는 %이다.

> ㄱ. (25, 69)     ㄴ. (26, 69)
> ㄷ. (25, 70)     ㄹ. (26, 70)

```cpp
if (temp >= 26 || humi >= 70) {
  digitalWrite(10, HIGH); delay(100);
  digitalWrite(10, LOW);  delay(100);
} else digitalWrite(10, LOW);
```

<details>
<summary>정답과 해설</summary>

`ㄴ, ㄷ, ㄹ`

ㄱ은 두 기준 모두 미달한다. ㄴ은 온도, ㄷ은 습도, ㄹ은 두 조건을 모두 충족한다.

</details>

## 14번  수신기의 초기 ledState는 false이다. 명령을 차례로 처리했을 때 내장 LED와 외부 LED의 최종 상태는? 단, PWM 명령은 D9에만 적용된다.

> LED_ON → TOGGLE → PWM:300 → TOGGLE

```cpp
// PWM 명령 처리 부분
int value = cmd.substring(4).toInt();
value = constrain(value, 0, 255);
analogWrite(9, value);
```

<details>
<summary>정답과 해설</summary>

`켜짐, PWM 255`

LED_ON으로 켜고 두 번 반전하면 다시 켜진다. 300은 constrain에 의해 255로 제한된다.

</details>

## 18번  D2와 GND 사이에 버튼을 연결하였다. 버튼을 누르고 있는 동안에만 D13의 LED가 켜지도록 (가), (나)에 들어갈 내용을 고른 것은? 단, 외부 저항은 없고 LED는 HIGH에서 켜진다.

```cpp
// setup
pinMode(2, (가));
pinMode(13, OUTPUT);
// loop
digitalWrite(13, digitalRead(2) == (나));
```

<details>
<summary>정답과 해설</summary>

`INPUT_PULLUP, LOW`

내부 풀업으로 평소 HIGH를 유지하고 누르면 GND에 연결되어 LOW가 된다. 이때 비교식이 참이면 D13이 HIGH가 된다.

</details>

## 19번  수신기의 UDP 처리 과정 중 (가)~(다)에 들어갈 함수를 순서대로 고른 것은?

```cpp
int size = Udp.(가)();
if (size > 0) {
  int len = Udp.(나)(packetBuffer, 63);
  Udp.beginPacket(Udp.remoteIP(), Udp.remotePort());
  Udp.print("OK");
  Udp.(다)();
}
```

<details>
<summary>정답과 해설</summary>

`parsePacket → read → endPacket`

parsePacket이 수신 데이터 크기를 반환한다. read로 버퍼에 읽고 응답을 작성한 다음 endPacket으로 전송한다.

</details>

## 21번  가변저항을 돌리면 시리얼 모니터의 값은 변하지만 LED는 계속 켜져 있다. 다음 코드에서 A0의 값이 커질수록 LED가 밝아지게 하려면 어떻게 수정해야 하는가?

```cpp
// D9는 OUTPUT으로 설정되어 있다.
int x = analogRead(A0);
Serial.println(x);
analogWrite(9, map(x, 0, 1023, 0, 255));
```

<details>
<summary>정답과 해설</summary>

`저항의 5 V 쪽 선을 D9로 옮긴다.`

LED가 고정 전원에 연결되어 D9의 영향을 받지 않는다. 저항의 전원 쪽을 D9로 옮겨야 출력값이 LED 밝기에 반영된다.

</details>

## 22번  다음 프로그램에서 (가), (나)에 들어갈 내용을 순서대로 고른 것은? 단, DHT11의 DATA는 D2에 연결하며 습도만 출력한다.

```cpp
#include <DHT.h>
DHT dht( (가) );
void setup(){ Serial.begin(9600); dht.begin(); }
void loop(){
  Serial.println(dht.(나)());
  delay(2000);
}
```

<details>
<summary>정답과 해설</summary>

`2, DHT11 / readHumidity`

DHT 객체는 핀 번호, 센서 종류 순으로 지정한다. 상대 습도를 읽는 함수는 readHumidity()이다.

</details>

## 25번  다음은 보드 A의 초기화 코드이다. (가)~(다)를 바르게 짝지은 것은?

```cpp
// A가 AP 생성, UDP 수신 포트 4210
WiFi.config(IPAddress(192,168,4,1));
int status = WiFi.(가)(ssid, pass);
if (status != (나)) return;
delay(5000);
Udp.begin((다));
```

<details>
<summary>정답과 해설</summary>

`beginAP / WL_AP_LISTENING / 4210`

수신기 A는 beginAP로 AP를 만들고 WL_AP_LISTENING을 확인한다. Udp.begin에는 통신 규약의 수신 포트 4210을 넣는다.

</details>

## 26번  입력 전압 0~5 V를 10비트로 변환한다. 다음 코드에 대한 설명으로 옳은 것만을 모두 고른 것은?

> ㄱ. x의 서로 다른 값은 총 1024개이다.
> ㄴ. x가 1023이면 p는 100이다.
> ㄷ. x가 511이면 p는 50이다.

```cpp
int x = analogRead(A0);
int p = map(x, 0, 1023, 0, 100);
```

<details>
<summary>정답과 해설</summary>

`ㄱ, ㄴ`

10비트는 1024단계이고 최댓값은 1023이다. 511×100÷1023은 약 49.95로 정수 연산 결과는 49이다.

</details>

## 27번  그림의 배선에 맞게 프로그램을 작성하려 한다. (가)~(다)를 순서대로 고른 것은? 단, DHT11 단품의 DATA 선에 필요한 저항도 추가한다.

```cpp
#define DHTPIN (가)
#define PIRPIN (나)
DHT dht(DHTPIN, DHT11);
// DATA에 10 kΩ (다) 저항 추가
```

<details>
<summary>정답과 해설</summary>

`4, 7, 풀업`

DHT11 DATA는 D4, PIR OUT은 D7이다. DATA와 VCC 사이에 저항을 연결해 대기 상태를 HIGH로 유지한다.

</details>

## 29번  온도가 18°C 미만이면 파랑, 18°C 이상 25°C 미만이면 초록, 25°C 이상이면 빨강 LED만 켜야 한다. (가), (나)의 조건으로 옳은 것은?

```cpp
// 각 함수는 해당 색만 켠다.
if ( (가) ) blue();
else if ( (나) ) green();
else red();
```

<details>
<summary>정답과 해설</summary>

`t < 18, t < 25`

18은 첫 조건에서 제외하고 25는 두 번째 조건에서도 제외한다. else if에 도달하면 이미 t는 18 이상이다.

</details>

## 30번  다음 명령을 순서대로 한 번씩 받았다. 세 번째 응답과 네 번째 명령 직후의 내장 LED 상태는? 단, 초기 상태는 꺼짐이며 대소문자를 구별한다.

> 수신 순서
> " LED_ON " → "PING" → "led_off" → "TOGGLE"

```cpp
String cmd = String(packetBuffer);
cmd.trim();
String reply = handleCommand(cmd);
```

<details>
<summary>정답과 해설</summary>

`ERR:UNKNOWN_CMD, 꺼짐`

첫 명령으로 켜지고 PING은 상태를 바꾸지 않는다. 소문자 led_off는 알 수 없는 명령이다. 마지막 TOGGLE이 켜진 LED를 끈다.

</details>

## 31번  두 스위치 중 정확히 하나만 눌렀을 때 LED를 켜려고 한다. a, b는 각각 D2, D3의 입력값이다. 빈칸에 들어갈 식은?

```cpp
int a = digitalRead(2);
int b = digitalRead(3);
digitalWrite(13, ( _____ ) ? HIGH : LOW);
```

<details>
<summary>정답과 해설</summary>

`a == b`

(가)만 누르면 (1,1), (나)만 누르면 (0,0)이다. 모두 떼면 (0,1), 모두 누르면 (1,0)이므로 두 입력값이 같을 때만 켠다.

</details>

## 32번  초음파 센서가 측정한 Echo의 HIGH 유지 시간이 1,500 μs이다. 다음 코드로 출력되는 값은? 단, 음속은 0.034 cm/μs이다.

```cpp
long duration = pulseIn(echoPin, HIGH);
float cm = duration * 0.034 / 2;
Serial.println(cm, 1);
```

<details>
<summary>정답과 해설</summary>

`25.5`

왕복 거리는 1,500×0.034＝51 cm이다. 편도는 25.5 cm이며 float로 계산해 소수 첫째 자리까지 출력한다.

</details>

## 33번  다음 실습 기록을 바탕으로 가장 먼저 확인할 사항은? 단, 보드와 포트 선택은 올바르며 모니터에는 글자가 깨져 보인다.

```cpp
// UART 방식 보드, 업로드 성공
// 시리얼 모니터 설정 115200 bps
void setup(){ Serial.begin(9600); }
void loop(){
  Serial.println(analogRead(A0)); delay(100);
}
```

<details>
<summary>정답과 해설</summary>

`모니터의 통신 속도를 9600으로 바꾼다.`

일반 UART에서 송수신 속도가 다르면 문자가 깨질 수 있다. Serial.begin(9600)에 맞춰 모니터를 9600으로 설정한다.

</details>

## 36번  수신기 A의 주소는 192.168.4.1이고 수신 포트는 4210이다. B가 192.168.4.2의 5300번 포트에서 명령을 보냈다. 다음 응답의 목적지는?

```cpp
Udp.beginPacket(Udp.remoteIP(), Udp.remotePort());
Udp.print(reply);
Udp.endPacket();
```

<details>
<summary>정답과 해설</summary>

`192.168.4.2, 5300`

remoteIP와 remotePort는 방금 수신한 패킷의 출발지 정보를 반환한다. 따라서 B의 5300번 포트가 응답 목적지이다.

</details>

## 37번  두 CdS를 같은 밝기에 두었더니 각각 1 kΩ이었다. 다음 코드의 출력값은? 단, 각 입력값은 1023×입력 전압÷5로 계산하며 변환 오차는 무시한다.

```cpp
int x = analogRead(A0);
int y = analogRead(A1);
Serial.println(x - y);
```

<details>
<summary>정답과 해설</summary>

`341`

A0는 전원 전압의 2/3이므로 682, A1은 1/3이므로 341이다. 출력은 682−341＝341이다.

</details>

## 38번  왼쪽과 오른쪽 라인 센서의 출력을 다음과 같이 처리한다. 세 번의 출력 결과를 순서대로 고른 것은? 단, 이 모듈은 검은색에서 LOW, 흰색에서 HIGH이다.

> 감지 순서 (왼쪽, 오른쪽)
> (검정, 흰색) → (검정, 검정) → (흰색, 검정)

```cpp
if (!L && R) Serial.print("L");
else if (L && !R) Serial.print("R");
else Serial.print("F");
```

<details>
<summary>정답과 해설</summary>

`L → F → R`

입력은 (0,1), (0,0), (1,0)이다. 첫 번째는 L, 가운데는 두 조건이 모두 거짓이므로 F, 마지막은 R이다.

</details>

## 39번  버튼을 한 번 누르고 있는 동안 TOGGLE이 여러 번 전송되었다. 다음 입력 순서에서 정확히 두 번, 누르기 시작하는 순간에만 전송하도록 빈칸에 들어갈 조건은?

> 입력 순서  HIGH, LOW, LOW, HIGH, HIGH, LOW

```cpp
// D2는 INPUT_PULLUP, 버튼 반대쪽은 GND
// prev의 초깃값은 HIGH, 매 반복 끝에 갱신
int now = digitalRead(2);
if ( _____ ) sendCommand("TOGGLE");
prev = now;
```

<details>
<summary>정답과 해설</summary>

`prev == HIGH && now == LOW`

누르는 순간은 HIGH에서 LOW로 바뀔 때다. 두 번째와 여섯 번째에만 전송한다. now만 검사하면 세 번째에도 중복 전송된다.

</details>

## 40번  제어기 B가 가변저항 값으로 명령을 만들고 수신기 A가 아래와 같이 처리한다. A0의 값이 768일 때 전송 문자열과 D9에 적용되는 출력값은?

```cpp
// B
int v = map(analogRead(A0), 0, 1023, 0, 255);
String cmd = String("PWM:") + v;
// A에서 같은 문자열 수신
int n = cmd.substring(4).toInt();
analogWrite(9, constrain(n, 0, 255));
```

<details>
<summary>정답과 해설</summary>

`PWM:191, 191`

768×255÷1023은 약 191.44이므로 191이다. PWM:이 네 글자여서 인덱스 4부터 읽으면 191 전체가 남는다. 범위 안이므로 그대로 출력한다.

</details>
