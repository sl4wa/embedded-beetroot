#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

// Зелений світлодіод: 3V3 -> 220 Ом -> анод, катод -> GPIO 15.
// У режимі open-drain LOW вмикає світлодіод.
#define LED_PIN 15

#define EXT_BUTTON_PIN 16 // Кнопка між GPIO 16 і GND.
#define BOOT_BUTTON_PIN 0
#define RGB_LED_48 48

#define SLOW_BLINK_MS 500
#define FAST_BLINK_MS 100

Adafruit_NeoPixel led(1, RGB_LED_48, NEO_GRB + NEO_KHZ800);

uint8_t colorIndex = 0;
bool lastBootState = HIGH;
bool lastExtState = HIGH;

int blinkDelay = 0; // До першого натискання LED не блимає.

void setup()
{
  Serial.begin(115200);
  delay(1000);

  pinMode(LED_PIN, OUTPUT_OPEN_DRAIN);
  digitalWrite(LED_PIN, HIGH);

  pinMode(EXT_BUTTON_PIN, INPUT_PULLUP);
  pinMode(BOOT_BUTTON_PIN, INPUT_PULLUP);

  led.begin();
  led.setBrightness(30);
  led.clear();
  led.show();
}

void loop()
{
  bool extState = digitalRead(EXT_BUTTON_PIN);
  if (lastExtState == HIGH && extState == LOW)
  {
    blinkDelay = (blinkDelay == SLOW_BLINK_MS) ? FAST_BLINK_MS : SLOW_BLINK_MS;
    Serial.println(blinkDelay == SLOW_BLINK_MS ? "SLOW" : "FAST");

    delay(50);
  }
  lastExtState = extState;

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

    delay(50);
  }
  lastBootState = bootState;

  if (blinkDelay > 0)
  {
    digitalWrite(LED_PIN, LOW);
    delay(blinkDelay);
    digitalWrite(LED_PIN, HIGH);
    delay(blinkDelay);
  }
}
