/*
 * websocket_config.h
 * EE31 Junior Design Project
 * 
 * Contains our project-specific websocket configuration - messages to send
 * and recieve and code to execute based on messaged
 * Cleaned up on 12/1
 *
 * Authors: Brandon Douglas
 *          Dorian Kodesch
 *          Giulio Galloni
 *          Owen Lawler
 */

#ifndef WEBSOCKET_CONFIG_H
#define WEBSOCKET_CONFIG_H

#include <WebSocketsClient.h>
#include <esp32_secrets.h>

const char * SEND_SWITCH_TO_0 = "send_switch_to_0";
const char * RECEIVE_SWITCH_TO_0 = "receive_switch_to_0";
const char * SEND_SWITCH_TO_1 = "send_switch_to_1";
const char * RECEIVE_SWITCH_TO_1 = "receive_switch_to_1";
const char * SEND_SWITCH_TO_2  = "send_switch_to_2";
const char * RECEIVE_SWITCH_TO_2  = "receive_switch_to_2";
const char * SEND_SWITCH_TO_3  = "send_switch_to_3";
const char * RECEIVE_SWITCH_TO_3  = "receive_switch_to_3";
const char * SEND_SWITCH_TO_4 = "send_switch_to_4";
const char * RECEIVE_SWITCH_TO_4 = "receive_switch_to_4";
const char * SEND_SWITCH_TO_5  = "send_switch_to_5";
const char * RECEIVE_SWITCH_TO_5  = "receive_switch_to_5";
const char * SEND_SWITCH_TO_6 = "send_switch_to_6";
const char * RECEIVE_SWITCH_TO_6 = "receive_switch_to_6";
const char * SEND_SWITCH_TO_7  = "send_switch_to_7";
const char * RECEIVE_SWITCH_TO_7  = "receive_switch_to_7";

// Network Configuration
// Update to tufts_eecs and network password
const char* WIFI_SSID = SECRET_SSID;
const char* WIFI_PASSWORD = SECRET_PASS;

const char* SERVER_IP = "10.5.9.24";  // IP of server ESP32
const uint16_t SERVER_PORT = 80;
const char* SERVER_PATH = "/ws";

// creates instance of web socket
WebSocketsClient webSocket;

//transmitting ID
const char* CLIENT_ID = "E40H1U59N3VT";
// Are we transmitting or recieving(true/false)? 
const bool transmitting = true;

//recieving client ID
// const char* CLIENT_ID = "SAMUELGOLDEY";
// const bool transmitting = false;

// Have we successfully connected to the websocket sever? (false at the start)
bool authenticated = false;

unsigned long last_send_time = 0;

void websockets_ee31_setup();
void websockets_ee31_loop();

#endif