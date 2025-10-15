//void restoreAngle() {
//  getAngle();
//
//  float desired_pitch = 0;
//  double integral_p = 0;
//  double prevError_p = 0;
//  float desired_roll = 0;
//  double integral_r = 0;
//  double prevError_r = 0;
//  while (true) {
//    imu::Vector<3> euler = bno.getVector(Adafruit_BNO055::VECTOR_EULER);
//    float pitch = euler.y();
//    float roll = euler.z();
//    Serial.print("Current roll: ");
//    Serial.print(euler.z());
//    Serial.print(" ");
//    Serial.print("Current pitch: ");
//    Serial.println(pitch);
//    if (pitch <= 0.01 && pitch >= -0.01) {
//      turnMotorsOff();
//      integral_p = 0;
//      prevError_p = 0;
//      break; // Exit condition
//    }
//    // PID control loop
//    double error = desired_pitch - pitch;
//    integral_p += error;
//    double derivative = error - prevError_p;
//    double output = Kp * error + Ki * integral_p + Kd * derivative;
//    prevError_p = error;
//    // Motor control
//    if (output < 0) setMotor(motor1.pinA, motor1.pinB, motor1.pwm, output);
//    else setDualMotors(motor2.pinA, motor2.pinB, motor2.pwm, motor3.pinA, motor3.pinB, motor3.pwm, -output, -output);
//    delay(20);
//  }
//  Serial.println("Pitch is set to zero");
//  delay(2000);
//  while (true) {
//    imu::Vector<3> euler = bno.getVector(Adafruit_BNO055::VECTOR_EULER);
//    float pitch = euler.y();
//    float roll = euler.z();
//    Serial.print("Current roll: ");
//    Serial.print(roll);
//    Serial.print(" ");
//    Serial.print("Current pitch: ");
//    Serial.println(pitch);
//    if (roll <= 0.01 && roll >= -0.01) {
//      turnMotorsOff();
//      integral_r = 0;
//      prevError_r = 0;
//      break; // Exit condition
//    }
//    // PID control loop
//    double error = desired_roll - roll;
//    integral_r += error;
//    double derivative = error - prevError_r;
//    double output = Kp * error + Ki * integral_r + Kd * derivative;
//    prevError_r = error;
//    // Motor control
//    if (output < 0) setDualMotors(motor1.pinA, motor1.pinB, motor1.pwm, motor3.pinA, motor3.pinB, motor3.pwm, -0.5*output, -output);
//    else setDualMotors(motor1.pinA, motor1.pinB, motor1.pwm, motor2.pinA, motor2.pinB, motor2.pwm, -0.5*output, -output);
//    delay(20);
//  }
//  Serial.println("Roll is set to zero");
//  delay(2000);
//}
//
//void getAngle() {
//  imu::Vector<3> euler = bno.getVector(Adafruit_BNO055::VECTOR_EULER);
//
//  float roll = euler.z();   // side bend
//  float pitch = euler.y();  // forward bend
//
//  float bend_angle_rad = atan2(pitch, roll);
//  float bend_angle = bend_angle_rad * 180.0 / PI;
//  if (bend_angle < 0) bend_angle += 360.0;
//
//  // Calculate bend magnitude (extent)
//  float bend_magnitude = sqrt(roll * roll + pitch * pitch);
//
//  Serial.print("Current roll: ");
//  Serial.print(euler.z());
//  Serial.print("Current pitch: ");
//  Serial.println(euler.y());
//}
