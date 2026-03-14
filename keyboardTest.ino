#include "KeyMatrix.h"
#include "RotaryEncoder.h"
#include "light.h"
#include "callback.h"
#include "behavior.h"
#include <Keyboard.h>

KeyMatrix matrix = KeyMatrix();

RotaryEncoder encoderA = RotaryEncoder(1, A0,
                                       {sendKey, (void *)KEY_UP_ARROW},
                                       {sendKey, (void *)KEY_DOWN_ARROW});
RotaryEncoder encoderB = RotaryEncoder(0, A1,
                                       {sendKey, (void *)KEY_LEFT_ARROW},
                                       {sendKey, (void *)KEY_RIGHT_ARROW});

Light light = Light();

#define SW_PIN 21

int frameCount = 0;
void setup()
{

    matrix.setup();
    light.setup();
    encoderA.begin();
    encoderB.begin();
    pinMode(SW_PIN, INPUT_PULLUP);

    Serial.begin(115200);
    delay(2000);
    Keyboard.begin();
}

void loop()
{
    frameCount++;
    light.loop();

    encoderA.loop();
    encoderB.loop();
    matrix.loop();
}
