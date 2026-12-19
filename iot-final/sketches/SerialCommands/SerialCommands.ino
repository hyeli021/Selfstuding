// 시리얼 모니터로 LED 명령과 응답 확인
// 내장 LED와 외부 LED D9. 줄 바꿈을 포함하여 전송합니다.

const int LED_PIN = LED_BUILTIN;
const int PWM_PIN = 9;
bool ledState = false;

String handleCommand(const String &cmd) {
  if (cmd == "LED_ON") {
    ledState = true;
    digitalWrite(LED_PIN, HIGH);
    return "OK:LED_ON";
  }
  if (cmd == "LED_OFF") {
    ledState = false;
    digitalWrite(LED_PIN, LOW);
    return "OK:LED_OFF";
  }
  if (cmd == "TOGGLE") {
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState ? HIGH : LOW);
    return ledState ? "OK:LED_ON" : "OK:LED_OFF";
  }
  if (cmd.startsWith("PWM:")) {
    int value = cmd.substring(4).toInt();
    value = constrain(value, 0, 255);
    analogWrite(PWM_PIN, value);
    return "OK:PWM=" + String(value);
  }
  if (cmd == "PING") {
    return "OK:PONG";
  }
  return "ERR:UNKNOWN_CMD";
}

void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);
  pinMode(PWM_PIN, OUTPUT);
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd.length() > 0) Serial.println(handleCommand(cmd));
  }
}
