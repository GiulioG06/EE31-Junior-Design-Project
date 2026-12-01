/*
 * color_sensing.cpp
 * EE31 Junior Design Project
 * 
 * Implementations for functions in color_sensing.h
 * Cleaned up on 12/1
 *
 * Authors: Brandon Douglas
 *          Dorian Kodesch
 *          Giulio Galloni
 *          Owen Lawler
 */

#include "color_sensing.h"

void setup_color_sensing()
{
    for (int ii = 0; ii < NUM_SENSORS; ii++)
    {
        setup_pins(ii);
    }
}

void loop_color_sensing(String* colors)
{
    for (int ii = 0; ii < NUM_SENSORS; ii++)
    {
        int led_readings[NUM_SENSOR_LEDS+1];
        read_sensor(ii, led_readings);
        colors[ii] = determine_color(led_readings);
        print_results(ii, led_readings, colors[ii]);
    }
}

void setup_pins(int sensor)
{
    int sensor_pin = SENSOR_PINS[sensor];
    int led_pin;

    pinMode(sensor_pin, INPUT);
    for (int ii = 0; ii < NUM_SENSOR_LEDS; ii++)
    {
        led_pin = LED_PINS[sensor][ii];
        pinMode(led_pin, OUTPUT);
        digitalWrite(led_pin, 0);
    }
}

void read_sensor(int sensor, int* led_readings)
{
    int sensor_pin = SENSOR_PINS[sensor];

    led_readings[0] = read_adc(sensor_pin);

    for (int ii = 0; ii < NUM_SENSOR_LEDS; ii++)
    {
        int led_pin = LED_PINS[sensor][ii];
        digitalWrite(led_pin, 1);
        led_readings[ii+1] = read_adc(sensor_pin) - led_readings[0];
        digitalWrite(led_pin, 0);
    }

    delay(SENSOR_DELAY);
}

int read_adc(int pin)
{
    delay(SENSOR_DELAY);
    int adc_reading_sum = 0;

    for (int i = 0; i < NUM_SAMPLES; i++) {
        adc_reading_sum += analogRead(pin);
    }
    delay(SENSOR_DELAY);

    return(adc_reading_sum / NUM_SAMPLES);
}

String determine_color(int* led_readings)
{
    String color = "None";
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

void print_results(int sensor, int* led_readings, String color_decision)
{
    Serial.print("Sensor ");
    Serial.print(sensor+1);
    Serial.println(":");

    Serial.print("Background: ");
    Serial.println(led_readings[0]);

    for (int ii = 0; ii < NUM_SENSOR_LEDS; ii++)
    {
        Serial.print(LED_COLORS[ii]);
        Serial.print(": ");
        Serial.println(led_readings[ii+1]);
    }

    Serial.print("Color: ");
    Serial.println(color_decision);
    Serial.println("");
}