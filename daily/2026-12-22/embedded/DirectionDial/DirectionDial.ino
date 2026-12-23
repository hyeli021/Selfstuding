// 목표: 가변저항으로 방향각을 흉내 내고, 0도 경계를 넘는 구간을 판별한다.
// UNO R4 WiFi에서 가변저항 양 끝은 5V와 GND, 가운데는 A0에 연결한다.
// 시리얼 모니터(9600bps)에 0~359가 표시된다. 350~359도와 0~10도에서만
// 내장 LED가 켜진다. 실제 방위를 측정하는 나침반은 아니다.
void setup() {
  Serial.begin(9600);
  analogReadResolution(10);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  int angle = analogRead(A0) * 360L / 1024;
  // 북쪽 구간은 숫자 축의 양 끝에 있으므로 OR로 묶는다.
  bool north = angle >= 350 || angle <= 10;
  digitalWrite(LED_BUILTIN, north ? HIGH : LOW);
  Serial.println(angle);
  delay(100);
}
