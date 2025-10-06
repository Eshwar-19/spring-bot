void setMotor(int pinAIN1, int pinAIN2, int pinPWMA, double pwmValue) {

  if (pwmValue > 0) {
    digitalWrite(pinAIN1, LOW);
    digitalWrite(pinAIN2, HIGH);
  } else if (pwmValue < 0) {
    digitalWrite(pinAIN1, HIGH);
    digitalWrite(pinAIN2, LOW);
  } else {
    digitalWrite(pinAIN1, LOW);
    digitalWrite(pinAIN2, LOW);
  }
  int duty = abs((int)pwmValue);
  if (duty > 1023) duty = 200; // Limit PWM
  if (duty < 60 && duty > 24) duty = 70;
  analogWrite(pinPWMA, duty);
}

void setDualMotors(int pinAIN1, int pinAIN2, int pinPWMA, int pinBIN1, int pinBIN2, int pinPWMB, double pwmValueA, double pwmValueB) {

  if (pwmValueA > 0) {
    digitalWrite(pinAIN1, LOW);
    digitalWrite(pinAIN2, HIGH);
  } else if (pwmValueA < 0) {
    digitalWrite(pinAIN1, HIGH);
    digitalWrite(pinAIN2, LOW);
  } else {
    digitalWrite(pinAIN1, LOW);
    digitalWrite(pinAIN2, LOW);
  }

  if (pwmValueB > 0) {
    digitalWrite(pinBIN1, LOW);
    digitalWrite(pinBIN2, HIGH);
  } else if (pwmValueB < 0) {
    digitalWrite(pinBIN1, HIGH);
    digitalWrite(pinBIN2, LOW);
  } else {
    digitalWrite(pinBIN1, LOW);
    digitalWrite(pinBIN2, LOW);
  }

  int dutyA = abs((int)pwmValueA);
  int dutyB = abs((int)pwmValueB);
  if (dutyA > 1023) dutyA = 200; // Limit PWM
  if (dutyA < 60 && dutyA > 24) dutyA = 70;
  if (dutyB > 1023) dutyB = 200; // Limit PWM
  if (dutyB < 60 && dutyB > 24) dutyB = 70;

  analogWrite(pinPWMA, dutyA);
  analogWrite(pinPWMB, dutyB);
}

void turnMotorsOff() {
  digitalWrite(motor1.pinA, HIGH);
  digitalWrite(motor1.pinB, HIGH);
  analogWrite(motor1.pwm, 0);
  digitalWrite(motor2.pinA, HIGH);
  digitalWrite(motor2.pinB, HIGH);
  analogWrite(motor2.pwm, 0);
  digitalWrite(motor3.pinA, HIGH);
  digitalWrite(motor3.pinB, HIGH);
  analogWrite(motor3.pwm, 0);
}

void makeMotorZero() {
  while (true) {
    long error = motor1.encoderValue;
    integral += error;
    long derivative = error - prevError;

    double output = Kpe * error + Kie * integral + Kde * derivative;
    prevError = error;

    if (abs(error) < 10) {
      turnMotorsOff();
      break;
    }

    // Motor control
    setMotor(motor1.pinA, motor1.pinB, motor1.pwm, output);

    // Debug
    Serial.print("Target: ");
    Serial.print(0);
    Serial.print(" | Position: ");
    Serial.print(motor1.encoderValue);
    Serial.print(" | Error: ");
    Serial.print(error);
    Serial.print(" | Output: ");
    Serial.println(output);

    delay(20);  // 50 Hz loo
  }
  while (true) {
    long error = motor2.encoderValue;
    integral += error;
    long derivative = error - prevError;

    double output = Kpe * error + Kie * integral + Kde * derivative;
    prevError = error;

    if (abs(error) < 10) {
      turnMotorsOff();
      break;
    }

    // Motor control
    setMotor(motor2.pinA, motor2.pinB, motor2.pwm, output);

    // Debug
    Serial.print("Target: ");
    Serial.print(0);
    Serial.print(" | Position: ");
    Serial.print(motor2.encoderValue);
    Serial.print(" | Error: ");
    Serial.print(error);
    Serial.print(" | Output: ");
    Serial.println(output);

    delay(20);  // 50 Hz loo
  }
  while (true) {
    long error = motor3.encoderValue;
    integral += error;
    long derivative = error - prevError;

    double output = Kpe * error + Kie * integral + Kde * derivative;
    prevError = error;

    if (abs(error) < 10) {
      turnMotorsOff();
      break;
    }

    // Motor control
    setMotor(motor3.pinA, motor3.pinB, motor3.pwm, output);

    // Debug
    Serial.print("Target: ");
    Serial.print(0);
    Serial.print(" | Position: ");
    Serial.print(motor3.encoderValue);
    Serial.print(" | Error: ");
    Serial.print(error);
    Serial.print(" | Output: ");
    Serial.println(output);

    delay(20);  // 50 Hz loo
  }
}

void updateEncoder(int motor, int channel, volatile long* encoderCount, int encoderPinA, int encoderPinB) {
  if (channel == 0) {
    if (digitalRead(encoderPinA) == digitalRead(encoderPinB)) {
      (*encoderCount)--;
    } else {
      (*encoderCount)++;
    }
  }
  else {
    if (digitalRead(encoderPinA) == digitalRead(encoderPinB)) {
      (*encoderCount)++;
    } else {
      (*encoderCount)--;
    }
  }
}

// Wrapper ISRs for motor1
void ISR_motor1_enc1() {
  updateEncoder(0, 0, &motor1.encoderValue, motor1.enc1, motor1.enc2);
}
void ISR_motor1_enc2() {
  updateEncoder(0, 1, &motor1.encoderValue, motor1.enc1, motor1.enc2);
}

// Wrapper ISRs for motor2
void ISR_motor2_enc1() {
  updateEncoder(1, 0, &motor2.encoderValue, motor2.enc1, motor2.enc2);
}
void ISR_motor2_enc2() {
  updateEncoder(1, 1, &motor2.encoderValue, motor2.enc1, motor2.enc2);
}

// Wrapper ISRs for motor3
void ISR_motor3_enc1() {
  updateEncoder(2, 0, &motor3.encoderValue, motor3.enc1, motor3.enc2);
}
void ISR_motor3_enc2() {
  updateEncoder(2, 1, &motor3.encoderValue, motor3.enc1, motor3.enc2);
}
