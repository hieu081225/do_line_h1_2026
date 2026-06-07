#ifndef SWITCHES_H
#define SWITCHES_H
#include "khaibao.h"

void SetupMode(){
  pinMode(SW1, INPUT_PULLUP);
  pinMode(SW2, INPUT_PULLUP);
  pinMode(SW3, INPUT_PULLUP);
}

int readSwitchMode(){
  int mode = 0;
  if(!digitalRead(SW1)) mode += 1;
  if(!digitalRead(SW2)) mode += 2;
  if(!digitalRead(SW3)) mode += 4;
  return mode;
}

#endif
