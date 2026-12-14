#include <Arduino.h>

// Фоторезистор між 3V3 і GPIO 4, резистор 10 кОм між GPIO 4 і GND.
#define ADC_PIN 4
// Світлодіод: анод через 220 Ом до GPIO 15, катод до GND.
#define LED_PIN 15

#define VREF_MV 3100 // верхня межа діапазону при 11 дБ, мВ
#define ADC_RESOLUTION 4095
#define VOLTAGE_THRESHOLD 2400
#define READ_INTERVAL_MS 100

unsigned long previousMillis = 0;

int getVoltage(int adcValue)
{
  return (adcValue * VREF_MV) / ADC_RESOLUTION;
}

float getErrorPercent(int calculatedMv, int calibratedMv)
{
  if (calibratedMv == 0)
  {
    return 0.0;
  }
  return (calculatedMv - calibratedMv) * 100.0 / calibratedMv;
}

void setup()
{
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
  pinMode(LED_PIN, OUTPUT);

  Serial.println("Everything is set up and ready to go!");
}

void loop()
{
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= READ_INTERVAL_MS)
  {
    previousMillis = currentMillis;

    int adcValue = analogRead(ADC_PIN);
    int calculatedMv = getVoltage(adcValue);
    int calibratedMv = analogReadMilliVolts(ADC_PIN);
    float errorPercent = getErrorPercent(calculatedMv, calibratedMv);

    bool ledOn = calibratedMv < VOLTAGE_THRESHOLD;
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);

    Serial.printf("RAW: %d, Calc: %d mV, Cal: %d mV, Error: %+.2f%%, LED: %s\n",
                  adcValue, calculatedMv, calibratedMv, errorPercent,
                  ledOn ? "ON" : "OFF");
  }
}
