/*!
 * @file getOxygenData.ino
 * @brief Read oxygen concentration ,The unit is concentration percent (% vol).
 * @n step: we must first determine the iic device address, will dial the code switch A0, A1 (ADDRESS_0 for [0 0]), (ADDRESS_1 for [1 0]), (ADDRESS_2 for [0 1]), (ADDRESS_3 for [1 1]).
 * @n Then calibrate the oxygen sensor
 * @n note: it takes time to stable oxygen concentration, about 10 minutes.
 * @n The experimental phenomenon is that a certain percentage of oxygen concentration is printed on the serial port.
 * @n Because the oxygen concentration in oxygen air is certain, the data will not be greater than 25% vol.
 * @copyright Copyright (c) 2010 DFRobot Co.Ltd (http://www.dfrobot.com)
 * @license The MIT License (MIT)
 * @author ZhixinLiu(zhixin.liu@dfrobot.com)
 * @version V1.0
 * @date 2021-10-22
 * @url https://github.com/DFRobot/DFRobot_OxygenSensor
 */
#include "DFRobot_OxygenSensor.h" //we include the library of the  
#include <LiquidCrystal.h>   //incluimos la libreria para el lcd

#define Oxygen_IICAddress ADDRESS_3    
#define COLLECT_NUMBER  10             // collect number, the collection range is 1-100.
DFRobot_OxygenSensor oxygen;
// initialize the library by associating any needed LCD interface pin
// with the arduino pin number it is connected to
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
char ChValue[5];

void setup() {
  // set up the LCD's number of columns and rows:
  lcd.begin(16, 2);
  // initialize the serial communications:
  Serial.begin(9600);
  while(!oxygen.begin(Oxygen_IICAddress)){
    lcd.write("I2c device number error !");
    delay(1000);
  }
  lcd.clear();
  lcd.write("I2c connect success !");

  
}

void loop() {
  // when characters arrive over the serial port...
  float oxygenData = oxygen.getOxygenData(COLLECT_NUMBER);
  float num=20.28;
  dtostrf(oxygenData, 10, 8, ChValue);
  for (int i = 0; i < 5; i++)
  {
    lcd.write(ChValue[i]);
  }
  lcd.write("%vol");
  
  //lcd.write(oxygenData);
  //lcd.write("%vol");
  delay(1000);
  lcd.clear();

}