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

//     //messages to send and recieve
//         const char * SEND_SWITCH_TO_0;
//         const char * SEND_SWITCH_TO_3;
//         const char * RECEIVE_SWITCH_TO_0;
//         const char * RECEIVE_SWITCH_TO_3;

//     // Network Configuration
//     // Update to tufts_eecs and network password
//         const char* WIFI_SSID;
//         const char* WIFI_PASSWORD;

//         const char* SERVER_IP;  // IP of server ESP32
//         const uint16_t SERVER_PORT;
//         const char* SERVER_PATH;

// // 

// //============================================================================//
// //=========================== WEBSOCKET SETUP ================================//
// //============================================================================//

// //is this the transmitting or recieveing bot?
// const bool transmitting;

// //transmitting ID
// //const char* CLIENT_ID;
// //recieving client ID
// const char* CLIENT_ID;


// WebSocketsClient webSocket;

// bool authenticated;
// unsigned long last_send_time;


// bool just_sent_s0;;

// // create LED instance for the built-in LED
// Adafruit_NeoPixel led(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// // we will probably incorporate the color array into a more comprehensive state
// // table as we add more complex state behaviors
// enum State {S0, S1, S2, S3, S4, S5, S6, NUM_STATES};
// const uint32_t colors[NUM_STATES] = {
//     0xff0000, 0xff6700, 0xffc40c, 0x00ff00, 0x0000ff, 0x541388, 0xe0218a};

// State current_state;


void webSocketEvent(WStype_t type, uint8_t* payload, size_t length);
void change_state();
//switches to state 0 and 3
void go_to_s0();
void go_to_s3();
void transmit_state_switch();
void state_setup();
void state_loop();

//state switch wrapper function
void transmit_state_switch();


#endif