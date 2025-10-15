void pinAssignment() {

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
