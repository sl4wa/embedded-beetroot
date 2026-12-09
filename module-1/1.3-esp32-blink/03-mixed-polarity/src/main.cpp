#include <Arduino.h>

// Зелений світлодіод: анод через 220 Ом до GPIO 17, катод до GND. Світиться при HIGH.
// Червоний і синій: аноди до 3V3, катоди через 220 Ом до GPIO 16 і 15 відповідно.
// Світяться при LOW.
#define GREEN_OUT 17
#define RED_OUT 16
#define BLUE_OUT 15

uint8_t offLevel(uint8_t onLevel)
{
  return onLevel == HIGH ? LOW : HIGH;
}

void setupLed(uint8_t pin, uint8_t onLevel)
{
  pinMode(pin, OUTPUT);
  digitalWrite(pin, offLevel(onLevel));
}

void blinkLed(uint8_t pin, uint8_t onLevel, const char *color)
{
  digitalWrite(pin, onLevel);
  Serial.print(color);
  Serial.println(" ON");
  delay(1000);
  digitalWrite(pin, offLevel(onLevel));
  Serial.print(color);
  Serial.println(" OFF");
}

void setup()
{
  Serial.begin(115200);
  setupLed(GREEN_OUT, HIGH);
  setupLed(RED_OUT, LOW);
  setupLed(BLUE_OUT, LOW);
}

void loop()
{
  blinkLed(GREEN_OUT, HIGH, "GREEN");
  blinkLed(RED_OUT, LOW, "RED");
  blinkLed(BLUE_OUT, LOW, "BLUE");
}
