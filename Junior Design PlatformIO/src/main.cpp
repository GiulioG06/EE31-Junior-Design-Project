#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define LED_COUNT 1
#define LED_PIN 38
#define LED_BRIGHTNESS 16

#define BUTTON_PIN 42

void change_state();

Adafruit_NeoPixel led(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

enum State {S0, S1, S2, S3, S4, S5, S6, NUM_STATES};
const uint32_t colors[NUM_STATES] = {
    0xff0000, 0xffa500, 0xffff00, 0x00ff00, 0x0000ff, 0x541388, 0x800080};

State current_state = S0;

void setup()
{
    led.begin();
    led.show();
    led.setBrightness(LED_BRIGHTNESS);

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    attachInterrupt(BUTTON_PIN, change_state, FALLING);

    current_state = S0;
}

void loop()
{
    led.setPixelColor(LED_COUNT, colors[current_state]);
    led.show();
}

void change_state()
{
    current_state = (State)((current_state + 1) % NUM_STATES);
}