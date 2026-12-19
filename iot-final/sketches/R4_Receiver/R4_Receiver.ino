// UDP 명령 수신과 LED 제어
// 보드 A · 내장 LED D13, 외부 LED D9, AP 수신 포트 4210

/*
 * [보드 A] 수신 측 (제어당하는 보드) - Arduino UNO R4 WiFi
 * - 자체 WiFi AP(핫스팟)를 만들고 UDP 4210 포트로 명령을 받습니다.
 * - 지원 명령:
 *     LED_ON          : 내장 LED(D13) 켜기
 *     LED_OFF         : 내장 LED 끄기
 *     TOGGLE          : 내장 LED 토글
 *     PWM:<0~255>     : D9 핀 PWM 출력 (LED 밝기, 모터 속도 등)
 *     PING            : 연결 확인
 * - 명령을 처리한 뒤 송신 측에 "OK:..." 또는 "ERR:..." 응답을 돌려줍니다.
 */

#include <WiFiS3.h>
#include <WiFiUdp.h>
#include "arduino_secrets.h"

char ssid[] = SECRET_SSID;
char pass[] = SECRET_PASS;

// ---- AP 설정 (송신 측 코드와 반드시 동일하게) ----

const unsigned int LOCAL_PORT = 4210;

// ---- 출력 핀 ----
const int LED_PIN = LED_BUILTIN;   // UNO R4는 D13
const int PWM_PIN = 9;             // PWM 가능 핀: 3, 5, 6, 9, 10, 11

WiFiUDP Udp;
char packetBuffer[64];
bool ledState = false;

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000);   // 시리얼 모니터 대기 (최대 3초)
      // !Serial : 시리얼 모니터가 연결되면 while 구문 빠져 나옴.
      // millis() < 3000 : 3초 대기, PC없이 전원만 연결했을 때 빠져나오기 위해 사용.

  pinMode(LED_PIN, OUTPUT);
  pinMode(PWM_PIN, OUTPUT);

  if (WiFi.status() == WL_NO_MODULE) {
    Serial.println("WiFi 모듈과 통신 실패!");
    while (true);
  }

  String fv = WiFi.firmwareVersion();
  if (fv < WIFI_FIRMWARE_LATEST_VERSION) {
    Serial.println("WiFi 펌웨어 업데이트를 권장합니다.");
  }

  // AP의 IP 주소를 고정 (송신 측이 이 주소로 보냄)
  WiFi.config(IPAddress(192, 168, 4, 1));

  Serial.print("AP 생성 중: ");
  Serial.println(ssid);
  int status = WiFi.beginAP(ssid, pass);
  if (status != WL_AP_LISTENING) {
    Serial.println("AP 생성 실패!");
    while (true);
  }

  delay(5000);  // AP가 안정될 때까지 대기

  Serial.print("AP IP 주소: ");
  Serial.println(WiFi.localIP());

  Udp.begin(LOCAL_PORT);
  Serial.print("UDP 수신 대기 포트: ");
  Serial.println(LOCAL_PORT);
}

void loop() {
  int packetSize = Udp.parsePacket();
  if (packetSize > 0) {
    int len = Udp.read(packetBuffer, sizeof(packetBuffer) - 1);
    if (len < 0) len = 0;
    packetBuffer[len] = '\0';

    String cmd = String(packetBuffer);
    cmd.trim();

    Serial.print("수신 [");
    Serial.print(Udp.remoteIP());
    Serial.print("]: ");
    Serial.println(cmd);

    String reply = handleCommand(cmd);

    // 보낸 쪽(IP/포트)으로 응답 전송
    Udp.beginPacket(Udp.remoteIP(), Udp.remotePort());
    Udp.print(reply);
    Udp.endPacket();
  }
}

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
