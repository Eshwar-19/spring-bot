void initialCalibration() {
  setPretension();
  makeInitialZero();
}

void makeInitialZero() {
  AngleData angle = getAngle();
  Serial.print("Current roll: ");
  Serial.print(angle.roll);
  Serial.print(" Current pitch: ");
  Serial.println(angle.pitch);
  if (angle.roll > 0) {
    changeRoll(motor3, 0);
  }
  else if (angle.roll < 0) {
    changeRoll(motor2, 0);
  }
  if (angle.pitch > 0) {
    changePitch(motor1, 0);
  }
  else if (angle.pitch < 0) {
    changePitch(motor2, motor3, 0);
  }
}

void setPretension() {
  moveToPositionLC(motor1, 1);
  moveToPositionLC(motor2, 1);
  moveToPositionLC(motor3, 1);
  releaseTension(motor1, scale1);
  scale1.tare();
  delay(1000);
  releaseTension(motor2, scale2);
  scale2.tare();
  delay(1000);
  releaseTension(motor3, scale3);
  scale3.tare();
  delay(1000);
  //  moveToPositionLC(motor1, 1);
  //  moveToPositionLC(motor2, 1);
  //  moveToPositionLC(motor3, 1);
  Serial.println("Pretensioning done");
  Serial.print("Reading1: ");
  Serial.print(scale1.get_units() * 20, 1); //scale.get_units() returns a float
  Serial.print(" g | ");
  Serial.print("Reading2: ");
  Serial.print(scale2.get_units() * 20, 1); //scale.get_units() returns a float
  Serial.print(" g | ");
  Serial.print("Reading3: ");
  Serial.print(scale3.get_units() * 20, 1); //scale.get_units() returns a float
  Serial.println(" g");
}

void releaseTension(Motor &motor, HX711 &scale) {
  float prevValue;
  bool flag = true;
  do {
beginning:
    int pwm = 80;
    int currCount = motor.encoderCount;
    prevValue = scale.get_units();
    if (flag == true) {
      setMotor(motor, -pwm, pwm);
      flag = false;
      Serial.print("Setting motor to ");
      Serial.println(-pwm);
    }
    else {
      setMotor(motor, -(pwm - 50), (pwm - 50));
      Serial.print("Setting motor to ");
      Serial.println(-(pwm - 50));
    }
    delay(10);
    if (currCount == motor.encoderCount) {
      pwm++;
      goto beginning;
    }
    Serial.print(scale.get_units());
    Serial.print(" ");
    Serial.println(prevValue);
  } while (scale.get_units() <= prevValue - 0.05);
  stopMotor(motor);
  Serial.print(motor.motorName);
  Serial.println(" tensioning end");
}

AngleData getAngle() {
  imu::Vector<3> euler = bno.getVector(Adafruit_BNO055::VECTOR_EULER);

  AngleData angle;
  angle.roll = euler.z();   // side bend
  angle.pitch = euler.y();  // forward bend

  float bend_angle_rad = atan2(angle.pitch, angle.roll);
  angle.bend_angle = bend_angle_rad * 180.0 / PI;
  if (angle.bend_angle < 0) angle.bend_angle += 360.0;

  angle.bend_magnitude = sqrt(angle.roll * angle.roll + angle.pitch * angle.pitch);

  return angle;
}

void changeRoll(Motor &motor, float target) {
  if (motor.motorID == 2) Serial.println("Increasing Roll");
  else Serial.println("Decreasing Roll");
  bool initflag1 = true;
  bool initflag2 = true;
  bool compensated = false;
  AngleData angle = getAngle();
  float currPitch = angle.pitch;
  while (abs(target - angle.roll) > tolerance) {
    if (initflag1) {
      setMotor(motor, 200, 200);
      delay(10);
      initflag1 = false;
    }
    else {
      setMotor(motor, 60, 60);
      delay(10);
    }
    if (angle.pitch - currPitch > tolerance) {
      Serial.println("Compensating");
      compensated = true;
      if (initflag2) {
        setMotor(motor1, 200, 200);
        delay(10);
        initflag2 = false;
      }
      else {
        setMotor(motor1, 60, 60);
        delay(5);
      }
    }
    else if (compensated) {
      Serial.println("Stop Compensating");
      stopMotor(motor1);
      initflag2 = true;
      compensated = false;
    }
    angle = getAngle();
    Serial.print("Current roll: ");
    Serial.print(angle.roll);
    Serial.print(" Current pitch: ");
    Serial.println(angle.pitch);
  }
  stopMotor(motor);
  Serial.print("Current roll: ");
  Serial.print(angle.roll);
  Serial.print(" Current pitch: ");
  Serial.println(angle.pitch);
}

void changePitch(Motor &motor2, Motor &motor3, float target) {
  Serial.println("Increasing Pitch");
  bool initflag1 = true;
  bool initflag2 = true;
  int motor2Pwm = 80;
  int motor3Pwm = 80;
  int pwm2Increment = 0;
  int pwm3Increment = 0;
  bool compensated = false;
  AngleData angle = getAngle();
  float currRoll = angle.roll;
  while (abs(target - angle.pitch) > tolerance) {
    if (initflag1) {
      setMotor(motor2, 200, 200);
      setMotor(motor3, 200, 200);
      delay(10);
      initflag1 = false;
    }
    else {
      setMotor(motor2, motor2Pwm, motor2Pwm);
      setMotor(motor3, motor3Pwm, motor3Pwm);
      delay(10);
    }
    if (abs(angle.roll - currRoll) > tolerance) {
      if (angle.roll > currRoll) {
        Serial.println("Compensating");
        compensated = true;
        pwm2Increment -= 2;
        motor2Pwm += pwm2Increment;
        if (motor2Pwm < 80) motor2Pwm = 80;
        Serial.println(motor2Pwm);
      }
      else if (angle.roll < currRoll) {
        Serial.println("Compensating");
        compensated = true;
        pwm3Increment -= 2;
        motor3Pwm += pwm3Increment;
        if (motor3Pwm < 80) motor3Pwm = 80;
        Serial.println(motor3Pwm);
      }
    }
    else if (compensated) {
      Serial.println("Stop Compensating");
      motor2Pwm += pwm2Increment;
      motor3Pwm += pwm3Increment;
      compensated = false;
    }
    angle = getAngle();
    Serial.print("Current roll: ");
    Serial.print(angle.roll);
    Serial.print(" Current pitch: ");
    Serial.println(angle.pitch);
  }
  stopMotor(motor2);
  stopMotor(motor3);
  Serial.print("Current roll: ");
  Serial.print(angle.roll);
  Serial.print(" Current pitch: ");
  Serial.println(angle.pitch);
}

void changePitch(Motor &motor, float target) {
  Serial.println("Decreasing Pitch");
  bool initflag1 = true;
  bool initflag2 = true;
  AngleData angle = getAngle();
  float currRoll = angle.roll;
  while (abs(target - angle.pitch) > tolerance) {
    if (initflag1) {
      setMotor(motor, 200, 200);
      delay(10);
      initflag1 = false;
    }
    else {
      setMotor(motor, 60, 60);
      delay(10);
    }
    angle = getAngle();
    Serial.print("Current roll: ");
    Serial.print(angle.roll);
    Serial.print(" Current pitch: ");
    Serial.println(angle.pitch);
  }
  stopMotor(motor);
  Serial.print("Current roll: ");
  Serial.print(angle.roll);
  Serial.print(" Current pitch: ");
  Serial.println(angle.pitch);
}
