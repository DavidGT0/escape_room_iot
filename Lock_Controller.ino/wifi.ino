IPAddress local_IP(192, 168, 4, 1);
IPAddress subnet(255, 255, 255, 0);
const char* networkName = "EscapeRoom"; 
const char* networkPass = "";

void handleRoot() {
  String html = "<!DOCTYPE html><html dir='rtl'><head><meta charset='UTF-8'><meta name='viewport' content='width=device-width, initial-scale=1.0'><title>חדר בריחה</title></head>";
  html += "<body style='text-align:center; font-family:Arial; margin-top:50px; background-color:#222; color:white;'>";
  html += "<h1>הזן קוד פתיחה</h1>";
  html += "<form action='/open' method='GET'>";
  html += "<input type='text' name='code' maxlength='4' style='font-size:30px; padding:10px; width:150px; text-align:center;'><br><br>";
  html += "<input type='submit' value='פתח דלת!' style='font-size:25px; padding:10px 20px; background-color:green; color:white; border-radius:10px;'>";
  html += "</form></body></html>";
  
  webSrv.send(200, "text/html", html);
}

void handlePuzzleSolved() {
  if (discoveredCount < 4) {
    discoveredCount++; 
    webSrv.send(200, "text/plain", "OK");
  } else {
    webSrv.send(200, "text/plain", "Full");
  }
}

void handleOpen() {
  if (webSrv.hasArg("code")) {
    String enteredCode = webSrv.arg("code");

    if (enteredCode == secretCode) {
      digitalWrite(DOOR_LOCK_PIN, HIGH);
      isUnlocked = true;
      timerStart = millis(); 
      webSrv.send(200, "text/html", "<body style='background-color:#222;'><h1 style='color:green; text-align:center; font-family:Arial; margin-top:50px;'>the door is open!</h1></body>");
    } else {
      webSrv.send(200, "text/html", "<body style='background-color:#222;'><h1 style='color:red; text-align:center; font-family:Arial; margin-top:50px;'>wrong try again!</h1><br><div style='text-align:center;'><a href='/' style='color:white; font-size:24px;'>go back</a></div></body>");
    }
  }
}

void initNetwork() {
  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(local_IP, local_IP, subnet);
  WiFi.softAP(networkName, networkPass);

  webSrv.on("/", HTTP_GET, handleRoot);
  webSrv.on("/open", HTTP_GET, handleOpen); 
  webSrv.on("/puzzleSolved", HTTP_GET, handlePuzzleSolved); 
  
  webSrv.begin();

  Serial.begin(115200);
  Serial.println("\n--- Server is ON ---");
  Serial.print("Network: ");
  Serial.println(networkName);
  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());  
}

void runServer() {
  webSrv.handleClient();
}