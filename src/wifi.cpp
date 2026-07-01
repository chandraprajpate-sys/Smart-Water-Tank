#include <Arduino.h>
#include <ESP8266WiFi.h>
#include "wifi.h"

const char* ssid = "vivo Y31 5G";
const char* password = "chintu@691";

void wifiBegin()
{
    Serial.println();
    Serial.println("Connecting to Wi-Fi...");

    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);

    int timeout = 20;

    while (WiFi.status() != WL_CONNECTED && timeout--)
    {
        delay(500);
        Serial.print(".");
    }

    if (WiFi.status() == WL_CONNECTED)
    {
        Serial.println();
        Serial.println("Wi-Fi Connected");
        
        Serial.print("IP Address : ");
        Serial.println(WiFi.localIP());
    }
    else
    {
        Serial.println();
        Serial.println("Wi-Fi Connection Failed");
    }
}

