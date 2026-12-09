#include <Arduino.h>

// Фоторезистор між 3V3 і GPIO 4, резистор 10 кОм між GPIO 4 і GND.
// На світлі опір фоторезистора падає, і напруга на GPIO 4 зростає.
#define ADC_PIN 4
// Світлодіод: анод через 220 Ом до GPIO 15, катод до GND.
#define LED_PIN 15

#define VREF_MV 3100
#define ADC_RESOLUTION 4095
#define VOLTAGE_THRESHOLD 2800 // вище порогу світлодіод світить, нижче гасне

int getVoltage(int adcValue)
{
  return (adcValue * VREF_MV) / ADC_RESOLUTION;
}

void setup()
{
  // Серійний монітор на 115200 бод
  Serial.begin(115200);
  analogReadResolution(12); // АЦП 12 біт (0–4095)
  pinMode(LED_PIN, OUTPUT); // пін світлодіода як вихід

  Serial.println("Everything is set up and ready to go!");
  analogSetAttenuation(ADC_11db);
}

void loop()
{
  int adcValue = analogRead(ADC_PIN); // сире значення АЦП
  int voltage = getVoltage(adcValue); // напруга за формулою, мВ

  int voltage_mv = analogReadMilliVolts(ADC_PIN);

  bool ledOn = voltage_mv > VOLTAGE_THRESHOLD;

  Serial.printf("ADC value %d, Voltage %d mV, Millivolts %d, LED %s\n", adcValue, voltage, voltage_mv, ledOn ? "ON" : "OFF");

  if (ledOn)
  {
    digitalWrite(LED_PIN, HIGH); // світло: вмикаємо
  }
  else
  {
    digitalWrite(LED_PIN, LOW); // темніше: гасимо
  }

  delay(200);
}
