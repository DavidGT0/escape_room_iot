#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DIYables_4Digit7Segment_74HC595.h> 

const int PIN_CLK = D5;   
const int PIN_LATCH = D6; 
const int PIN_DATA = D7;  
const int DOOR_LOCK_PIN = D4; 

DIYables_4Digit7Segment_74HC595 display(PIN_CLK, PIN_LATCH, PIN_DATA);

ESP8266WebServer webSrv(80);

unsigned long timerStart = 0; 
const unsigned long UNLOCK_DELAY = 5000; 
bool isUnlocked = false; 

String secretCode = "1234"; 
int discoveredCount = 0; 

void setup() {
  pinMode(DOOR_LOCK_PIN, OUTPUT);
  digitalWrite(DOOR_LOCK_PIN, LOW); 

  initNetwork(); 
}

void loop() {
  runServer();
  
  display.loop(); 

  updateScreenDisplay();

  if (isUnlocked == true && (millis() - timerStart >= UNLOCK_DELAY)) {
    digitalWrite(DOOR_LOCK_PIN, LOW);
    isUnlocked = false; 
  }
}

void updateScreenDisplay() {
  if (discoveredCount == 0) {
    display.printInt(0, false); 
  } else {
    String displayStr = secretCode.substring(0, discoveredCount);
    display.printInt(displayStr.toInt(), false);
  }
}