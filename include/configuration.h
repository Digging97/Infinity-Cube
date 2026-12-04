#ifndef CONFIGURATION_H
#define CONFIGURATION_H


#include <FastLED.h>
#include <Encoder.h>
#include <Bounce2.h>

//Led Stripe
#define LED_PIN 7
#define NUM_LEDS 144
#define BRIGHT_MAX 180

CRGB leds[NUM_LEDS];

//On/Off Switch
const uint8_t SW_MASTER = A4;

// Encoder buttons
#define BTN_HUE 2      // TIP: pin 2 is an interrupt pin — consider swapping it
#define BTN_SPEED 5    // with an encoder signal pin, e.g. encHue(2,3), BTN_HUE 4
#define BTN_BRIGHT 9

// Encoders
Encoder encHue(3, 4);     // pin 3 = interrupt, pin 4 = polled
Encoder encSpeed(6, 8);   // polled pins: call encSpeed.read() often to avoid missed steps
Encoder encBright(10, 11);// polled pins: call encBright.read() often to avoid missed steps


// Debouncer objects (25 ms covers typical mechanical bounce)
Bounce swMaster   = Bounce();
Bounce btnHue     = Bounce();
Bounce btnSpeed   = Bounce();
Bounce btnBright  = Bounce();

const unsigned long DEBOUNCE_MS = 25;


inline void configuration_setup(){
    swMaster.attach(SW_MASTER, INPUT_PULLUP);
    btnHue.attach(BTN_HUE, INPUT_PULLUP);
    btnSpeed.attach(BTN_SPEED, INPUT_PULLUP);
    btnBright.attach(BTN_BRIGHT, INPUT_PULLUP);

    swMaster.interval(DEBOUNCE_MS);
    btnHue.interval(DEBOUNCE_MS);
    btnSpeed.interval(DEBOUNCE_MS);
    btnBright.interval(DEBOUNCE_MS);

    FastLED.addLeds<WS2812, LED_PIN, GRB>(leds, NUM_LEDS);
}

// MUST be called at the top of loop() so the debouncers sample the pins.
inline void configuration_update() {
    swMaster.update();
    btnHue.update();
    btnSpeed.update();
    btnBright.update();
}

// --- Master switch / power handling --------------------------------------

// Master switch state: true = ON (switch pulled to GND).
inline bool masterSwitchOn() { return swMaster.read() == LOW; }

// Sets every LED to black immediately.
inline void ledsOff() {
    fill_solid(leds, NUM_LEDS, CRGB::Black);
    FastLED.show();
}

// Call in loop() (after configuration_update()).
// Returns true while the master switch is ON. When the switch is turned OFF,
// all LEDs are cleared exactly once; afterwards it returns false every cycle
// so your animation code can simply skip updating the strip.
inline bool masterPower() {
    static bool wasOn = true;               // ensures the strip is cleared on boot if switch starts OFF
    bool on = masterSwitchOn();

    if (!on && wasOn) {
        ledsOff();                          // switch just flipped OFF -> blank once
    }
    wasOn = on;
    return on;
}

// --- Encoder buttons ------------------------------------------------------

// True only for one loop iteration at the moment of the press.
inline bool huePressed()    { return btnHue.fell(); }
inline bool speedPressed()  { return btnSpeed.fell(); }
inline bool brightPressed() { return btnBright.fell(); }


#endif