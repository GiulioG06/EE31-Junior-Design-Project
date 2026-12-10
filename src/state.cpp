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

String wavyColor = "Red"; // "red" or "blue"
bool isLeft;

state_func *state_functions[NUM_STATES] = {
    state0, state1, state2, state3, state4, state5, state6};
State *state;

bool isPartnerDemo;
int botNum;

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
                        state->currentState = 5;
                        state->nextState = state_functions[state->currentState];
                        transmitMessage(BOT1_ACK);
                    }
                }
                else
                {
                    if (message.indexOf(BOT2_SWITCH_TO_0) >= 0)
                    {
                        state->currentState = 0;
                        state->nextState = state_functions[state->currentState];
                    }
                    if (message.indexOf(BOT2_SWITCH_TO_6))
                    {
                        state->currentState = 6;
                        state->nextState = state_functions[state->currentState];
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
    if (authenticated)
    {
        webSocket.sendTXT(txt);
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

void setup_state(State *s)
{
    isPartnerDemo = false;
    state = s;

    wavyColor = "blue";
    isLeft = wavyColor == "blue";

    *state = {state0, 0, false, false, "black"};

    // set up RGB LED so it can indicate current state
    led.begin();
    led.setBrightness(LED_BRIGHTNESS);
    led.show();
}

void loop_state()
{
    // webSocket.loop();

    if (state->nextState)
    {
        state->nextState(state);

        // update LED colors
        if (state->currentColor == "Red")
{
    led.setPixelColor(0, 0xff0000);
    }
    else if (state->currentColor == "Yellow")
    {
    led.setPixelColor(0, 0x00ff00);
    }
    else if (state->currentColor == "Blue")
    {
    led.setPixelColor(0, 0x0000ff);
    }
    else
    {
    led.setPixelColor(0, 0xffffff);
    }
    led.show();
        }
}

// move forward until wall detected
void state0(State *s) {
  s->isTransition = false;

  if (s->wallDetected) {
    Serial.println("Wall detected in state 0");
    stopMotors();
    change_state(s);
    return;
  }

  driveStraight(s);
}

// turn around
// note: assumes turn function is blocking
void state1(State *s)
{
    if (s->isTransition)
    {
        Serial.println("Transitioning to state 1");
        Serial.println("Spinning 180 degrees");
        turnToAngle(180.0);
    }
    s->isTransition = false;
    change_state(s);
}

// move forward until wavy lane found
void state2(State *s)
{
    if (s->currentColor == "Red")
    {
        if (isPartnerDemo)
        {
            if (botNum == 1) transmitMessage(BOT2_SWITCH_TO_0);
            else transmitMessage(BOT1_SWITCH_TO_5);
        }
        stopMotors();
        turnToAngle(-70.0);
        change_state(s);
        return;
    }

    driveStraight(s);
}

// follow wavy lane until wall detected
void state3(State *s)
{
    s->isTransition = false;

    if (s->wallDetected)
    {
        turnToAngle(-90.0);
        change_state(s);
        return;
    }
    
    lane_following_loop("Red");
    
}

// move forward until yellow lane found
void state4(State *s)
{
    s->isTransition = false;

    if (s->currentColor == "Yellow")
    {
        turnToAngle(-90.0);
        change_state(s);
        return;
    }

    driveStraight(s);
    
}

// follow yellow lane until wall detected
void state5(State *s)
{
    s->isTransition = false;

    if (s->wallDetected)
    {
        turnToAngle(-90.0);
        change_state(s);
        return;
    }

    lane_following_loop("Yellow");
}

// return to original spot
void state6(State *s)
{
    s->isTransition = false;

    if (s->wallDetected)
    {
        driveStop();
        if (isPartnerDemo)
        {
            if (botNum == 1) transmitMessage("bot1-returned");
            else transmitMessage("bot2-returned");
        }
        return;
    }

    driveForward(100);
}

// go to next state
void change_state(State *s)
{
    s->currentState++;
    s->nextState = state_functions[s->currentState];
    s->isTransition = true;
}