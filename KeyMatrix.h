#pragma once
#include <Arduino.h>

class KeyMatrix
{
public:
    void setup();
    void loop();
    void printMatrix();

private:
    int rowState;
    int frameCount;
};