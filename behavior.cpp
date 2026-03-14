#include <Arduino.h>
#include "behavior.h"
#include <Keyboard.h>

void printCallback(void *arg)
{
    Serial.println((const char *)arg);
}

void sendKey(void *arg)
{
    char k = (char)(uintptr_t)arg; // void* から char に変換
    Keyboard.write(k);
}