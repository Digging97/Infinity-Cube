// =====================================================================
// test_enc11.h — single EC11 encoder test, output on Serial
// =====================================================================
// Wiring under test:
//   CLK (A) -> D2,  DT (B) -> D3,  C (common) -> GND
//   SW (push button) -> D4,  other SW pin -> GND
//
// Expected serial output (115200 baud):
//   - rotating clockwise:  "ROT +1 +2 -1 -2 ..."   (position goes up)
//   - rotating counter-cw: position goes down
//   - pushing the button:  "BTN DOWN" / "BTN UP"
// If ROT always prints +/-2 (or never +1/-1): your EC11 has full-cycle
// detents — that is fine, counts just come in pairs.
// If rotating does nothing: swap the CLK and DT wires.
// =====================================================================

#ifndef TEST_ENC11
#define TEST_ENC11

#include <Arduino.h>
#include <Encoder.h>

Encoder enc(2, 3);              // CLK, DT
const uint8_t BTN_PIN = 4;      // encoder push button

int32_t lastPos = 0;
bool lastBtn = HIGH;

inline void test_setup() {
    Serial.begin(115200);
    pinMode(BTN_PIN, INPUT_PULLUP);
    Serial.println();
    Serial.println(F("=== EC11 encoder test ==="));
    Serial.println(F("Rotate the encoder and press its button."));
    Serial.print(F("Start position: "));
    Serial.println(enc.read());
}

inline void test_loop() {
    // --- rotation ---
    int32_t pos = enc.read();
    if (pos != lastPos) {
        Serial.print(F("ROT "));
        Serial.print(pos > lastPos ? F("+") : F("-"));
        Serial.print(abs(pos - lastPos));
        Serial.print(F("  pos="));
        Serial.println(pos);
        lastPos = pos;
    }

    // --- push button ---
    bool btn = digitalRead(BTN_PIN);
    if (btn != lastBtn) {                 // crude but fine for a test
        delay(20);                        // debounce
        if (digitalRead(BTN_PIN) == btn) {
            lastBtn = btn;
            Serial.println(btn == LOW ? F("BTN DOWN") : F("BTN UP"));
        }
    }
}

#endif // TEST_ENCODER_H
