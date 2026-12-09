#include <Arduino.h>

#define LED_OUT 15

// Зелений підключений до GND і світиться при HIGH.
// Червоний підключений до 3V3 і світиться при LOW.
// Кожен світлодіод з'єднаний з GPIO 15 через свій резистор 220 Ом.
void showLed(uint8_t level, const char *color)
{
  digitalWrite(LED_OUT, level);
  Serial.print(color);
  Serial.println(" ON");
  delay(1000);
}

void setup()
{
  Serial.begin(115200);
  pinMode(LED_OUT, OUTPUT);
}

void loop()
{
  showLed(HIGH, "GREEN");
  showLed(LOW, "RED");
}
