#include <Arduino.h>

// Фоторезистор між 3V3 і GPIO 4, резистор 10 кОм між GPIO 4 і GND.
// На світлі опір фоторезистора падає, і напруга на GPIO 4 зростає.
#define ADC_PIN 4
// Світлодіод: анод через 220 Ом до GPIO 15, катод до GND.
#define LED_PIN 15

#define VOLTAGE_THRESHOLD 2400 // нижче цієї напруги, мВ, світлодіод світиться
#define READ_INTERVAL_MS 100   // період зчитування АЦП

unsigned long previousMillis = 0; // час останнього зчитування

void setup()
{
  Serial.begin(115200);
  analogReadResolution(12);       // АЦП 12 біт (0-4095)
  analogSetAttenuation(ADC_11db); // вхідний діапазон до ~3,1 В
  pinMode(LED_PIN, OUTPUT);       // пін світлодіода як вихід

  Serial.println("Everything is set up and ready to go!");
}

void loop()
{
  // Зчитуємо раз на READ_INTERVAL_MS, не блокуючи loop
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= READ_INTERVAL_MS)
  {
    previousMillis = currentMillis;

    int calibratedMv = analogReadMilliVolts(ADC_PIN); // напруга з калібруванням

    bool ledOn = calibratedMv < VOLTAGE_THRESHOLD;
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);

    Serial.printf("Cal: %d mV, LED: %s\n", calibratedMv, ledOn ? "ON" : "OFF");
  }
}
