#include <Arduino.h>
#include <etl/vector.h>

class Config
{
  public:
    static constexpr size_t LED_COUNT = 2;
    static constexpr size_t INTERNAL_LED_INDEX = 0;
    static constexpr size_t EXTERNAL_LED_INDEX = 1;

    static constexpr uint8_t INTERNAL_LED_PIN = LED_BUILTIN;
    static constexpr uint8_t EXTERNAL_LED_PIN = 15;
    static constexpr uint32_t INTERNAL_INTERVAL_MS = 500;
    static constexpr uint32_t EXTERNAL_INTERVAL_MS = 200;
};

enum class LedState
{
  Off,
  On
};

class Led
{
  private:
    uint8_t pin;
    LedState state = LedState::Off;

  public:
    explicit Led(uint8_t pin) : pin(pin) {}

    void init()
    {
      pinMode(pin, OUTPUT);
      set(LedState::Off);
    }

    void set(LedState state)
    {
      this->state = state;
      digitalWrite(pin, state == LedState::On ? HIGH : LOW);
    }

    LedState getState() const
    {
      return state;
    }
};

etl::vector<Led, Config::LED_COUNT> leds;

void blink(Led& led, uint32_t interval,
           uint32_t& lastToggleTime, uint32_t currentTime)
{
  if (currentTime - lastToggleTime >= interval)
  {
    lastToggleTime = currentTime;

    if (led.getState() == LedState::On)
    {
      led.set(LedState::Off);
    }
    else
    {
      led.set(LedState::On);
    }
  }
}

void setup()
{
  leds.emplace_back(Config::INTERNAL_LED_PIN);
  leds.emplace_back(Config::EXTERNAL_LED_PIN);

  leds[Config::INTERNAL_LED_INDEX].init();
  leds[Config::EXTERNAL_LED_INDEX].init();
}

void loop()
{
  static uint32_t internalLastToggleTime = 0;
  static uint32_t externalLastToggleTime = 0;

  const uint32_t currentTime = millis();

  blink(leds[Config::INTERNAL_LED_INDEX], Config::INTERNAL_INTERVAL_MS,
        internalLastToggleTime, currentTime);

  blink(leds[Config::EXTERNAL_LED_INDEX], Config::EXTERNAL_INTERVAL_MS,
        externalLastToggleTime, currentTime);
}
