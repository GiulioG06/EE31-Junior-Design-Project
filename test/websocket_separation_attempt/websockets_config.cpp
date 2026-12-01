/*
 * websocket_config.cpp
 * EE31 Junior Design Project
 * 
 * Implementations for functions in websocket_config.h
 * Cleaned up on 12/1
 *
 * Authors: Brandon Douglas
 *          Dorian Kodesch
 *          Giulio Galloni
 *          Owen Lawler
 */

#include "websockets_config.h"

//============================================================================//
//============================================================================//
//============================================================================//

//ee31 specific websocket configuration
void websockets_ee31_setup() {

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println();
    Serial.println("Wi-Fi connected");

    webSocket.begin(
        SERVER_IP,
        SERVER_PORT,
        SERVER_PATH
    );
    
    webSocket.setReconnectInterval(5000);
    webSocket.enableHeartbeat(15000, 3000, 2);
}

void websockets_ee31_loop() {
    //Poll for a websocket message
    webSocket.loop();
}

