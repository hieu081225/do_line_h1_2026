#ifndef PID_H
#define PID_H
#include "khaibao.h"
#include "read_sensor.h"
#include "motor.h"
#include "Turns.h"

void PID_Controller1(int base_speed, int p, int d) {
  read_black_line();
  if (sumOnSensor > 0) line_position = sensorWight / sumOnSensor;
  error = center_position - line_position;
  derivative = error - previous_error;
  int right_motor_correction = base_speed + (error * p + derivative * d);
  int left_motor_correction = base_speed - (error * p + derivative * d);
  previous_error = error;
  switch (bitSensor) {
      //left side detection
      case 0b11110000: direction = "left"; break;
      case 0b11111000: direction = "left"; break;
      case 0b11111100: direction = "left"; break;
      //right side detection
      case 0b00011111: direction = "right"; break;
      case 0b00001111: direction = "right"; break;
      case 0b00111111: direction = "right"; break;
    }

    //turn execution when all the sensor on the white surface.
  if (bitSensor == 0) {
    error = 0;
    if (direction != "straight") {  //if the direction is either left or right
      delay(delay_before_turn);

        if (direction == "right") {
            //right turn logic
          turnRight(turnSpeed, turnSpeed);
          SerialBT.println("phải");
        } else {
          //left turn logic
          turnLeft(turnSpeed, turnSpeed);
          SerialBT.println("trái");
        }
        //hard_stop(); //after executing turns the robot will stop. this is only for turn test
      }
    } else if (bitSensor == 255) {
      //stop, T intersection, Cross intersection.
      distance(5);                //move 10cm forward.
      read_black_line();          //then read sensor value
      while (bitSensor == 255) {  //if sensor value still on black line. that means its stop point
        stop();                   //then robot stop
        read_black_line();        //update sensor if it's changing or not.
      }
      if (bitSensor == 0) {
        direction = "right";  //turn for T intersection.
      } else {
        if (bitSensor > 0 && bitSensor < 255) {
          direction = "straight";  //for Cross intersection
        }
      }
    }
      motor(left_motor_correction, right_motor_correction);
}






void PID_Controller2(int base_speed, int p, int d) {
  read_black_line();

  if (sumOnSensor > 0) line_position = sensorWight / sumOnSensor;
  error = center_position - line_position;
  derivative = error - previous_error;

  int right_motor_correction = base_speed + (error * p + derivative * d);
  int left_motor_correction = base_speed - (error * p + derivative * d);
  previous_error = error;
  
  motor(left_motor_correction, right_motor_correction);
}







void PID_Controller(int base_speed, int p, int d) {

    read_black_line();

    if (sumOnSensor > 0) { 
      line_position = sensorWight / sumOnSensor;
    }
    if (bitSensor == 255 || bitSensor == 0) {  
      distance(5);                  //move 10cm forward.
      read_black_line();            //then read sensor value
      while (bitSensor == 255 || bitSensor == 0) {    //if sensor value still on black line. that means its stop point
        stop();                     //then robot stop
        // if (inverseON = !inverseON) {
        //   SerialBT.print("bám line trắng ");
        // } else {
        //   SerialBT.print("bám line đen   ");
        // }
        Bit_Sensor_Show();
        read_black_line();          //update sensor if it's changing or not.
      } 
    } 
    if (
       0b00111111 == bitSensor ||
       0b10011111 == bitSensor ||
       0b11001111 == bitSensor ||
       0b11100111 == bitSensor ||
       0b11110011 == bitSensor ||
       0b11111001 == bitSensor ||
       0b11111100 == bitSensor ||
       0b00011111 == bitSensor ||
       0b10001111 == bitSensor ||
       0b11000111 == bitSensor ||
       0b11100011 == bitSensor ||
       0b11110001 == bitSensor 
    ) {
      //inverseON = !inverseON;
      inverseON = !inverseON;
      read_black_line();

      error = center_position - line_position;
      derivative = error - previous_error;

      int right_motor_correction = base_speed + (error * p + derivative * d);
      int left_motor_correction = base_speed - (error * p + derivative * d);
      previous_error = error;
  
      motor(left_motor_correction, right_motor_correction);
      inverseON = !inverseON;
      SerialBT.print("bám line trắng ");
    }
  else {
      error = center_position - line_position;
      derivative = error - previous_error;

      int right_motor_correction = base_speed + (error * p + derivative * d);
      int left_motor_correction = base_speed - (error * p + derivative * d);
      previous_error = error;
  
      motor(left_motor_correction, right_motor_correction);
  } 
}


#endif




