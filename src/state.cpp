#include "state.h"
#include "newMotor.h"
#include "lane_following.h"
#include "collision_avoidance.h"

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

int time_since_wavy_following_start = 0;
bool wavy_following_started = false;

void webSocketEvent(WStype_t type, uint8_t* payload, size_t length);
bool transmitMessage(const char *txt);

String wavyColor = "Red"; // "Red" or "Blue"
bool isLeft;

state_func *state_functions[NUM_STATES] = {
    state0, state1, state2, state3, state4, state5, state6};

bool isPartnerDemo;
int botNum;

//*****BOOLEAN CHECKS FOR WEBSOCKET MESSAGES*****

// have we (bot 2) recieved the start messaged from bot 1?
bool bot2_startmessage_received = false;

// have we (bot 2) sent the message to bot 1 that we've found the red lane?
bool bot2_redlanefound_sent = false;

// have we (bot 2) recieved bot 1's message that we can start moving down
// the yellow lane?
bool bot2_startyellow_received = false;

// have we (bot 2) told bot 1 that we've returned to our starting position?
bool bot2_returned_sent = false;

// have we (bot 2) recieved bot 2's message that we can star moving down
// the yellow lane?
bool bot1_ack_received = false;

bool bot2_ack_received = false;

bool bot1_bluelanefound_sent = false;

bool bot1_returned_sent = false;

bool bot1_has_acked_bot2_return = false;

bool bot1_startyellow_received = false;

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
                        transmitMessage(BOT1_ACK);
                        bot1_startyellow_received = true;
                        //state.currentState = 5;
                        //state.nextState = state_functions[state.currentState];

                    }

                    if (message.indexOf(BOT2_RETURNED) >= 0)
                    {
                        transmitMessage(BOT1_ACK);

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
                    if (message.indexOf(BOT2_SWITCH_TO_6) >= 0)
                    {
                        Serial.println("recieved bot2_startyellow_received");
                        bot2_startyellow_received = true;
                        //state.currentState = 6;
                        //state.nextState = state_functions[state.currentState];
                    }

                    if (message.indexOf(BOT1_ACK) >= 0)
                    {
                        Serial.println("recieved bot1_ack_received");
                        bot1_ack_received = true;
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

bool transmitMessage(const char *txt)
{
    if (!authenticated) {
        Serial.println("Not authenticated, cannot send message");
        return false;
    }
    if (millis() - time_since_last_message_test <= 5000) {
        return false;
    }

    time_since_last_message_test = millis();
    Serial.print("Sent ");
    Serial.println(txt);
    return webSocket.sendTXT(txt);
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

void ledSignal() {
    for (int i = 0; i < 3; i++) {
        led.setPixelColor(0, 0xffffff); // White
        led.show();
        delay(150);
        led.setPixelColor(0, 0);
        led.show();
        delay(150);
    }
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
    //led.begin();
    //led.setBrightness(LED_BRIGHTNESS);
    //led.show();
}

void loop_state(State *state)
{
     webSocket.loop();

    //Serial.println("in state loop!");

    //************//************//************//************//*********** */
    //test: "echo" messages that we need to detect. (for testing without BC)
    if (FAKE_BOT1) {
        static unsigned long last_fake_message = 0;
        if (isPartnerDemo && botNum == 2 && authenticated && millis() - last_fake_message > 5000) {
            last_fake_message = millis();
            if (!bot2_startmessage_received) {
                webSocket.sendTXT(BOT2_SWITCH_TO_0);
                Serial.println("FAKE: Sending BOT2_SWITCH_TO_0");
            } else if (state->nextState == state4 && !bot1_ack_received) {
                webSocket.sendTXT(BOT1_ACK);
                Serial.println("FAKE: Sending BOT1_ACK");
            } else if (state->nextState == state5 && !bot2_startyellow_received) {
                webSocket.sendTXT(BOT2_SWITCH_TO_6);
                Serial.println("FAKE: Sending BOT2_SWITCH_TO_6");
            }
        }
    }
    //************//************//************//************//*********** */

    if (state->nextState)
    {
        state->nextState(state);

        // update LED colors
        //led.setPixelColor(0, colors[state->currentState]);
        //led.show();
    }
}

// move forward until wall detected
// same for both solo demos


void state0(State *s) {
    if(!isPartnerDemo) {
        digitalWrite(IR_LED_PIN, 1);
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
        //if no start message recieved, do nothig
        static bool ledSignaled = false;
        if (botNum == 1) {
            if (!ledSignaled) {
                ledSignal();
                ledSignaled = true;
            }
            digitalWrite(IR_LED_PIN, 1);

            s->isTransition = false;

            if (s->wallDetected) {
                Serial.println("Wall detected in state 0");
                stopMotors();
                change_state(s);
                return;
            }

            driveStraight(s);
        }
        else {
            if(bot2_startmessage_received) {
                digitalWrite(IR_LED_PIN, 1);
                if (!ledSignaled) {
                    ledSignal();
                    ledSignaled = true;
                }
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
}

// turn around
// note: assumes turn function is blocking
// same for both solo demos
void state1(State *s)
{
    float turnAngle;

    if(botNum == 2) {
        turnAngle = 180.0;
    } else {
        turnAngle = -180.0;
    }

    if (s->isTransition)
    {
        s->wallDetected = false;
        Serial.println("Transitioning to state 1");
        Serial.println("Spinning 180 degrees");
        turnToAngle(turnAngle);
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
        this_delay = 700;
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
    driveForward(95);
}

// follow wavy lane until wall detected
void state3(State *s)
{
    if (!wavy_following_started) {
        wavy_following_started = true;
        time_since_wavy_following_start = millis();
    }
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
        if (botNum == 1) {
            if(botNum == 1 && !bot1_bluelanefound_sent) {
            bot1_bluelanefound_sent = transmitMessage(BOT2_SWITCH_TO_0);
            }

            if(millis() - time_since_wavy_following_start < 5000) {
                digitalWrite(IR_LED_PIN, 0);
            } else {
                digitalWrite(IR_LED_PIN, 1);
        }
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
                if(millis() - time_since_wavy_following_start > 5000) {
                    turnToAngle(turnAngle);
                    change_state(s);
                    return;
                }
            }
                
            lane_following_loop(wavyColor);
        }

        else {
            if(millis() - time_since_wavy_following_start < 5000) {
            digitalWrite(IR_LED_PIN, 0);
        } else {
            digitalWrite(IR_LED_PIN, 1);
        }

        if(botNum == 2 && !bot2_redlanefound_sent) {
            bot2_redlanefound_sent = transmitMessage(BOT1_SWITCH_TO_5);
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
            if(millis() - time_since_wavy_following_start > 5000) {
                turnToAngle(turnAngle);
                change_state(s);
                return;
            }
        }
            
        lane_following_loop(wavyColor);
        }
    }
}

// move forward until yellow lane found
// partner: wait for ACK first
void state4(State *s)
{
    if (isPartnerDemo && botNum == 2 && !bot1_ack_received) {
        stopMotors();
        if (!bot2_redlanefound_sent) {
            bot2_redlanefound_sent = transmitMessage(BOT1_SWITCH_TO_5);
        }
        return;
    }

    float turnAngle;
    if(botNum == 2) {
        turnAngle = -80.0;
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
        if (botNum == 1) {
            if (!bot1_startyellow_received) {
                stopMotors();
            }

            else {
                if (!bot2_ack_received) {
                    bot2_ack_received = transmitMessage("bot2-ack");
                }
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
        if (botNum == 1) {
            s->isTransition = false;

            if (s->wallDetected)
            {
                driveStop();
                if (!bot1_returned_sent) {
                    bot1_returned_sent = transmitMessage("bot1-returned");
                }

                if (bot2_returned_sent && !bot1_has_acked_bot2_return) {
                    ledSignal();
                    bot1_has_acked_bot2_return = true;
                }
                return;
            }

            driveForward(100);

        }

        else {
            s->isTransition = false;
        static bool isHome = false;

        if (s->wallDetected && !isHome)
        {
            isHome = true;
            driveStop();
            ledSignal();
        }

        if (isHome) {
            driveStop();
            if (botNum == 2 && !bot2_returned_sent) {
                bot2_returned_sent = transmitMessage(BOT2_RETURNED);
            }
            return;
        }

        driveForward(100);
        //if we hit a wall, we're back at the start. send a message that we 
        //got there.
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