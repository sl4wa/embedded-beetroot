#include <Arduino.h>

#define BUTTON_PIN 16 // Кнопка між GPIO 16 і GND.

volatile uint32_t edgeCount = 0;
uint32_t lastCount = 0;

void IRAM_ATTR buttonIsr()
{
  edgeCount = edgeCount + 1;
}

void setup()
{
  Serial.begin(115200);
  delay(1000);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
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
