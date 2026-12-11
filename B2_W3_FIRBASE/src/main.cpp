#include <Arduino.h>
#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>
#include <Wire.h>
#include "time.h"

#include "arduino_secrets.h"
#include "calibratie_huis.h"

// Define Firebase objects
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

// Variable to save USER UID
String uid;

// Database main path (to be updated in setup with the user UID)
String databasePath;
// Database child nodes
String tempPath = "/temperature";
String humPath = "/humidity";
String timePath = "/timestamp";

// Parent Node (to be updated in every loop)
String parentPath;

int timestamp;
FirebaseJson json;

const char *ntpServer = "pool.ntp.org";

// Timer variables (send new readings every three minutes)
unsigned long sendDataPrevMillis = 0;
unsigned long timerDelay = 5000;

const int SEN0114_PIN = A1;
const int SEN0193_PIN = A2;
const int DHT_PIN = D7;

DHT dht(DHT_PIN, DHT22);

// Initialize WiFi
void initWiFi()
{
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi ..");
  while (WiFi.status() != WL_CONNECTED)
  {
    Serial.print('.');
    delay(1000);
  }
  Serial.println(WiFi.localIP());
  Serial.println();
}

// Function that gets current epoch time
unsigned long getTime()
{
  time_t now;
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo))
  {
    // Serial.println("Failed to obtain time");
    return (0);
  }
  time(&now);
  return now;
}

int calculateMoisturePercentage(int sensorValue, int sensorMinValue, int sensorMaxValue)
{
  return map(sensorValue, sensorMinValue, sensorMaxValue, 0, 100);
}

void outputSerialSoilValues(String soilSensorType, int rawValue, int percentage)
{
  Serial.print(soilSensorType + "soil sensor value: ");
  Serial.print(rawValue);
  Serial.print(" - Soil moisture percentage: ");
  Serial.print(percentage);
  Serial.println("%");
}

void tempHum()
{
  float buitenTemperatuur = dht.readTemperature();
  float luchtvochtigheid = dht.readHumidity();

  Serial.print("Buitentemperatuur: ");
  Serial.print(buitenTemperatuur);
  Serial.print("°C - Luchtvochtigheid: ");
  Serial.print(luchtvochtigheid);
  Serial.println("%");
}

void setup()
{
  Serial.begin(9600);

  dht.begin();

  initWiFi();
  configTime(0, 0, ntpServer);

  // Assign the api key (required)
  config.api_key = API_KEY;

  // Assign the RTDB URL (required)
  config.database_url = DATABASE_URL;

  // Check if the credentials are set
  if (config.api_key.length() == 0 || config.database_url.length() == 0)
  {
    Serial.println("Firebase credentials are missing!");
    return;
  }

  Firebase.reconnectWiFi(true);
  fbdo.setResponseSize(4096);

  // Initialize the library with the Firebase authen and config
  Firebase.begin(&config, &auth);

  // Update database path
  databasePath = "/plantsysteem";
}

void loop()
{

  // Send new readings to database
  if (millis() - sendDataPrevMillis > timerDelay || sendDataPrevMillis == 0)
  {
    sendDataPrevMillis = millis();

    float buitenTemperatuur = dht.readTemperature();
    float luchtvochtigheid = dht.readHumidity();

    int resSensorValue = analogRead(SEN0114_PIN);
    int resMoisturePercentage = calculateMoisturePercentage(resSensorValue, RESISTIEVE_SENSOR_INTERVAL_MIN, RESISTIEVE_SENSOR_INTERVAL_MAX);

    int capSensorValue = analogRead(SEN0193_PIN);
    int capMoisturePercentage = calculateMoisturePercentage(capSensorValue, CAPACITIEVE_SENSOR_INTERVAL_MIN, CAPACITIEVE_SENSOR_INTERVAL_MAX);

    // Get current timestamp
    timestamp = getTime();
    Serial.print("time: ");
    Serial.println(timestamp);

    parentPath = databasePath + "/plant" + String(timestamp);

    json.set(tempPath.c_str(), String(dht.readTemperature()));
    json.set(humPath.c_str(), String(dht.readHumidity()));
    json.set(timePath, String(timestamp));
    Serial.printf("Set json... %s\n", Firebase.RTDB.setJSON(&fbdo, parentPath.c_str(), &json) ? "ok" : fbdo.errorReason().c_str());
  }
}