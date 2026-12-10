#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

// Зелений світлодіод: 3V3 -> 220 Ом -> анод, катод -> GPIO 15.
// Open-drain: LOW з'єднує катод з GND і світлодіод світить, HIGH відпускає пін.
#define LED_PIN 15

#define EXT_BUTTON_PIN 16 // зовнішня кнопка між GPIO 16 і GND
#define BOOT_BUTTON_PIN 0 // вбудована кнопка BOOT
#define RGB_LED_48 48     // вбудований RGB

#define SLOW_BLINK_MS 500
#define FAST_BLINK_MS 100

Adafruit_NeoPixel led(1, RGB_LED_48, NEO_GRB + NEO_KHZ800);

uint8_t colorIndex = 0;    // Індекс кольору (0 - зелений, 1 - червоний, 2 - синій)
bool lastBootState = HIGH; // попередній стан BOOT
bool lastExtState = HIGH;  // попередній стан зовнішньої кнопки

int blinkDelay = 0; // 0: не блимає до першого натискання

void setup()
{
  // Ініціалізація послідовного інтерфейсу для відладки
  Serial.begin(115200);
  delay(1000); // Очікування стабілізації Serial

  pinMode(LED_PIN, OUTPUT_OPEN_DRAIN);
  digitalWrite(LED_PIN, HIGH); // світлодіод вимкнений

  pinMode(EXT_BUTTON_PIN, INPUT_PULLUP);
  pinMode(BOOT_BUTTON_PIN, INPUT_PULLUP);

  // Ініціалізація RGB світлодіода
  led.begin();
  led.setBrightness(30);
  led.clear();
  led.show();
}

void loop()
{
  // Зовнішня кнопка: перше натискання - повільно, далі по черзі
  bool extState = digitalRead(EXT_BUTTON_PIN);
  if (lastExtState == HIGH && extState == LOW)
  {
    blinkDelay = (blinkDelay == SLOW_BLINK_MS) ? FAST_BLINK_MS : SLOW_BLINK_MS;
    Serial.println(blinkDelay == SLOW_BLINK_MS ? "SLOW" : "FAST");

    // Антибрязкіт
    delay(50);
  }
  lastExtState = extState;

  // BOOT: колір RGB по колу
  bool bootState = digitalRead(BOOT_BUTTON_PIN);
  if (lastBootState == HIGH && bootState == LOW)
  {
    switch (colorIndex)
    {
    case 0:
      led.setPixelColor(0, led.Color(0, 255, 0));
      Serial.println("GREEN");
      break;

    case 1:
      led.setPixelColor(0, led.Color(255, 0, 0));
      Serial.println("RED");
      break;

    case 2:
      led.setPixelColor(0, led.Color(0, 0, 255));
      Serial.println("BLUE");
      break;
    }

    led.show();

    colorIndex = (colorIndex + 1) % 3;

    // Антибрязкіт
    delay(50);
  }
  lastBootState = bootState;

  // Блимання після першого натискання зовнішньої кнопки
  if (blinkDelay > 0)
  {
    digitalWrite(LED_PIN, LOW); // світить
    delay(blinkDelay);
    digitalWrite(LED_PIN, HIGH); // не світить
    delay(blinkDelay);
  }
}
