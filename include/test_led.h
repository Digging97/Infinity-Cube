#ifndef TEST_LED
#define TEST_LED


#include <FastLED.h>

#define LED_PIN     7
#define NUM_LEDS    144
#define hell        180
#define ld          20
#define delay_2     100
CRGB leds[NUM_LEDS];


inline void test_setup(){
    FastLED.addLeds<WS2812, LED_PIN, GRB>(leds, NUM_LEDS);

}


inline void reset_led(){

    for(int i=0; i<NUM_LEDS; i++){
        leds [i] = CRGB(0,0,0);
        FastLED.show();
        delay(ld);
    }
}




inline void test_loop(){
    for(int i=0; i<NUM_LEDS; i++){
      leds[i] = CRGB(hell,0,0);
      FastLED.show();   
      delay(delay_2);
    }
    reset_led;
    for(int i=0; i<NUM_LEDS; i++){
      leds[i] = CRGB(0,hell,0);
      FastLED.show();
      delay(delay_2);
    }
    reset_led;
    for(int i=0; i<NUM_LEDS; i++){
      leds[i] = CRGB(0,0,hell);
      FastLED.show();
      delay(delay_2);
    }
    reset_led;

}




#endif