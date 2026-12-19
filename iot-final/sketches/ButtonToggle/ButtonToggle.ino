// 버튼 상태 변화와 디바운싱으로 한 번씩 반전
// D2와 GND 사이에 버튼 연결

int previousReading = HIGH;
int stable = HIGH;
unsigned long changedAt = 0;
bool on = false;

void setup() {
  Serial.begin(9600);
  pinMode(2, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  int reading = digitalRead(2);
  unsigned long now = millis();
  if (reading != previousReading) {
    previousReading = reading;
    changedAt = now;
  }
  if (now - changedAt > 50 && reading != stable) {
    stable = reading;
    if (stable == LOW) {
      on = !on;
      digitalWrite(LED_BUILTIN, on ? HIGH : LOW);
      Serial.println(on);
    }
  }
}
