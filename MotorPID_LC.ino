// Move motor to target position
void moveToPositionLC(Motor &motor, long targetPosition) {
  long desiredPosition = targetPosition;

  // Reset PID variables
  motor.prevError = 0;
  motor.integral = 0;
  int prevOutput = 0;
  int feedback = 0;
  int count = 0;
  Serial.print("motorID: ");
  Serial.println(motor.motorID);

  // Control loop - runs until position is settled
  while (true) {
    // PID control
    switch (motor.motorID) {
      case 1:
        feedback = scale1.get_units();
        break;
      case 2:
        feedback = scale2.get_units();
        break;
      case 3:
        feedback = scale3.get_units();
        break;
    }
    Serial.print("Feedback: ");
    Serial.print(feedback);
    long error = desiredPosition - feedback;
    long errorPercent = error / desiredPosition;
    motor.integral += error;
    long derivative = error - motor.prevError;

    double output = motor.Kp * error * 20 + (motor.Ki + 0.2) * motor.integral + motor.Kd * derivative * 2;
    motor.prevError = error;

    // Motor control
    setMotor(motor, output, 100);

    // Check if settled
    if (error <= 1) {
      stopMotor(motor);
      Serial.print(" | Error: ");
      Serial.println(error);
      break;
    }
    prevOutput = (int)output;

    // Debug output
    if (count % 1 == 0) {
      Serial.print(" | Target: ");
      Serial.print(desiredPosition);
      Serial.print(" | Error: ");
      Serial.println(error);
    }

    delay(20);  // 50 Hz loop
    count++;
  }
}
