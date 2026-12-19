// 두 라인 센서의 흑백 조합 판독
// 왼쪽 D8, 오른쪽 D7. 검정이 HIGH인 모듈은 black을 HIGH로 변경합니다.

const int black = LOW;

void setup() {
  Serial.begin(9600);
  pinMode(8, INPUT);
  pinMode(7, INPUT);
}

void loop() {
  bool leftBlack = digitalRead(8) == black;
  bool rightBlack = digitalRead(7) == black;
  if (leftBlack == rightBlack) Serial.println("F");
  else if (leftBlack) Serial.println("L");
  else Serial.println("R");
  delay(100);
}
