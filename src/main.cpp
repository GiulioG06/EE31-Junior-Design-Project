#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <WebSocketsClient.h>
#include <esp32_secrets.h>

#define NUM_LEDS 1
#define LED_PIN 38
#define LED_BRIGHTNESS 32

//pin for GPIO interrupt to switch state and button pins
#define BUTTON_PIN 47
#define LED_5V_PIN 4
#define IR_SENSOR_5V_PIN 5
#define COLLISION_SENSOR_VOUT_PIN 6

//messages to send and recieve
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
const char* CLIENT_ID = "E40H1U59N3VT";
//recieving client ID
//const char* CLIENT_ID = "SAMUELGOLDEY";

//state switch wrapper function
void transmit_state_switch();

WebSocketsClient webSocket;

bool authenticated = false;
unsigned long last_send_time = 0;

//switches to state 0 and 3
void go_to_s0();
void go_to_s3();

bool just_sent_s0 = true;

//timer for the ADC
int last_sampled_sensor_pin = 0;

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
            if (message.indexOf("send_switch_to_3") >= 0) 
            {
                go_to_s3();
            }

            if (message.indexOf("send_switch_to_0") >= 0) 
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

//read pin function declaration
int read_collision_avoidance_pin();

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

    //collision sensor setup
    pinMode(LED_5V_PIN, OUTPUT);        //LED 5v supply
    digitalWrite(LED_5V_PIN, 1);
    pinMode(IR_SENSOR_5V_PIN, OUTPUT);  //Phototransistor 5V supply
    digitalWrite(IR_SENSOR_5V_PIN, 1);
    pinMode(COLLISION_SENSOR_VOUT_PIN, INPUT);  //Vout sensor input

    //calibrate the sensor
}

void loop()
{
    //Poll for a websocket message
    webSocket.loop();

    //If we receive a request for a message, send a message
    if(transmitting) {
        transmit_state_switch();
    }

    //update LED colors
    // led.setPixelColor(0, colors[current_state]);
    // led.show();

    //Read the averaged ADC value and print it
    int new_adc_read = 4096 - read_collision_avoidance_pin();
    Serial.println(new_adc_read);
    if(new_adc_read >= 1000) {
        Serial.println("Wall!");
        led.setPixelColor(0, colors[0]);
    } else {
        led.setPixelColor(0, colors[3]);
    }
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
        if (authenticated && millis() - last_send_time >= 2000) 
    {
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
        last_send_time = millis();
    }
}


//read the sensor pin every 20 milliseconds
int read_collision_avoidance_pin() {
    int adcReading_sum = 0;
    //read the pin 20 times
    for (int i = 0; i < num_samples_to_average; i++) {
        adcReading_sum += analogRead(COLLISION_SENSOR_VOUT_PIN);
    }
    //calculate average reading and return
    return(adcReading_sum / num_samples_to_average);
    
}

// //read the sensor pin every 20 milliseconds
// void read_collision_avoidance_pin() {
//     int currTime = millis();
//     if(currTime - last_sampled_sensor_pin >= 5) {
        
//         //get_average_ADC_reading();
        
//         int adcReading = analogRead(COLLISION_SENSOR_VOUT_PIN);
//         Serial.print("ADC value: ");
//         Serial.println(adcReading);

//     //update time
//         last_sampled_sensor_pin = currTime;
//     }
// }
