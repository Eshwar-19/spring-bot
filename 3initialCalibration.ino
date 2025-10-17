void initialCalibration() {
  releaseTension(motor1, scale1);
  scale1.tare();
  delay(1000);
  releaseTension(motor2, scale2);
  scale2.tare();
  delay(1000);
  releaseTension(motor3, scale3);
  scale3.tare();
  delay(1000);
  moveToPositionLC(motor1, 2);
  moveToPositionLC(motor2, 2);
  moveToPositionLC(motor3, 2);
  Serial.println("Initial Calibration Start");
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
  } while (scale.get_units() <= prevValue);
  stopMotor(motor);
  Serial.print(motor.motorName);
  Serial.println("tensioning end");
}
