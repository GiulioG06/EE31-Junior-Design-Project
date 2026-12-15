// #ifndef STATE_H
// #define STATE_H

// #include <Arduino.h>
// #include <Adafruit_NeoPixel.h>
// #include <WebSocketsClient.h>
// #include <esp32_secrets.h>

// // use built-in RGB LED to indicate current state
// #define NUM_LEDS 1
// #define LED_PIN 38
// #define LED_BRIGHTNESS 32

// #define NUM_STATES 7

// #define BOT1_SWITCH_TO_5 "bot2-red-lane-found"
// #define BOT2_SWITCH_TO_0 "bot1-blue-lane-found"
// #define BOT2_SWITCH_TO_6 "bot1-returned"

// #define BOT1_ACK "bot1-ack"
// #define BOT2_ACK "bot2-ack"

// struct State;
// typedef void state_func(State *state);

// // state struct encodes next state, current state, 
// struct State
// {
//     state_func *nextState;
//     int currentState;

//     // when this is true, run on-entry code for state
//     bool isTransition;

//     // fed in by main from other code
//     bool wallDetected;

    
//     String currentColor;
// };

// state_func state0;
// state_func state1;
// state_func state2;
// state_func state3;
// state_func state4;
// state_func state5;
// state_func state6;

// const uint32_t colors[NUM_STATES] = {
//     0xff0000, 0xff6700, 0xffc40c, 0x00ff00, 0x0000ff, 0x541388, 0xe0218a};

// void setup_state(State *s);
// void loop_state();
// void change_state(State *s);

// #endif

#ifndef STATE_H
#define STATE_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <WebSocketsClient.h>
#include <esp32_secrets.h>

// use built-in RGB LED to indicate current state
#define NUM_LEDS 1
#define LED_PIN 38
#define LED_BRIGHTNESS 32

// 
#define DEMO_SWITCH 47
#define BOT_SWITCH 21

#define NUM_STATES 7

#define BOT1_SWITCH_TO_5 "bot2-red-lane-found"
#define BOT2_SWITCH_TO_0 "bot1-blue-lane-found"
#define BOT2_SWITCH_TO_6 "bot1-returned"
#define BOT2_RETURNED "bot2-returned"

#define BOT1_ACK "bot1-ack"
#define BOT2_ACK "bot2-ack"

#define FAKE_BOT1 0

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

const uint32_t colors[NUM_STATES] = {
    0xff0000, 0xff6700, 0xffc40c, 0x00ff00, 0x0000ff, 0x541388, 0xe0218a};

void setup_state(State *state);
void setup_websocket();
void loop_state(State *state);
void change_state(State *state);

#endif