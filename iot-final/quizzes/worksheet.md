# 40문제 문제지의 코드

문제에 나온 빈칸과 오류를 유지했다. 각 코드 아래에 풀이를 덧붙였다.

## 11~12번

```cpp
int raw = analogRead(A0);
int pwm = map(raw, 0, 1023, 0, 255);
analogWrite(9, pwm);
Serial.println(pwm);
```

`raw`가 0, 512, 1023일 때 차례로 0, 127, 255가 출력된다. 12번은 `map(raw, 0, 1023, 255, 0)`으로 반전한다.

## 13번

```cpp
DHT dht(2, DHT11);
// setup()
dht.begin();
// loop()
float temp = dht.[A]();
float humi = dht.[B]();
```

A는 `readTemperature`, B는 `readHumidity`이다.

## 14번

```cpp
if (temp >= 26 || humi >= 70) Serial.print("W");
else Serial.print("N");
```

두 값 중 어느 하나라도 기준 이상이면 W를 출력한다. 입력이 (25, 70), (26, 45), (25, 69), (27, 80) 순서이면 출력은 `WWNW`이다.

## 15번

```cpp
pinMode(7, [A]);      // setup()
pinMode(13, OUTPUT);
int motion = [B](7); // loop()
digitalWrite(13, motion);
```

A는 `INPUT`, B는 `digitalRead`이다.

## 16번

```cpp
if (cmd == "LED_ON") ledState = true;
if (cmd == "TOGGLE") ledState = !ledState;
digitalWrite(13, ledState ? HIGH : LOW);
```

TOGGLE은 이전 상태를 반전한다. 초깃값이 false일 때 `TOGGLE → LED_ON → TOGGLE → TOGGLE`의 결과는 `HIGH → HIGH → LOW → HIGH`이다.

## 31번

```cpp
unsigned long t = pulseIn(ECHO, HIGH);
float distance = t * 0.034 / [A];
```

A는 2이다. Echo는 왕복 시간을 측정한다. 1,000 μs라면 1,000 × 0.034 ÷ 2 = 17 cm이다.

## 32번

```cpp
digitalWrite(9, digitalRead(8));   // D8 = sensor OUT
```

검정이 LOW일 때 켜려면 `digitalWrite(9, !digitalRead(8))`을 사용한다.

## 33번

```cpp
int now = digitalRead(2);
if (prev == HIGH && now == LOW) Serial.print("T");
prev = now;
```

HIGH에서 LOW가 될 때만 T가 출력된다. 초깃값이 HIGH이고 입력이 `HIGH, LOW, LOW, HIGH, LOW, HIGH`이면 2번째와 5번째에 `T`가 한 번씩 출력된다.

## 34번

```cpp
int p = map(raw, 0, 1023, 0, 255);
analogWrite(9, p);
analogWrite(10, [A]);
```

A에 `255 - p`를 넣는다. raw가 512이면 D9는 127, D10은 128이다.

## 35번

```cpp
cmd.trim();
if (cmd.startsWith("PWM:")) {
  int v = cmd.substring(4).toInt();
  analogWrite(9, constrain(v, 0, 255));
}
```

`PWM:`으로 시작할 때에만 숫자 부분을 잘라 범위를 제한한다. ` PWM:320 `은 255, `PWM:-5`는 0을 기록한다. `PWM=80`은 콜론이 없어서 새 값을 기록하지 않는다.

## 36번

```cpp
Udp.beginPacket(Udp.[A](), Udp.[B]());
Udp.print(reply); Udp.endPacket();
```

A는 `remoteIP`, B는 `remotePort`이다.
