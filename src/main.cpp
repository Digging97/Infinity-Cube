#include <Arduino.h>

#include "configuration.h"
#include "led_wipe.h"

LedWipe wipe;

void setup() {
    configuration_setup();
    wipe.begin();
}

void loop() {
    configuration_update();          // sample debouncers first

    bool on = masterPower();         // clears the strip once when switched OFF
    wipe.update(on);
}