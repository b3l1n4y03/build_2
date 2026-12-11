#include <Arduino.h>

#define LED_GROEN D5
#define LED_WIT D6
#define LED_ROOD D7

unsigned long previousMillisGroen = 0;
unsigned long previousMillisWit = 0;
unsigned long previousMillisRood = 0;

const long groenInterval = 14000;
const long groenDuration = 6000;
const long witInterval = 6000;
const long witDuration = 4000;
const long roodInterval = 10000;
const long roodDuration = 1000;

void setup()
{
  pinMode(LED_WIT, OUTPUT);
  pinMode(LED_ROOD, OUTPUT);
  pinMode(LED_GROEN, OUTPUT);
  Serial.begin(9600);
}

void loop()
{
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillisGroen >= groenInterval)
  {
    previousMillisGroen = currentMillis;
    digitalWrite(LED_GROEN, HIGH);
  }
  else if (currentMillis - previousMillisGroen >= groenDuration)
  {
    digitalWrite(LED_GROEN, LOW);
  }

  if (currentMillis - previousMillisWit >= witInterval)
  {
    previousMillisWit = currentMillis;
    digitalWrite(LED_WIT, HIGH);
  }
  else if (currentMillis - previousMillisWit >= witDuration)
  {
    digitalWrite(LED_WIT, LOW);
  }

  if (currentMillis - previousMillisRood >= roodInterval)
  {
    previousMillisRood = currentMillis;
    digitalWrite(LED_ROOD, HIGH);
  }
  else if (currentMillis - previousMillisRood >= roodDuration)
  {
    digitalWrite(LED_ROOD, LOW);
  }
}
