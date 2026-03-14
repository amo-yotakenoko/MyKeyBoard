#include <Adafruit_NeoPixel.h>
#include "light.h"

#define NUM_LEDS 1
#define LED_PIN A2
#define BRIGHTNESS 255

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

uint8_t frame = 0;

void Light::setup()
{
    strip.begin();
    strip.setBrightness(BRIGHTNESS);
    strip.show(); // 初期消灯
}

void Light::loop()
{
    frame++;

    // HSV色生成
    uint32_t color = strip.gamma32(strip.ColorHSV(micros() / 50, 255, 128));

    strip.setPixelColor(0, color);

    // strip.setPixelColor(0, strip.Color(0, 255, 0));
    strip.show();

    // Serial.print("frame: ");
    // Serial.println(frame);
}
