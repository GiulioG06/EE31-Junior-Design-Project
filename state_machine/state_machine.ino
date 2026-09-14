// state_machine.ino
// eventually will implement finite state machine for demo segments. currently cycles through colors on a timer and displays them on the built-in RGB LED

// TODO:
// create state machine framework
// implement push button response
// receive and respond to websocket signals
// finetune colors???

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define RGB_PIN 38

Adafruit_NeoPixel pixels(1, RGB_PIN, NEO_GRB + NEO_KHZ800);

unsigned long last_color_change_ms;
unsigned long color_duration_ms = 500;
const uint32_t num_states = 7;
const uint32_t colors[7] = {0xff0000, 0xff7f00, 0xffff00, 0x00ff00, 0x0000ff, 0x9400d3, 0xffc0cb};
uint32_t color_idx;

void setup() {
  last_color_change_ms = millis();
  color_idx = 0;
  pixels.begin();
  pixels.setBrightness(16);
}

void loop() {
  if (millis() > (last_color_change_ms + color_duration_ms)) {
    last_color_change_ms += color_duration_ms;
    pixels.setPixelColor(0, colors[color_idx]);
    pixels.show();
    
    color_idx = (color_idx + 1) % num_states;
  }
}