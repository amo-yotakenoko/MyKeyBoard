#include "callback.h"
#include <Arduino.h>

void runCallback(Callback *cb)
{
    if (cb->func != NULL)
    {
        cb->func(cb->arg);
    }
}