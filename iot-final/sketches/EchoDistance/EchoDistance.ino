// 초음파 왕복 시간으로 거리 계산
// TRIG D6, ECHO D7, 표시 LED D9

const int trig = 6;
const int echo = 7;

void setup() {
  Serial.begin(9600);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(9, OUTPUT);
}

void loop() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  unsigned long duration = pulseIn(echo, HIGH, 30000UL);
  if (duration == 0) {
    digitalWrite(9, LOW);
    Serial.println("No echo");
  } else {
    float cm = duration * 0.034f / 2.0f;
    Serial.println(cm, 1);
    digitalWrite(9, cm <= 20 ? HIGH : LOW);
  }
  delay(100);
}
