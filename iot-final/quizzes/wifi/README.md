# 7차시 오답해설 20문제 · 코드 문항

문제 번호는 회차를 합친 순서다. 전체 선택지와 회로도는 [퀴즈 원본](quiz.html)을 다운로드해 확인한다.

## 1번  수신 보드 A가 직접 무선 네트워크를 만들고 제어 보드 B가 접속한다. (가)와 (나)에 들어갈 함수를 순서대로 고른 것은?

```cpp
// 보드 A
WiFi.(가)(ssid, pass);
// 보드 B
WiFi.(나)(ssid, pass);
```

<details>
<summary>정답과 해설</summary>

`beginAP, begin`

A는 beginAP로 접속을 기다려. B는 begin으로 A의 WiFi에 접속한 다음 명령을 보내. 이 구성에서는 별도 공유기가 없어도 돼.

</details>

## 3번  보드 B의 D2와 GND 사이에 버튼을 연결하였다. 버튼을 누르기 시작할 때만 명령을 보내는 조건은? 단, 채터링은 무시한다.

> prev의 초깃값은 HIGH이다.

```cpp
// setup에서 pinMode(2, INPUT_PULLUP) 실행
int now = digitalRead(2);
if ( _____ ) sendCommand("TOGGLE");
prev = now;
```

<details>
<summary>정답과 해설</summary>

`prev == HIGH && now == LOW`

뗌 → 누름은 HIGH → LOW야. 계속 눌러 LOW → LOW가 되면 두 번째부터는 전송하지 않아.

</details>

## 4번  다음 코드에서 cmd가 "PWM:300"일 때 (가) 직후의 n과 (나) 직후의 n을 순서대로 고른 것은?

```cpp
int n = cmd.substring(4).toInt();  // (가)
n = constrain(n, 0, 255);         // (나)
analogWrite(9, n);
```

<details>
<summary>정답과 해설</summary>

`300, 255`

P, W, M, 콜론이 0~3번이므로 남는 문자열은 "300"이야. 정수 300을 만든 뒤 255보다 커서 255로 제한해.

</details>

## 5번  다음 실습에서 B가 명령을 보낼 목적지와 A가 응답을 보낼 목적지를 순서대로 바르게 짝지은 것은?

> A의 IP는 192.168.4.1, 수신 포트는 4210이다.
> B의 IP는 192.168.4.2, 송수신 포트는 4211이다.
> 보기에서 A와 B는 각 보드의 IP를 뜻한다.

```cpp
// A의 응답 코드
Udp.beginPacket(Udp.remoteIP(), Udp.remotePort());
```

<details>
<summary>정답과 해설</summary>

`A의 4210 → B의 4211`

명령은 B에서 A의 4210으로 가. A가 받은 패킷의 출발지는 B의 4211이므로 답장은 거기로 돌아가.

</details>

## 6번  다음 코드에서 줄바꿈 없이 LED_OFF를 수신하였다. 읽기 요청의 최대 바이트 수, len, 널 문자가 들어갈 배열 인덱스를 차례대로 고른 것은?

> 단, 수신 오류는 없으며 각 문자는 1바이트이다.

```cpp
char buf[64];
int len = Udp.read(buf, sizeof(buf) - 1);
buf[len] = '\0';
```

<details>
<summary>정답과 해설</summary>

`63, 7, 7`

LED_OFF는 3＋1＋3＝7글자야. 0~6번에 내용이 들어가고 바로 다음인 7번에 널 문자를 넣어. 최대 요청량은 64−1＝63이야.

</details>

## 7번  다음 중 수신 보드가 내장 LED를 켜고 OK:LED_ON을 응답하는 입력만을 모두 고른 것은?

> ㄱ. " LED_ON "     ㄴ. "led_on"
> ㄷ. "LED_ON\n"     ㄹ. "LED_ ON"
> 단, \n은 줄바꿈 문자이다.

```cpp
cmd.trim();
if (cmd == "LED_ON") {
  digitalWrite(13, HIGH);
  return "OK:LED_ON";
}
return "ERR:UNKNOWN_CMD";
```

<details>
<summary>정답과 해설</summary>

`ㄱ, ㄷ`

ㄱ은 양끝 공백, ㄷ은 마지막 줄바꿈이 없어져 LED_ON이 돼. ㄴ은 소문자로 남고 ㄹ은 중간 공백이 남아.

</details>

## 8번  보드 B의 A0 입력값이 512일 때 실제 전송할 명령은? 단, 전송 시간 조건은 만족한다.

```cpp
int lastPwm = 124;
int pwm = map(analogRead(A0), 0, 1023, 0, 255);
if (abs(pwm - lastPwm) >= 3)
  sendCommand("PWM:" + String(pwm));
```

<details>
<summary>정답과 해설</summary>

`PWM:127`

512×255÷1023＝127.63…에서 소수 부분을 버리면 127이야. 127−124＝3이고 3 이상에 해당하므로 PWM:127을 보내.

</details>

## 9번  다음 코드에서 WiFi 모듈은 정상이고 펌웨어 버전 비교식만 참이다. AP 생성에 성공했다면 출력 순서는?

```cpp
if (WiFi.status() == WL_NO_MODULE) {
  Serial.print("A"); while (true);
}
if (fv < WIFI_FIRMWARE_LATEST_VERSION)
  Serial.print("B");
if (WiFi.beginAP(ssid, pass) != WL_AP_LISTENING) {
  Serial.print("C"); while (true);
}
Serial.print("D");
```

<details>
<summary>정답과 해설</summary>

`BD`

모듈 정상이라 A를 건너뛰고, 펌웨어 비교식이 참이라 B를 출력해. AP 생성 성공으로 실패 조건은 거짓이므로 C를 건너뛰고 D까지 출력해.

</details>

## 10번  보드 A의 다음 코드에서 (가)~(다)에 들어갈 함수를 순서대로 고른 것은?

```cpp
if (Udp.(가)() > 0) {
  int n = Udp.(나)(buf, 63);
  // 수신 내용 처리 후 reply 생성
  Udp.beginPacket(Udp.remoteIP(), Udp.remotePort());
  Udp.print(reply);
  Udp.(다)();
}
```

<details>
<summary>정답과 해설</summary>

`parsePacket → read → endPacket`

(가)는 도착 여부를 검사하므로 parsePacket, (나)는 배열과 최대 길이를 받으므로 read야. print로 응답을 작성한 다음 endPacket으로 전송해.

</details>

## 11번  스위치를 한 번 누르고 있는 동안 내장 LED가 여러 번 반전되었다. 다음 코드에서 원인을 제거할 수정으로 가장 적절한 것은? 단, D2는 내부 풀업이며 채터링은 없다.

> prev의 초깃값은 HIGH이다.

```cpp
int now = digitalRead(2);
if (now == LOW) sendCommand("TOGGLE");
prev = now;
```

<details>
<summary>정답과 해설</summary>

`조건을 prev == HIGH && now == LOW로 바꾼다.`

직전 HIGH와 현재 LOW를 함께 검사하면 첫 반복에서만 전송해. 그 뒤 prev가 LOW로 갱신돼서 계속 누르고 있어도 다시 보내지 않아.

</details>

## 12번  보드 B에서 다음 코드를 실행하였다. TOGGLE 명령을 전송하는 시각을 모두 고른 것은?

> 초깃값은 lastButton = HIGH, lastDebounce = 0이다.
> (시각 ms, 입력) 순서로 아래 네 번만 검사한다.
> (50, LOW) → (60, LOW) → (120, HIGH) → (180, LOW)

```cpp
if (reading != lastButton && t - lastDebounce > 50) {
  lastDebounce = t;
  if (reading == LOW) sendCommand("TOGGLE");
  lastButton = reading;
}
```

<details>
<summary>정답과 해설</summary>

`60ms, 180ms`

50ms는 50 초과가 아니므로 무시해. 60ms에 첫 LOW를 인정하고 전송해. 120ms에는 HIGH를 기억만 해. 180ms에는 60ms가 지났고 LOW로 바뀌어 다시 전송해.

</details>

## 13번  다음 코드에서 전송되는 PWM 값을 순서대로 나열한 것은? 각 검사 사이의 시간은 충분하다.

> lastPwm의 초깃값은 100이다.
> pwm 입력 순서  102 → 103 → 101 → 100 → 97

```cpp
if (abs(pwm - lastPwm) >= 3) {
  lastPwm = pwm;
  sendCommand("PWM:" + String(pwm));
}
```

<details>
<summary>정답과 해설</summary>

`103 → 100 → 97`

102는 차이 2로 무시해. 103은 차이 3이라 보내고 기준을 103으로 바꿔. 101은 차이 2로 무시해. 100과 97은 각각 직전 전송값보다 3 작아서 둘 다 보내.

</details>

## 14번  가변저항을 돌려도 외부 LED가 계속 같은 밝기로 켜져 있다. 아래 실습 기록에 따라 코드의 의도대로 밝기를 조절하기 위한 수정은?

> 수신 기록  PWM:0 → PWM:128 → PWM:255
> 실제 배선  5V → 저항 → 외부 LED → GND
> 내장 LED는 TOGGLE 명령에 정상 반응한다.

```cpp
// 보드 A
analogWrite(9, value);
```

<details>
<summary>정답과 해설</summary>

`저항의 5V 쪽 선을 D9로 옮긴다.`

수신 기록이 변하므로 명령은 도착했어. 현재 LED는 고정된 5V에서 전원을 받아. 저항의 5V 쪽을 D9로 옮기면 D9의 PWM이 LED에 적용돼.

</details>

## 15번  아래에 제시된 함수만을 기준으로 "PWM:128"을 처리한 결과는? D9의 PWM 값은 처음에 0이다.

```cpp
String handleCommand(String cmd) {
  if (cmd.startsWith("PWM:")) {
    int v = cmd.substring(4).toInt();
    analogWrite(9, constrain(v, 0, 255));
  }
  if (cmd == "PING") return "OK:PONG";
  return "ERR:UNKNOWN_CMD";
}
```

<details>
<summary>정답과 해설</summary>

`128, ERR:UNKNOWN_CMD`

128을 D9에 출력한 후 첫 번째 if를 빠져나와. PING은 아니므로 마지막 오류 문자열을 반환해. PDF 12쪽 그림과 같은 흐름이야. 실습 파일에는 PWM 성공 응답을 반환하는 줄이 추가돼 있어.

</details>

## 16번  수신기에서 다음과 같이 코드를 수정했다. 초기 ledState가 false일 때 LED_ON, TOGGLE을 차례로 실행한 직후의 실제 LED 상태는?

> 단, ledState는 명령 사이에 유지된다.

```cpp
if (cmd == "LED_ON") {
  digitalWrite(13, HIGH);
} else if (cmd == "TOGGLE") {
  ledState = !ledState;
  digitalWrite(13, ledState ? HIGH : LOW);
}
```

<details>
<summary>정답과 해설</summary>

`켜짐 → 켜짐`

LED_ON이 D13만 켜서 변수는 여전히 false야. TOGGLE은 false를 true로 바꾸고 HIGH를 출력해. 정상 동작을 원하면 LED_ON 블록에 ledState = true를 추가해야 해.

</details>

## 17번  보드 B의 시리얼 모니터에서 다음 세 줄을 순서대로 입력하였다. 실제 전송 횟수와 보드 A의 응답 순서가 옳은 것은?

> 첫째 줄 "   "   둘째 줄 " PING "   셋째 줄 "ping"
> 각 줄 끝에 줄바꿈을 입력한다. A는 대소문자를 구별하며 전송 손실은 없다.

```cpp
String line = Serial.readStringUntil('\n');
line.trim();
if (line.length() > 0) sendCommand(line);
```

<details>
<summary>정답과 해설</summary>

`2회, OK:PONG → ERR:UNKNOWN_CMD`

첫 줄은 공백을 없애면 길이 0이라 건너뛰어. 둘째 줄은 PING이 되어 OK:PONG을 받아. 셋째 줄도 보내지만 소문자라 오류 응답을 받아.

</details>

## 18번  보드 A에서 AP 생성에 성공했지만 B는 접속 실패 메시지를 반복한다. <보기>에서 이 현상에 대한 설명으로 옳은 것만을 모두 고른 것은?

> ㄱ. B가 지정한 SSID가 A의 이름과 같은지 확인한다.
> ㄴ. 접속 실패 중에도 Udp.begin(4211)이 3초마다 실행된다.
> ㄷ. 비밀번호가 다르면 WiFi 접속에 실패할 수 있다.

```cpp
// 보드 B
while (WiFi.begin(ssid, pass) != WL_CONNECTED) {
  Serial.println("접속 실패");
  delay(3000);
}
Udp.begin(4211);
```

<details>
<summary>정답과 해설</summary>

`ㄱ, ㄷ`

SSID와 비밀번호가 다르면 접속에 실패할 수 있어 ㄱ, ㄷ이 맞아. 실패 출력과 3초 대기만 반복되고 Udp.begin에는 아직 도달하지 않아.

</details>

## 20번  다음 코드를 세 번 실행하였다. 전송한 PWM 명령 수와 보드 A의 최종 PWM 값은? 단, 각 명령은 모두 정상 처리된다.

> 초기 lastPwm과 보드 A의 PWM 값은 모두 0이다.
> x는 0 → 512 → 520 순이며 검사 시간 조건을 만족한다.

```cpp
int pwm = map(x, 0, 1023, 0, 255);
if (abs(pwm - lastPwm) >= 3) {
  lastPwm = pwm;
  sendCommand("PWM:" + String(pwm));
}
```

<details>
<summary>정답과 해설</summary>

`1회, 127`

0은 차이 0이라 전송하지 않아. 512는 127로 바뀌어 한 번 전송해. 520×255÷1023은 129.62…라 129가 돼. 129−127＝2라 보내지 않으므로 A에는 127이 남아.

</details>
