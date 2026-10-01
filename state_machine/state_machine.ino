// state_machine.ino
// eventually will implement finite state machine for demo segments. currently cycles through colors on a timer and displays them on the built-in RGB LED

// TODO:
// switch from timer-based cycle to push button response
// implement websocket response
// move state indication colors to state table once we need to account for more complicated state behaviors
// finetune colors (???)

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define RGB_PIN 38

Adafruit_NeoPixel pixels(1, RGB_PIN, NEO_GRB + NEO_KHZ800);

// color cycle timing, delete once we have the push button response
unsigned long last_color_change_ms;
unsigned long color_duration_ms = 500;

typedef enum {S0, S1, S2, S3, S4, S5, S6, NUM_STATES} State;
State current_state = S0;

const uint32_t colors[7] = {0xff0000, 0xff7f00, 0xffff00, 0x00ff00, 0x0000ff, 0x9400d3, 0xffc0cb};

void setup() {
  last_color_change_ms = millis();
  current_state = S0;
  pixels.begin();
  pixels.setBrightness(16);
}

void loop() {
  if (millis() > (last_color_change_ms + color_duration_ms)) {
    last_color_change_ms += color_duration_ms;
    pixels.setPixelColor(0, colors[current_state]);
    pixels.show();
    
    current_state = (State)((current_state + 1) % NUM_STATES);
  }
}