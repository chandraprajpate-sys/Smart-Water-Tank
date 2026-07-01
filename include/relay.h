#ifndef RELAY_H
#define RELAY_H

#include <Arduino.h>

// Relay Pins
#define RELAY1_PIN D1
#define RELAY2_PIN D2

// Functions
void relayBegin();

void relay1On();
void relay1Off();

void relay2On();
void relay2Off();

#endif
