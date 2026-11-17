// TODO:
// * sync with Brandon's modularity work
// * make this code modular
// * decide on sensor 2 pins
#include <Arduino.h>

#define NUM_LEDS 1
#define LED_PIN 38
#define LED_BRIGHTNESS 32

// pin for GPIO interrupt to switch state
#define BUTTON_PIN 47

// color sensor pin assignments
#define SENSOR1_LED_RED_PIN 16
#define SENSOR1_LED_GREEN_PIN 15
#define SENSOR1_LED_BLUE_PIN 17
#define VS_SENSOR1_VOUT_PIN 7
#define SENSOR2_LED_RED_PIN 16
#define SENSOR2_LED_GREEN_PIN 15
#define SENSOR2_LED_BLUE_PIN 17
#define VS_SENSOR2_VOUT_PIN 7
#define SENSOR_DELAY 50

String led_colors[num_leds] = {"Red", "Green", "Blue"};

const int num_sensors = 2;
const int num_leds = 3;

// for ease of switching between sensors
int sensor_led_pins[num_sensors][num_leds] = {
    {SENSOR1_LED_RED_PIN, SENSOR1_LED_GREEN_PIN, SENSOR1_LED_BLUE_PIN},
    {SENSOR2_LED_RED_PIN, SENSOR2_LED_GREEN_PIN, SENSOR2_LED_BLUE_PIN}
};

int sensor_pins[num_sensors] = {VS_SENSOR1_VOUT_PIN, VS_SENSOR2_VOUT_PIN}; 

void init_sensor_pins(int sensor);
int* get_sensor_reading(int sensor);
int get_adc_reading(int pin);
String get_color(int* led_readings);
void print_result(int sensor, int* led_readings, String color);

int num_samples_to_average = 20;

void setup()
{
    Serial.begin(115200);
    for (int ii = 1; ii <= num_sensors; ii++)
    {
        init_sensor_pins(ii);
    }
}

void loop()
{
    for (int ii = 1; ii <= num_sensors; ii++)
    {
        int* led_readings = get_sensor_reading(ii);
        String color = get_color(led_readings);
        print_result(ii, led_readings, color);
    }

    Serial.println("");
}

void init_sensor_pins(int sensor)
{
    int sensor_pin = sensor_pins[sensor];
    int* led_pins = sensor_led_pins[sensor];

    pinMode(sensor_pin, INPUT);
    for (int ii = 0; ii < num_leds; ii++)
    {
        int led_pin = led_pins[ii];
        pinMode(led_pin, OUTPUT);
        digitalWrite(led_pin, 0);
    }
}

int* get_sensor_reading(int sensor)
{
    int sensor_pin = sensor_pins[sensor];
    int* led_pins = sensor_led_pins[sensor];

    // adc_readings = background red green blue
    int led_readings[num_leds];
    int background_reading = get_adc_reading(sensor_pin);
    delay(SENSOR_DELAY);

    for (int ii = 1; ii <= num_leds; ii++)
    {
        digitalWrite(led_pins[ii], 1);
        led_readings[ii] = get_adc_reading(sensor_pin) - background_reading;
        delay(SENSOR_DELAY);
        digitalWrite(led_pins[ii], 0);
    }

    return led_readings;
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

String get_color(int* led_readings)
{
    String color = "None";
    if (led_readings[2] > 600)
    {
        color = "Blue";
    }
    else if ((led_readings[0] > 1000) and (led_readings[1] > 300))
    {
        color = "Yellow";
    }
    else if (led_readings[0] > 400)
    {
        color = "Red";
    }
    else
    {
        color = "Black";
    }
}

void print_result(int sensor, int* led_readings, String color)
{
    Serial.print("Sensor ");
    Serial.print(sensor);
    Serial.println(":");

    for (int ii = 0; ii < num_leds; ii++)
    {
        Serial.print(led_colors[ii]);
        Serial.print(": ");
        Serial.println(led_readings[ii]);
    }

    Serial.print("Color: ");
    Serial.println(color);
    Serial.println("");
}