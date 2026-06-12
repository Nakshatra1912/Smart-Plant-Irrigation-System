#define BLYNK_TEMPLATE_ID "TMPL37r4GvdYr"
#define BLYNK_TEMPLATE_NAME "Moisture Monitoring"
#define BLYNK_AUTH_TOKEN "7ovqw6eVDpJIY_8L65wYmUe88TACysko"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

// WiFi Credentials
char ssid[] = "iPhone";
char pass[] = "nakshu19";

//Soil Moisture Sensor
#define MOISTURE_PIN A0

// Relay Pin
#define LIGHT_PIN D3
#define PUMP_PIN D1

// Blynk Virtual Pins
#define VPIN_MOISTURE V2
#define VPIN_LIGHT V3
#define VPIN_PUMP V5

void setup()
{
  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, LOW);

  pinMode(LIGHT_PIN, OUTPUT);
  digitalWrite(LIGHT_PIN, HIGH);

  Serial.begin(9600);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Blynk.syncVirtual(V5);
}

// Light Button
BLYNK_WRITE(V3)
{
  int state = param.asInt();
  digitalWrite(LIGHT_PIN, state);

  Serial.print("Light: ");
  Serial.println(state);
}

// Pump Button
BLYNK_WRITE(V5)
{
  int state = param.asInt();

  if(state == 1)
  {
    digitalWrite(PUMP_PIN, LOW);   // ON
    Serial.println("Pump ON");
  }
  else
  {
    digitalWrite(PUMP_PIN, HIGH);  // OFF
    Serial.println("Pump OFF");
  }
}

void loop()
{
  Blynk.run();

  int sensorValue = analogRead(MOISTURE_PIN);

  int moistureValue = map(sensorValue, 1023, 0, 0, 100);

  Serial.print("Moisture: ");
  Serial.println(moistureValue);

  Blynk.virtualWrite(VPIN_MOISTURE, moistureValue);

  delay(1000);
}