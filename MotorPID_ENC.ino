// Initialize motor pins and interrupts
void initMotor(Motor &motor) {
  // Encoder setup
  pinMode(motor.encoderPinA, INPUT_PULLUP);
  pinMode(motor.encoderPinB, INPUT_PULLUP);

  // Attach interrupts based on motor
  if (&motor == &motor1) {
    attachInterrupt(digitalPinToInterrupt(motor.encoderPinA), updateEncoder1A, CHANGE);
    attachInterrupt(digitalPinToInterrupt(motor.encoderPinB), updateEncoder1B, CHANGE);
  } else if (&motor == &motor2) {
    attachInterrupt(digitalPinToInterrupt(motor.encoderPinA), updateEncoder2A, CHANGE);
    attachInterrupt(digitalPinToInterrupt(motor.encoderPinB), updateEncoder2B, CHANGE);
  } else if (&motor == &motor3) {
    attachInterrupt(digitalPinToInterrupt(motor.encoderPinA), updateEncoder3A, CHANGE);
    attachInterrupt(digitalPinToInterrupt(motor.encoderPinB), updateEncoder3B, CHANGE);
  }

  // Motor pins
  pinMode(motor.pinAIN1, OUTPUT);
  pinMode(motor.pinAIN2, OUTPUT);
  pinMode(motor.pinPWMA, OUTPUT);
}

// Move motor to target position
void moveToPosition(Motor &motor, long targetPosition) {
  long desiredPosition = targetPosition;

  // Reset PID variables
  motor.prevError = 0;
  motor.integral = 0;
  int prevOutput = 0;

  int count = 0;
  long staticError = 0;

  // Control loop - runs until position is settled
  while (true) {
    // PID control
    long error = desiredPosition - motor.encoderCount;
    motor.integral += error;
    long derivative = error - motor.prevError;

    double output = motor.Kp * error + motor.Ki * motor.integral + motor.Kd * derivative;
    motor.prevError = error;

    // Motor control
    setMotor(motor, output, 200);

    // Check if settled
    if (prevOutput == (int)output) {
      for (int i = 0; i < 10; i++) {
        setMotor(motor, output, 200);
      }
      stopMotor(motor);
      break;
    }
    prevOutput = (int)output;

    // Debug output
    //    if (count % 5 == 0) {
    //      Serial.print("Target: ");
    //      Serial.print(motor.encoderCount);
    //      Serial.print(" | Error: ");
    //      Serial.println(error);
    //    }

    delay(20);  // 50 Hz loop
    count++;
    staticError = error;
  }
  Serial.print(750-staticError);
  Serial.print(";");
  Serial.print(2*3.1415*7*(750-staticError)/4741);
  Serial.print(";");
}

// Move motor to target position
void move2ToPosition(Motor &motor1, long targetPosition1, Motor &motor2, long targetPosition2) {
  long desiredPosition1 = targetPosition1;
  long desiredPosition2 = targetPosition2;

  // Reset PID variables
  motor1.prevError = 0;
  motor1.integral = 0;
  int prevOutput1 = 0;
  motor2.prevError = 0;
  motor2.integral = 0;
  int prevOutput2 = 0;

  int count = 0;

  // Control loop - runs until position is settled
  while (true) {
    // PID control
    long error1 = desiredPosition1 - motor1.encoderCount;
    long error2 = desiredPosition2 - motor2.encoderCount;
    motor1.integral += error1;
    motor2.integral += error2;
    long derivative1 = error1 - motor1.prevError;
    long derivative2 = error2 - motor2.prevError;

    double output1 = motor1.Kp * error1 + motor1.Ki * motor1.integral + motor1.Kd * derivative1;
    double output2 = motor2.Kp * error2 + motor2.Ki * motor2.integral + motor2.Kd * derivative2;
    motor1.prevError = error1;
    motor2.prevError = error2;

    // Motor control
    setMotor(motor1, output1, 200);
    setMotor(motor2, output2, 200);

    // Check if settled
    if ((prevOutput1 == (int)output1) && (prevOutput2 == (int)output2)) {
      for (int i = 0; i < 10; i++) {
        setMotor(motor1, output1, 200);
        setMotor(motor2, output2, 200);
      }
      stopMotor(motor1);
      stopMotor(motor2);
      break;
    }
    prevOutput1 = (int)output1;
    prevOutput2 = (int)output2;

    // Debug output
    if (count % 5 == 0) {
      Serial.print("Target1: ");
      Serial.print(desiredPosition1);
      Serial.print(" | Error1: ");
      Serial.print(error1);
      Serial.print(" | Target2: ");
      Serial.print(desiredPosition2);
      Serial.print(" | Error2: ");
      Serial.println(error2);
    }

    delay(10);  // 100 Hz loop
    count++;
  }
}

// Move motor to target position
void move3ToPosition(long targetPosition1, long targetPosition2, long targetPosition3) {
  long desiredPosition1 = targetPosition1;
  long desiredPosition2 = targetPosition2;
  long desiredPosition3 = targetPosition3;

  // Reset PID variables
  motor1.prevError = 0;
  motor1.integral = 0;
  int prevOutput1 = 0;
  motor2.prevError = 0;
  motor2.integral = 0;
  int prevOutput2 = 0;
  motor3.prevError = 0;
  motor3.integral = 0;
  int prevOutput3 = 0;

  int count = 0;

  // Control loop - runs until position is settled
  while (true) {
    // PID control
    long error1 = desiredPosition1 - motor1.encoderCount;
    long error2 = desiredPosition2 - motor2.encoderCount;
    long error3 = desiredPosition3 - motor3.encoderCount;
    motor1.integral += error1;
    motor2.integral += error2;
    motor3.integral += error3;
    long derivative1 = error1 - motor1.prevError;
    long derivative2 = error2 - motor2.prevError;
    long derivative3 = error3 - motor3.prevError;

    double output1 = motor1.Kp * error1 + motor1.Ki * motor1.integral + motor1.Kd * derivative1;
    double output2 = motor2.Kp * error2 + motor2.Ki * motor2.integral + motor2.Kd * derivative2;
    double output3 = motor3.Kp * error3 + motor3.Ki * motor3.integral + motor3.Kd * derivative3;
    motor1.prevError = error1;
    motor2.prevError = error2;
    motor3.prevError = error3;

    // Motor control
    setMotor(motor1, output1, 200);
    setMotor(motor2, output2, 200);
    setMotor(motor3, output3, 200);

    // Check if settled
    if ((prevOutput1 == (int)output1) && (prevOutput2 == (int)output2) && (prevOutput3 == (int)output3)) {
      for (int i = 0; i < 10; i++) {
        setMotor(motor1, output1, 200);
        setMotor(motor2, output2, 200);
        setMotor(motor3, output3, 200);
      }
      stopMotor(motor1);
      stopMotor(motor2);
      stopMotor(motor3);
      break;
    }
    prevOutput1 = (int)output1;
    prevOutput2 = (int)output2;
    prevOutput3 = (int)output3;

    // Debug output
    if (count % 5 == 0) {
      Serial.print("Target1: ");
      Serial.print(desiredPosition1);
      Serial.print(" | Error1: ");
      Serial.print(error1);
      Serial.print(" | Target2: ");
      Serial.print(desiredPosition2);
      Serial.print(" | Error2: ");
      Serial.print(error2);
      Serial.print(" | Target3: ");
      Serial.print(desiredPosition3);
      Serial.print(" | Error3: ");
      Serial.println(error3);
    }

    delay(5);  // 200 Hz loop
    count++;
  }
}

void setMotor(Motor &motor, double pwmValue, int maxDuty) {
  int duty = abs((int)pwmValue);
  if (duty > maxDuty) duty = maxDuty; // Limit PWM

  if (pwmValue > 0) {
    digitalWrite(motor.pinAIN1, HIGH);
    digitalWrite(motor.pinAIN2, LOW);
  } else if (pwmValue < 0) {
    digitalWrite(motor.pinAIN1, LOW);
    digitalWrite(motor.pinAIN2, HIGH);
  } else {
    digitalWrite(motor.pinAIN1, LOW);
    digitalWrite(motor.pinAIN2, LOW);
  }

  analogWrite(motor.pinPWMA, duty);
}

void stopMotor(Motor &motor) {
  digitalWrite(motor.pinAIN1, LOW);
  digitalWrite(motor.pinAIN2, LOW);
  analogWrite(motor.pinPWMA, 0);
}

// Encoder update helper function
void updateEncoder(int channel, volatile long* encoderCount, int encoderPinA, int encoderPinB) {
  if (channel == 0) {
    if (digitalRead(encoderPinA) == digitalRead(encoderPinB)) {
      (*encoderCount)--;
    } else {
      (*encoderCount)++;
    }
  } else {
    if (digitalRead(encoderPinA) == digitalRead(encoderPinB)) {
      (*encoderCount)++;
    } else {
      (*encoderCount)--;
    }
  }
}

// ISR functions for Motor 1
void updateEncoder1A() {
  updateEncoder(0, &motor1.encoderCount, motor1.encoderPinA, motor1.encoderPinB);
}

void updateEncoder1B() {
  updateEncoder(1, &motor1.encoderCount, motor1.encoderPinA, motor1.encoderPinB);
}

// ISR functions for Motor 2
void updateEncoder2A() {
  updateEncoder(0, &motor2.encoderCount, motor2.encoderPinA, motor2.encoderPinB);
}

void updateEncoder2B() {
  updateEncoder(1, &motor2.encoderCount, motor2.encoderPinA, motor2.encoderPinB);
}

// ISR functions for Motor 3
void updateEncoder3A() {
  updateEncoder(0, &motor3.encoderCount, motor3.encoderPinA, motor3.encoderPinB);
}

void updateEncoder3B() {
  updateEncoder(1, &motor3.encoderCount, motor3.encoderPinA, motor3.encoderPinB);
}
