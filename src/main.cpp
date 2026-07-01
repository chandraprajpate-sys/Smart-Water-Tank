/*
----------------------------------------------------
 Smart Water Tank Controller
 Version : V2.2.0
 Module : Sensor + Relay
----------------------------------------------------
*/
#include <Arduino.h>
#include "sensor.h"
#include "relay.h"
#include "wifi.h"
#include "web.h"
// ===============================
// Tank Configuration
// ===============================
const float TANK_HEIGHT = 120.0;

bool motorRunning = false;

// Live Data for Web Dashboard
float liveDistance = 0;
float liveWaterHeight = 0;
float liveWaterPercent = 0;

void printHeader()
{
    Serial.println();
    Serial.println("====================================");
    Serial.println(" Smart Water Tank Controller");
    Serial.println(" Version : V2.2.0");
    Serial.println("====================================");
}

// ===============================
void setup()
{
    Serial.begin(115200);

    sensorBegin();
    relayBegin();
    wifiBegin();
    webBegin();

    printHeader();

    Serial.println("Relay Test Starting...");

    relay1On();
    delay(1000);

    relay1Off();
    delay(500);

    relay2On();
    delay(1000);

    relay2Off();

    Serial.println("Relay Test Complete");
    Serial.println();
}

// =====================================
// Main Loop
// =====================================
void loop()
{
    webHandle();

    float distance = getDistance();

    if (distance < 0)
    {
        relay1Off();

        Serial.println("------------------------------------");
        Serial.println("Sensor Status : ERROR");
        Serial.println("Motor : OFF");
        Serial.println("------------------------------------");

        delay(1000);
        return;
    }

    float waterHeight =
     getWaterHeight(TANK_HEIGHT);
    float waterPercent =
     getWaterPercent (TANK_HEIGHT);

     // Update Live Data

     liveDistance = distance;
     liveWaterHeight = waterHeight;
     liveWaterPercent = waterPercent;


if (!motorRunning && waterPercent <= 25.0)
{
    relay1On();
    motorRunning = true;
    Serial.println("Motor Started");
}

// Tank Full → Motor OFF
if (motorRunning && waterPercent >= 95.0)
{
    relay1Off();
    motorRunning = false;
    Serial.println("Motor Stopped");
}

    Serial.println("------------------------------------");

    Serial.print("Distance : ");
    Serial.print(distance, 1);
    Serial.println(" cm");

    Serial.print("Tank Height : ");
    Serial.print(TANK_HEIGHT, 1);
    Serial.println(" cm");

    Serial.print("Water Height : ");
    Serial.print(waterHeight, 1);
    Serial.println(" cm");

    Serial.print("Water Level : ");
    Serial.print(waterPercent, 1);
    Serial.println(" %");

    Serial.print("Motor : ");

if (motorRunning)
    Serial.println("ON");
else
    Serial.println("OFF");

    Serial.println("Sensor Status : OK");
    Serial.println("------------------------------------");
    Serial.println();

    delay(1000);
}
