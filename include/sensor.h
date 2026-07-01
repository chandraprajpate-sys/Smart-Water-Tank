#ifndef SENSOR_H
#define SENSOR_H

#include <Arduino.h>

// Sensor Pins
#define TRIG_PIN D5
#define ECHO_PIN D6

// Functions
void sensorBegin();

float getDistance();
float getWaterHeight(float
tankHeight);
float getWaterPercent(float
tankHeight);

#endif