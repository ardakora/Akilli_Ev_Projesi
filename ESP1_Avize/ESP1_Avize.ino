#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "WIFI_ISMI_GIR";
const char* password = "WIFI_SIFRE_GIR";

ESP8266WebServer server(80);

// Röle pini (D1 pinine bağlı)
const int RELAY_PIN = 5; 

bool isLightOn = false;

void handleRoot() {
  String html = "<html><body><h1>Avize Kontrol</h1>";
  html += "<p>Durum: " + String(isLightOn ? "ACIK" : "KAPALI") + "</p>";
  html += "<a href=\"/on\"><button>AC</button></a> ";
  html += "<a href=\"/off\"><button>KAPAT</button></a>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

void handleOn() {
  digitalWrite(RELAY_PIN, HIGH);
  isLightOn = true;
  server.send(200, "text/plain", "AVIZE ACIK");
}

void handleOff() {
  digitalWrite(RELAY_PIN, LOW);
  isLightOn = false;
  server.send(200, "text/plain", "AVIZE KAPALI");
}

void handleStatus() {
  server.send(200, "text/plain", isLightOn ? "ON" : "OFF");
}

void setup() {
  Serial.begin(115200);
  
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // Başlangıçta kapalı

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
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.on("/status", handleStatus);
  
  server.begin();
  Serial.println("HTTP Sunucu baslatildi.");
}

void loop() {
  server.handleClient();
}
