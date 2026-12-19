# 40문제 바로채점 · 코드 문항

문제 번호는 회차를 합친 순서다. 전체 선택지와 회로도는 [퀴즈 원본](quiz.html)을 다운로드해 확인한다.

## 2번  7번 핀에서 센서의 HIGH 또는 LOW 값을 읽으려면?

```cpp
int motion = ________;
```

<details>
<summary>정답과 해설</summary>

`digitalRead(7)`

digitalRead(7)은 7번 핀의 상태를 읽어. 그 결과가 motion에 들어가.

</details>

## 6번  이 코드를 실행하면 내장 LED가 어떻게 될까?

```cpp
pinMode(LED_BUILTIN, OUTPUT);
digitalWrite(LED_BUILTIN, HIGH);
```

<details>
<summary>정답과 해설</summary>

`켜진다`

OUTPUT으로 설정한 핀에 HIGH를 출력했어. LOW로 바꾸는 줄이 없어서 계속 켜져 있어.

</details>

## 10번  A0의 아날로그 값을 읽는 코드는 어느 것일까?

```cpp
int value = ________;
```

<details>
<summary>정답과 해설</summary>

`analogRead(A0)`

analogRead(A0)로 A0의 전압을 읽어 숫자로 바꿔. 수업의 10비트 설정에서는 0부터 1023까지야.

</details>

## 12번  온도가 정확히 26도일 때 출력되는 글자는?

```cpp
int temp = 26;
if (temp >= 26) Serial.print("W");
else Serial.print("N");
```

<details>
<summary>정답과 해설</summary>

`W`

26 이상에는 26도 포함돼. 첫 번째 조건이 참이어서 W가 출력돼.

</details>

## 16번  습도를 읽으려면 어떤 함수를 써야 할까?

```cpp
float humi = dht.________;
```

<details>
<summary>정답과 해설</summary>

`readHumidity()`

readHumidity()는 습도를 읽고, readTemperature()는 온도를 읽어.

</details>

## 20번  8비트 PWM에서 아래 코드의 출력값은 얼마일까?

```cpp
int x = map(1023, 0, 1023, 0, 255);
Serial.print(x);
```

<details>
<summary>정답과 해설</summary>

`255`

0~1023을 0~255로 바꾸니까 입력의 끝값 1023은 255가 돼.

</details>

## 22번  내부 풀업을 사용해. D2와 GND 사이에 연결한 버튼을 누르면 무엇이 읽힐까?

```cpp
pinMode(2, INPUT_PULLUP);
int button = digitalRead(2);
```

<details>
<summary>정답과 해설</summary>

`LOW`

내부 풀업은 평소 HIGH야. 버튼을 누르면 GND와 바로 이어져 LOW가 돼.

</details>

## 26번  검은 선에서 LOW가 나오는 센서야. 검은 선 위에서 LED는 어떻게 될까?

```cpp
if (digitalRead(8) == LOW) {
  digitalWrite(9, HIGH);
} else {
  digitalWrite(9, LOW);
}
```

<details>
<summary>정답과 해설</summary>

`켜진다`

D8에서 LOW를 읽으면 조건이 참이 돼서 D9에 HIGH를 출력해.

</details>

## 30번  두 LED의 PWM 값을 더하면 255야. 첫 번째 값이 100이면 두 번째 값은?

```cpp
int p = 100;
analogWrite(9, p);
analogWrite(10, 255 - p);
```

<details>
<summary>정답과 해설</summary>

`155`

255에서 100을 빼면 155야. 첫 번째 값과 더하면 255가 돼.

</details>

## 32번  초음파로 거리를 구할 때 마지막에 2로 나누는 이유는?

```cpp
float cm = t * 0.034 / 2;
```

<details>
<summary>정답과 해설</summary>

`측정 시간이 왕복 시간이어서`

시간에 음속을 곱하면 갔다 온 전체 거리가 돼. 물체까지의 편도 거리는 그 절반이야.

</details>

## 36번  아래 코드에서 최댓값을 255로 제한했어. v에 저장되는 값은?

```cpp
int v = constrain(300, 0, 255);
```

<details>
<summary>정답과 해설</summary>

`255`

300이 최댓값 255보다 커서 결과는 255가 돼.

</details>

## 40번  UDP 응답을 보내려 해. 보낸 사람의 IP 주소를 알려 주는 함수는?

```cpp
Udp.beginPacket(________,
                Udp.remotePort());
```

<details>
<summary>정답과 해설</summary>

`Udp.remoteIP()`

remoteIP()는 보낸 사람의 IP 주소를, remotePort()는 포트 번호를 알려 줘.

</details>
