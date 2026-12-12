#include <Arduino.h>

// Програма 3: таймер стабільності на millis()
#define BUTTON_PIN 16 // кнопка між GPIO 16 і GND
#define DEBOUNCE_MS 50

int lastReading = HIGH;          // попереднє зчитане значення
int stableState = HIGH;          // стан, що тримався DEBOUNCE_MS
unsigned long lastChangeMs = 0;  // час останньої зміни рівня
int pressCount = 0;              // скільки разів натиснули кнопку

void setup()
{
  // Ініціалізація послідовного інтерфейсу для відладки
  Serial.begin(115200);
  delay(1000); // Очікування стабілізації Serial

  pinMode(BUTTON_PIN, INPUT_PULLUP); // Вхід з внутрішнім pull-up резистором
  stableState = lastReading = digitalRead(BUTTON_PIN);
  lastChangeMs = millis();
  Serial.println("Presses: 0");
}

void loop()
{
  int reading = digitalRead(BUTTON_PIN);

  // Рівень змінився — починаємо відлік заново
  if (reading != lastReading)
  {
    lastReading = reading;
    lastChangeMs = millis();
  }

  // Новий стан приймаємо після DEBOUNCE_MS без змін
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
