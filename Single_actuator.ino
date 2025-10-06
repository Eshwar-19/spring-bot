#include "HX711.h"
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <math.h>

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
double Kpe = 1.0;   // Proportional gain
double Kie = 0.01;   // Integral gain
double Kde = 0.1;   // Derivative gain

struct loadCell {
  int CLK;
  int DOUT;
  int calibration_factor;
  int loadValue;
};

long prevError = 0;
double integral = 0;

int PWM_KICK   = 70;      // boost value
int KICK_TIME  = 150;     // ms
int STALL_TIME = 200;     // ms no encoder movement → stall

static unsigned long lastCheck = millis();
unsigned long lastMoveTime = 0;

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
  imu::Vector<3> euler = bno.getVector(Adafruit_BNO055::VECTOR_EULER);
  float pitch = euler.y();
  float roll = euler.z();
  Serial.print(motor1.encoderValue);
  Serial.print(" ");
  Serial.print(motor2.encoderValue);
  Serial.print(" ");
  Serial.print(motor3.encoderValue);
  Serial.print(" ");
  Serial.print("Current roll: ");
  Serial.print(roll);
  Serial.print(" ");
  Serial.print("Current pitch: ");
  Serial.println(pitch);
  if (Serial.available() > 0) {
    char c = Serial.read();
    if (c == 'r' || c == 'R') {
      makeMotorZero();
    }
  }
}
