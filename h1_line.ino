#include "khaibao.h"
#include "switches.h"
#include "read_sensor.h"
#include "run.h"
#include "motor.h"
#include "PID_Controller.h"
#include "Turns.h"
#include "SensorCalibration.h"

HardwareSerial SerialBT(PA10, PA9);
bool calibrated = false;
int currentMode = 0;
int lastMode = -1;

void setup() {
    SetupMode();
    Setupmotor();
    SerialBT.begin(115200);
    }

void loop() {
  int readMode = readSwitchMode();
  if(readMode != lastMode){
    currentMode = readMode;
    SerialBT.print("Mode:   "); SerialBT.println(currentMode);
    lastMode = currentMode;
    calibrated = false;
  }
  switch(currentMode){    
      case 4:
        if (!calibrated) {
              calibrateSensor();
              delay(2500);
              calibrated = true;
            }
        PID_Controller(100,kp,kd);
        // Bit_Sensor_Show();
        break;
      case 6:
        if (!calibrated) {
              calibrateSensor();
              delay(2500);
              calibrated = true;
            }
        PID_Controller2(100,kp,kd);
        break;
      case 2:
      if (!calibrated) {
            calibrateSensor();
            SerialBT.print("da calib xong"); 
            delay(2500);
            calibrated = true;
          }
      Bit_Sensor_Show();
      break;  
      // đã đổi
  }
}
