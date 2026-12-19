// 가변저항 입력값 500으로 LED 제어
// 가변저항의 양 끝은 5V와 GND, 가운데는 A0, LED는 D11

void setup() {
  Serial.begin(9600);
  pinMode(11, OUTPUT);
}

void loop() {
  int value = analogRead(A0);
  Serial.print("ADC = ");
  Serial.println(value);
  digitalWrite(11, value >= 500 ? HIGH : LOW);
  delay(100);
}
