void setupPheripherals()
{
  Serial.println("Setup pheripherals Start");
  //HX711 setup

  scale1.begin(loadCell1.DOUT, loadCell1.CLK);
  scale2.begin(loadCell2.DOUT, loadCell2.CLK);
  scale3.begin(loadCell3.DOUT, loadCell3.CLK);
  scale1.set_scale(loadCell1.calibration_factor);
  scale2.set_scale(loadCell2.calibration_factor);
  scale3.set_scale(loadCell3.calibration_factor);
  scale1.tare();
  scale2.tare();
  scale3.tare();

  if (!bno.begin()) {
    Serial.println("Failed to initialize BNO055! Check wiring.");
    while (1);
  }

  //BNO055 sensor setup
  bno.setExtCrystalUse(true);

  //Motor and Encoder setup
  pinMode(motor1.enc1, INPUT_PULLUP);
  pinMode(motor1.enc2, INPUT_PULLUP);
  pinMode(motor2.enc1, INPUT_PULLUP);
  pinMode(motor2.enc2, INPUT_PULLUP);
  pinMode(motor3.enc1, INPUT_PULLUP);
  pinMode(motor3.enc2, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(motor1.enc1), ISR_motor1_enc1, CHANGE);
  attachInterrupt(digitalPinToInterrupt(motor1.enc2), ISR_motor1_enc2, CHANGE);
  attachInterrupt(digitalPinToInterrupt(motor2.enc1), ISR_motor2_enc1, CHANGE);
  attachInterrupt(digitalPinToInterrupt(motor2.enc2), ISR_motor2_enc2, CHANGE);
  attachInterrupt(digitalPinToInterrupt(motor3.enc1), ISR_motor3_enc1, CHANGE);
  attachInterrupt(digitalPinToInterrupt(motor3.enc2), ISR_motor3_enc2, CHANGE);

  pinMode(motor1.pinA, OUTPUT);
  pinMode(motor1.pinB, OUTPUT);
  pinMode(motor1.pwm, OUTPUT);
  pinMode(motor2.pinA, OUTPUT);
  pinMode(motor2.pinB, OUTPUT);
  pinMode(motor2.pwm, OUTPUT);
  pinMode(motor3.pinA, OUTPUT);
  pinMode(motor3.pinB, OUTPUT);
  pinMode(motor3.pwm, OUTPUT);

  Serial.println("Setup pheripherals done");
  delay(2000);
}
