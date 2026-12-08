#include "collision_avoidance.h"

void setup_collision_avoidance()
{
    // pinMode(IR_SENSOR_VIN_PIN, OUTPUT); //Phototransistor 5V supply
    // digitalWrite(IR_SENSOR_VIN_PIN, 1);
    pinMode(IR_SENSOR_VOUT_PIN, INPUT); //Vout sensor input
    // pinMode(IR_SENSOR_LED_PIN, OUTPUT); //LED 5v supply
    // digitalWrite(IR_SENSOR_LED_PIN, 1);
}

bool loop_collision_avoidance()
{
    int adc_reading = read_ir_sensor();
    Serial.print("IR Reading: ");
    Serial.println(adc_reading);
    return adc_reading >= 20;
}

int read_ir_sensor() {
    int adc_reading_sum = 0;
    //read the pin 20 times
    for (int i = 0; i < NUM_SAMPLES_TO_AVG; i++) {
        adc_reading_sum += analogRead(IR_SENSOR_VOUT_PIN);
    }
    //calculate average reading and return
    return(adc_reading_sum / NUM_SAMPLES_TO_AVG);
    
}