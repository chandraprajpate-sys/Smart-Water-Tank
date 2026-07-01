#include "sensor.h"

#define FILTER_SAMPLES 10

void sensorBegin()
{
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
    digitalWrite(TRIG_PIN, LOW);
}

float getDistance()
{
    float total = 0;
    int valid = 0;

    for (int i = 0; i < FILTER_SAMPLES; i++)
    {
        digitalWrite(TRIG_PIN, LOW);
        delayMicroseconds(2);

        digitalWrite(TRIG_PIN, HIGH);
        delayMicroseconds(10);

        digitalWrite(TRIG_PIN, LOW);

        long duration = pulseIn(ECHO_PIN, HIGH, 30000);

        if (duration == 0)
            continue;

        float distance = duration * 0.0343 / 2.0;

        if (distance > 2 && distance < 400)
        {
            total += distance;
            valid++;
        }

        delay(5);
    }

    if (valid == 0)
        return -1;

    return total / valid;
}

float getWaterHeight(float tankHeight)
{
    float distance = getDistance();

    if (distance < 0)
        return -1;

    float waterHeight = tankHeight - distance;

    if (waterHeight < 0)
        waterHeight = 0;

    if (waterHeight > tankHeight)
        waterHeight = tankHeight;

    return waterHeight;
}

float getWaterPercent(float tankHeight)
{
    float waterHeight = getWaterHeight(tankHeight);

    if (waterHeight < 0)
        return -1;

    return (waterHeight * 100.0) / tankHeight;
}