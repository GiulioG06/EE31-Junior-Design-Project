#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <WebSocketsClient.h>
#include <esp32_secrets.h>

#define NUM_LEDS 1
#define LED_PIN 38
#define LED_BRIGHTNESS 32

//pin for GPIO interrupt to switch state
#define BUTTON_PIN 47

//color sensor pin assignments
#define LED_RED_PIN 16
#define LED_BLUE_PIN 17
#define LED_GREEN_PIN 15
#define VS_SENSOR_VOUT_PIN 7
#define SENSOR_DELAY 50

//messages to send and receive
const char * SEND_SWITCH_TO_0 = "send_switch_to_0";
const char * SEND_SWITCH_TO_3  = "send_switch_to_3";
const char * RECEIVE_SWITCH_TO_0 = "receive_switch_to_0";
const char * RECEIVE_SWITCH_TO_3  = "receive_switch_to_3";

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

//is this the transmitting or recieveing bot?
const bool transmitting = true;

//transmitting ID
//const char* CLIENT_ID = "E40H1U59N3VT";
//recieving client ID
const char* CLIENT_ID = "SAMUELGOLDEY";

//state switch wrapper function
void transmit_state_switch();

WebSocketsClient webSocket;

bool authenticated = false;
unsigned long last_send_time = 0;

//switches to state 0 and 3
void go_to_s0();
void go_to_s3();

bool just_sent_s0 = true;

int get_adc_reading(int pin);

int num_samples_to_average = 20;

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

//add 1 to the state
void change_state();

// create LED instance for the built-in LED
Adafruit_NeoPixel led(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// we will probably incorporate the color array into a more comprehensive state
// table as we add more complex state behaviors
enum State {S0, S1, S2, S3, S4, S5, S6, NUM_STATES};
const uint32_t colors[NUM_STATES] = {
    0xff0000, 0xff6700, 0xffc40c, 0x00ff00, 0x0000ff, 0x541388, 0xe0218a};

State current_state = S0;

void setup()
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

    //color sensor LED setup
    pinMode(LED_RED_PIN, OUTPUT);
    digitalWrite(LED_RED_PIN, 0);
    pinMode(LED_BLUE_PIN, OUTPUT);
    digitalWrite(LED_BLUE_PIN, 0);
    pinMode(LED_GREEN_PIN, OUTPUT);
    digitalWrite(LED_GREEN_PIN, 0);
    pinMode(VS_SENSOR_VOUT_PIN, INPUT);
}

void loop()
{
    // //Poll for a websocket message
    // webSocket.loop();

    // //If we receive a request for a message, send a message
    // if(transmitting) {
    //     transmit_state_switch();
    // }

    // //update LED colors
    // led.setPixelColor(0, colors[current_state]);
    // led.show();

    //ADC values
    int red_reading = 0;
    int blue_reading = 0;
    int green_reading = 0;
    delay(SENSOR_DELAY);
    int background_reading = get_adc_reading(VS_SENSOR_VOUT_PIN);

    digitalWrite(LED_RED_PIN, 1);
    delay(SENSOR_DELAY);
    red_reading = get_adc_reading(VS_SENSOR_VOUT_PIN) - background_reading;
    digitalWrite(LED_RED_PIN, 0);
    digitalWrite(LED_BLUE_PIN, 1);
    delay(SENSOR_DELAY);
    blue_reading = get_adc_reading(VS_SENSOR_VOUT_PIN) - background_reading;
    digitalWrite(LED_BLUE_PIN, 0);
    digitalWrite(LED_GREEN_PIN, 1);
    delay(SENSOR_DELAY);
    green_reading = get_adc_reading(VS_SENSOR_VOUT_PIN) - background_reading;
    digitalWrite(LED_GREEN_PIN, 0);


    //get decision function - TODO: wrap in function
    char colorUnder = 'n';
    if(blue_reading > 600) {
        colorUnder = 'u';
    } else if ((red_reading > 1000) && (green_reading > 300)){
        colorUnder = 'y';
    } else if (red_reading > 400) {
        colorUnder = 'r';
    } else {
        colorUnder = 'b';
    }

    Serial.println(colorUnder);

    Serial.print("Background: ");
    Serial.println(background_reading);
    Serial.print("Red: ");
    Serial.println(red_reading);
    Serial.print("Blue: ");
    Serial.println(blue_reading);
    Serial.print("Green: ");
    Serial.println(green_reading);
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

int get_adc_reading(int pin)
{
    int adcReading_sum = 0;
    //read the pin 20 times
    for (int i = 0; i < num_samples_to_average; i++) {
        adcReading_sum += analogRead(pin);
    }
    //calculate average reading and return
    return(adcReading_sum / num_samples_to_average);
}