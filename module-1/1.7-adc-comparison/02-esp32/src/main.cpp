#include <Arduino.h>

// Потенціометр 10 кОм між 3V3 і GND, повзунок на GPIO4.
#define ADC_PIN 4
#define VREF 3.10f          // приблизна верхня межа діапазону при 11 дБ, В
#define ADC_MAX 4095        // максимальний код 12-бітного АЦП
#define SAMPLE_COUNT 16     // кількість відліків для усереднення
#define INTERVAL_MS 500     // інтервал між відліками, мс

void setup()
{
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
}

void loop()
{
  int rawSum = 0;
  int calibratedSumMv = 0;
  for (int i = 0; i < SAMPLE_COUNT; i++)
  {
    delay(INTERVAL_MS);
    rawSum += analogRead(ADC_PIN);
    calibratedSumMv += analogReadMilliVolts(ADC_PIN);
  }

  float raw = (float)rawSum / SAMPLE_COUNT;
  float voltage = raw * VREF / ADC_MAX;
  float calibrated = (float)calibratedSumMv / SAMPLE_COUNT / 1000;

  Serial.printf("RAW: %.4f, Calc: %.3f V, Cal: %.3f V\n", raw, voltage, calibrated);
}
