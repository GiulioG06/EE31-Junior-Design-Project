#ifndef WEBSOCKETS_H
#define WEBSOCKETS_H

#include <Arduino.h>
#include <WebSocketsClient.h>
#include <esp32_secrets.h>
#include "state.h"

#define BOT1_SWITCH_TO_5 "bot2-red-lane-found"
#define BOT2_SWITCH_TO_0 "bot1-blue-lane-found"
#define BOT2_SWITCH_TO_6 "bot1-returned"

#define BOT1_ACK "bot1-ack"
#define BOT2_ACK "bot2-ack"

const char* WIFI_SSID = SECRET_SSID;
const char* WIFI_PASSWORD = SECRET_PASS;

const char* SERVER_IP = "10.5.9.24";  // IP of server ESP32
const uint16_t SERVER_PORT = 80;
const char* SERVER_PATH = "/ws";

WebSocketsClient webSocket;
const char *CLIENT_ID = "E40H1U59N3VT";
bool authenticated = false;
unsigned long last_send_time = 0;

void webSocketEvent(WStype_t type, uint8_t* payload, size_t length);
void transmitMessage(String txt);

#endif