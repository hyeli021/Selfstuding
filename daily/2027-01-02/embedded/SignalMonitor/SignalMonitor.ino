// 목표와 예상 동작: 연속으로 참인 측정 횟수 출력 (참 조건은 양의 두 자리 수)
// 배선: UNO R4 WiFi에서 가변저항 양 끝은 5V와 GND, 중앙은 A0에 연결한다.
// 100ms마다 10비트 입력을 읽고 조건을 판단한다. 초기 상태는 거짓이다.
// 시리얼 출력은 9600bps로 관찰한다. static 지역 변수는 다음 호출에도 값이 유지된다.
void setup() {
  Serial.begin(9600);
  analogReadResolution(10);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  static unsigned long lastMs = 0;
  unsigned long now = millis();
  if (now - lastMs < 100) return;
  lastMs = now;

  int x = analogRead(A0);
  bool active = x >= 10 && x < 100;
  static unsigned long streak = 0;
  streak = active ? streak + 1 : 0;
  Serial.println(streak);
}
