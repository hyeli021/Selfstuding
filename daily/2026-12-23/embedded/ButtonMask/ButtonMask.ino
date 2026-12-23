/*
 * 목표: 세 버튼의 상태를 비트 OR로 묶어 100ms마다 숫자 하나로 기록한다.
 * UNO R4 WiFi에서 왼쪽, 가운데, 오른쪽 버튼을 각각 D2, D3, D4와
 * GND 사이에 연결한다. 내부 풀업을 쓰므로 누른 버튼은 LOW다.
 * 시리얼 모니터를 9600bps로 열고 확인한다.
 * 모두 떼면 0, 가운데만 누르면 2, 양옆만 누르면 5, 모두 누르면 7이다.
 * 같은 값도 반복해서 보내므로 연속 기록을 longest_hold.c에 넣을 수 있다.
 * 측정 간격보다 짧은 누름은 놓칠 수 있다.
 */
const int LEFT_PIN = 2;
const int MIDDLE_PIN = 3;
const int RIGHT_PIN = 4;
const unsigned long SAMPLE_MS = 100;
unsigned long previousMs = 0;

void setup() {
  Serial.begin(9600);
  pinMode(LEFT_PIN, INPUT_PULLUP);
  pinMode(MIDDLE_PIN, INPUT_PULLUP);
  pinMode(RIGHT_PIN, INPUT_PULLUP);
}

void loop() {
  unsigned long now = millis();
  if (now - previousMs < SAMPLE_MS) {
    return;
  }
  previousMs = now;

  // 매번 0에서 시작해 눌린 버튼에 해당하는 비트만 켠다.
  int mask = 0;
  if (digitalRead(LEFT_PIN) == LOW)   mask |= 4;
  if (digitalRead(MIDDLE_PIN) == LOW) mask |= 2;
  if (digitalRead(RIGHT_PIN) == LOW)  mask |= 1;
  Serial.println(mask);
}
