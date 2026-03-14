#include "RotaryEncoder.h"
#include "callback.h"

RotaryEncoder::RotaryEncoder(uint8_t a, uint8_t b, Callback left, Callback right)
{
    pinA = a;
    pinB = b;
    stateCount = 0;
    value = 0;

    lastState = 0;
    lastTimer = 0;
    callbacks[0] = left;
    callbacks[1] = right;
}

void RotaryEncoder::begin()
{
    pinMode(pinA, INPUT_PULLUP);
    pinMode(pinB, INPUT_PULLUP);
}

int direction(int last, int now)
{
    // 右回り
    if (last == 0 && now == 1)
        return 1;
    else if (last == 1 && now == 3)
        return 1;
    else if (last == 3 && now == 2)
        return 1;
    else if (last == 2 && now == 0)
        return 1;

    // 左回り
    else if (last == 0 && now == 2)
        return -1;
    else if (last == 2 && now == 3)
        return -1;
    else if (last == 3 && now == 1)
        return -1;
    else if (last == 1 && now == 0)
        return -1;

    // 無効・チャタリング・ステップ飛び
    else
        return 0;
}
// loopで値を読む
int RotaryEncoder::loop()
{
    // Serial.println("loop");
    int stateA = digitalRead(pinA);
    int stateB = digitalRead(pinB);

    // Serial.print("stateA ");
    // Serial.print(stateA);
    // Serial.print(" stateB ");
    // Serial.println(stateB);

    int state = (stateA << 1) | stateB;
    int dir = direction(lastState, state);

    if (dir != 0)
    {
        stateCount += dir;
        if (stateCount == 4 || stateCount == -4)
        {
            value += stateCount < 0 ? -1 : 1;
            runCallback(&callbacks[stateCount < 0 ? 0 : 1]);
            // Serial.print("value ");
            // Serial.println(value);
            stateCount = 0;
        }

        lastState = state;
    }
    if (millis() - lastTimer > 1000)
    {
        stateCount = 0;
        lastTimer = millis();
        // Serial.print("valueReset ");
        // Serial.println(stateCount);
    }
}
