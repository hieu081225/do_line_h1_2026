#ifndef KHAIBAO_H
#define KHAIBAO_H
#include <Arduino.h>

extern HardwareSerial SerialBT;


//---------- Motors ----------
#define right_motor_speed     PA11
#define right_motor_forward   PB15
#define right_motor_backward  PB14
#define left_motor_speed      PA8
#define left_motor_backward   PB13
#define left_motor_forward    PB12
//---------- Sensor ----------
  // khai báo chân cảm biến
#define S1 PB0
#define S2 PA7
#define S3 PA6
#define S4 PA5
#define S5 PA4
#define S6 PA3
#define S7 PA2
#define S8 PA1
  //giá trị cảm biến
const uint8_t sensorNumber = 8;
const uint8_t sensorPin[sensorNumber] = {S1,S2,S3,S4,S5,S6,S7,S8};
int sensorADC[sensorNumber];     // giá trị analog đọc được
int sensorDigital[sensorNumber];
int bitWeight[sensorNumber] = { 1, 2, 4, 8, 16, 32, 64, 128 };
int WeightValue[sensorNumber] = { 10, 20, 30, 40, 50, 60, 70, 80 };
int theshold = 900;
int sumOnSensor;
int sensorWight;
int bitSensor;
int Max_ADC[sensorNumber];
int Min_ADC[sensorNumber];
int Reference_ADC[sensorNumber];
//---------- Mode ----------
#define SW1 PB11
#define SW2 PA15
#define SW3 PA12
//---------- PID Variables ----------
float line_position;
float error;
float center_position = 45;
float derivative, previous_error;
int base_speed = 60;
int kp = 8;
int kd = 100;
//---------- Turns variable ----------
String direction = "straight"; 
#define delay_before_turn 100 
#define turnSpeed 100
//timers
#define stop_time 20

//---------- inverse parameter ----------
bool inverseON = 0;  //0 = normal line, 1 = inverse line

//---------- distance calibration parameters ----------
uint16_t test_time = 500; 
int measured_distance = 30;

#endif