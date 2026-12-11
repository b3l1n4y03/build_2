#include <Arduino.h>

const int SEN0114_PIN = A1; //de gouden met 2 uiteindes
const int SEN0193_PIN = A0; //de zwarte met 1 uiteinde

// ARDUINO
// const int RESISTANCE_MIN = 0;
// const int RESISTANCE_MAX = 760;
// const int CAPACITANCE_MAX = 250;
// const int CAPACITANCE_MIN = 516;

// LEDS
#define LEDROOD 5
#define LEDGROEN 6
#define LEDWIT 7

// MOISTURE LEVEL
const int AirValue = 520;   // you need to replace this value with Value_1
const int WaterValue = 260; // you need to replace this value with Value_2
int intervals = (AirValue - WaterValue) / 3;
int soilMoistureValue = 0;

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

  if (soilMoistureValue > WaterValue && soilMoistureValue < (WaterValue + intervals))
  {
    Serial.println("Very Wet");
    digitalWrite(LEDWIT, HIGH);
    delay(1000);
    digitalWrite(LEDWIT, LOW);
  }
  else if (soilMoistureValue > (WaterValue + intervals) && soilMoistureValue < (AirValue - intervals))
  {
    Serial.println("Wet");
    digitalWrite(LEDGROEN, HIGH);
    delay(1000);
    digitalWrite(LEDGROEN, LOW);
  }
  else if (soilMoistureValue < AirValue && soilMoistureValue > (AirValue - intervals))
  {
    Serial.println("Dry");
    digitalWrite(LEDROOD, HIGH);
    delay(1000);
    digitalWrite(LEDROOD, LOW);
  }
}

void setup()
{
  Serial.begin(9600);
  pinMode(LEDROOD, OUTPUT);
  pinMode(LEDGROEN, OUTPUT);
  pinMode(LEDWIT, OUTPUT);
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