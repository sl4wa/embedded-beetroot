#include <Arduino.h>

// Потенціометр 10 кОм між 3V3 і GND, повзунок на GPIO4.
#define ADC_PIN 4
#define VREF 3.10f // приблизна верхня межа діапазону при 11 дБ, В
#define ADC_MAX 4095
#define SAMPLE_COUNT 16
#define INTERVAL_MS 500

void setup()
{
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
}

void loop()
{
  static unsigned long previousMillis = millis();
  static int sampleCount = 0;
  static int rawSum = 0;
  static int calibratedSumMv = 0;

  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis < INTERVAL_MS)
    return;

  previousMillis = currentMillis;
  rawSum += analogRead(ADC_PIN);
  calibratedSumMv += analogReadMilliVolts(ADC_PIN);
  sampleCount++;

  if (sampleCount < SAMPLE_COUNT)
    return;

  float raw = (float)rawSum / SAMPLE_COUNT;
  float voltage = raw * VREF / ADC_MAX;
  float calibrated = (float)calibratedSumMv / SAMPLE_COUNT / 1000;

  Serial.printf("RAW: %.4f, Calc: %.3f V, Cal: %.3f V\n", raw, voltage, calibrated);

  sampleCount = 0;
  rawSum = 0;
  calibratedSumMv = 0;
}
