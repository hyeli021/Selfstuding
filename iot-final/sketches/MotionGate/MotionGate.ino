// 버튼을 누른 동안만 PIR 신호 표시
// D2는 내부 풀업 버튼, D7은 PIR OUT

void setup() {
  Serial.begin(9600);
  pinMode(2, INPUT_PULLUP);
  pinMode(7, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  bool pressed = digitalRead(2) == LOW;
  bool motion = digitalRead(7) == HIGH;
  digitalWrite(LED_BUILTIN, pressed && motion ? HIGH : LOW);
  Serial.println(pressed && motion);
  delay(100);
}
