#include <Arduino.h>

// Потенціометр 10 кОм між 3V3 і GND, повзунок на PA2.
#define ADC_PIN PA2
#define VREF 3.3f // номінальна напруга живлення, В
#define ADC_MAX 4095
#define SAMPLE_COUNT 16
#define INTERVAL_MS 500

void setup()
{
  Serial.begin(115200);
  analogReadResolution(12);
}

void loop()
{
  static unsigned long previousMillis = millis();
  static int sampleCount = 0;
  static int rawSum = 0;

  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis < INTERVAL_MS)
    return;

  previousMillis = currentMillis;
  rawSum += analogRead(ADC_PIN);
  sampleCount++;

  if (sampleCount < SAMPLE_COUNT)
    return;

  float raw = (float)rawSum / SAMPLE_COUNT;
  float voltage = raw * VREF / ADC_MAX;

  Serial.print("RAW: ");
  Serial.print(raw, 4);
  Serial.print(", Calc: ");
  Serial.print(voltage, 3);
  Serial.println(" V");

  sampleCount = 0;
  rawSum = 0;
}
