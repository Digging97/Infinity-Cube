// =====================================================================
//  Controls.h — reusable input library
//  Three rotary encoders + their push buttons.
//  Encoder deltas are reported in DETENTS (one click = ±1), so the
//  consumer decides how much each detent changes a value.
// =====================================================================
#ifndef CONTROLS_H
#define CONTROLS_H

#include <Arduino.h>
#include <Encoder.h>
#include <Bounce2.h>

// Pin assignments (moved here from configuration.h)
#define BTN_HUE    2
#define BTN_SPEED  5
#define BTN_BRIGHT 9

#define ENC_HUE_A    3
#define ENC_HUE_B    4
#define ENC_SPEED_A  6
#define ENC_SPEED_B  8
#define ENC_BRIGHT_A 10
#define ENC_BRIGHT_B 11

const unsigned long DEBOUNCE_MS = 25;

class Controls {
public:
    void begin() {
        btnHue.attach(BTN_HUE, INPUT_PULLUP);
        btnSpeed.attach(BTN_SPEED, INPUT_PULLUP);
        btnBright.attach(BTN_BRIGHT, INPUT_PULLUP);
        btnHue.interval(DEBOUNCE_MS);
        btnSpeed.interval(DEBOUNCE_MS);
        btnBright.interval(DEBOUNCE_MS);
    }

    // MUST be called every loop() — samples buttons and reads
    // the two polled encoders so no steps are missed.
    void update() {
        btnHue.update();
        btnSpeed.update();
        btnBright.update();
        hueD    = detents(encHue);
        speedD  = detents(encSpeed);
        brightD = detents(encBright);
    }

    int hueDelta()    const { return hueD; }      // detents since last update()
    int speedDelta()  const { return speedD; }
    int brightDelta() const { return brightD; }

    bool huePressed()    { return btnHue.fell(); }  // true for one loop per press
    bool speedPressed()  { return btnSpeed.fell(); }
    bool brightPressed() { return btnBright.fell(); }

private:
    Encoder encHue   {ENC_HUE_A, ENC_HUE_B};
    Encoder encSpeed {ENC_SPEED_A, ENC_SPEED_B};
    Encoder encBright{ENC_BRIGHT_A, ENC_BRIGHT_B};

    Bounce btnHue    = Bounce();
    Bounce btnSpeed  = Bounce();
    Bounce btnBright = Bounce();

    int hueD = 0, speedD = 0, brightD = 0;

    static int detents(Encoder &enc) {
        long d = enc.read();
        enc.write(0);
        return (int)(d / 4);   // 4 quadrature counts per detent
    }
};

Controls controls;   // one global instance (single-sketch use)

#endif