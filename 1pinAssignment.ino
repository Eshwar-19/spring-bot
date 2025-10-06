void pinAssignment() {

  // Motor Encoders
  motor1.enc1 = 35;
  motor1.enc2 = 34;
  motor2.enc1 = 39;
  motor2.enc2 = 36;
  motor3.enc1 = 4;
  motor3.enc2 = 16;

  motor1.encoderValue = 0;
  motor2.encoderValue = 0;
  motor3.encoderValue = 0;
  motor1.lastSavedCount = 0;
  motor2.lastSavedCount = 0;
  motor3.lastSavedCount = 0;
  
  // Motor Controls
  motor1.pinA  = 26;
  motor1.pinB  = 27;
  motor1.pwm   = 25;
  motor2.pinA  = 17;
  motor2.pinB  = 23;
  motor2.pwm   = 14;
  motor3.pinA  = 18;
  motor3.pinB  = 19;
  motor3.pwm   = 33;

  // Load cell
  loadCell1.calibration_factor =  4180.0;
  loadCell2.calibration_factor =  4240.0;
  loadCell3.calibration_factor =  4220.0;

  loadCell1.CLK = loadCell2.CLK = loadCell3.CLK = 12;
  loadCell1.DOUT = 13;
  loadCell2.DOUT = 5;
  loadCell3.DOUT = 32;

  Serial.println("Pin assignment done");
  delay(2000);
}
