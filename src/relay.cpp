#include "relay.h"

void relayBegin()
{
    pinMode(RELAY1_PIN, OUTPUT);
    pinMode(RELAY2_PIN, OUTPUT);

    // Relay OFF at startup (Active LOW Relay)
    digitalWrite(RELAY1_PIN, HIGH);
    digitalWrite(RELAY2_PIN, HIGH);
}

void relay1On()
{
    digitalWrite(RELAY1_PIN, LOW);
}

void relay1Off()
{
    digitalWrite(RELAY1_PIN, HIGH);
}

void relay2On()
{
    digitalWrite(RELAY2_PIN, LOW);
}

void relay2Off()
{
    digitalWrite(RELAY2_PIN, HIGH);
}