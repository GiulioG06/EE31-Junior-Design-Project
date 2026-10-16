#include "state.h"




//poll constantly for a websocket message
void webSocketEvent(WStype_t type, uint8_t* payload, size_t length)
{
    switch (type)
    {
        case WStype_CONNECTED:
            Serial.println("Connected to WebSocket server");

            // First message must be an approved ID!
            webSocket.sendTXT(CLIENT_ID);
            break;

        case WStype_TEXT:
        {
            String message;

            for (size_t i = 0; i < length; i++)
            {
                message += (char)payload[i];
            }

            Serial.print("Received: ");
            Serial.println(message);

            if (message.indexOf("\"authenticated\"") >= 0 &&
                message.indexOf("\"ok\"") >= 0)
            {
                authenticated = true;
                Serial.println("Client authenticated");
            }

            if (message.indexOf("\"error\"") >= 0) 
            {
                authenticated = false;
                Serial.println("Authentication failed");
            }

            //recieving ESP32 state switching cases
            if (message.indexOf("switch_to_state_3") >= 0) 
            {
                go_to_s3();
            }

            if (message.indexOf("switch_to_state_0") >= 0) 
            {
                go_to_s0();
            }

            break;
        }

        case WStype_DISCONNECTED:
            authenticated = false;
            Serial.println("Disconnected");
            break;

        case WStype_ERROR:
            Serial.println("WebSocket error");
            break;

        default:
        break;
    }
}

//============================================================================//
//============================================================================//
//============================================================================//

void state_setup()
{
    Serial.begin(115200);
    while (!Serial);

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

    webSocket.onEvent(webSocketEvent);
    webSocket.setReconnectInterval(5000);
    webSocket.enableHeartbeat(15000, 3000, 2);
    led.begin();
    led.setBrightness(LED_BRIGHTNESS);
    led.show();

    //LED setup
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    attachInterrupt(BUTTON_PIN, change_state, FALLING);
    
    current_state = S0;
}

void state_loop()
{
    //Poll for a websocket message
    webSocket.loop();

    //If we receive a request for a message, send a message
    if(transmitting) {
        transmit_state_switch();
    }

    //update LED colors
    led.setPixelColor(0, colors[current_state]);
    led.show();
}

// state change interupt, off of the button
void change_state()
{
    current_state = (State)((current_state + 1) % NUM_STATES);
}

//state change ISR, change to state 0 after receiving websocket command
void go_to_s0()
{
    current_state = S0;
}

//state change ISR, change to state 3 after receiving websocket command
void go_to_s3()
{
    current_state = S3;
}

void transmit_state_switch() {
        if (authenticated && millis() - last_send_time >= 10000) 
    {
        last_send_time = millis();
        // if we switched to s0 last time, switch to s3 and vice versa
        if(just_sent_s0) {
            just_sent_s0 = false;
            char* my_message = (char*)SEND_SWITCH_TO_3;
            webSocket.sendTXT(my_message);
        } else {
            just_sent_s0 = true;
            char* my_message = (char*)SEND_SWITCH_TO_0;
            webSocket.sendTXT(my_message);
        }
    }
}
