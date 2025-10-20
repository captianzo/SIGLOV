#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "WiFi SSID";
const char* password = "WiFi Password";

const char* serverIP = "IP Address"; // Your PC IP
const int serverPort = 5000;

int flexPin = 33;    
int mode = 1;        // Default mode
int lastStage = 0;   // Track last flex stage

void setup() {
  Serial.begin(115200);
  analogSetPinAttenuation(flexPin, ADC_11db);

  // Wi-Fi connect
  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! ESP32 IP: ");
  Serial.println(WiFi.localIP());

  Serial.println("Use Serial input to change mode:");
  Serial.println("1 → Other fingers straight (Greeting Mode)");
  Serial.println("2 → Other fingers half bent (Response Mode)");
  Serial.println("3 → Other fingers fully bent (Emergency Mode)");
}

void sendGesture(String code) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = String("http://") + serverIP + ":" + serverPort + "/speak?code=" + code;
    http.begin(url);
    int httpResponse = http.GET();
    if (httpResponse > 0) {
      Serial.print("Sent gesture "); Serial.print(code);
      Serial.print(" | Response: "); Serial.println(httpResponse);
    } else {
      Serial.print("Error sending gesture: "); Serial.println(httpResponse);
    }
    http.end();
  } else {
    Serial.println("Wi-Fi disconnected");
  }
}

void loop() {
  // ---- Serial input for mode switching ----
  if (Serial.available()) {
    char c = Serial.read();
    if (c == '1') { mode = 1; Serial.println("Mode 1: Greeting Mode"); }
    if (c == '2') { mode = 2; Serial.println("Mode 2: Response Mode"); }
    if (c == '3') { mode = 3; Serial.println("Mode 3: Emergency Mode"); }
  }

  // ---- Flex sensor reading ----
  int flexValue = analogRead(flexPin);
  int stage;

  if (flexValue < 2000) stage = 1;
  else if (flexValue <= 4000) stage = 2;
  else stage = 3;

  // Only send gesture if stage changed
  if (stage != lastStage) {
    lastStage = stage;

    String gestureCode;
    if (mode == 1) gestureCode = "M1G" + String(stage);
    else if (mode == 2) gestureCode = "M2G" + String(stage);
    else if (mode == 3) gestureCode = "M3G" + String(stage);

    sendGesture(gestureCode);
  }

  delay(50);
}
