# 전 범위 실전 20문제 · 코드 문항

문제 번호는 회차를 합친 순서다. 전체 선택지와 회로도는 [퀴즈 원본](quiz.html)을 다운로드해 확인한다.

## 2번  다음 실습 결과를 만족하도록 (가), (나)에 들어갈 식을 순서대로 고른 것은?

> A0가 0일 때 D9는 꺼지고 D11은 가장 밝다.
> A0가 1023일 때 D9는 가장 밝고 D11은 꺼진다.
> 두 PWM 출력값의 합은 항상 255이다.

```cpp
int v = analogRead(A0);
int x = map(v, 0, 1023, 0, 255);
analogWrite(9, (가));
analogWrite(11, (나));
```

<details>
<summary>정답과 해설</summary>

`x, 255 - x`

D9에는 x를 넣고 D11에는 255−x를 넣어. 예를 들어 x＝80이면 D9는 80, D11은 175라서 합이 255야. 양 끝에서도 조건이 맞아.

</details>

## 4번  그림의 회로를 내부 풀업 방식으로 바꾼 뒤에도 버튼을 누른 동안에만 LED가 켜지도록 하려 한다. 외부 저항을 제거한 뒤 필요한 수정을 모두 고른 것은?

> ㄱ. 스위치의 5 V 쪽을 GND로 옮긴다.
> ㄴ. D2의 설정을 INPUT_PULLUP으로 변경한다.
> ㄷ. 비교식의 HIGH를 LOW로 변경한다.
> 단, D13은 HIGH일 때 켜진다.

```cpp
pinMode(2, INPUT);
// loop 안의 기존 코드
digitalWrite(13, digitalRead(2) == HIGH);
```

<details>
<summary>정답과 해설</summary>

`ㄱ, ㄴ, ㄷ`

내부 풀업을 켜고 버튼을 GND 쪽으로 바꾸면 누를 때 LOW가 돼. 이때 비교식이 참이 되도록 LOW와 비교해야 D13이 켜져. 세 가지가 모두 필요해.

</details>

## 6번  그림에서 가변저항의 이동 단자는 저항 구간의 정중앙에 있다. A0에 걸리는 전압과 코드가 출력하는 문자는?

> 양 끝 단자의 전압은 5 V와 0 V이다. 저항은 위치에 비례하고 ADC는 0–5 V를 0–1023으로 변환한다.

```cpp
int v = analogRead(A0);
if (v >= 500) Serial.print("A");
else Serial.print("B");
```

<details>
<summary>정답과 해설</summary>

`2.5 V, A`

두 저항 구간이 같으므로 A0는 5 V의 절반인 2.5 V야. 읽은 값은 약 511~512라서 500 이상이야. 따라서 A를 출력해.

</details>

## 12번  온도가 18℃ 미만이면 파랑, 18℃ 이상 25℃ 미만이면 초록, 25℃ 이상이면 빨강 LED만 켜야 한다. 다음 코드가 요구 사항과 다르게 작동하는 입력은?

> 각 함수는 해당 색만 켜고 다른 두 색은 끈다. 한 번의 실행이 끝난 직후를 기준으로 한다.

```cpp
if (t < 18) blue();
if (t < 25) green();
else red();
```

<details>
<summary>정답과 해설</summary>

`17℃`

17℃이면 blue가 먼저 실행되지만 17은 25보다도 작으므로 green이 다시 실행돼. 초록이 남아서 틀려. 두 번째 if를 else if로 바꾸면 파랑을 켠 뒤 남은 조건을 건너뛰어.

</details>

## 14번  다음은 DHT11 단품을 이용한 실습 기록이다. 수업 자료의 측정 조건과 배선을 모두 만족하도록 수정할 항목만을 고른 것은?

> ㄱ. DATA 선을 D4에 연결했다.
> ㄴ. DATA와 5 V 사이에 10 kΩ 저항을 연결했다.
> ㄷ. NC 핀을 연결하지 않았다.
> ㄹ. 측정 반복 간격을 약 0.2초로 설정했다.
> 단, DHTPIN 선언은 유지한다.

```cpp
#define DHTPIN 2
DHT dht(DHTPIN, DHT11);
// loop에서 한 번씩 수행
float h = dht.readHumidity();
float t = dht.readTemperature();
delay(200);
```

<details>
<summary>정답과 해설</summary>

`ㄱ, ㄹ`

코드가 D2를 사용하므로 ㄱ의 DATA를 D2로 옮겨. 200ms는 0.2초라서 ㄹ도 수정해. 수업 예제처럼 delay(2000)을 쓰면 2초 간격이 돼. ㄴ과 ㄷ은 이미 맞아.

</details>

## 17번  그림에서 주변이 밝아져 CdS의 저항이 30 kΩ에서 10 kΩ으로 감소하였다. A0 전압의 변화와 LED 상태 변화로 옳은 것은?

> ADC는 0–5 V를 0–1023으로 변환한다. D11이 HIGH일 때 LED가 켜진다.

```cpp
int x = analogRead(A0);
digitalWrite(11, x >= 500 ? HIGH : LOW);
```

<details>
<summary>정답과 해설</summary>

`1.25 V → 2.5 V, 꺼짐 → 켜짐`

처음에는 5×10÷40＝1.25 V라서 ADC 값은 약 256이고 꺼져. 밝아지면 5×10÷20＝2.5 V라서 ADC 값은 약 512가 되어 켜져.

</details>

## 18번  다음 코드는 입력에 따라 LED를 점멸시킨다. 주어진 측정값을 한 번씩 순서대로 처리할 때 LED를 켜는 명령의 실행 횟수와 HIGH 유지 시간의 합은?

> (온도 ℃, 습도 %) 순서로 입력한다.
> (26, 60) → (25, 70) → (27, 72) → (25, 69)
> 단, delay 외의 실행 시간은 무시한다.

```cpp
if (temp >= 26 || humi >= 70) {
  digitalWrite(10, HIGH); delay(100);
  digitalWrite(10, LOW);  delay(100);
} else digitalWrite(10, LOW);
```

<details>
<summary>정답과 해설</summary>

`3회, 300 ms`

첫 번째는 온도, 두 번째는 습도, 세 번째는 둘 다 만족해. 마지막은 둘 다 미달이야. 총 3회 켜지고 한 번에 100ms씩이므로 합계는 300ms야.

</details>

## 20번  다음 실습에서 (가), (나), (다)의 연결을 순서대로 바르게 짝지은 것은?

> B에서 버튼을 누르면 TOGGLE을 전송한다.
> A에서는 TOGGLE을 받을 때 (다)의 상태만 반전한다.
> 수업에서 사용한 보드와 핀 배치를 따른다.

```cpp
// B에서 읽은 v를 PWM 명령으로 전송
int v = map(analogRead((가)), 0, 1023, 0, 255);
// A에서 수신한 밝기 n을 출력
analogWrite((나), n);
```

<details>
<summary>정답과 해설</summary>

`A0, D9, D13`

analogRead 자리에는 A0가 들어가. 밝기 명령은 외부 LED가 연결된 D9로 출력해. 버튼의 TOGGLE은 내장 LED D13만 반전시켜.

</details>
