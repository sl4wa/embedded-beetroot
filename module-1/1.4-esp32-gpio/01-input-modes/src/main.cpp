#include <Arduino.h>

#define GPIO_IN_15 15
#define GPIO_IN_16 16
#define GPIO_IN_17 17

const char *level(uint8_t pin)
{
  return digitalRead(pin) ? "HIGH" : "LOW";
}

void setup()
{
  // Ініціалізація послідовного інтерфейсу для відладки
  Serial.begin(115200);
  delay(1000); // Очікування стабілізації Serial

  pinMode(GPIO_IN_15, INPUT);          // вхід без підтяжки
  pinMode(GPIO_IN_16, INPUT_PULLUP);   // підтяжка до живлення
  pinMode(GPIO_IN_17, INPUT_PULLDOWN); // підтяжка до землі
}

void loop()
{
  Serial.printf("GPIO 15: %s\n", level(GPIO_IN_15));
  Serial.printf("GPIO 16: %s\n", level(GPIO_IN_16));
  Serial.printf("GPIO 17: %s\n", level(GPIO_IN_17));

  delay(2000);
}
