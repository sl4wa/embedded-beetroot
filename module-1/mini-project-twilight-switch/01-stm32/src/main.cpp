#include <Arduino.h>

#define ADC_PIN PA2
#define RELAY_PIN PB9

#define VREF 3300 // номінальна напруга живлення, мВ
#define ADC_MAX 4095

// Пороги гістерезису, мВ
#define THRESHOLD_DARK 1500
#define THRESHOLD_LIGHT 1700
#define READ_INTERVAL_MS 100

bool relayOn = false;

void setup()
{
  Serial.begin(115200);
  analogReadResolution(12);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);
}

void loop()
{
  static unsigned long previousMillis = millis() - READ_INTERVAL_MS;
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis < READ_INTERVAL_MS)
    return;

  previousMillis = currentMillis;
  int raw = analogRead(ADC_PIN);
  int voltageMv = (long)raw * VREF / ADC_MAX;

  if (voltageMv < THRESHOLD_DARK)
    relayOn = true;
  else if (voltageMv > THRESHOLD_LIGHT)
    relayOn = false;
  digitalWrite(RELAY_PIN, relayOn);

  Serial.print("RAW: ");
  Serial.print(raw);
  Serial.print(", ADC: ");
  Serial.print(voltageMv);
  Serial.print(" mV, Relay: ");
  Serial.println(relayOn ? "ON" : "OFF");
}
