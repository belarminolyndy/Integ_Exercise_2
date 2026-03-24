
#include <WiFi.h>
#include <WebServer.h>

// WiFi Credentials
const char* ssid = "Xiaoba";
const char* password = "minghao10";

WebServer server(80);

// Pin Configuration
const int ledPin = 2;
bool ledStatus = LOW;

void handleRoot() {

  String html = "<!doctype html><html><head>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>ESP32 LED Control</title></head>";
  html += "<body style='font-family:Arial;padding:20px;text-align:center;'>";

  html += "<h2>ESP32 Web Server</h2>";
  html += "<p>LED is currently: <strong>";
  html += (ledStatus ? "ON" : "OFF");
  html += "</strong></p>";

  html += "<p><a href='/on'><button style='background-color:#4CAF50;color:white;padding:15px 32px;font-size:16px;'>Turn ON</button></a></p>";
  html += "<p><a href='/off'><button style='background-color:#f44336;color:white;padding:15px 32px;font-size:16px;'>Turn OFF</button></a></p>";

  html += "</body></html>";

  server.send(200, "text/html", html);
}

void handleLEDOn() {
  ledStatus = HIGH;
  digitalWrite(ledPin, ledStatus);
  server.sendHeader("Location","/");
  server.send(303);
}

void handleLEDOff() {
  ledStatus = LOW;
  digitalWrite(ledPin, ledStatus);
  server.sendHeader("Location","/");
  server.send(303);
}

void setup() {

  Serial.begin(115200);

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, ledStatus);

  WiFi.begin(ssid, password);

  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/on", handleLEDOn);
  server.on("/off", handleLEDOff);

  server.begin();
}

void loop() {
  server.handleClient();
}
