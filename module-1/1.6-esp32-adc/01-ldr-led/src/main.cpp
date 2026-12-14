#include <Arduino.h>

// Фоторезистор між 3V3 і GPIO 4, резистор 10 кОм між GPIO 4 і GND.
// На світлі опір фоторезистора падає, і напруга на GPIO 4 зростає.
#define ADC_PIN 4
// Світлодіод: анод через 220 Ом до GPIO 15, катод до GND.
#define LED_PIN 15

#define VREF_MV 3100           // верхня межа діапазону при 11 дБ, мВ
#define ADC_RESOLUTION 4095    // максимальне значення 12-бітного АЦП
#define VOLTAGE_THRESHOLD 2400 // нижче цієї напруги, мВ, світлодіод світиться
#define READ_INTERVAL_MS 100   // період зчитування АЦП

unsigned long previousMillis = 0; // час останнього зчитування

// Напруга за формулою: RAW / 4095 * 3100 мВ
int getVoltage(int adcValue)
{
  return (adcValue * VREF_MV) / ADC_RESOLUTION;
}

// Відносна похибка обчисленої напруги щодо каліброваної, %
float getErrorPercent(int calculatedMv, int calibratedMv)
{
  if (calibratedMv == 0)
  {
    return 0.0; // захист від ділення на нуль
  }
  return (calculatedMv - calibratedMv) * 100.0 / calibratedMv;
}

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

    int adcValue = analogRead(ADC_PIN);               // сире значення АЦП
    int calculatedMv = getVoltage(adcValue);          // напруга за формулою
    int calibratedMv = analogReadMilliVolts(ADC_PIN); // напруга з калібруванням
    float errorPercent = getErrorPercent(calculatedMv, calibratedMv);

    bool ledOn = calibratedMv < VOLTAGE_THRESHOLD;
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);

    Serial.printf("RAW: %d, Calc: %d mV, Cal: %d mV, Error: %+.2f%%, LED: %s\n",
                  adcValue, calculatedMv, calibratedMv, errorPercent,
                  ledOn ? "ON" : "OFF");
  }
}
