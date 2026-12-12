#include <Arduino.h>

#define BUTTON_PIN 16 // Кнопка між GPIO 16 і GND.
#define DEBOUNCE_MS 50

int lastReading = HIGH;
int pressCount = 0;

void setup()
{
  Serial.begin(115200);
  delay(1000);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  lastReading = digitalRead(BUTTON_PIN);
  Serial.println("Presses: 0");
}

void loop()
{
  int reading = digitalRead(BUTTON_PIN);

  if (lastReading == HIGH && reading == LOW)
  {
    pressCount++;
    Serial.print("Presses: ");
    Serial.println(pressCount);
    delay(DEBOUNCE_MS);
  }
  lastReading = reading;
}
