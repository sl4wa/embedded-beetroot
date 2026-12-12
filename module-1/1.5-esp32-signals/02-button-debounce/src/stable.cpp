#include <Arduino.h>

#define BUTTON_PIN 16 // Кнопка між GPIO 16 і GND.
#define DEBOUNCE_MS 50

int lastReading = HIGH;
int stableState = HIGH;
unsigned long lastChangeMs = 0;
int pressCount = 0;

void setup()
{
  Serial.begin(115200);
  delay(1000);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  stableState = lastReading = digitalRead(BUTTON_PIN);
  lastChangeMs = millis();
  Serial.println("Presses: 0");
}

void loop()
{
  int reading = digitalRead(BUTTON_PIN);

  if (reading != lastReading)
  {
    lastReading = reading;
    lastChangeMs = millis();
  }

  // Приймаємо стан після DEBOUNCE_MS без змін.
  if (reading != stableState && millis() - lastChangeMs >= DEBOUNCE_MS)
  {
    stableState = reading;
    if (stableState == LOW)
    {
      pressCount++;
      Serial.print("Presses: ");
      Serial.println(pressCount);
    }
  }
}
