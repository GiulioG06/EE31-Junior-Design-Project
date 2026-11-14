#ifndef STATE_H
#define STATE_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <WebSocketsClient.h>
#include <esp32_secrets.h>

// // general declarations


//     //pin for GPIO interrupt to switch state
        #define BUTTON_PIN 47
        #define NUM_LEDS 1
        #define LED_PIN 38
        #define LED_BRIGHTNESS 32


void webSocketEvent(WStype_t type, uint8_t* payload, size_t length);
void change_state();
//switches to state 0 and 3
void go_to_s0();
void go_to_s1();
void go_to_s2();
void go_to_s3();
void go_to_s4();
void go_to_s5();
void go_to_s6();
void transmit_state_switch();
void state_setup();
void state_loop();

void go_to_bot2state1();

//state switch wrapper function
void transmit_state_switch();


#endif