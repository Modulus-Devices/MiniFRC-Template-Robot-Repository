/*
Program: [ROBOT NAME] Code
Creation: [MONTH DAY YEAR]
Contributors: [CONTRIBUTORS]
Team: [TEAM NAME] [TEAM NUMBER]
Use: [USE]
*/

// Library Dependencies
#include <PestoLink-Receive.h>
#include <Alfredo_NoU3.h>
#include <stdio.h>

// In-File Dependencies
#include "Constants.h"
#include "Drivetrain.h"

// Motor Functions Init
NoU_Motor myMotor(myMotorTerminal);

// Servo Functions Init
NoU_Servo myServo(myServoHeader);

// --- Variables ---
float measured_angle = 27.451;
float angular_scale = (5.0*2.0*PI) / measured_angle;
float movementSpeed = 1;


// Functions
// [You functions here!]


void setup() {
  PestoLink.begin("[ROBOT NAME]");
  Serial.begin(115200);

  NoU3.begin();
  NoU3.calibrateIMUs(); // this takes exactly one second. Do not move the robot during calibration.

  // Per Dependency Starts
  beginDrivetrain(); // Starts the drivetrain

  // Motor Flips
  myMotor.setInverted(false);
}

void loop() {
  // This measures your batteries voltage and sends it to PestoLink
  float batteryVoltage = NoU3.getBatteryVoltage();
  PestoLink.printBatteryVoltage(batteryVoltage);
  
  // Get robot heading (in radians) from the gyro
  float heading = NoU3.roll * ANGULAR_SCALE;


  if (PestoLink.isConnected()) {
    // --- Robot Functions ---

    /*
      Put your epic robot code here!
    
    */

    updateDrivetrain(PestoLink.getAxis(0), PestoLink.getAxis(1), PestoLink.getAxis(2), movementSpeed);
    NoU3.setServiceLight(LIGHT_ENABLED);
  } else {
    updateDrivetrain(0, 0, 0,0);
    NoU3.setServiceLight(LIGHT_DISABLED);
  }
}
