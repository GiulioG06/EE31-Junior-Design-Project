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

int time_since_last_black = 0;

void setup_color_sensing()
{
    Serial.println("Color Sensing Setup...");
    for (int ii = 0; ii < NUM_SENSORS; ii++)
    {
        setup_pins(ii);
    }

    pinMode(INDICATOR_RED_PIN, OUTPUT);
    pinMode(INDICATOR_YELLOW_PIN, OUTPUT);
    pinMode(INDICATOR_BLUE_PIN, OUTPUT);

    Serial.println("Finished Color Sensing Setup!");
}

void loop_color_sensing(String* colors)
{
    //if youre preivous color was BLACK for both sensors, add a deadtime
    //check if at least a certain time has passed since this deadtime
    //before sampling again.
    // if((colors[0] == colors[1]) && (colors[1] == "Black")) {
    //     time_since_last_black = millis();
    // }

    //read sensors
    //create temp variables for each sensors color without putting them into
    //real color
    String tempColors[2];
    tempColors[0] == "Purple";
    tempColors[1] == "Pink";
    for (int ii = 0; ii < NUM_SENSORS; ii++)
    {
        int led_readings[NUM_SENSOR_LEDS+1];
        read_sensor(ii, led_readings);
        tempColors[ii] = determine_color(led_readings, ii);
        Serial.println("temp 0 = " + tempColors[0]);
        Serial.println("temp 1 = " + tempColors[1]);
         //print_results(ii, led_readings, colors[ii]);
    }

    //check if both are black. if so, update lock count and put in new values
    if((tempColors[0] == tempColors[1]) && (tempColors[0] == "Black")) {
        colors[0] = tempColors[0];
        colors[1] = tempColors[1];
        time_since_last_black = millis();
        //prev 20
    } else if (millis() - time_since_last_black > 150) {
        colors[0] = tempColors[0];
        colors[1] = tempColors[1];
    }


    // //only update color if you're outside the black lockout time.
    //     if(millis() - time_since_last_black > 50) {
    //         colors[ii] = determine_color(led_readings, ii);
    //     }

    // indicate color sensing result with the LEDs
    // currently, only indicates color when both sensors agree -- we don't
    // have the pins to indicate each sensor's individual reading
    // also all lights off = black
    if (colors[0] == colors[1])
    {
        digitalWrite(INDICATOR_RED_PIN, colors[0] == "Red");
        digitalWrite(INDICATOR_YELLOW_PIN, colors[0] == "Yellow");
        digitalWrite(INDICATOR_BLUE_PIN, colors[0] == "Blue");
    }
    else
    {
        digitalWrite(INDICATOR_RED_PIN, 0);
        digitalWrite(INDICATOR_YELLOW_PIN, 0);
        digitalWrite(INDICATOR_BLUE_PIN, 0);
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

//TODO: pass in argument for sensor 1 vs sensor 2
//sensor 1 is driver side, sensor 2 is passenger side
String determine_color(int* led_readings, int which_sensor)
{
    String color = "None";
    int red_reading = led_readings[1];
    int green_reading = led_readings[2];
    int blue_reading = led_readings[3];

    if(which_sensor == 0) {
        //driver side sensor (sensor 1)
        //if ((green_reading > 600) && (red_reading > 500) && (blue_reading > 20))
        if ((green_reading > 520) && (red_reading > 460))
        {
            color = "Yellow";
        }
        //else if ((green_reading > 330)  && (red_reading > 50) && (blue_reading > 120))
        //below good
        //else if ((green_reading > 200)  && (green_reading < 500) && (red_reading > 0) && (red_reading < 440) && (blue_reading > 60))
        else if ((green_reading > 200)  && (green_reading < 500) && (red_reading > 0) && (red_reading < 440) && (blue_reading > 60))
        {
            color = "Blue";
        }
        //else if (red_reading > 175  && (red_reading > green_reading))
        //from prev commit
        //else if ((red_reading > 140) && (red_reading < 500) && (green_reading < 250))
        //trial
        else if ((red_reading > 100) && (red_reading < 500) && (green_reading < 250))
        {
            color = "Red";
        }
        else
        {
            color = "Black";
        }
    } else {
        //Serial.print("hi\n");
        //passenger side sensor (sensor 2)
        if ((blue_reading > 1700) && (red_reading > 1000) && (green_reading > 50))
        {
            color = "Yellow";
        }
        //else if ((blue_reading > 1100) && (red_reading > 140) && (green_reading > 330))
        //below good
        //else if ((blue_reading > 500) && (blue_reading < 1700) && (red_reading > 0) && (red_reading < 1000) && (green_reading > 0))
        else if ((blue_reading > 500) && (blue_reading < 1700) && (red_reading > 0) && (red_reading < 1000) && (green_reading > 100))
        {
            color = "Blue";
        }
        //prev commit
        //else if ((red_reading > 400) && (red_reading > green_reading) && (blue_reading < 1000))
        //current
        else if ((red_reading > 300) && (red_reading > green_reading) && (blue_reading < 1000))
        {
            color = "Red";
        }
        else
        {
            color = "Black";
        }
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