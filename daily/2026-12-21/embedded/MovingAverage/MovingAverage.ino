/*
 * 학습 목표
 *   가변저항을 읽어 최근 8개 값의 이동 평균으로 짧은 흔들림을 완화한다.
 *   원형 배열을 이용해 매번 8개를 다시 더하지 않고 합계를 갱신한다.
 *
 * 배선과 관찰 방법 (Arduino UNO R4 WiFi)
 *   10 kΩ 가변저항 양 끝을 5V와 GND에, 가운데 단자를 A0에 연결한다.
 *   시리얼 플로터를 9600 bps로 열고 손잡이를 빠르게 돌려 본다.
 *   raw는 즉시 변하고 avg는 약 0.8초에 걸쳐 새 값에 가까워진다.
 *   0을 8번 읽은 직후 1023이 들어오면 첫 평균은 1023 / 8 = 127이다.
 *   반대로 전원을 켠 직후에는 첫 값 하나만으로 평균을 계산한다.
 */

const int WINDOW_SIZE = 8;
const unsigned long INTERVAL_MS = 100;
int samples[WINDOW_SIZE] = {};
int nextIndex = 0;
int countUsed = 0;
int sum = 0;
unsigned long lastSampleMs = 0;

int updateAverage(int raw) {
  // 처음에는 비어 있는 칸의 값이 0이고, 한 바퀴 뒤부터는 가장 오래된 값이다.
  sum -= samples[nextIndex];
  samples[nextIndex] = raw;
  sum += raw;
  nextIndex = (nextIndex + 1) % WINDOW_SIZE;

  if (countUsed < WINDOW_SIZE) {
    ++countUsed;
  }
  return sum / countUsed;  // 정수 평균이므로 소수점 아래는 버린다.
}

void setup() {
  Serial.begin(9600);
  analogReadResolution(10);  // 0~1023
}

void loop() {
  unsigned long now = millis();
  // 부호 없는 정수의 차를 쓰면 millis()가 0으로 돌아가도 경과 시간을 구할 수 있다.
  if (now - lastSampleMs < INTERVAL_MS) {
    return;
  }
  lastSampleMs = now;

  int raw = analogRead(A0);
  int average = updateAverage(raw);
  Serial.print("raw:");
  Serial.print(raw);
  Serial.print('\t');
  Serial.print("avg:");
  Serial.println(average);
}
