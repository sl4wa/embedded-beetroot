#include <Arduino.h>

// Програма 1: лічильник спадних фронтів через переривання
#define BUTTON_PIN 16 // кнопка між GPIO 16 і GND

volatile uint32_t edgeCount = 0; // змінюється в перериванні
uint32_t lastCount = 0;          // останнє виведене значення

void IRAM_ATTR buttonIsr()
{
  edgeCount = edgeCount + 1;
}

void setup()
{
  // Ініціалізація послідовного інтерфейсу для відладки
  Serial.begin(115200);
  delay(1000); // Очікування стабілізації Serial

  pinMode(BUTTON_PIN, INPUT_PULLUP); // Вхід з внутрішнім pull-up резистором
  // FALLING: перехід з HIGH у LOW при натисканні
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonIsr, FALLING);
  Serial.println("Falling edges: 0");
}

void loop()
{
  if (edgeCount != lastCount)
  {
    lastCount = edgeCount;
    Serial.print("Falling edges: ");
    Serial.println(lastCount);
  }
  delay(10);
}
