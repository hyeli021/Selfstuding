// 조도에 따라 상태를 유지하는 자동 조명
// 5V에서 CdS, A0, 10 kΩ, GND 순으로 연결합니다. LED는 D9입니다.

bool on = false;

void setup() {
  Serial.begin(9600);
  pinMode(9, OUTPUT);
}

void loop() {
  int x = analogRead(A0);
  // 이 배선에서는 어두울수록 x가 작아집니다.
  if (x < 450) on = true;
  else if (x > 550) on = false;
  digitalWrite(9, on ? HIGH : LOW);
  Serial.println(x);
  delay(100);
}
