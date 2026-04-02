#pragma once
#include <Arduino.h>

#define ledR D8
#define ledG D3
#define ledB D4
#define ledY D1
#define btnR D5
#define btnG D7
#define btnB D2
#define btnY D6

#define P3_SHOW 101
#define P3_GAME 102
#define P3_RESET 103
#define P3_SOLVED 104

int leds[4] = { ledR, ledG, ledB, ledY };
int btns[4] = { btnR, btnG, btnB, btnY };
int levels[8];
int simoneState = P3_SHOW;
int timeGame = 800;

void blinkOnce() {
  unsigned long time = millis();
  for (int i = 0; i < 4; i++) digitalWrite(leds[i], HIGH);
  while (millis() - time < 600) { delay(10); } 
  for (int i = 0; i < 4; i++) digitalWrite(leds[i], LOW);
  while (millis() - time < 1000) { delay(10); }
}

void blinkGame() {
  Serial.println("--- Starting Sequence ---");
  for (int i = 0; i < 8; i++) {
    levels[i] = random(4);
    digitalWrite(leds[levels[i]], HIGH);
    unsigned long startBlink = millis();
    while (millis() - startBlink < timeGame) { delay(10); }
    digitalWrite(leds[levels[i]], LOW);
    startBlink = millis();
    while (millis() - startBlink < 150) { delay(10); }
  }
  simoneState = P3_GAME;
  Serial.println("--- Your Turn! ---");
}

int whichBtn() {
  while (true) {
    delay(10); 
    for (int i = 0; i < 4; i++) {
      if (digitalRead(btns[i]) == LOW) {
        Serial.print("Button Pressed: "); Serial.println(i);
        digitalWrite(leds[i], HIGH);
        while (digitalRead(btns[i]) == LOW) { delay(10); }
        digitalWrite(leds[i], LOW);
        delay(100); 
        return i;
      }
    }
  }
}

bool game() {
  for (int i = 0; i < 8; i++) {
    int pressed = whichBtn();
    if (pressed == levels[i]) {
      Serial.print("Step "); Serial.print(i+1); Serial.println(": Correct!");
    } else {
      Serial.print("Step "); Serial.print(i+1); Serial.println(": WRONG!");
      simoneState = P3_RESET;
      return false;
    }
  }
  return true;
}

void resetP3() {
  Serial.println("Resetting Game...");
  blinkOnce();
  delay(1000);
  simoneState = P3_SHOW;
}

void setupPuzzle3() {
  for (int i = 0; i < 4; i++) {
    pinMode(leds[i], OUTPUT);
    pinMode(btns[i], INPUT_PULLUP);
    digitalWrite(leds[i], LOW);
  }
}

bool runPuzzle3() {
  switch (simoneState) {
    case P3_SHOW:
      blinkGame();
      break;
    case P3_GAME:
      if(game()){
        Serial.println("PUZZLE SOLVED!");
        simoneState = P3_SOLVED;
      }
      break;
    case P3_RESET:
      resetP3();
      break;
    case P3_SOLVED:
      return true;
  }
  return false;
}
