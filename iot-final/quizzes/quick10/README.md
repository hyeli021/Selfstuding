# 시험 직전 10문제 · 코드 문항

문제 번호는 회차를 합친 순서다. 전체 선택지와 회로도는 [퀴즈 원본](quiz.html)을 다운로드해 확인한다.

## 3번  가변저항 입력값이 512일 때 D11의 PWM 값은?

```cpp
int v = map(analogRead(A0), 0, 1023, 0, 255);
analogWrite(9, v);
analogWrite(11, 255-v);
```

<details>
<summary>정답과 해설</summary>

`128`

512×255÷1023＝127.63…이므로 v는 127이야. D11에는 255−127＝128이 출력돼.

</details>

## 7번  D2와 GND 사이에 버튼이 있다. 아래 입력을 한 번씩 읽으면 count의 최종값은?

> INPUT_PULLUP 사용. 처음 prev는 HIGH, count는 0이다.
> 입력 순서   HIGH → LOW → LOW → HIGH → LOW

```cpp
int now = digitalRead(2);
if (prev == HIGH && now == LOW) count++;
prev = now;
```

<details>
<summary>정답과 해설</summary>

`2`

두 번째와 다섯 번째만 HIGH에서 LOW로 바뀌어. 세 번째는 이전에도 LOW였으므로 증가하지 않아.

</details>

## 9번  A의 내장 LED는 처음 꺼져 있다. 명령 처리 후 내장 LED 상태와 D9의 PWM 값은?

> LED_ON → PWM:300 → TOGGLE → PING

```cpp
value = constrain(value, 0, 255);
analogWrite(9, value);
```

<details>
<summary>정답과 해설</summary>

`꺼짐, 255`

내장 LED는 LED_ON으로 켜졌다가 TOGGLE로 꺼져. constrain은 300을 상한 255로 제한해. 256으로 나눈 나머지를 구하지 않아.

</details>
