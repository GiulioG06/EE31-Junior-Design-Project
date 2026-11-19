// TODO:
// * sync with Brandon's modularity work
// * make this code modular
// * decide on sensor 2 pins
#include <Arduino.h>

// color sensor pin assignments
#define VS_SENSOR1_LED_RED_PIN 16
#define VS_SENSOR1_LED_GREEN_PIN 15
#define VS_SENSOR1_LED_BLUE_PIN 17
#define VS_SENSOR1_VOUT_PIN 7
#define VS_SENSOR2_LED_RED_PIN 21
#define VS_SENSOR2_LED_GREEN_PIN 45
#define VS_SENSOR2_LED_BLUE_PIN 40
#define VS_SENSOR2_VOUT_PIN 9
#define SENSOR_DELAY 50

const int num_sensors = 2;
const int num_leds = 3;

// for ease of switching between sensors
const int vs_sensor_pins[num_sensors] = {
    VS_SENSOR1_VOUT_PIN, VS_SENSOR2_VOUT_PIN};
const int vs_led_pins[num_sensors][num_leds] =
{
    {VS_SENSOR1_LED_RED_PIN, VS_SENSOR1_LED_GREEN_PIN, VS_SENSOR1_LED_BLUE_PIN},
    {VS_SENSOR2_LED_RED_PIN, VS_SENSOR2_LED_GREEN_PIN, VS_SENSOR2_LED_BLUE_PIN}
};
const String led_colors[num_leds] = {"Red", "Green", "Blue"};

void init_vs_sensor_pins(int sensor);
void get_vs_sensor_reading(int sensor, int* led_readings);
int get_adc_reading(int pin);
String get_color(int* led_readings);
void print_result(int sensor, int* led_readings, String color);

int num_samples_to_average = 20;

void setup()
{
    Serial.begin(115200);

    for (int ii = 0; ii < num_sensors; ii++)
    {
        init_vs_sensor_pins(ii);
    }
}

void loop()
{
    for (int ii = 0; ii < num_sensors; ii++)
    {
        int led_readings[num_leds+1];
        get_vs_sensor_reading(ii, led_readings);
        String color = get_color(led_readings);
        print_result(ii, led_readings, color);
    }
}

void init_vs_sensor_pins(int sensor)
{
    int sensor_pin = vs_sensor_pins[sensor];
    int led_pin;

    pinMode(sensor_pin, INPUT);
    for (int ii = 0; ii < num_leds; ii++)
    {
        led_pin = vs_led_pins[sensor][ii];
        pinMode(led_pin, OUTPUT);
        digitalWrite(led_pin, 0);
    }
}

void get_vs_sensor_reading(int sensor, int* led_readings)
{
    int sensor_pin = vs_sensor_pins[sensor];

    delay(SENSOR_DELAY);
    led_readings[0] = get_adc_reading(sensor_pin);
    delay(SENSOR_DELAY);

    for (int ii = 0; ii < num_leds; ii++)
    {
        int led_pin = vs_led_pins[sensor][ii];
        digitalWrite(led_pin, 1);
        delay(SENSOR_DELAY);
        led_readings[ii+1] = get_adc_reading(sensor_pin) - led_readings[0];
        delay(SENSOR_DELAY);
        digitalWrite(led_pin, 0);
    }

    delay(SENSOR_DELAY);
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
    int background_reading = led_readings[0];
    int red_reading = led_readings[1];
    int green_reading = led_readings[2];
    int blue_reading = led_readings[3];

    if ((red_reading < 300) && (green_reading > 700))
    {
        color = "Blue";
    }
    else if ((red_reading > 300) && (green_reading > 1000))
    {
        color = "Yellow";
    }
    else if (red_reading > 300)
    {
        color = "Red";
    }
    else
    {
        color = "Black";
    }

    return color;
}

void print_result(int sensor, int* led_readings, String color)
{
    Serial.print("Sensor ");
    Serial.print(sensor+1);
    Serial.println(":");

    Serial.print("Background: ");
    Serial.println(led_readings[0]);

    for (int ii = 0; ii < num_leds; ii++)
    {
        Serial.print(led_colors[ii]);
        Serial.print(": ");
        Serial.println(led_readings[ii+1]);
    }

    Serial.print("Color: ");
    Serial.println(color);
    Serial.println("");
}