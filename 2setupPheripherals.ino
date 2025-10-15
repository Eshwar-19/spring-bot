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
  initMotor(motor1);
  initMotor(motor2);
  initMotor(motor3);

  Serial.println("Setup pheripherals done");
  delay(2000);
}
