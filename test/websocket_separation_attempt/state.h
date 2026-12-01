/*
 * state.h
 * EE31 Junior Design Project
 * 
 * Defines pins and functions needed for the state machine and websockets
 * 
 * NOTE: all websocket message declarations are here, even if they control
 * another system on the bot (like the state machine)
 * Cleaned up on 12/1
 *
 * Authors: Brandon Douglas
 *          Dorian Kodesch
 *          Giulio Galloni
 *          Owen Lawler
 */

#ifndef STATE_H
#define STATE_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <WebSocketsClient.h>
//#include <esp32_secrets.h>


// Information for GPIO interrupt to switch state (when we did our demo)
#define BUTTON_PIN 47
#define NUM_LEDS 1
#define LED_PIN 38
#define LED_BRIGHTNESS 32

void change_state();

//State switches
void go_to_s0();
void go_to_s1();
void go_to_s2();
void go_to_s3();
void go_to_s4();
void go_to_s5();
void go_to_s6();

// Setup and loop functions
void webSocketEvent(WStype_t type, uint8_t* payload, size_t length);
void transmit_state_switch();
void state_setup();
void state_loop();

#endif