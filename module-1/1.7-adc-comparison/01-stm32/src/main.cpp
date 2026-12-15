#include <Arduino.h>

// Потенціометр 10 кОм між 3V3 і GND, повзунок на PA2.
#define ADC_PIN PA2
#define VREF 3.3f           // номінальна напруга живлення, В
#define ADC_MAX 4095        // максимальний код 12-бітного АЦП
#define SAMPLE_COUNT 16     // кількість відліків для усереднення
#define INTERVAL_MS 500     // інтервал між відліками, мс

void setup()
{
  Serial.begin(115200);
  analogReadResolution(12);
}

void loop()
{
  int rawSum = 0;
  for (int i = 0; i < SAMPLE_COUNT; i++)
  {
    delay(INTERVAL_MS);
    rawSum += analogRead(ADC_PIN);
  }

  float raw = (float)rawSum / SAMPLE_COUNT;
  float voltage = raw * VREF / ADC_MAX;

  Serial.print("RAW: ");
  Serial.print(raw, 4);
  Serial.print(", Calc: ");
  Serial.print(voltage, 3);
  Serial.println(" V");
}
