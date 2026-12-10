/*
 * color_sensing.h
 * EE31 Junior Design Project
 * 
 * Defines pins and fuctions needed to flash the LEDs and read the color 
 * sensor's phototransistor through an ADC.
 * Cleaned up on 12/1
 *
 * Authors: Brandon Douglas
 *          Dorian Kodesch
 *          Giulio Galloni
 *          Owen Lawler
 */


// TODO: move adc reading function to wherever we put general functionality
#ifndef COLOR_SENSING_H
#define COLOR_SENSING_H

#include <Arduino.h>

// Pins needed for sensor 1 on the left(?) side of the bot 
#define SENSOR1_VOUT_PIN 15
#define SENSOR1_LED_RED_PIN 16
#define SENSOR1_LED_GREEN_PIN 17
#define SENSOR1_LED_BLUE_PIN 10

// Pins needed for sensor 2
#define SENSOR2_VOUT_PIN 3
#define SENSOR2_LED_RED_PIN 45
#define SENSOR2_LED_GREEN_PIN 40
#define SENSOR2_LED_BLUE_PIN 39

// pins for indicator lights
#define INDICATOR_RED_PIN 12
#define INDICATOR_YELLOW_PIN 13
#define INDICATOR_BLUE_PIN 14

// Adding delays between lighting changes and sensor measurements gives the
// Photodetector time to settle
#define SENSOR_DELAY 15

// Take many samples and average them to reduce noise
const int NUM_SAMPLES = 20;

// Arrays for ease of switching between sensors
const int NUM_SENSORS = 2;
const int NUM_SENSOR_LEDS = 3;

const int SENSOR_PINS[NUM_SENSORS] = {SENSOR1_VOUT_PIN, SENSOR2_VOUT_PIN};
const int LED_PINS[NUM_SENSORS][NUM_SENSOR_LEDS] =
{
    {SENSOR1_LED_RED_PIN, SENSOR1_LED_GREEN_PIN, SENSOR1_LED_BLUE_PIN},
    {SENSOR2_LED_RED_PIN, SENSOR2_LED_GREEN_PIN, SENSOR2_LED_BLUE_PIN}
};

// Colors array (with Arduino string library)
const String LED_COLORS[NUM_SENSOR_LEDS] = {"Red", "Yellow", "Blue"};

// Functions
void setup_color_sensing();
void loop_color_sensing(String* colors);
void setup_pins(int sensor);
void read_sensor(int sensor, int* led_readings);
int read_adc(int pin);
String determine_color(int* led_readings, int which_sensor);
void print_results(int sensor, int* led_readings, String color_decision);

#endif