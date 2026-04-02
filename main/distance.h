#pragma once
#include <Arduino.h>

#define TRIG_PIN D1
#define ECHO_PIN D2

void setupPuzzle4() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

float getDistance() {
  digitalWrite(TRIG_PIN, LOW); 
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); 
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  float duration = pulseIn(ECHO_PIN, HIGH, 30000); 
  return (duration * 0.034) / 2;
}
