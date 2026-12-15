// #include "state.h"
// #include "newMotor.h"
// #include "lane_following.h"

// Adafruit_NeoPixel led(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// const char* WIFI_SSID = SECRET_SSID;
// const char* WIFI_PASSWORD = SECRET_PASS;

// const char* SERVER_IP = "10.5.9.24";  // IP of server ESP32
// const uint16_t SERVER_PORT = 80;
// const char* SERVER_PATH = "/ws";

// WebSocketsClient webSocket;
// const char *CLIENT_ID = "E40H1U59N3VT";
// bool authenticated = false;
// unsigned long last_send_time = 0;

// void webSocketEvent(WStype_t type, uint8_t* payload, size_t length);
// void transmitMessage(char *txt);

// String wavyColor = "Red"; // "red" or "blue"
// bool isLeft;

// state_func *state_functions[NUM_STATES] = {
//     state0, state1, state2, state3, state4, state5, state6};
// State *state_ptr;

// bool isPartnerDemo;
// int botNum;

// void webSocketEvent(WStype_t type, uint8_t* payload, size_t length)
// {
//     switch (type)
//     {
//         case WStype_CONNECTED:
//             Serial.println("Connected to WebSocket server");

//             // First message must be an approved ID!
//             webSocket.sendTXT(CLIENT_ID);
//             break;

//         case WStype_TEXT:
//         {
//             String message;

//             for (size_t i = 0; i < length; i++)
//             {
//                 message += (char)payload[i];
//             }

//             Serial.print("Received: ");
//             Serial.println(message);

//             if (message.indexOf("\"authenticated\"") >= 0 &&
//                 message.indexOf("\"ok\"") >= 0)
//             {
//                 authenticated = true;
//                 Serial.println("Client authenticated");
//             }

//             if (message.indexOf("\"error\"") >= 0) 
//             {
//                 authenticated = false;
//                 Serial.println("Authentication failed");
//             }

//             //Partner demo messages - recieving ESP32 state switching cases
//             if (isPartnerDemo)
//             {
//                 if (botNum == 1)
//                 {
//                     //Check the Bot 1 commands
//                     if (message.indexOf(BOT1_SWITCH_TO_5) >= 0)
//                     {
//                         state_ptr->currentState = 5;
//                         state_ptr->nextState = state_functions[state_ptr->currentState];
//                         transmitMessage(BOT1_ACK);
//                     }
//                 }
//                 else
//                 {
//                     //Checjk the bot 2 commands
//                     if (message.indexOf(BOT2_SWITCH_TO_0) >= 0)
//                     {
//                         state_ptr->currentState = 0;
//                         state_ptr->nextState = state_functions[state_ptr->currentState];
//                     }
//                     if (message.indexOf(BOT2_SWITCH_TO_6))
//                     {
//                         state_ptr->currentState = 6;
//                         state_ptr->nextState = state_functions[state_ptr->currentState];
//                     }
//                 }
//             }

//             break;
//         }

//         case WStype_DISCONNECTED:
//             authenticated = false;
//             Serial.println("Disconnected");
//             break;

//         case WStype_ERROR:
//             Serial.println("WebSocket error");
//             break;

//         default:
//         break;
//     }
// }

// void transmitMessage(char *txt)
// {
//     if (authenticated)
//     {
//         webSocket.sendTXT(txt);
//     }
// }

// void setup_websocket()
// {
//     Serial.println("Websocket settings up...");
//     WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

//     while (WiFi.status() != WL_CONNECTED) {
//         delay(50);
//         Serial.print(".");
//     }

//     Serial.println();
//     Serial.println("Wi-Fi connected");

//     webSocket.begin(
//         SERVER_IP,
//         SERVER_PORT,
//         SERVER_PATH
//     );

//     webSocket.onEvent(webSocketEvent);
//     webSocket.setReconnectInterval(5000);
//     webSocket.enableHeartbeat(15000, 3000, 2);

//     Serial.println("Websocket Setup Complete");
// }

// void setup_state(State *s)
// {
//     //change if we are doing partner demo
//     isPartnerDemo = false;
//     state_ptr = s;

//     wavyColor = "blue";
//     isLeft = wavyColor == "blue";

//     state_ptr = s;

//     // set up RGB LED so it can indicate current state
//     led.begin();
//     led.setBrightness(LED_BRIGHTNESS);
//     led.show();
// }

// void loop_state()
// {
//     Serial.println("looping state...");
//     //poll the WebSocket server for a message
//      //webSocket.loop();

//     if (state_ptr->nextState)
//     {
//         state_ptr->nextState(state_ptr);

//         // update LED colors
//     if (state_ptr->currentColor == "Red")
//     {
//     led.setPixelColor(0, 0xff0000);
//     }
//     else if (state_ptr->currentColor == "Yellow")
//     {
//     led.setPixelColor(0, 0x00ff00);
//     }
//     else if (state_ptr->currentColor == "Blue")
//     {
//     led.setPixelColor(0, 0x0000ff);
//     }
//     else
//     {
//     led.setPixelColor(0, 0xffffff);
//     }
//     led.show();
//     }
// }

// // move forward until wall detected
// void state0(State *s) {
//   s->isTransition = false;

//   if (s->wallDetected) {
//     Serial.println("Wall detected in state 0");
//     stopMotors();
//     change_state(s);
//     return;
//   }

//   driveStraight(s);
// }

// // turn around
// // note: assumes turn function is blocking
// void state1(State *s)
// {
//     if (s->isTransition)
//     {
//         Serial.println("Transitioning to state 1");
//         Serial.println("Spinning 180 degrees");
//         turnToAngle(180.0);
//     }
//     s->isTransition = false;
//     change_state(s);
// }

// // move forward until wavy lane found
// void state2(State *s)
// {
//     if (s->currentColor == "Red")
//     {
//         if (isPartnerDemo)
//         {
//             if (botNum == 1) transmitMessage(BOT2_SWITCH_TO_0);
//             else transmitMessage(BOT1_SWITCH_TO_5);
//         }
//         stopMotors();
//         turnToAngle(-70.0);
//         change_state(s);
//         return;
//     }

//     driveStraight(s);
// }

// // follow wavy lane until wall detected
// void state3(State *s)
// {
//     s->isTransition = false;

//     if (s->wallDetected)
//     {
//         turnToAngle(-90.0);
//         change_state(s);
//         return;
//     }
    
//     lane_following_loop("Red");
    
// }

// // move forward until yellow lane found
// void state4(State *s)
// {
//     s->isTransition = false;

//     if (s->currentColor == "Yellow")
//     {
//         turnToAngle(-90.0);
//         change_state(s);
//         return;
//     }

//     driveStraight(s);
    
// }

// // follow yellow lane until wall detected
// void state5(State *s)
// {
//     s->isTransition = false;

//     if (s->wallDetected)
//     {
//         turnToAngle(-90.0);
//         change_state(s);
//         return;
//     }

//     lane_following_loop("Yellow");
// }

// // return to original spot
// void state6(State *s)
// {
//     s->isTransition = false;

//     if (s->wallDetected)
//     {
//         driveStop();
//         if (isPartnerDemo)
//         {
//             if (botNum == 1) transmitMessage("bot1-returned");
//             else transmitMessage("bot2-returned");
//         }
//         return;
//     }

//     driveForward(100);
// }

// // go to next state
// void change_state(State *s)
// {
//     s->currentState++;
//     s->nextState = state_functions[s->currentState];
//     s->isTransition = true;
// }


/*

* LDKFSJ:KLSDJF:LKSJD:LKJSDLKFJ:KLSJD:LFJ:SLDJFLDSJLJ:LSDFJ:LKSJDLFJS

*/

#include "state.h"
#include "newMotor.h"
#include "lane_following.h"

Adafruit_NeoPixel led(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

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
void transmitMessage(char *txt);

String wavyColor = "Red"; // "Red" or "Blue"
bool isLeft;

state_func *state_functions[NUM_STATES] = {
    state0, state1, state2, state3, state4, state5, state6};

bool isPartnerDemo;
int botNum;

//*****BOOLEAN CHECKS FOR WEBSOCKET MESSAGES*****

//have we(bot 2) recieved the start messaged from bot 1?
bool bot2_startmessage_received = false;

//have we (bot 2) sent the message to bot 1 that we've found the red lane?
bool bot2_redlanefound_sent = false;

//have we (bot 2) recieved bot 1's message that we can start moving down
//the yellow lane?
bool bot2_startyellow_received = false;

//have we (bot 2) told bot 1 that we've returned to our starting position?
bool bot2_returned_sent = false;

//**********************************************
int time_since_last_message_test = 0;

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
            if (isPartnerDemo)
            {
                if (botNum == 1)
                {
                    if (message.indexOf(BOT1_SWITCH_TO_5) >= 0)
                    {
                        //state.currentState = 5;
                        //state.nextState = state_functions[state.currentState];

                    }
                }
                else
                {
                    if (message.indexOf(BOT2_SWITCH_TO_0) >= 0)
                    {
                        Serial.println("recieved bot2_startmessage");
                        bot2_startmessage_received = true;
                        //state.currentState = 0;
                        //state.nextState = state_functions[state.currentState];
                    }
                    if (message.indexOf(BOT2_SWITCH_TO_6))
                    {
                        Serial.println("recieved bot2_startyellow_received");
                        bot2_startyellow_received = true;
                        //state.currentState = 6;
                        //state.nextState = state_functions[state.currentState];
                    }
                }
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

void transmitMessage(char *txt)
{
    if (millis() - time_since_last_message_test > 5000) {
        time_since_last_message_test = millis();
        if (authenticated)
        {
            Serial.print("sent ");
            Serial.print(txt);
            webSocket.sendTXT(txt);
        }

    }
}

void setup_websocket()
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
}

void setup_state(State *state)
{
    pinMode(DEMO_SWITCH, INPUT);
    pinMode(BOT_SWITCH, INPUT);

    //IF isPartnerDemo is false, it is a solo demo.
    //If true, it is the partner demo.
    isPartnerDemo = digitalRead(DEMO_SWITCH) == 0;
    //BotNum either one or two
    botNum = 2 - digitalRead(BOT_SWITCH);
    Serial.print("Partner demo is ");
    if(isPartnerDemo) {
        Serial.println("true");
    } else {
        Serial.println("false");
    }
    Serial.print("Bot number is ");
    Serial.println(botNum);

    //Basing wavy lane color off of the SLIDES.
    //bot 1 follows the blue line for wavy following
    //bot 2 follows the red  line for wavy following
    if (botNum == 2) wavyColor = "Red";
    else wavyColor = "Blue";
    isLeft = wavyColor == "Blue";

    //THIS INITIALIZES THE STATE AT ZERO. Don't remove it, it breaks the state
    //loop
    *state = {state0, 0, false, false, "Black"};



    // set up RGB LED so it can indicate current state
    led.begin();
    led.setBrightness(LED_BRIGHTNESS);
    led.show();
}

void loop_state(State *state)
{
     webSocket.loop();

    //Serial.println("in state loop!");

    //************//************//************//************//*********** */
    //test: "echo" messages that we need to detect. (for testing without BC)
    if(!bot2_startmessage_received) {
        transmitMessage(BOT2_SWITCH_TO_0);
    } else if (!bot2_startyellow_received){
        transmitMessage(BOT2_SWITCH_TO_6);
    } else if(!bot2_returned_sent) {
        transmitMessage(BOT2_RETURNED);
    }
    //************//************//************//************//*********** */

    if (state->nextState)
    {
        state->nextState(state);

        // update LED colors
        led.setPixelColor(0, colors[state->currentState]);
        led.show();
    }
}

// move forward until wall detected
// same for both solo demos


void state0(State *s) {
    if(!isPartnerDemo) {
        //if solo demo, just drive straight until wall detected
            //Serial.println("in state0");
        s->isTransition = false;

    if (s->wallDetected) {
        Serial.println("Wall detected in state 0");
        stopMotors();
        change_state(s);
        return;
    }

    driveStraight(s);
    } else {
        //if partner demo, if bot2, if we recieve the start message, start
        //if no start message recieved, do nothign 
        if(bot2_startmessage_received) {
            Serial.println("in state0");
            s->isTransition = false;

            if (s->wallDetected) {
                Serial.println("Wall detected in state 0");
                stopMotors();
                change_state(s);
                return;
            }
            driveStraight(s);
        }
    }
}

// turn around
// note: assumes turn function is blocking
// same for both solo demos
void state1(State *s)
{
    if (s->isTransition)
    {
        s->wallDetected = false;
        Serial.println("Transitioning to state 1");
        Serial.println("Spinning 180 degrees");
        turnToAngle(180.0);
    }
    s->isTransition = false;
    change_state(s);
}

// move forward until wavy lane found
// bot 1: red lane, bot 2: blue lane
void state2(State *s)
{
    //decide lane color based on bot number
    //decide angle based on bot number
    String lane_color;
    float turnAngle;
    //bot 2 solo demo seems to need a different delay when turning in this
    //specific spot.
    int this_delay;
    if(botNum == 2) {
        lane_color = "Red";
        turnAngle = -90.0;
        this_delay = 500;
    } else {
        lane_color = "Blue";
        turnAngle = 90.0;
        this_delay = 700;
    }

    if (s->currentColor == wavyColor)                                                                                                                                                           
    {
        //delay a little bit so that you are more centered on the lane
        delay(this_delay);
        stopMotors();
        turnToAngle(turnAngle);
        change_state(s);
        s->wallDetected = false;
        return;
    }

    //driveStraight(s);
    driveForward(92);
}

// follow wavy lane until wall detected
void state3(State *s)
{
    String lane_color;
    float turnAngle;
    
    if (!isPartnerDemo) {
        //botnum 2 means you're following the red line
        if(botNum == 2) {
            lane_color = "Red";
            turnAngle = -70.0;
        } else {
            lane_color = "Blue";
            turnAngle = 70.0;
        }
        s->isTransition = false;

        if (s->wallDetected)
        {
            turnToAngle(turnAngle);
            change_state(s);
            return;
        }
            
        lane_following_loop(wavyColor);
    }
    else {
        if(!bot2_redlanefound_sent) {
            transmitMessage(BOT1_SWITCH_TO_5);
        }

        //this ack check is only needed after we finish moving down the red
        //lane. also BOT1_ACK is a string not a boolean
        //if(BOT1_ACK) {

        if(botNum == 2) {
            lane_color = "Red";
            turnAngle = -70.0;
        } else {
            lane_color = "Blue";
            turnAngle = 70.0;
        }
        s->isTransition = false;

        if (s->wallDetected)
        {
            turnToAngle(turnAngle);
            change_state(s);
            return;
        }
            
        lane_following_loop(wavyColor);
        //}
    }
    
}

// move forward until yellow lane found
// partner: wait for ACK first
void state4(State *s)
{
    float turnAngle;
    if(botNum == 2) {
        turnAngle = -70.0;
    } else {
        turnAngle = 110.0;
    }
    s->isTransition = false;

    if (s->currentColor == "Yellow")
    {
        delay(600);
        driveStop();
        turnToAngle(turnAngle);
        change_state(s);
        return;
    }

    // driveStraight(s);
    driveForward(90);
    
}

// follow yellow lane until wall detected
void state5(State *s)
{
    if (!isPartnerDemo) {
        driveForward(100);
        float turnAngle;
        if(botNum == 2) {
            turnAngle = -90.0;
        } else {
            turnAngle = 90.0;
        }
        s->isTransition = false;

        if (s->wallDetected)
        {
            turnToAngle(turnAngle);
            change_state(s);
            return;
        }

        lane_following_loop("Yellow");
    }
    else {
        if(bot2_startyellow_received) {
            driveForward(100);
            float turnAngle;
            if(botNum == 2) {
                turnAngle = -90.0;
            } else {
                turnAngle = 90.0;
            }
            s->isTransition = false;

            if (s->wallDetected)
            {
                turnToAngle(turnAngle);
                change_state(s);
                return;
            }

            lane_following_loop("Yellow");
        }
    }
}

// return to original spot
void state6(State *s)
{
    if (!isPartnerDemo) {
        s->isTransition = false;

        if (s->wallDetected)
        {
            driveStop();
            return;
        }

        driveForward(100);
    }

    else {
        s->isTransition = false;

        if (s->wallDetected)
        {
            driveStop();
            return;
        }

        driveForward(100);
        //if we hit a wall, we're back at the start. send a message that we 
        //got there.
        if(s->wallDetected) {
            if (!bot2_returned_sent) {
                transmitMessage(BOT2_RETURNED);
            }
        }
    }
}

// go to next state
void change_state(State *s)
{
    int nextState = s->currentState++;
    s->nextState = state_functions[nextState];
    s->wallDetected = false;
    s->isTransition = true;
}