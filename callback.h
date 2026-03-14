#ifndef CALLBACK_H
#define CALLBACK_H

#include <Arduino.h>

typedef struct
{
    void (*func)(void *);
    void *arg;
} Callback;

void runCallback(Callback *cb);

#endif