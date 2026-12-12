#include <Arduino.h>

// Програма 2: програмна затримка після натискання
#define BUTTON_PIN 16 // кнопка між GPIO 16 і GND
#define DEBOUNCE_MS 50

int lastReading = HIGH; // попередній стан кнопки
int pressCount = 0;     // скільки разів натиснули кнопку

void setup()
{
  // Ініціалізація послідовного інтерфейсу для відладки
  Serial.begin(115200);
  delay(1000); // Очікування стабілізації Serial

  pinMode(BUTTON_PIN, INPUT_PULLUP); // Вхід з внутрішнім pull-up резистором
  lastReading = digitalRead(BUTTON_PIN);
  Serial.println("Presses: 0");
}

void loop()
{
  int reading = digitalRead(BUTTON_PIN);

  // Перехід HIGH → LOW — натискання
  if (lastReading == HIGH && reading == LOW)
  {
    pressCount++;
    Serial.print("Presses: ");
    Serial.println(pressCount);
    delay(DEBOUNCE_MS); // пропускаємо брязкіт після натискання
  }
  lastReading = reading;
}
