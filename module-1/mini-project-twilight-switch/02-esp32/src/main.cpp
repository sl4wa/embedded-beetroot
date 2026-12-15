#include <Arduino.h>

#define ADC_PIN 4
#define RELAY_PIN 9

// Пороги гістерезису, мВ
#define THRESHOLD_DARK 1500
#define THRESHOLD_LIGHT 1700
#define READ_INTERVAL_MS 100

bool relayOn = false;

void setup()
{
  Serial.begin(115200);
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
  int voltageMv = analogReadMilliVolts(ADC_PIN);

  if (voltageMv < THRESHOLD_DARK)
    relayOn = true;
  else if (voltageMv > THRESHOLD_LIGHT)
    relayOn = false;
  digitalWrite(RELAY_PIN, relayOn);

  Serial.printf("ADC: %d mV, Relay: %s\n", voltageMv, relayOn ? "ON" : "OFF");
}
