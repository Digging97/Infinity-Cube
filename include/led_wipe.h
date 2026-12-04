// =====================================================================
//  File: LedWipe.h   (put this next to configuration.h / main.cpp)
//  LED wipe animation driven by the three encoders + their buttons.
//
//  Roles:
//    encHue    -> hue of the wipe colour (wraps around 0..255)
//    encSpeed  -> wipe speed (fast <-> slow)
//    encBright -> overall brightness (0 .. BRIGHT_MAX)
//    BTN_HUE    press -> toggle rainbow mode (hue drifts on its own)
//    BTN_SPEED  press -> reverse wipe direction
//    BTN_BRIGHT press -> pause / resume the wipe
//    SW_MASTER       -> handled by masterPower() in configuration.h
//
//  Usage in main.cpp:
//    LedWipe wipe;
//    setup():  configuration_setup(); wipe.begin();
//    loop():   configuration_update();
//              bool on = masterPower();
//              wipe.update(on);
// =====================================================================

#ifndef LED_WIPE_H
#define LED_WIPE_H

#include <Arduino.h>
#include "configuration.h"

class LedWipe {
public:
    void begin() {
        FastLED.setBrightness(brightness);
        lastStep = millis();
    }

    // Call every loop(), after configuration_update().
    // Pass the value returned by masterPower(). While the master switch
    // is OFF the strip stays dark (already cleared once by masterPower)
    // and the wipe simply restarts from scratch when power returns.
    void update(bool masterOn) {
        if (!masterOn) {
            phase = PAINT;
            pos   = (dir > 0) ? 0 : NUM_LEDS - 1;
            return;
        }

        readEncoders();
        readButtons();

        if (paused) return;

        unsigned long now = millis();
        if (now - lastStep < interval()) return;
        lastStep = now;

        if (rainbow && phase == PAINT) hue++;          // drifting rainbow while painting

        if (phase == PAINT) {
            leds[pos] = CHSV(hue, 255, 255);
            pos += dir;
            if (finished()) { phase = ERASE; pos = startPos(); }
        } else {                                        // ERASE
            leds[pos] = CRGB::Black;
            pos += dir;
            if (finished()) { phase = PAINT; pos = startPos(); hue += 16; }
        }
        FastLED.show();
    }

private:
    enum Phase : uint8_t { PAINT, ERASE };

    Phase        phase      = PAINT;
    int          pos        = 0;
    int8_t       dir        = 1;      // +1 = 0 -> NUM_LEDS, -1 = NUM_LEDS -> 0
    uint8_t      hue        = 0;
    int16_t      speedLevel = 128;    // 0 = slowest, 255 = fastest
    uint8_t      brightness = BRIGHT_MAX;
    bool         rainbow    = false;
    bool         paused     = false;
    unsigned long lastStep  = 0;

    int startPos() const { return (dir > 0) ? 0 : NUM_LEDS - 1; }
    bool finished() const { return (dir > 0) ? (pos >= NUM_LEDS) : (pos < 0); }

    // Milliseconds between one-LED steps. Higher speedLevel -> shorter delay.
    uint16_t interval() const {
        return map(speedLevel, 0, 255, 400, 2);
    }

    void readEncoders() {
        // Quadrature encoders give 4 counts per detent; consume and reset.
        long d = encHue.read();
        encHue.write(0);
        if (d) hue = (uint8_t)(hue + d * 4);           // wraps naturally at 255

        d = encSpeed.read();
        encSpeed.write(0);
        if (d) speedLevel = constrain(speedLevel + (int16_t)(d * 2), 0, 255);

        d = encBright.read();
        encBright.write(0);
        if (d) {
            brightness = constrain(brightness + (int16_t)(d * 4), 0, BRIGHT_MAX);
            FastLED.setBrightness(brightness);
        }
    }

    void readButtons() {
        if (huePressed())    rainbow = !rainbow;
        if (speedPressed())  { dir = -dir; pos = startPos(); }   // restart from other end
        if (brightPressed()) paused  = !paused;
    }
};

#endif // LED_WIPE_H