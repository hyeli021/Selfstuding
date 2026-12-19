// DHT11 온습도 측정과 조건부 점멸
// DHT11 DATA D2, LED D10

#include <DHT.h>

DHT dht(2, DHT11);

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(10, OUTPUT);
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (isnan(h) || isnan(t)) {
    Serial.println("DHT read failed");
  } else {
    Serial.print(h);
    Serial.print("%, ");
    Serial.print(t);
    Serial.println(" C");
    if (t >= 26 || h >= 70) {
      digitalWrite(10, HIGH);
      delay(100);
      digitalWrite(10, LOW);
      delay(100);
    }
  }
  delay(2000);
}
