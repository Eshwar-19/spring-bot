#include "HX711.h"
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <math.h>

// Motor structure
struct Motor {
  const char* motorName;
  int motorID;
  int encoderPinA;
  int encoderPinB;
  volatile long encoderCount;
  int pinAIN1;
  int pinAIN2;
  int pinPWMA;
  double Kp;
  double Ki;
  double Kd;
  long prevError;
  double integral;

  // Constructor for easy initialization
  Motor(const char* motorName, int motorID, int encA, int encB, int ain1, int ain2, int pwma, double kp = 2.0, double ki = 0.0, double kd = 0.1)
    : motorName(motorName), motorID(motorID),
      encoderPinA(encA), encoderPinB(encB), encoderCount(0),
      pinAIN1(ain1), pinAIN2(ain2), pinPWMA(pwma),
      Kp(kp), Ki(ki), Kd(kd), prevError(0), integral(0) {}
};

// PID for encoder input
double Kpe = 1.0;   // Proportional gain
double Kie = 0.01;   // Integral gain
double Kde = 0.1;   // Derivative gain

struct loadCell {
  int CLK;
  int DOUT;
  int calibration_factor;
  int loadValue;
};

struct AngleData {
  float roll;
  float pitch;
  float bend_angle;
  float bend_magnitude;
};

float tolerance = 0.2;

// Define three motors
Motor motor1("motor1", 1, 35, 34, 26, 27, 25);    // Motor 1
Motor motor2("motor2", 2, 39, 36, 17, 23, 14);    // Motor 2
Motor motor3("motor3", 3, 4, 16, 18, 19, 33);    // Motor 3
loadCell loadCell1, loadCell2, loadCell3;
Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x28);
HX711 scale1, scale2, scale3;

void setup() {
  Serial.begin(115200);
  pinAssignment();
  setupPheripherals();
  initialCalibration();
  delay(2000);
  AngleData angle = getAngle();
  Serial.print(angle.roll);
  Serial.print(";");
  Serial.print(angle.pitch);
  Serial.print(";");
  Serial.print(scale1.get_units() * 20, 1);
  Serial.print(";");
  delay(2000);
  move3ToPosition(motor1.encoderCount + 750,motor2.encoderCount + 750,motor3.encoderCount + 750);
  delay(2000);
  angle = getAngle();
  Serial.print(angle.roll);
  Serial.print(";");
  Serial.print(angle.pitch);
  Serial.print(";");
  Serial.println(scale1.get_units() * 20, 1);
}

void loop() {
  //  AngleData angle = getAngle();
  //  Serial.print("Current roll: ");
  //  Serial.print(angle.roll);
  //  Serial.print(" Current pitch: ");
  //  Serial.println(angle.pitch);
  //  delay(3000);
}
