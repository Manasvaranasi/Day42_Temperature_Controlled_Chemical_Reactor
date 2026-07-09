#include <Servo.h>

// ======================================================
// TEMPERATURE-CONTROLLED CHEMICAL REACTOR
// Day 42 of 45 Days Embedded & Electronics Challenge
// Author: MANAS VARANASI
// ======================================================


// ---------------- SENSOR PIN ----------------

const int temperaturePin = A0;


// ---------------- OUTPUT PINS ----------------

const int heaterLED = 3;
const int normalLED = 4;
const int warningLED = 5;
const int coolingFan = 6;
const int servoPin = 9;


// ---------------- SERVO OBJECT ----------------

Servo safetyValve;


// ---------------- VARIABLES ----------------

int temperatureSensorValue = 0;

float voltage = 0.0;
float temperature = 0.0;


// ======================================================
// SETUP
// ======================================================

void setup()
{
  // Configure output pins

  pinMode(heaterLED, OUTPUT);
  pinMode(normalLED, OUTPUT);
  pinMode(warningLED, OUTPUT);
  pinMode(coolingFan, OUTPUT);


  // Attach safety valve servo

  safetyValve.attach(servoPin);


  // Keep safety valve closed initially

  safetyValve.write(0);


  // Start Serial Monitor

  Serial.begin(9600);


  Serial.println("==========================================");
  Serial.println(" TEMPERATURE-CONTROLLED CHEMICAL REACTOR");
  Serial.println("==========================================");
  Serial.println();
}


// ======================================================
// MAIN LOOP
// ======================================================

void loop()
{
  // ----------------------------------------------------
  // READ TMP36 TEMPERATURE SENSOR
  // ----------------------------------------------------

  temperatureSensorValue = analogRead(temperaturePin);


  // Convert analog reading into voltage

  voltage = temperatureSensorValue * (5.0 / 1023.0);


  // Convert TMP36 voltage into Celsius

  temperature = (voltage - 0.5) * 100.0;


  // ----------------------------------------------------
  // DISPLAY TEMPERATURE
  // ----------------------------------------------------

  Serial.print("Reactor Temperature : ");
  Serial.print(temperature, 1);
  Serial.println(" C");


  // ====================================================
  // CONDITION 1: LOW TEMPERATURE
  // Below 25°C
  // ====================================================

  if (temperature < 25)
  {
    // Heater ON

    digitalWrite(heaterLED, HIGH);


    // Other indicators OFF

    digitalWrite(normalLED, LOW);
    digitalWrite(warningLED, LOW);


    // Cooling fan OFF

    digitalWrite(coolingFan, LOW);


    // Safety valve CLOSED

    safetyValve.write(0);


    Serial.println("Reactor Status      : LOW TEMPERATURE");
    Serial.println("Heater              : ON");
    Serial.println("Cooling Fan         : OFF");
    Serial.println("Safety Valve        : CLOSED");
  }


  // ====================================================
  // CONDITION 2: NORMAL OPERATION
  // 25°C to 40°C
  // ====================================================

  else if (temperature <= 40)
  {
    // Heater OFF

    digitalWrite(heaterLED, LOW);


    // Normal LED ON

    digitalWrite(normalLED, HIGH);
    digitalWrite(warningLED, LOW);


    // Cooling fan OFF

    digitalWrite(coolingFan, LOW);


    // Safety valve CLOSED

    safetyValve.write(0);


    Serial.println("Reactor Status      : NORMAL OPERATION");
    Serial.println("Heater              : OFF");
    Serial.println("Cooling Fan         : OFF");
    Serial.println("Safety Valve        : CLOSED");
  }


  // ====================================================
  // CONDITION 3: HIGH TEMPERATURE
  // Above 40°C to 60°C
  // ====================================================

  else if (temperature <= 60)
  {
    // Heater OFF

    digitalWrite(heaterLED, LOW);


    // Warning LED ON

    digitalWrite(normalLED, LOW);
    digitalWrite(warningLED, HIGH);


    // Cooling fan ON

    digitalWrite(coolingFan, HIGH);


    // Safety valve remains CLOSED

    safetyValve.write(0);


    Serial.println("Reactor Status      : HIGH TEMPERATURE");
    Serial.println("Heater              : OFF");
    Serial.println("Cooling Fan         : ON");
    Serial.println("Safety Valve        : CLOSED");
  }


  // ====================================================
  // CONDITION 4: CRITICAL TEMPERATURE
  // Above 60°C
  // ====================================================

  else
  {
    // Heater OFF

    digitalWrite(heaterLED, LOW);


    // Warning LED ON

    digitalWrite(normalLED, LOW);
    digitalWrite(warningLED, HIGH);


    // Cooling fan ON

    digitalWrite(coolingFan, HIGH);


    // Open emergency safety valve

    safetyValve.write(90);


    Serial.println("Reactor Status      : CRITICAL TEMPERATURE");
    Serial.println("ALERT               : EMERGENCY SHUTDOWN");
    Serial.println("Heater              : OFF");
    Serial.println("Cooling Fan         : ON");
    Serial.println("Safety Valve        : OPEN");
  }


  // ----------------------------------------------------
  // SEPARATOR
  // ----------------------------------------------------

  Serial.println("------------------------------------------");


  // Wait before next reading

  delay(1000);
}