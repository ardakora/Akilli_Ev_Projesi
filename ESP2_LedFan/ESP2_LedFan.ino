#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "WIFI_ISMI_GIR";
const char* password = "WIFI_SIFRE_GIR";

ESP8266WebServer server(80);

// Pin Tanımlamaları
// Mosfet Gate Pini (Şerit LED kontrolü için - PWM destekli D2 pini)
const int LED_PIN = 4; 
// L298N IN1 pini (Havalandırma fanı kontrolü için - D3 pini)
const int FAN_PIN = 0; 

int ledBrightness = 0;
bool isFanOn = false;

void handleRoot() {
  String html = "<html><body><h1>Led ve Fan Kontrol</h1>";
  html += "<p>Fan Durum: " + String(isFanOn ? "ACIK" : "KAPALI") + "</p>";
  html += "<p>Led Parlaklik: " + String(ledBrightness) + "</p>";
  html += "<a href=\"/fanOn\"><button>Fan AC</button></a> ";
  html += "<a href=\"/fanOff\"><button>Fan KAPAT</button></a><br><br>";
  html += "<a href=\"/ledOn\"><button>Led %100</button></a> ";
  html += "<a href=\"/ledOff\"><button>Led KAPAT</button></a>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

void handleFanOn() {
  digitalWrite(FAN_PIN, HIGH);
  isFanOn = true;
  server.send(200, "text/plain", "FAN ACIK");
}

void handleFanOff() {
  digitalWrite(FAN_PIN, LOW);
  isFanOn = false;
  server.send(200, "text/plain", "FAN KAPALI");
}

void handleLedOn() {
  ledBrightness = 255;
  analogWrite(LED_PIN, ledBrightness);
  server.send(200, "text/plain", "LED ACIK");
}

void handleLedOff() {
  ledBrightness = 0;
  analogWrite(LED_PIN, ledBrightness);
  server.send(200, "text/plain", "LED KAPALI");
}

void handleLedPwm() {
  if (server.hasArg("val")) {
    ledBrightness = server.arg("val").toInt();
    if(ledBrightness > 255) ledBrightness = 255;
    if(ledBrightness < 0) ledBrightness = 0;
    analogWrite(LED_PIN, ledBrightness);
    server.send(200, "text/plain", "LED PARLAKLIK AYARLANDI: " + String(ledBrightness));
  } else {
    server.send(400, "text/plain", "Eksik parametre");
  }
}

void setup() {
  Serial.begin(115200);
  
  pinMode(LED_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);
  analogWrite(LED_PIN, 0);

  WiFi.begin(ssid, password);
  Serial.print("WiFi Baglaniliyor");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("\nBaglandi!");
  Serial.print("IP Adresi: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/fanOn", handleFanOn);
  server.on("/fanOff", handleFanOff);
  server.on("/ledOn", handleLedOn);
  server.on("/ledOff", handleLedOff);
  server.on("/ledPwm", handleLedPwm);
  
  server.begin();
  Serial.println("HTTP Sunucu baslatildi.");
}

void loop() {
  server.handleClient();
}
