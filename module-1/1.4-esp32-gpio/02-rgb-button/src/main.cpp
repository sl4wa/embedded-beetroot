#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define BUTTON_PIN 0
#define RGB_LED_48 48

Adafruit_NeoPixel led(1, RGB_LED_48, NEO_GRB + NEO_KHZ800);

uint8_t colorIndex = 0;
bool lastButtonState = HIGH;

bool buttonState;

void setup()
{
  Serial.begin(115200);
  delay(1000);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  led.begin();
  led.setBrightness(30);
  led.clear();
  led.show();
}

void loop()
{
  buttonState = digitalRead(BUTTON_PIN);

  if (lastButtonState == HIGH && buttonState == LOW)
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

  lastButtonState = buttonState;
}
