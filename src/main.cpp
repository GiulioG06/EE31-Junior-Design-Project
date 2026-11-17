// TODO:
// * sync with Brandon's modularity work
// * make this code modular
// * decide on sensor 2 pins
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
#define SENSOR1_LED_RED_PIN 16
#define SENSOR1_LED_BLUE_PIN 17
#define SENSOR1_LED_GREEN_PIN 15
#define VS_SENSOR1_VOUT_PIN 7
#define SENSOR2_LED_RED_PIN 16
#define SENSOR2_LED_BLUE_PIN 17
#define SENSOR2_LED_GREEN_PIN 15
#define VS_SENSOR2_VOUT_PIN 7
#define SENSOR_DELAY 50

int init_sensor_pins(int sensor);
int get_adc_reading(int pin);

int num_samples_to_average = 20;

void setup()
{
    Serial.begin(115200);
    pinMode(SENSOR1_LED_RED_PIN, OUTPUT);
    digitalWrite(SENSOR1_LED_RED_PIN, 0);
    pinMode(SENSOR1_LED_BLUE_PIN, OUTPUT);
    digitalWrite(SENSOR1_LED_BLUE_PIN, 0);
    pinMode(SENSOR1_LED_GREEN_PIN, OUTPUT);
    digitalWrite(SENSOR1_LED_GREEN_PIN, 0);
    pinMode(VS_SENSOR1_VOUT_PIN, INPUT);

    pinMode(SENSOR2_LED_RED_PIN, OUTPUT);
    digitalWrite(SENSOR2_LED_RED_PIN, 0);
    pinMode(SENSOR2_LED_BLUE_PIN, OUTPUT);
    digitalWrite(SENSOR2_LED_BLUE_PIN, 0);
    pinMode(SENSOR2_LED_GREEN_PIN, OUTPUT);
    digitalWrite(SENSOR2_LED_GREEN_PIN, 0);
    pinMode(VS_SENSOR2_VOUT_PIN, INPUT);
}

void loop()
{
    int red_reading = 0;
    int blue_reading = 0;
    int green_reading = 0;
    delay(SENSOR_DELAY);
    int background_reading = get_adc_reading(VS_SENSOR1_VOUT_PIN);

    digitalWrite(SENSOR1_LED_RED_PIN, 1);
    delay(SENSOR_DELAY);
    red_reading = get_adc_reading(VS_SENSOR1_VOUT_PIN) - background_reading;
    digitalWrite(SENSOR1_LED_RED_PIN, 0);
    digitalWrite(SENSOR1_LED_BLUE_PIN, 1);
    delay(SENSOR_DELAY);
    blue_reading = get_adc_reading(VS_SENSOR1_VOUT_PIN) - background_reading;
    digitalWrite(SENSOR1_LED_BLUE_PIN, 0);
    digitalWrite(SENSOR1_LED_GREEN_PIN, 1);
    delay(SENSOR_DELAY);
    green_reading = get_adc_reading(VS_SENSOR1_VOUT_PIN) - background_reading;
    digitalWrite(SENSOR1_LED_GREEN_PIN, 0);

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