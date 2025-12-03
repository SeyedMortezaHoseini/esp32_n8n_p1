#include <WiFi.h>
#include <HTTPClient.h>
const char* ssid = "Electro_Hobbyist";
const char* password = "1111222334";
const char* n8nWebhookUrl = "https://seyedm.app.n8n.cloud/webhook/4b07e8ad-1572-47db-8c39-2f638e2e685b";
const int pbutton = 23; 
volatile bool buttonPressed = false;
void IRAM_ATTR pressDetected() {
  buttonPressed = true;
}
void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  pinMode(pbutton, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(pbutton), pressDetected, RISING);
  Serial.println("Pushbutton is ready. Waiting for press...");
}

void loop() {
  if (buttonPressed) {
    Serial.println("Press detected! Sending data to n8n...");
    sendPressAlertToN8n();
    buttonPressed = false; 
    delay(5000); 
  }
}
void sendPressAlertToN8n() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(n8nWebhookUrl);
    http.addHeader("Content-Type", "application/json");
    String jsonPayload = "{\"event\":\"button pressed!\", \"device\":\"esp32-c3\"}";
    int httpResponseCode = http.POST(jsonPayload);
    if (httpResponseCode > 0) {
      Serial.print("HTTP Response code: ");
      Serial.println(httpResponseCode);
    } else {
      Serial.print("HTTP Error: ");
      Serial.println(httpResponseCode);
    }
    http.end();
  } else {
    Serial.println("WiFi is not connected.");
  }
}