#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const char* ssid = "WIFI_ISMI_GIR";
const char* password = "WIFI_SIFRE_GIR";

// Hedef ESP'lerin IP Adreslerini Buraya Girin (Seri Port Ekranından Aldığınız IP'ler)
const char* esp1_avize_ip = "192.168.1.100";
const char* esp2_ledfan_ip = "192.168.1.101";

// Ekran Ayarları
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Joystick Pinleri (ESP32 ADC Pinleri)
const int JOY_X = 34;
const int JOY_Y = 35;
const int JOY_BTN = 32;

int menuIndex = 0;
const int menuCount = 3; // 0: Avize, 1: Fan, 2: Led
bool lastBtnState = HIGH;

void setup() {
  Serial.begin(115200);
  
  pinMode(JOY_BTN, INPUT_PULLUP);
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println(F("SSD1306 baglantisi basarisiz"));
    for(;;);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 20);
  display.println("WiFi Baglaniliyor...");
  display.display();

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  display.clearDisplay();
  display.setCursor(0, 20);
  display.println("Baglandi!");
  display.display();
  delay(1000);
}

void sendCommand(String ip, String path) {
  if(WiFi.status()== WL_CONNECTED){
    HTTPClient http;
    String url = "http://" + ip + path;
    http.begin(url);
    int httpResponseCode = http.GET();
    if (httpResponseCode > 0) {
      Serial.print("HTTP Yaniti: ");
      Serial.println(httpResponseCode);
    }
    else {
      Serial.print("Hata kodu: ");
      Serial.println(httpResponseCode);
    }
    http.end();
  }
}

void loop() {
  int xVal = analogRead(JOY_X);
  int yVal = analogRead(JOY_Y);
  bool btnState = digitalRead(JOY_BTN);
  
  // Menüde gezinme (Y ekseni)
  if (yVal < 1000) {
    menuIndex--;
    if(menuIndex < 0) menuIndex = menuCount - 1;
    delay(200); // Basit debounce
  } else if (yVal > 3000) {
    menuIndex++;
    if(menuIndex >= menuCount) menuIndex = 0;
    delay(200);
  }
  
  // Tıklama ile işlem yapma
  if (btnState == LOW && lastBtnState == HIGH) {
    if (menuIndex == 0) {
      // Avize Toggle mantığı (Örnek olarak sadece aç komutu atıyoruz, toggle için durumu okumak gerekebilir veya ayrı butonlar atayabilirsiniz)
      // Basitlik açısından X eksenini de kullanabiliriz: Sağa çekince AÇ, Sola çekince KAPAT
    }
    delay(200);
  }
  lastBtnState = btnState;

  // X ekseni ile Aç/Kapat
  if (xVal > 3000) { // Sağa çekildi (AÇ)
    if (menuIndex == 0) sendCommand(esp1_avize_ip, "/on");
    if (menuIndex == 1) sendCommand(esp2_ledfan_ip, "/fanOn");
    if (menuIndex == 2) sendCommand(esp2_ledfan_ip, "/ledOn");
    delay(500);
  } else if (xVal < 1000) { // Sola çekildi (KAPAT)
    if (menuIndex == 0) sendCommand(esp1_avize_ip, "/off");
    if (menuIndex == 1) sendCommand(esp2_ledfan_ip, "/fanOff");
    if (menuIndex == 2) sendCommand(esp2_ledfan_ip, "/ledOff");
    delay(500);
  }

  // Ekranı güncelle
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.println("Akilli Ev Kontrol");
  display.println("-----------------");
  
  for(int i=0; i<menuCount; i++){
    if(i == menuIndex) display.print("-> ");
    else display.print("   ");
    
    if(i == 0) display.println("Avize");
    else if(i == 1) display.println("Havalandirma Fan");
    else if(i == 2) display.println("Serit Led");
  }
  
  display.setCursor(0, 50);
  display.println("Sol:KAPAT  Sag:AC");
  display.display();
  
  delay(100);
}
