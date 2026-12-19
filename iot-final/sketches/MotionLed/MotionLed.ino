// PIR 움직임 신호를 LED에 표시
// PIR OUT D7, 출력은 내장 LED

void setup() {
  Serial.begin(9600);
  pinMode(7, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  int motion = digitalRead(7);
  digitalWrite(LED_BUILTIN, motion);
  Serial.println(motion);
  delay(100);
}
