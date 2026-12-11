#include <Arduino.h>

const int SEN0114_PIN = A1;
const int SEN0193_PIN = A2;

// ARDUINO
// const int RESISTANCE_MIN = 0;
// const int RESISTANCE_MAX = 760;
// const int CAPACITANCE_MAX = 250;
// const int CAPACITANCE_MIN = 516;

// FIREBEETLE
const int RESISTANCE_MIN = 0;
const int RESISTANCE_MAX = 3000;
const int CAPACITANCE_MAX = 1420;
const int CAPACITANCE_MIN = 3150;

/*
  https://wiki.dfrobot.com/Moisture_Sensor__SKU_SEN0114_
  Resistance sensor values:
    Dry: 0  ~300
    Wet: 300~700
    Water: 700~950
*/

/*
 https://wiki.dfrobot.com/Capacitive_Soil_Moisture_Sensor_SKU_SEN0193
 Capacitive sensor values
    Dry: (520 430]
    Wet: (430 350]
    Water: (350 260]
*/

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

void setup()
{
  Serial.begin(9600);
}

void loop()
{
  int resSensorValue = analogRead(SEN0114_PIN);
  int resMoisturePercentage = calculateMoisturePercentage(resSensorValue, RESISTANCE_MIN, RESISTANCE_MAX);

  int capSensorValue = analogRead(SEN0193_PIN);
  int capMoisturePercentage = calculateMoisturePercentage(capSensorValue, CAPACITANCE_MIN, CAPACITANCE_MAX);

  outputSerialSoilValues("Resistance type ", resSensorValue, resMoisturePercentage);
  outputSerialSoilValues("Capacitance type ", capSensorValue, capMoisturePercentage);
  Serial.println("--------");

  delay(5000);
}