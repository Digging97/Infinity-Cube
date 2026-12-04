// =====================================================================
//  Indicators.h — button-press feedback flashes on the LED strip.
//  Flashes two 6-LED stripes in a colour, holds, fades out, then
//  restores the LEDs to whatever the animation had there before.
// =====================================================================
#ifndef INDICATORS_H
#define INDICATORS_H

#include <Arduino.h>
#include "configuration.h"

class ButtonIndicators {
public:
    static const uint8_t LEDS_PER_STRIPE = 6;
    static const uint16_t HOLD_MS = 150;   // full-on phase
    static const uint16_t FADE_MS = 450;   // fade-out phase
    static const uint8_t  MIN_FLASH_BRIGHTNESS = 40;

    // Flash colour hues: red / green / blue
    static const uint8_t HUE_RED   = 0;
    static const uint8_t HUE_GREEN = 96;
    static const uint8_t HUE_BLUE  = 160;

    // Call every loop(). Also owns the global brightness: it keeps it
    // at least MIN_FLASH_BRIGHTNESS while flashing, otherwise applies
    // the user's value. Pass the user's brightness every call.
    void update(uint8_t userBrightness) {
        FastLED.setBrightness(flashing ? max(userBrightness, MIN_FLASH_BRIGHTNESS)
                                       : userBrightness);
        if (!flashing) {
            if (needsRestore) {
                restore();
                needsRestore = false;
                FastLED.show();   // <-- was missing: display the restored pixels
            }
            return;
        }
        paint();
    }

    // s1, s2: stripe numbers, 1-based (stripe n = LEDs (n-1)*6 .. n*6-1)
    void flash(uint8_t hue, uint8_t s1, uint8_t s2) {
        save(0, s1);
        save(1, s2);
        flashHue   = hue;
        flashStart = millis();
        flashing     = true;
        needsRestore = true;
        paint();
    }

    void reset() {                       // cancel (e.g. master switch OFF)
        flashing = false;
        needsRestore = false;
    }

    bool isFlashing() const { return flashing; }

private:
    uint8_t stripe[2]  = {1, 1};
    CRGB    saved[2][LEDS_PER_STRIPE];
    uint8_t flashHue = 0;
    unsigned long flashStart = 0;
    bool flashing = false, needsRestore = false;

    static int stripeLed(uint8_t stripe, uint8_t i) {
        return (stripe - 1) * LEDS_PER_STRIPE + i;
    }

    void save(uint8_t slot, uint8_t s) {
        stripe[slot] = s;
        for (uint8_t i = 0; i < LEDS_PER_STRIPE; i++)
            saved[slot][i] = leds[stripeLed(s, i)];
    }

    void restore() {
        for (uint8_t k = 0; k < 2; k++)
            for (uint8_t i = 0; i < LEDS_PER_STRIPE; i++)
                leds[stripeLed(stripe[k], i)] = saved[k][i];
    }

    void paint() {
        unsigned long t = millis() - flashStart;
        uint8_t level;
        if (t < HOLD_MS) {
            level = 255;
        } else if (t < HOLD_MS + FADE_MS) {
            uint16_t remaining = HOLD_MS + FADE_MS - t;
            level = (uint8_t)((remaining * 255UL) / FADE_MS);
        } else {
            flashing = false;            // fade finished; restore on next update()
            return;
        }
        CRGB c = CHSV(flashHue, 255, 255);
        c.nscale8(level);
        for (uint8_t k = 0; k < 2; k++)
            for (uint8_t i = 0; i < LEDS_PER_STRIPE; i++)
                leds[stripeLed(stripe[k], i)] = c;
    }
};

#endif