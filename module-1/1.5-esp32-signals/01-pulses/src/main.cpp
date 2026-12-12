#include <Arduino.h>

#define OUT_PIN 17 // вихід push-pull

#define PULSE_MS 10 // тривалість імпульсу
#define PAUSE_MS 15 // тривалість паузи

void setup()
{
  pinMode(OUT_PIN, OUTPUT); // OUTPUT-Push-Pull
  digitalWrite(OUT_PIN, LOW);
}

void loop()
{
  digitalWrite(OUT_PIN, HIGH);
  delay(PULSE_MS);

  digitalWrite(OUT_PIN, LOW);
  delay(PAUSE_MS);
}
