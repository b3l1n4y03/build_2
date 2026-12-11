#include <Arduino.h>

#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>

#include <SPI.h>
#include <Wire.h>

#define LEDROOD 5
#define LEDGROEN 6

#define DHTPIN 7

#define DHTTYPE DHT22

// See guide for details on sensor wiring and usage:
//   https://learn.adafruit.com/dht/overview

DHT_Unified dht(DHTPIN, DHTTYPE);

void setup()
{
  Serial.begin(9600);

  // Initialize device.
  dht.begin();

  sensor_t sensor;
  dht.temperature().getSensor(&sensor);
  dht.humidity().getSensor(&sensor);

  pinMode(LEDROOD, OUTPUT);
  pinMode(LEDGROEN, OUTPUT);
}

void loop()
{
  // Get temperature event and print its value.

  sensors_event_t event;
  dht.temperature().getEvent(&event);
  if (isnan(event.temperature))
  {
    Serial.println(F("Error reading temperature!"));
  }
  else
  {
    digitalWrite(LEDROOD, HIGH);
    Serial.print(F("Temperature: "));
    Serial.print(event.temperature);
    Serial.println(F("°C"));
    delay(3000);
    digitalWrite(LEDROOD, LOW);
  }
  // Get humidity event and print its value.
  dht.humidity().getEvent(&event);
  if (isnan(event.relative_humidity))
  {
    Serial.println(F("Error reading humidity!"));
  }
  else
  {
    digitalWrite(LEDGROEN, HIGH);
    Serial.print(F("Humidity: "));
    Serial.print(event.relative_humidity);
    Serial.println(F("%"));
    delay(3000);
    digitalWrite(LEDGROEN, LOW);
  }
}