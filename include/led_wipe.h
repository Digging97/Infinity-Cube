// =====================================================================
//  LedWipe.h
//  encHue    -> wipe colour; turning it RECOLOURS the LEDs already glowing
//  encSpeed  -> wipe speed (±2 per detent)
//  encBright -> brightness (±2 per detent)
//  BTN_HUE    -> toggles colour mode:
//                FIXED  — colour stays where the encoder puts it
//                DRIFT  — colour shifts a little at every new wipe
//  BTN_SPEED  -> reverse wipe direction
//  BTN_BRIGHT -> pause / resume
// =====================================================================
#ifndef LED_WIPE_H
#define LED_WIPE_H

#include <Arduino.h>
#include "configuration.h"
#include "indicators.h"

class LedWipe {
public:
    void begin() {
        FastLED.setBrightness(brightness);
        lastStep = millis();
    }

    void update(bool masterOn) {
        if (!masterOn) {
            indicators.reset();
            phase = PAINT;
            pos   = startPos();
            return;
        }

        handleEncoders();
        handleButtons();

        bool stepped = false;
        if (!paused) {
            unsigned long now = millis();
            if (now - lastStep >= interval()) {
                lastStep = now;
                step();
                stepped = true;
            }
        }

        indicators.update(brightness);   // paints flash, manages brightness floor
        if (stepped || indicators.isFlashing()) FastLED.show();
    }

private:
    enum Phase : uint8_t { PAINT, ERASE };
    enum Mode  : uint8_t { FIXED, DRIFT };

    Phase phase = PAINT;
    Mode  mode  = FIXED;
    int   pos   = 0;
    int8_t dir  = 1;
    uint8_t hue = 0;
    int16_t speedLevel = 128;
    uint8_t brightness = BRIGHT_MAX;
    bool    paused  = false;
    unsigned long lastStep = 0;
    ButtonIndicators indicators;

    int startPos() const { return (dir > 0) ? 0 : NUM_LEDS - 1; }
    int endLimit() const { return (dir > 0) ? NUM_LEDS : -1; }
    bool finished() const { return (dir > 0) ? (pos >= NUM_LEDS) : (pos < 0); }

    uint16_t interval() const { return map(speedLevel, 0, 255, 400, 2); }

    void repaintLit() {
        if (phase == PAINT) {
            for (int i = startPos(); i != pos; i += dir) leds[i] = CHSV(hue, 255, 255);
        } else {
            for (int i = pos; i != endLimit(); i += dir) leds[i] = CHSV(hue, 255, 255);
        }
    }

    void step() {
        if (phase == PAINT) {
            leds[pos] = CHSV(hue, 255, 255);
            pos += dir;
            if (finished()) { phase = ERASE; pos = startPos(); }
        } else {
            leds[pos] = CRGB::Black;
            pos += dir;
            if (finished()) {
                phase = PAINT;
                pos   = startPos();
                if (mode == DRIFT) hue += 8;
            }
        }
    }

    void handleEncoders() {
        int d = controls.hueDelta();
        if (d) {
            hue = (uint8_t)(hue + d);
            repaintLit();
        }

        d = controls.speedDelta();
        if (d) speedLevel = constrain(speedLevel + d * 2, 0, 255);

        d = controls.brightDelta();
        if (d) brightness = constrain(brightness + d * 2, 0, BRIGHT_MAX);
        // NOTE: FastLED.setBrightness() is now owned by indicators.update()
    }

    void handleButtons() {
        if (controls.huePressed()) {
            mode = (mode == FIXED) ? DRIFT : FIXED;
            indicators.flash(ButtonIndicators::HUE_RED,   1, 9);    // stripes 1 & 9
        }
        if (controls.speedPressed()) {
            dir = -dir;
            pos = startPos();
            indicators.flash(ButtonIndicators::HUE_GREEN, 4, 8);    // stripes 4 & 8
        }
        if (controls.brightPressed()) {
            paused = !paused;
            indicators.flash(ButtonIndicators::HUE_BLUE,  5, 24);   // stripes 5 & 24
        }
    }
};

#endif