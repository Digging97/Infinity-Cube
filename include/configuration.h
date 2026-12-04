#ifndef CONFIGURATION_H
#define CONFIGURATION_H

#include <Arduino.h>
#include <FastLED.h>
#include "controls.h"

// LED strip
#define LED_PIN 7
#define NUM_LEDS 144
#define BRIGHT_MAX 180
CRGB leds[NUM_LEDS];

// Master on/off switch
const uint8_t SW_MASTER = A4;
Bounce swMaster = Bounce();

inline void configuration_setup() {
    swMaster.attach(SW_MASTER, INPUT_PULLUP);
    swMaster.interval(DEBOUNCE_MS);        // from controls.h
    FastLED.addLeds<WS2812, LED_PIN, GRB>(leds, NUM_LEDS);
    controls.begin();
}

// MUST be called at the top of loop() so debouncers sample the pins.
inline void configuration_update() {
    swMaster.update();
    controls.update();                     // buttons + encoders
}

inline bool masterSwitchOn() { return swMaster.read() == LOW; }

inline void ledsOff() {
    fill_solid(leds, NUM_LEDS, CRGB::Black);
    FastLED.show();
}

inline bool masterPower() {
    static bool wasOn = true;
    bool on = masterSwitchOn();
    if (!on && wasOn) ledsOff();
    wasOn = on;
    return on;
}

#endif