
#include <Arduino.h>
#include "callback.h"

class RotaryEncoder
{
public:
    RotaryEncoder(uint8_t a, uint8_t b, Callback left, Callback right);
    void begin();
    int loop();
    int get() { return stateCount; }
    Callback callbacks[2];

private:
    uint8_t pinA;
    uint8_t pinB;
    int stateCount;
    int lastState;
    int value;
    unsigned long lastTimer;
};