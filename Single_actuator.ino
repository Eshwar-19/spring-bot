#include "HX711.h"
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <math.h>
#include <EEPROM.h>

struct DCmotor {
  int pinA;
  int pinB;
  int pwm;
  int enc1;
  int enc2;
  long encoderValue;
  long lastSavedCount;
};

// PID for BNO input
double Kp = 10.0;   // Proportional gain
double Ki = 0.1;   // Integral gain
double Kd = 2.0;   // Derivative gain

// PID for encoder input
double Kpe = 4.0;   // Proportional gain
double Kie = 0.0;   // Integral gain
double Kde = 0.1;   // Derivative gain

struct loadCell {
  int CLK;
  int DOUT;
  int calibration_factor;
  int loadValue;
};

long prevError = 0;
double integral = 0;

DCmotor motor1, motor2, motor3;
loadCell loadCell1, loadCell2, loadCell3;
Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x28);
HX711 scale1, scale2, scale3;

void setup() {
  Serial.begin(115200);
  Serial.println("In Setup");
  pinAssignment();
  setupPheripherals();
  initialCalibration();
}

void loop() {
  Serial.print(motor1.encoderValue);
  Serial.print(" ");
  Serial.print(motor2.encoderValue);
  Serial.print(" ");
  Serial.println(motor3.encoderValue);
  if (Serial.available() > 0) {
    char c = Serial.read();
    if (c == 'r' || c == 'R') {
      makeMotorZero();
    }
  }
}
