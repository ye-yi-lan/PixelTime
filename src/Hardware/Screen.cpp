#include "Hardware\Screen.h"
#include "config.h"
extern CRGB leds[SCREEN_NUM];

void Screen::input()
{
    FastLED.addLeds<WS2812B, SCREEN_PIN, GRB>(leds, SCREEN_NUM).setCorrection(TypicalLEDStrip);
    FastLED.setDither(BINARY_DITHER);
    // FastLED.setBrightness(128);
}

void Screen::show()
{
    FastLED.show();
}
