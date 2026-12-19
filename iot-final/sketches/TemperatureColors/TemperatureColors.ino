// 온도 구간에 따라 LED 색 선택
// DHT11 DATA D2, 파랑 D9, 초록 D10, 빨강 D11

#include <DHT.h>

DHT dht(2, DHT11);

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);
}

void loop() {
  float t = dht.readTemperature();
  if (isnan(t)) Serial.println("DHT read failed");
  else Serial.println(t);
  digitalWrite(9, t < 18 ? HIGH : LOW);
  digitalWrite(10, t >= 18 && t < 25 ? HIGH : LOW);
  digitalWrite(11, t >= 25 ? HIGH : LOW);
  delay(2000);
}
