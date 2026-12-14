#include <Arduino.h>
#include <WiFi.h>
#include <ESPmDNS.h>
#include <WebServer.h>
#include <LittleFS.h>
#include "secrets.h"

const int ledPin = 23;
WebServer server(80);

void setup() {
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  Serial.begin(115200);

  // Initialize filesystem
  if (!LittleFS.begin(true)){
    Serial.println("An Error has occured while mounting LittleFS");
    return;
  }
    
  // Connect to a WiFi network
  Serial.print("Connecting to ");
  Serial.println(wifi_ssid);
  WiFi.begin(wifi_ssid, wifi_password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("Wifi connected.");

  // multicast DNS
  if (MDNS.begin("esp32")) {
    Serial.println("Adresse : http://esp32.local");
  }

  // Serve files
  server.serveStatic("/", LittleFS, "/index.html");
  server.serveStatic("/style.css", LittleFS, "/style.css");
  server.serveStatic("/script.js", LittleFS, "/script.js");

  // Handle 404
  server.onNotFound([]() {
    server.send(404, "text/plain", "File Not Found");
  });

  // Handle action
  server.on("/ledon", HTTP_POST, []() { digitalWrite(ledPin, HIGH); server.send(200, "text/plain", "ON"); });
  server.on("/ledoff", HTTP_POST, []() { digitalWrite(ledPin, LOW); server.send(200, "text/plain", "OFF"); });
  server.on("/state", HTTP_GET, []() { server.send(200, "text/plain", digitalRead(ledPin) ? "ON" : "OFF"); });

  // Start the server
  server.begin();
}

void loop(){
  server.handleClient();
}

