#include <Arduino.h>

#include <SPI.h>
#include <WiFi.h>

#include "arduino_secrets_IoT.h"

/*
  Rui Santos
  Complete project details at https://RandomNerdTutorials.com/solved-reconnect-esp32-to-wifi/

  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files.

  The above copyright notice and this permission notice shall be included in all
  copies or substantial portions of the Software.
*/

// Replace with your network credentials (STATION)
const char *SSID = SECRET_SSID;
const char *PASSWORD = SECRET_PASS;

void setup()
{
  Serial.begin(9600);

  // Verbinding maken met Wi-Fi-netwerk
  WiFi.begin(SSID, PASSWORD);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(1000);
    Serial.println("Verbinding maken met WiFi...");
  }

  Serial.println("Verbonden met Wi-Fi");
}
void loop()
{

}
