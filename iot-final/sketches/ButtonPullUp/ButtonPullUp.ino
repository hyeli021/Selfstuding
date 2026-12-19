// 내부 풀업 버튼으로 LED 켜기
// D2와 GND 사이에 버튼 연결

void setup() {
  Serial.begin(9600);
  pinMode(2, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  int value = digitalRead(2);
  digitalWrite(LED_BUILTIN, value == LOW ? HIGH : LOW);
  Serial.println(value);
  delay(100);
}
