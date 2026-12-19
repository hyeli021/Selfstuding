# 중급 40문제 · 코드 문항

문제 번호는 회차를 합친 순서다. 전체 선택지와 회로도는 [퀴즈 원본](quiz.html)을 다운로드해 확인한다.

## 1번  두 버튼을 동시에 눌렀어. D2와 D3가 INPUT이라면 시리얼 모니터에 어떤 두 자리가 찍힐까? HIGH는 1, LOW는 0이야.

```cpp
Serial.print(digitalRead(2));
Serial.print(digitalRead(3));
```

<details>
<summary>정답과 해설</summary>

`10`

D2는 5 V에 연결돼 1, D3는 GND에 연결돼 0이야. print는 줄을 바꾸지 않아서 10이 돼.

</details>

## 2번  A0에서 499, 500, 501을 차례로 읽었어. 매번 아래 코드를 실행하면 출력은?

```cpp
int x = analogRead(A0);
if (x >= 500) Serial.print("Y");
else Serial.print("N");
```

<details>
<summary>정답과 해설</summary>

`NYY`

500도 조건에 포함돼. 499만 N이고 500과 501은 Y야.

</details>

## 6번  bool 변수 on은 처음에 false야. motion이 HIGH, HIGH, LOW 순서로 바뀔 때마다 코드를 실행하면 출력은?

```cpp
if (motion == HIGH) on = !on;
Serial.print(on ? 1 : 0);
```

<details>
<summary>정답과 해설</summary>

`100`

첫 HIGH에서 1, 두 번째 HIGH에서 0으로 뒤집혀. 마지막 LOW에서는 그대로 0이야.

</details>

## 10번  온도와 습도가 (26, 65), (25, 70), (25, 69) 순이야. 경고 코드가 실행되는 횟수는?

```cpp
if (temp >= 26 || humi >= 70) {
  Serial.println("WARN");
}
```

<details>
<summary>정답과 해설</summary>

`2회`

첫 쌍은 온도, 두 번째 쌍은 습도가 기준에 걸려. 논리합은 하나만 참이어도 되므로 총 2회야.

</details>

## 14번  가변저항의 읽기 값이 341일 때 D9의 PWM 출력값은? map()은 정수로 계산해.

```cpp
int p = map(341, 0, 1023, 0, 255);
analogWrite(9, 255 - p);
```

<details>
<summary>정답과 해설</summary>

`170`

341은 입력 범위의 1/3이라 p는 85야. 출력할 때 255에서 85를 빼므로 170이 돼.

</details>

## 15번  그림대로 연결한 상태에서 아래 코드를 실행해. D13의 LED는 HIGH에서 켜져. 버튼을 뗐다가 누르면?

```cpp
digitalWrite(13, !digitalRead(2));
```

<details>
<summary>정답과 해설</summary>

`켜짐 → 켜짐`

A와 B는 항상 연결돼 D2가 계속 LOW야. 느낌표가 그 값을 뒤집어서 D13은 계속 HIGH야.

</details>

## 18번  검은 선은 LOW, 흰 바닥은 HIGH야. 센서가 흰색 → 검은색 → 흰색을 지나면 아래 코드가 내보내는 값은?

```cpp
int v = digitalRead(8);
Serial.print(v == LOW ? 1 : 0);
```

<details>
<summary>정답과 해설</summary>

`0 → 1 → 0`

LOW와 같은지 비교해서 검은 선에서만 참이 돼. 삼항 연산자는 참이면 1, 거짓이면 0을 선택해.

</details>

## 20번  ECHO의 HIGH 시간이 2,000 μs야. 음속이 0.034 cm/μs일 때 물체까지의 거리(cm)를 구하는 식은?

```cpp
unsigned long t = pulseIn(ECHO, HIGH);
float cm = ________;
```

<details>
<summary>정답과 해설</summary>

`t * 0.034 / 2`

소리가 왕복한 거리는 68 cm야. 물체까지의 편도 거리는 절반인 34 cm가 돼.

</details>

## 22번  prev는 처음에 HIGH야. 입력이 LOW, LOW, HIGH, LOW로 바뀔 때마다 코드를 실행해. T는 몇 번째에 출력될까?

```cpp
int now = digitalRead(2);
if (prev == HIGH && now == LOW)
  Serial.print("T");
prev = now;
```

<details>
<summary>정답과 해설</summary>

`1번째와 4번째`

직전이 HIGH인데 지금이 LOW여야 해. 2번째는 계속 누른 상태라 출력하지 않아.

</details>

## 26번  cmd에 "  PWM:280  "이 들어왔어. 앞뒤 공백을 포함한 이 문자열을 아래 코드로 처리하면 출력되는 값은?

```cpp
cmd.trim();
int v = cmd.substring(4).toInt();
Serial.print(constrain(v, 0, 255));
```

<details>
<summary>정답과 해설</summary>

`255`

trim()을 거치면 PWM:280이야. 숫자 280을 읽은 뒤 constrain()이 최댓값 255로 제한해.

</details>

## 27번  두 핀은 INPUT이야. 두 버튼을 모두 뗀 상태와 모두 누른 상태에서 순서대로 실행하면?

```cpp
int a = digitalRead(2);
int b = digitalRead(3);
Serial.print(a == b ? 1 : 0);
```

<details>
<summary>정답과 해설</summary>

`두 번 모두 0`

둘 다 떼면 D2는 LOW, D3는 HIGH야. 둘 다 누르면 HIGH와 LOW로 서로 바뀌어서 두 번 모두 같지 않아.

</details>

## 30번  초기에는 LED가 꺼져 있어. 수신 명령이 LED_ON, LED_ON, TOGGLE 순서일 때 출력은?

```cpp
if (cmd == "LED_ON") on = true;
if (cmd == "TOGGLE") on = !on;
Serial.print(on ? 1 : 0);
```

<details>
<summary>정답과 해설</summary>

`110`

LED_ON은 켜짐으로 설정해. 이미 켜져 있어도 그대로야. 마지막 TOGGLE에서만 꺼져.

</details>

## 33번  GND 선을 B에서 C로 옮겼어. D13의 LED는 HIGH일 때 켜져. 버튼을 누른 동안에만 켜려면 빈칸에 무엇을 넣을까?

```cpp
int b = digitalRead(2);
digitalWrite(13, ________ ? HIGH : LOW);
```

<details>
<summary>정답과 해설</summary>

`b == LOW`

평소에는 내부 풀업 때문에 HIGH야. 버튼을 누르면 A와 C가 이어져 D2가 LOW로 바뀌어.

</details>

## 34번  D9는 처음에 HIGH야. x가 499, 500, 501일 때 아래 코드를 순서대로 한 번씩 실행해. 각 실행 직후의 상태는?

```cpp
if (x > 500) digitalWrite(9, HIGH);
if (x < 500) digitalWrite(9, LOW);
```

<details>
<summary>정답과 해설</summary>

`LOW → LOW → HIGH`

두 조건이 모두 거짓이면 출력이 바뀌지 않아. 499에서 LOW를 출력했으므로 500에서도 LOW가 유지돼.

</details>

## 37번  PIR은 움직임을 감지하면 HIGH를 출력해. D13은 HIGH에서 켜지는데 움직임이 없을 때만 켜져. 움직임이 있을 때만 켜지도록 한 줄을 고치려면?

```cpp
pinMode(7, INPUT);
int m = digitalRead(7);
digitalWrite(13, !m);
```

<details>
<summary>정답과 해설</summary>

`마지막 줄을 digitalWrite(13, m);으로 바꾼다`

!m 때문에 감지 신호가 반대로 전달돼. 센서의 HIGH를 그대로 LED에 전달하려면 느낌표를 빼면 돼.

</details>

## 38번  온도가 17, 18, 25 순서로 들어와. 아래 코드를 한 번씩 실행하면 출력되는 문자는?

```cpp
if (t < 18) Serial.print("B");
else if (t < 25) Serial.print("G");
else Serial.print("R");
```

<details>
<summary>정답과 해설</summary>

`BGR`

17은 첫 조건을 만족해 B, 18은 두 번째에서 G야. 25는 25 미만이 아니므로 R이 출력돼.

</details>

## 40번  내부 풀업 버튼을 누른 동시에 조도값이 400 미만일 때만 LED를 켜려 해. 알맞은 조건은?

```cpp
int b = digitalRead(2);
int light = analogRead(A0);
if (________) digitalWrite(9, HIGH);
else digitalWrite(9, LOW);
```

<details>
<summary>정답과 해설</summary>

`b == LOW && light < 400`

내부 풀업에서 눌림은 LOW야. 어두운 조건은 400 미만이므로 두 조건을 &&로 묶어야 해.

</details>
