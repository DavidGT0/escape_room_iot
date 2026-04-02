#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>
#include <DHT.h>
#include "simon.h"    
#include "distance.h" 

const char* ssid = "EscapeRoom";
const char* password = "";

#define DHTPIN D4      
#define FAN_PIN D8     
#define TRIG_PIN D1    
#define ECHO_PIN D2    
#define MUX_S0 D5
#define MUX_S1 D6
#define MUX_S2 D7
#define MUX_OUT A0

#define DHTTYPE DHT22 
DHT dht(DHTPIN, DHTTYPE);

enum GameState { 
  P1_LIGHT_CHALLENGE, 
  P2_TEMP_CHALLENGE, 
  P3_SEQUENCE_CHALLENGE, 
  P4_DISTANCE_CHALLENGE, 
  ALL_PUZZLES_SOLVED 
};

GameState currentState = P1_LIGHT_CHALLENGE; 

unsigned long actionStartTime = 0;
float baselineTemp = 0;
bool isTempSet = false;
int lightBaseline = 0; 
unsigned long lastPrint = 0; 

void sendSignal() {
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;
    HTTPClient http;
    http.begin(client, "http://192.168.4.1/puzzleSolved");
    int httpCode = http.GET();
    http.end();
  }
}

int readMux(int channel) {
  digitalWrite(MUX_S0, bitRead(channel, 0));
  digitalWrite(MUX_S1, bitRead(channel, 1));
  digitalWrite(MUX_S2, bitRead(channel, 2));
  delay(5);
  return analogRead(MUX_OUT);
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  
  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW); 
  
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  
  pinMode(MUX_S0, OUTPUT); 
  pinMode(MUX_S1, OUTPUT); 
  pinMode(MUX_S2, OUTPUT);

  setupPuzzle3(); 
  setupPuzzle4(); 

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to EscapeRoom WiFi");

  delay(500); 
  lightBaseline = readMux(0); 
  Serial.print("Light Baseline: "); Serial.println(lightBaseline);
}

void loop() {
  unsigned long currentMillis = millis();

  switch (currentState) {
    
    case P1_LIGHT_CHALLENGE: {
      int currentLight = readMux(0);
      
      if (currentMillis - lastPrint > 500) {
        Serial.print("Current Light: "); Serial.println(currentLight);
        lastPrint = currentMillis;
      }

      if (currentLight < (lightBaseline * 0.7)) { 
        if (actionStartTime == 0) actionStartTime = currentMillis;
        if (currentMillis - actionStartTime >= 2000) {
          Serial.println("P1 Solved!");
          sendSignal(); 
          digitalWrite(FAN_PIN, HIGH); 
          currentState = P2_TEMP_CHALLENGE;
          actionStartTime = 0;
          isTempSet = false; 
        }
      } else { 
        actionStartTime = 0; 
      }
      break;
    }

    case P2_TEMP_CHALLENGE: {
      float currentTemp = dht.readTemperature();
      if (!isTempSet && !isnan(currentTemp)) {
        baselineTemp = currentTemp;
        isTempSet = true;
      }
      if (currentTemp <= (baselineTemp - 2.0)) {
        if (actionStartTime == 0) actionStartTime = currentMillis;
        if (currentMillis - actionStartTime >= 2000) {
          Serial.println("P2 Solved!");
          sendSignal();
          currentState = P3_SEQUENCE_CHALLENGE;
          actionStartTime = 0;
        }
      } else { actionStartTime = 0; }
      break;
    }

    case P3_SEQUENCE_CHALLENGE: {
      if (runPuzzle3() == true) { 
        Serial.println("P3 Solved!");
        sendSignal(); 
        currentState = P4_DISTANCE_CHALLENGE; 
      }
      break;
    }

    case P4_DISTANCE_CHALLENGE: {
      float distRead = getDistance(); 
      
      if (currentMillis - lastPrint > 500) {
        Serial.print("Dist: "); Serial.println(distRead);
        lastPrint = currentMillis;
      }

      if (distRead >= 18.0 && distRead <= 22.0) {
        if (actionStartTime == 0) actionStartTime = currentMillis;
        if (currentMillis - actionStartTime >= 2000) {
          Serial.println("P4 Solved!");
          sendSignal(); 
          currentState = ALL_PUZZLES_SOLVED;
        }
      } else { actionStartTime = 0; }
      break;
    }

    case ALL_PUZZLES_SOLVED:
      break;
  }
}
