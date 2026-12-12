#include <Arduino.h>

#define OUT_PIN 17

#define PULSE_MS 10
#define PAUSE_MS 15

void setup()
{
  pinMode(OUT_PIN, OUTPUT);
  digitalWrite(OUT_PIN, LOW);
}

void loop()
{
  digitalWrite(OUT_PIN, HIGH);
  delay(PULSE_MS);

  digitalWrite(OUT_PIN, LOW);
  delay(PAUSE_MS);
}
