# 전 범위 응용 20문제 · 코드 문항

문제 번호는 회차를 합친 순서다. 전체 선택지와 회로도는 [퀴즈 원본](quiz.html)을 다운로드해 확인한다.

## 2번  온실 경보기가 실제로 작동한 기록이다. 다음 중 네 번의 기록을 모두 만족하는 조건식은?

> 온도 t, 습도 h, 경보 순서
> (25, 69) 꺼짐　 (26, 69) 켜짐
> (25, 70) 켜짐　 (26, 70) 켜짐

```cpp
if ( _____ ) digitalWrite(10, HIGH);
else digitalWrite(10, LOW);
```

<details>
<summary>정답과 해설</summary>

`t >= 26 || h >= 70`

26도만으로도 켜지고 습도 70%만으로도 켜져. 둘 다 기준에 닿아도 켜지므로 두 조건을 등호가 있는 비교와 논리합으로 묶어.

</details>

## 3번  어두울 때만 켜지는 가로등을 만들었다. 그림처럼 CdS를 연결했을 때 두 환경을 구분할 수 있는 코드는?

> 밝을 때 CdS는 5 kΩ, 어두울 때 20 kΩ이다.
> ADC는 0–5 V를 0–1023으로 변환한다.
> D9가 HIGH일 때 LED가 켜진다.

```cpp
int x = analogRead(A0);
```

<details>
<summary>정답과 해설</summary>

`digitalWrite(9, x > 500);`

밝을 때 x는 1023×5÷15＝341, 어두울 때는 1023×20÷30＝682야. 341에서는 거짓, 682에서는 참이 되는 조건을 고르면 돼.

</details>

## 4번  다음 코드의 실행 기록과 일치하는 A0 입력값의 범위는? 두 줄은 같은 x로 실행된다.

> 시리얼 모니터에 124가 출력되고 D11은 LOW였다.
> map은 정수 나눗셈으로 소수 부분을 버린다.

```cpp
int x = analogRead(A0);
int y = map(x, 0, 1023, 0, 255);
Serial.println(y);
digitalWrite(11, x >= 500);
```

<details>
<summary>정답과 해설</summary>

`498 이상 499 이하`

497은 123으로, 498부터 501까지는 124로 변환돼. 그런데 LOW가 되려면 x가 500 미만이어야 해. 두 조건을 동시에 만족하는 값은 498과 499야.

</details>

## 6번  DHT11이 정상 측정한 값이 아래와 같다. 경보가 울려야 하는데 울리지 않았다. 핀과 센서 종류는 올바르다. 원인을 고른 것은?

> 실제 온도 31℃, 실제 습도 65%
> 목표는 온도 30℃ 이상이면서 습도 60% 이상일 때만 경보를 울리는 것이다.

```cpp
float h = dht.readTemperature();
float t = dht.readHumidity();
if (t >= 30 && h >= 60) alarmOn();
else alarmOff();
```

<details>
<summary>정답과 해설</summary>

`온도와 습도를 읽는 함수가 서로 바뀌었다.`

현재 h＝31, t＝65야. 65≥30은 참이지만 31≥60은 거짓이라 꺼져. h에 readHumidity(), t에 readTemperature()를 저장하면 목표대로 작동해.

</details>

## 7번  그림에서 A, B를 모두 누르거나 모두 뗐을 때만 LED를 켜려고 한다. 빈칸에 알맞은 식은?

> 두 핀은 INPUT이고 LED는 HIGH에서 켜진다.

```cpp
int a = digitalRead(2);
int b = digitalRead(3);
digitalWrite(13, _____ );
```

<details>
<summary>정답과 해설</summary>

`a != b`

둘 다 떼면 (0,1), 둘 다 누르면 (1,0)이야. 하나만 누르면 (1,1) 또는 (0,0)이므로 입력값이 서로 다를 때만 켜야 해.

</details>

## 9번  버튼을 누른 상태에서만 움직임을 감지하도록 만들었다. 아래 파형에서 LED가 켜지는 구간 번호를 모두 고른 것은?

> D2는 내부 풀업 버튼, D7은 감지 시 HIGH인 PIR 출력이다. 높은 선은 1, 낮은 선은 0이며 각 구간 중앙에서 읽는다.

```cpp
int b = digitalRead(2);
int p = digitalRead(7);
digitalWrite(13, !b && p);
```

<details>
<summary>정답과 해설</summary>

`3, 5, 8`

D2가 낮은 구간은 2, 3, 5, 8이야. D7이 높은 구간은 3, 4, 5, 6, 8이야. 공통으로 들어간 3, 5, 8만 켜져.

</details>

## 12번  초음파 센서 앞 물체가 가까워지면서 Echo 시간이 2,000 μs에서 1,200 μs로 변했다. 물체가 이동한 거리와 마지막 LED 상태는?

> 음속은 0.034 cm/μs이고 Echo는 왕복 시간이다. 물체는 센서를 향해 직선으로 움직이며 HIGH에서 LED가 켜진다.

```cpp
float cm = duration * 0.034 / 2;
digitalWrite(9, cm <= 20);
```

<details>
<summary>정답과 해설</summary>

`13.6 cm, 꺼짐`

처음 34 cm에서 마지막 20.4 cm로 변해 13.6 cm 이동했어. cm는 float라 20.4가 그대로 남고 20 이하가 아니므로 LED는 꺼져.

</details>

## 16번  DHT11이 보낸 데이터 중 한 바이트를 잘못 읽었다. 수신한 체크섬이 정상이고 습도 정수 부분만 손상되었다면 실제 습도와 경보 결과는?

> 수신 바이트를 십진수로 표시하면 61, 0, 24, 0, 90이다.
> 체크섬은 앞 네 바이트 합의 하위 8비트이다. 여기서는 합이 256 미만이다. 복원한 습도 h와 온도 t로 판정한다.

```cpp
if (h >= 65 && t < 25) alarmOn();
else alarmOff();
```

<details>
<summary>정답과 해설</summary>

`66%, 켜짐`

손상된 수를 x라고 하면 x＋0＋24＋0＝90이므로 x＝66이야. 습도 66은 65 이상이고 온도 24는 25 미만이므로 두 조건을 만족해 경보가 울려.

</details>

## 18번  교실 조명 제어기에서 A0의 값이 기준 부근을 오갈 때 LED가 자주 깜빡인다. 아래 코드를 적용하면 여섯 번의 측정 직후 LED 상태는 차례대로 어떻게 되는가?

> on은 반복 사이에 유지되며 초깃값은 false이다.
> x 입력 순서   440, 500, 550, 560, 450, 449
> 켜짐을 1, 꺼짐을 0으로 나타낸다.

```cpp
if (x < 450) on = true;
else if (x > 550) on = false;
digitalWrite(9, on);
```

<details>
<summary>정답과 해설</summary>

`111001`

440에서 켜지고 500과 550에서 유지돼. 560에서 꺼지고 450에서도 꺼진 채로 남아. 마지막 449에서 다시 켜져. 따라서 111001이야.

</details>

## 19번  보드 B는 움직임 감지 모듈의 OUT을 읽는다. A의 내장 LED가 꺼진 상태에서 그림의 여덟 구간을 한 번씩 읽었다. 기존 코드와 수정 코드 실행 후 최종 LED 상태를 순서대로 고른 것은?

> 두 실험은 각각 처음부터 시작하며 prev의 초깃값은 LOW이다. 위쪽은 HIGH, 아래쪽은 LOW이다. 보낸 명령은 한 번씩 모두 도착한다.

```cpp
// 기존 코드
if (now == HIGH) sendCommand("TOGGLE");
// 수정 코드에서는 위 한 줄 대신 다음 두 줄만 사용
if (prev == LOW && now == HIGH) sendCommand("TOGGLE");
prev = now;
```

<details>
<summary>정답과 해설</summary>

`켜짐, 꺼짐`

기존에는 2, 3, 4, 7, 8번의 다섯 번이라 최종 켜짐이야. 수정 후에는 2, 7번에만 보내므로 두 번 반전되어 꺼짐이야.

</details>

## 20번  학생이 아래 두 파일을 수정하고 업로드한 뒤 통신 실습을 했다. 기록을 모두 설명할 수 있는 원인과 수정 방법으로 가장 적절한 것은?

> A는 4210, B는 4211 포트 하나씩만 열었다. B는 4211에서 명령을 보낸다. A는 LED_ON을 수신하고 LED도 켰으나 B에 응답이 오지 않았다. 패킷 손실은 없다.

```cpp
// B의 송신 코드
Udp.beginPacket(targetIP, 4210);
Udp.print(cmd); Udp.endPacket();
// A의 응답 코드
Udp.beginPacket(Udp.remoteIP(), 4210);
Udp.print(reply); Udp.endPacket();
```

<details>
<summary>정답과 해설</summary>

`A의 응답 목적지 4210을 Udp.remotePort()로 바꾼다.`

명령이 도착했으므로 B에서 A로 가는 4210은 맞아. A가 응답할 때 B의 IP는 제대로 찾았지만 포트를 4210으로 고정했어. remotePort()를 쓰면 B가 보낸 4211로 돌아가.

</details>
