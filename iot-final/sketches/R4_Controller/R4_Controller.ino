// 버튼과 가변저항으로 UDP 명령 전송
// 보드 B · D2 버튼을 GND에 연결, 가변저항 A0, 응답 포트 4211

/*
 * [보드 B] 송신 측 (제어하는 보드) - Arduino UNO R4 WiFi
 * - 보드 A가 만든 AP에 접속해서 UDP로 명령을 보냅니다.
 * - 입력:
 *     D2 버튼 (GND와 연결, 내부 풀업 사용) -> 누를 때마다 "TOGGLE"
 *     A0 가변저항                          -> 값이 바뀌면 "PWM:<0~255>"
 *     시리얼 모니터에 직접 입력한 문자열   -> 그대로 전송 (예: LED_ON)
 */

#include <WiFiS3.h>
#include <WiFiUdp.h>
#include "arduino_secrets.h"

char ssid[] = SECRET_SSID;
char pass[] = SECRET_PASS;

// ---- 보드 A와 동일하게 ----

IPAddress targetIP(192, 168, 4, 1);
const unsigned int TARGET_PORT = 4210;
const unsigned int LOCAL_PORT  = 4211;

// ---- 입력 핀 ----
const int BUTTON_PIN = 2;
const int POT_PIN    = A0;

WiFiUDP Udp;
char replyBuffer[64];

int lastButton = HIGH;
unsigned long lastDebounce = 0;
int lastPwm = -1;
unsigned long lastPotSend = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  if (WiFi.status() == WL_NO_MODULE) {
    Serial.println("WiFi 모듈과 통신 실패!");
    while (true);
  }

  connectWiFi();
  Udp.begin(LOCAL_PORT);
  sendCommand("PING");
}

void loop() {
  // 1) 연결이 끊기면 재접속
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("연결 끊김 - 재접속 시도");
    connectWiFi();
    Udp.begin(LOCAL_PORT);
  }

  // 2) 버튼: 눌리는 순간(HIGH->LOW)만 감지, 50ms 디바운스
  int reading = digitalRead(BUTTON_PIN);
  if (reading != lastButton && millis() - lastDebounce > 50) {
    lastDebounce = millis();
    if (reading == LOW) {
      sendCommand("TOGGLE");
    }
    lastButton = reading;
  }

  // 3) 가변저항: 값이 일정 이상 바뀌었을 때만, 최대 20Hz로 전송
  if (millis() - lastPotSend > 50) {
    int pwm = map(analogRead(POT_PIN), 0, 1023, 0, 255);
    if (abs(pwm - lastPwm) >= 3) {
      lastPwm = pwm;
      sendCommand("PWM:" + String(pwm));
    }
    lastPotSend = millis();
  }

  // 4) 시리얼 모니터 입력을 그대로 전송
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    line.trim();
    if (line.length() > 0) sendCommand(line);
  }

  // 5) 보드 A의 응답 수신
  int packetSize = Udp.parsePacket();
  if (packetSize > 0) {
    int len = Udp.read(replyBuffer, sizeof(replyBuffer) - 1);
    if (len < 0) len = 0;
    replyBuffer[len] = '\0';
    Serial.print("응답: ");
    Serial.println(replyBuffer);
  }
}

void connectWiFi() {
  Serial.print("접속 중: ");
  Serial.println(ssid);

  while (WiFi.begin(ssid, pass) != WL_CONNECTED) {
    Serial.println("  실패, 3초 후 재시도");
    delay(3000);
  }

  // UNO R4는 접속 직후 IP가 0.0.0.0일 수 있어서 IP 할당까지 대기
  while (WiFi.localIP() == IPAddress(0, 0, 0, 0)) {
    delay(200);
  }

  Serial.print("접속 완료, 내 IP: ");
  Serial.println(WiFi.localIP());
}

void sendCommand(const String &cmd) {
  Udp.beginPacket(targetIP, TARGET_PORT);
  Udp.print(cmd);
  Udp.endPacket();
  Serial.print("전송: ");
  Serial.println(cmd);
}
