void restorePitch() {
  getPitch();
  
  float desired_pitch = 0;
  double integral = 0;
  double prevError = 0;
  while (true) {
    imu::Vector<3> euler = bno.getVector(Adafruit_BNO055::VECTOR_EULER);
    float pitch = euler.y();
    Serial.print("Current pitch: ");
    Serial.println(pitch);
    if (pitch <= 0.1 && pitch >= -0.1) {
      turnMotorsOff();
      break; // Exit condition
    }
    // PID control loop
    double error = desired_pitch - pitch;
    integral += error;
    double derivative = error - prevError;
    double output = Kp * error + Ki * integral + Kd * derivative;
    prevError = error;
    // Motor control
    if (output < 0) setMotor(motor1.pinA, motor1.pinB, motor1.pwm, output);
    else setDualMotors(motor2.pinA, motor2.pinB, motor2.pwm, motor3.pinA, motor3.pinB, motor3.pwm, -output, -output);
    delay(20);
  }
  Serial.println("Pitch is set to zero");
  delay(2000);
}

void getPitch() {
  imu::Vector<3> euler = bno.getVector(Adafruit_BNO055::VECTOR_EULER);

  float roll = euler.z();   // side bend
  float pitch = euler.y();  // forward bend

  float bend_angle_rad = atan2(pitch, roll);
  float bend_angle = bend_angle_rad * 180.0 / PI;
  if (bend_angle < 0) bend_angle += 360.0;

  // Calculate bend magnitude (extent)
  float bend_magnitude = sqrt(roll * roll + pitch * pitch);

  Serial.print("Current pitch: ");
  Serial.println(euler.y());
}
