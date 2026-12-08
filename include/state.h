#ifndef STATE_H
#define STATE_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#include "motor.h"
#include "lane_following.h"

// use built-in RGB LED to indicate current state
#define NUM_LEDS 1
#define LED_PIN 38
#define LED_BRIGHTNESS 32

#define NUM_STATES 7

struct State;
typedef void state_func(State *state);

// state struct encodes next state, current state, 
struct State
{
    state_func *nextState;
    int currentState;

    // when this is true, run on-entry code for state
    bool isTransition;

    // fed in by main from other code
    bool wallDetected;
    String currentColor;
};

state_func state0;
state_func state1;
state_func state2;
state_func state3;
state_func state4;
state_func state5;
state_func state6;

state_func *state_functions[NUM_STATES] = {
    state0, state1, state2, state3, state4, state5, state6};

struct State state;

bool isPartnerDemo;
int botNum;

const uint32_t colors[NUM_STATES] = {
    0xff0000, 0xff6700, 0xffc40c, 0x00ff00, 0x0000ff, 0x541388, 0xe0218a};
Adafruit_NeoPixel led(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

String wavyColor; // "red" or "blue"
bool isLeft;

void setup_state();
void loop_state();
void change_state(State *state);

#endif