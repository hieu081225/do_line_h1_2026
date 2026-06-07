#ifndef READ_SENSOR_H
#define READ_SENSOR_H
#include "khaibao.h"
#include "SensorCalibration.h"

void read_black_line() {
  // Reset lại trạng thái bitSensor mỗi lần quét
  sumOnSensor = 0;
  sensorWight = 0;
  bitSensor   = 0; 

  for(int i = 0; i < sensorNumber; i++) {
    sensorADC[i] = analogRead(sensorPin[i]);
    //analog to digital
    if (sensorADC[i] < Reference_ADC[i]) {
      if (inverseON == 0) {    //black line - normal mode.
        sensorDigital[i] = 1;  //black line =1
      } else {
        sensorDigital[i] = 0;  //black line =0 (black line -inverse mode)
      }
    } else {
      if (inverseON == 0) {    //white line - normal mode
        sensorDigital[i] = 0;  //white line =0 - normal mode
      } else {
        sensorDigital[i] = 1;  //white line - inverse mode.
      }
    }
    sumOnSensor += sensorDigital[i];
    sensorWight += sensorDigital[i] * WeightValue[i];
    bitSensor   += sensorDigital[i] * bitWeight[(sensorNumber - 1) - i];
  }
}

void Bit_Sensor_Show() {
    read_black_line();  //take sensor reading

    //SerialBT.print("Decimal: " + String(bitSensor));  //Decimal Value Show
    //SerialBT.print("        | Bit Sensor: ");
    SerialBT.print("     |    ");

    for (int i = (sensorNumber - 1); i >= 0; i--) {  //display bitsensor data in binary
      SerialBT.print(String(bitRead(bitSensor, i)));
    }
    SerialBT.println();
}

#endif