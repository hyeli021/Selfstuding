// 외부 풀다운과 풀업 버튼의 입력 비교
// D2는 외부 풀다운, D3는 외부 풀업으로 구성합니다.

void setup() {
  Serial.begin(9600);
  pinMode(2, INPUT);
  pinMode(3, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  int a = digitalRead(2);
  int b = digitalRead(3);
  Serial.print(a);
  Serial.print(",");
  Serial.println(b);
  // 서로 반대 방식이므로 판독값이 같을 때 한쪽만 눌린 상태입니다.
  digitalWrite(LED_BUILTIN, a == b ? HIGH : LOW);
  delay(100);
}
