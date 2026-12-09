#include <Arduino.h>

// Світлодіоди підключені анодом до 3V3, а катодом через 220 Ом до GPIO.
// Тому світлодіод світиться, коли на виході LOW (0 В), і гасне при HIGH (3.3 В).
#define GREEN_OUT 17
#define RED_OUT 16
#define BLUE_OUT 15

#define LED_ON LOW
#define LED_OFF HIGH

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
