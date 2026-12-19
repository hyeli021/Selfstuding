// 가변저항으로 두 LED 밝기를 반대로 조절
// A0 가변저항, D9와 D11에 각각 전류 제한 저항과 LED 연결

void setup() {
  Serial.begin(9600);
  pinMode(9, OUTPUT);
  pinMode(11, OUTPUT);
}

void loop() {
  int raw = analogRead(A0);
  int pwm = map(raw, 0, 1023, 0, 255);
  analogWrite(9, pwm);
  analogWrite(11, 255 - pwm);
  Serial.print("PWM = ");
  Serial.print(pwm);
  Serial.print(", duty (%) = ");
  Serial.println(map(pwm, 0, 255, 0, 100));
  delay(100);
}
