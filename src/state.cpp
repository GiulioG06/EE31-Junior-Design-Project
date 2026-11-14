#include "state.h"
#include "motor.h"


// Original state switch messages
// const char * SEND_SWITCH_TO_0 = "send_switch_to_0";
// const char * RECEIVE_SWITCH_TO_0 = "receive_switch_to_0";
// const char * SEND_SWITCH_TO_1 = "send_switch_to_1";
// const char * RECEIVE_SWITCH_TO_1 = "receive_switch_to_1";
// const char * SEND_SWITCH_TO_2  = "send_switch_to_2";
// const char * RECEIVE_SWITCH_TO_2  = "receive_switch_to_2";
// const char * SEND_SWITCH_TO_3  = "send_switch_to_3";
// const char * RECEIVE_SWITCH_TO_3  = "receive_switch_to_3";
// const char * SEND_SWITCH_TO_4 = "send_switch_to_4";
// const char * RECEIVE_SWITCH_TO_4 = "receive_switch_to_4";
// const char * SEND_SWITCH_TO_5  = "send_switch_to_5";
// const char * RECEIVE_SWITCH_TO_5  = "receive_switch_to_5";
// const char * SEND_SWITCH_TO_6 = "send_switch_to_6";
// const char * RECEIVE_SWITCH_TO_6 = "receive_switch_to_6";
// const char * SEND_SWITCH_TO_7  = "send_switch_to_7";
// const char * RECEIVE_SWITCH_TO_7  = "receive_switch_to_7";

const char * RECIEVE_state1 = "“indigo-forward”";
const char * TRANSMIT_state2 = "bluesClues-forward";

bool switchReady = false;

enum State {S0, S1, S2, S3, S4, S5, S6, NUM_STATES};
const uint32_t colors[NUM_STATES] = {
    0xff0000, 0xff6700, 0xffc40c, 0x00ff00, 0x0000ff, 0x541388, 0xe0218a};

Adafruit_NeoPixel led(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// Network Configuration
// Update to tufts_eecs and network password
const char* WIFI_SSID = SECRET_SSID;
const char* WIFI_PASSWORD = SECRET_PASS;

const char* SERVER_IP = "10.5.9.24";  // IP of server ESP32
const uint16_t SERVER_PORT = 80;
const char* SERVER_PATH = "/ws";


//============================================================================//
//=========================== WEBSOCKET SETUP ================================//
//============================================================================//

// creates instance of web socket
WebSocketsClient webSocket;

//is this the transmitting or recieveing bot?

//============================================================================//
//============================================================================//
//============================================================================//

//transmitting ID
const char* CLIENT_ID = "E40H1U59N3VT";
const bool transmitting = false;
bool authenticated = false;

//============================================================================//
//============================================================================//
//============================================================================//



unsigned long last_send_time = 0;

// create LED instance for the built-in LED

// we will probably incorporate the color array into a more comprehensive state
// table as we add more complex state behaviors

State current_state = S0;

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
            if (message.indexOf(RECIEVE_state1) >= 0) go_to_bot2state1();
            // if (message.indexOf(TRANSMIT_state2) >= 0) go_to_bot2state2();
            // if (message.indexOf(SEND_SWITCH_TO_2) >= 0) go_to_s2();
            // if (message.indexOf(SEND_SWITCH_TO_3) >= 0) go_to_s3();
            // if (message.indexOf(SEND_SWITCH_TO_4) >= 0) go_to_s4();
            // if (message.indexOf(SEND_SWITCH_TO_5) >= 0) go_to_s5();
            // if (message.indexOf(SEND_SWITCH_TO_6) >= 0) go_to_s6();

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
    //update LED colors
    led.setPixelColor(0, 0);
    led.show();

    //Poll for a websocket message
    webSocket.loop();

    //If we receive a request for a message, send a message
    // if(transmitting) {
    //     transmit_state_switch();
    // }

    
}

// state change interupt, off of the button
void change_state()
{
    current_state = (State)((current_state + 1) % NUM_STATES);
}

/*
    this function is the command for when the bot recieves the first message
    it must drive forward for 5 seconds
    then stop, flash LED, then go to state 2 which will be transimtting

    the transsition bool must then be changed true
*/
void go_to_bot2state1(){
    // driving motions
    // drives forward for 5 seconds, then stops
    driveForward(150);
    last_send_time = millis();
    while(authenticated && millis() - last_send_time <= 5000);
    driveStop();

    // hard code flashing led for .1 seconds
    led.setPixelColor(0, colors[current_state]);
    led.show();
    delay(100);
    led.setPixelColor(0, 0);
    led.show();

    // send message to transmit
    char* my_message = (char*)TRANSMIT_state2;
    webSocket.sendTXT(my_message);
}


//state change ISR, change to state 0 after receiving websocket command
// void go_to_s0(){ current_state = S0; 
//     Serial.println("received s0");
//     driveStop();
// }
// void go_to_s1(){ current_state = S1; 
//     Serial.println("received s1");
//     driveStop(); 
//     driveForward(100);
// }
// void go_to_s2(){ current_state = S2; 
//     Serial.println("received s2");
//     driveStop(); 
//     driveBackward(100);
// }
// void go_to_s3(){ current_state = S3; 
//     Serial.println("received s3");
//     driveStop(); 
//     driveSpin(100, true);
// }
// void go_to_s4(){ current_state = S4; 
//     Serial.println("received s4");
//     driveStop();
//     driveSpin(100, false);
// }
// void go_to_s5(){ current_state = S5; 
//     Serial.println("received s5");
//     spinAngle(true, 90);
    
// }
// void go_to_s6(){ current_state = S6; 
//     Serial.println("received s6");
//     spinAngle(false, 90);
// }



void transmit_state_switch() {
        if (authenticated && millis() - last_send_time >= 2000) 
    {
        // if we switched to s0 last time, switch to s3 and vice versa
        // if(just_sent_s0){
        //     just_sent_s0 = false;
        //     just_sent_s1 = true;
        //     char* my_message = (char*)SEND_SWITCH_TO_1;
        //     webSocket.sendTXT(my_message);
        // } 
        // else if(just_sent_s1){
        //     just_sent_s1 = false;
        //     just_sent_s2 = true;
        //     char* my_message = (char*)SEND_SWITCH_TO_2;
        //     webSocket.sendTXT(my_message);
        // }
        // else if(just_sent_s2){
        //     just_sent_s2 = false;
        //     just_sent_s3 = true;
        //     char* my_message = (char*)SEND_SWITCH_TO_3;
        //     webSocket.sendTXT(my_message);
        // } 
        // else if(just_sent_s3){
        //     just_sent_s3 = false;
        //     just_sent_s4 = true;
        //     char* my_message = (char*)SEND_SWITCH_TO_4;
        //     webSocket.sendTXT(my_message);
        // }
        // else if(just_sent_s4){
        //     just_sent_s4 = false;
        //     just_sent_s5 = true;
        //     char* my_message = (char*)SEND_SWITCH_TO_5;
        //     webSocket.sendTXT(my_message);
        // } 
        // else if(just_sent_s5){
        //     just_sent_s5 = false;
        //     just_sent_s6 = true;
        //     char* my_message = (char*)SEND_SWITCH_TO_6;
        //     webSocket.sendTXT(my_message);
        // }
        // else if(just_sent_s6){
        //     just_sent_s6 = false;
        //     just_sent_s0 = true;
        //     char* my_message = (char*)SEND_SWITCH_TO_0;
        //     webSocket.sendTXT(my_message);
        // }
        last_send_time = millis();
    }
}
