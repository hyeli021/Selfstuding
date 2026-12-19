// 외부 풀다운 버튼으로 LED 켜기
// 5V와 D2 사이에 버튼, D2와 GND 사이에 10 kΩ

void setup() {
  Serial.begin(9600);
  pinMode(2, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  int value = digitalRead(2);
  digitalWrite(LED_BUILTIN, value == HIGH ? HIGH : LOW);
  Serial.println(value);
  delay(100);
}
