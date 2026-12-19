# 시험 직전 50문제 · 코드 문항

문제 번호는 회차를 합친 순서다. 전체 선택지와 회로도는 [퀴즈 원본](quiz.html)을 다운로드해 확인한다.

## 3번  아래 코드를 실행하면 출력되는 두 수는?

```cpp
int v = map(600, 0, 1023, 0, 255);
Serial.print(v); Serial.print(", ");
Serial.println(255 - v);
```

<details>
<summary>정답과 해설</summary>

`149, 106`

600 × 255 ÷ 1023은 약 149.56이야. 정수 나눗셈에서 소수 부분을 버리면 v는 149가 돼. 두 번째 값은 255 - 149 = 106이야.

</details>

## 6번  다음 코드에 버튼을 한 번 눌렀더니 LED가 여러 번 반전됐다. 채터링이 없어도 발생하는 원인은?

```cpp
// D2는 INPUT_PULLUP, 버튼 반대쪽은 GND
if (digitalRead(2) == LOW) on = !on;
digitalWrite(13, on);
```

<details>
<summary>정답과 해설</summary>

`누른 동안 조건이 계속 참이 된다.`

LOW일 때마다 반전하므로 계속 누르면 반복돼. prev가 HIGH이고 현재가 LOW인 순간에만 실행하면 돼.

</details>

## 7번  초음파 센서 측정값이 다음과 같을 때 시리얼 출력은?

```cpp
float cm = 1400 * 0.034 / 2;
Serial.print(cm, 1); Serial.print(" cm, ");
Serial.println(cm < 24);
```

<details>
<summary>정답과 해설</summary>

`23.8 cm, 1`

1,400×0.034÷2＝23.8 cm야. 23.8은 24보다 작아서 1이 출력돼.

</details>

## 9번  다음 조건에서 점멸 한 주기와 듀티비는?

```cpp
// 반복 실행, 명령 처리 시간 무시
digitalWrite(9, HIGH); delay(30);
digitalWrite(9, LOW);  delay(90);
```

<details>
<summary>정답과 해설</summary>

`120 ms, 25%`

한 주기는 30＋90＝120 ms이고 30÷120＝0.25이므로 25%야.

</details>

## 12번  온도가 오르면서 19℃, 20℃, 21℃가 차례로 입력됐다. 시리얼 출력은?

```cpp
if (t < 20) Serial.print("A");
if (t <= 20) Serial.print("B");
else Serial.print("C");
```

<details>
<summary>정답과 해설</summary>

`ABBC`

19에서는 A와 B를 모두 출력해. 20에서는 B만, 21에서는 C만 출력해.

</details>

## 14번  DHT11 단품을 연결한 회로에서 데이터 선이 대기 상태일 때 HIGH가 되게 하려 한다. (가), (나)에 들어갈 내용은?

> DATA는 D4에 연결하고, DATA와 (가) 사이에 10 kΩ을 연결했다.

```cpp
DHT dht((나), DHT11);
```

<details>
<summary>정답과 해설</summary>

`VCC, 4`

VCC와 DATA를 10 kΩ으로 잇고 센서의 실제 DATA 연결 핀을 객체에 넣어.

</details>

## 19번  보드 B에서 A0를 읽어 다음 명령을 전송한다. x가 1023일 때 보드 A의 D9에 적용되는 값은?

```cpp
// B
int v = map(x,0,1023,0,255) + 20;
String cmd = String("PWM:") + v;
// A
int n = cmd.substring(4).toInt();
analogWrite(9, constrain(n,0,255));
```

<details>
<summary>정답과 해설</summary>

`255`

map 결과는 255라서 PWM:275를 보내. substring(4)는 275를 남기고 최종 출력은 255야.

</details>

## 22번  아래 네 조건 중 부저가 울리는 횟수는?

> (t, h, mute) 순서
> (28,70,0), (30,80,1), (27,75,0), (27,74,0)

```cpp
if ((t >= 28 || h >= 75) && !mute) beep();
```

<details>
<summary>정답과 해설</summary>

`2회`

첫째는 온도로 통과, 둘째는 음소거로 제외, 셋째는 습도로 통과, 넷째는 둘 다 미달이야.

</details>

## 28번  가변저항을 최대로 돌려도 LED의 PWM 값이 100까지만 나온다. 0부터 255 전체 범위를 쓰려면 어느 부분을 바꿔야 하는가?

```cpp
int x = analogRead(A0);
int y = map(x,0,1023,0,100);
analogWrite(9,y);
```

<details>
<summary>정답과 해설</summary>

`마지막 100을 255로 변경`

현재는 x가 1023이어도 y는 100이야. 마지막 인수만 255로 바꿔야 입력 전체와 원하는 출력 전체가 대응해.

</details>

## 29번  두 버튼을 정확히 하나만 눌렀을 때 출력되는 a+b의 가능한 값을 모두 고르면?

```cpp
int a = digitalRead(2);
int b = digitalRead(3);
Serial.println(a+b);
```

<details>
<summary>정답과 해설</summary>

`0과 2`

A만 누르면 (1,1)이라 합이 2야. B만 누르면 (0,0)이라 합이 0이야.

</details>

## 33번  여덟 구간에서 아래 조건이 참인 횟수는? 높은 선은 1이고 각 칸의 중앙에서 읽는다.

```cpp
if (!digitalRead(2) && digitalRead(7)) count++;
```

<details>
<summary>정답과 해설</summary>

`2회`

D2가 낮은 칸은 2, 3, 5, 6이야. 그중 D7이 높은 칸은 2, 6뿐이라 두 번이야.

</details>

## 35번  코드를 한 번 실행했을 때 표시되는 문자열은?

```cpp
int a = 3, b = 4;
Serial.print(a/b*100);
Serial.print("/");
Serial.println(a*100/b);
```

<details>
<summary>정답과 해설</summary>

`0/75`

3÷4를 정수로 계산하면 0이고 여기에 100을 곱해도 0이야. 3×100을 먼저 계산하면 300÷4＝75야.

</details>

## 37번  센서가 출력한 값을 다음 순서로 처리했다. alarmOn()이 실행되는 횟수는?

> (t,p) 순서  (17,1), (18,1), (24,1), (25,1), (27,0)

```cpp
if ((t < 18 || t >= 25) && p) alarmOn();
```

<details>
<summary>정답과 해설</summary>

`2회`

17과 25는 감지값도 1이라 실행돼. 18과 24는 온도 조건이 거짓이고 마지막 27은 사람이 없어 제외돼.

</details>

## 38번  라인 센서 프로그램의 출력 순서는?

> 검정 HIGH, 흰색 LOW. 왼쪽과 오른쪽 순서
> (검,흰) → (흰,흰) → (검,검) → (흰,검)

```cpp
if (L == R) Serial.print("S");
else if (L) Serial.print("L");
else Serial.print("R");
```

<details>
<summary>정답과 해설</summary>

`LSSR`

입력은 (1,0), (0,0), (1,1), (0,1)이야. 같으면 S, 다르면 L이 1인지 검사해 LSSR이 돼.

</details>

## 42번  다음 설정으로 LED를 1초에 다섯 번 규칙적으로 점멸시키려고 한다. HIGH와 LOW 시간을 같게 할 때 빈칸의 값은?

> 두 delay 외의 실행 시간은 무시하며 빈칸 x는 ms 단위이다.

```cpp
digitalWrite(9,HIGH); delay(x);
digitalWrite(9,LOW); delay(x);
```

<details>
<summary>정답과 해설</summary>

`100`

주기의 절반씩 켜고 끄므로 각각 100 ms씩 대기해야 해.

</details>

## 45번  DHT11이 2초 간격으로 측정하고 있다. 매번 아래 코드가 실행될 때 처음과 두 번째에 최종적으로 켜지는 색은?

> 측정 온도는 17℃ → 25℃이며 각 함수는 해당 색 LED만 켠다.

```cpp
if (t < 18) blue();
if (t < 25) green();
else red();
```

<details>
<summary>정답과 해설</summary>

`초록, 빨강`

17일 때 blue를 켠 뒤 25 미만이라 green으로 바뀌어. 25일 때 두 조건이 거짓이라 red를 켜.

</details>

## 47번  시리얼 모니터에 표시되는 마지막 수는?

> 온도 24℃, 습도 62%이며 측정은 성공했다.

```cpp
float h = dht.readHumidity();
float t = dht.readTemperature();
int n = (h - t) / 5;
Serial.println(n);
```

<details>
<summary>정답과 해설</summary>

`7`

h는 62, t는 24야. 차이는 38이고 38÷5＝7.6에서 int로 저장할 때 소수 부분을 버려 7이 돼.

</details>

## 48번  A0 입력값을 읽고 밝기 변화가 큰 경우에만 전송한다. 실제 전송되는 두 값은?

> last는 처음 80이며 v는 82 → 83 → 81 → 79 → 78이다.

```cpp
if (abs(v-last) >= 3) {
  sendValue(v);
  last = v;
}
```

<details>
<summary>정답과 해설</summary>

`83, 79`

80에서 82는 무시하고 83은 보내. 81은 83과 2 차이라 무시하고 79는 4 차이라 보내. 78은 79와 1 차이라 무시해.

</details>

## 49번  그림에서 버튼을 어떻게 조작해야 다음 코드가 1을 출력하는가?

```cpp
int a = digitalRead(2);
int b = digitalRead(3);
Serial.println(!a && !b);
```

<details>
<summary>정답과 해설</summary>

`B만 누른다.`

!a와 !b가 모두 참이어야 하므로 A를 떼고 B만 눌러. 이때 두 핀의 전압은 모두 0 V가 돼.

</details>
