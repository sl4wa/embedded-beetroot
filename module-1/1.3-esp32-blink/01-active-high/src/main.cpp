#include <Arduino.h>

// Світлодіоди підключені анодом через 220 Ом до GPIO, а катодом до GND.
// Тому світлодіод світиться, коли на виході HIGH (3.3 В), і гасне при LOW (0 В).
#define GREEN_OUT 17
#define RED_OUT 16
#define BLUE_OUT 15

#define LED_ON HIGH
#define LED_OFF LOW

void setupLed(uint8_t pin)
{
  pinMode(pin, OUTPUT);
  digitalWrite(pin, LED_OFF);
}

void blinkLed(uint8_t pin, const char *color)
{
  digitalWrite(pin, LED_ON);
  Serial.print(color);
  Serial.println(" ON");
  delay(1000);
  digitalWrite(pin, LED_OFF);
  Serial.print(color);
  Serial.println(" OFF");
}

void setup()
{
  Serial.begin(115200);
  setupLed(GREEN_OUT);
  setupLed(RED_OUT);
  setupLed(BLUE_OUT);
}

void loop()
{
  blinkLed(GREEN_OUT, "GREEN");
  blinkLed(RED_OUT, "RED");
  blinkLed(BLUE_OUT, "BLUE");
}
