#include <Arduino.h>

// Фоторезистор між 3V3 і GPIO 4, резистор 10 кОм між GPIO 4 і GND.
#define ADC_PIN 4
// Світлодіод: анод через 220 Ом до GPIO 15, катод до GND.
#define LED_PIN 15

#define VOLTAGE_THRESHOLD 2400
#define READ_INTERVAL_MS 100

unsigned long previousMillis = 0;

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

    int calibratedMv = analogReadMilliVolts(ADC_PIN);

    bool ledOn = calibratedMv < VOLTAGE_THRESHOLD;
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);

    Serial.printf("Cal: %d mV, LED: %s\n", calibratedMv, ledOn ? "ON" : "OFF");
  }
}
