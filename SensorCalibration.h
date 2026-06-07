#ifndef CALIBRATESENSOR_H
#define CALIBRATESENSOR_H
#include "khaibao.h"
#include "motor.h"

void calibrateSensor() {
  // Initialize calibration limits
  for (int i = 0; i < sensorNumber; i++) {
    Max_ADC[i] = 0;     // Set the maximum ADC value for each sensor to 0 (lowest possible)
    Min_ADC[i] = 4095;  // Set the minimum ADC value for each sensor to 1024 (highest possible, since ADC range is 0–1023)
  }
  for (int i = 0; i<1; i++) {
    delay(1000);
    motor(80, 80);
    for (int sweep = 0; sweep < 1500; sweep++) {
      // Read each sensor one by one
      for (int i = 0; i < sensorNumber; i++) {
        sensorADC[i] = analogRead(sensorPin[i]);
        // Update the maximum and minimum ADC values recorded for this sensor
        Max_ADC[i] = max(Max_ADC[i], sensorADC[i]);
        Min_ADC[i] = min(Min_ADC[i], sensorADC[i]);
      }
    }
    motor(-80, -80);
    for (int sweep = 0; sweep < 1500; sweep++) {
      // Read each sensor one by one
      for (int i = 0; i < sensorNumber; i++) {
        sensorADC[i] = analogRead(sensorPin[i]);
        // Update the maximum and minimum ADC values recorded for this sensor
        Max_ADC[i] = max(Max_ADC[i], sensorADC[i]);
        Min_ADC[i] = min(Min_ADC[i], sensorADC[i]);
      }
    }
    motor(0,0);
    for (int i = 0; i < sensorNumber; i++) {
      Reference_ADC[i] = (Max_ADC[i] + Min_ADC[i]) / 2.0; 
    }
  }
}



#endif