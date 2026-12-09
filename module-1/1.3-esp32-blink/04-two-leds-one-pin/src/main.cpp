#include <Arduino.h>

#define LED_OUT 15

// Зелений до GND, червоний до 3V3. Кожен має свій резистор 220 Ом.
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
