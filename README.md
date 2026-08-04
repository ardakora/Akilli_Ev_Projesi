# Akıllı Ev Projesi - ESP8266 & ESP32 🏠💡

Bu proje, evdeki çeşitli cihazları (Avize, Şerit LED, Havalandırma Fanı) mikrodenetleyiciler (ESP8266/ESP32) aracılığıyla uzaktan kontrol edebilmek için tasarlanmış, maliyet odaklı ve tamamen kendin-yap (DIY) bir Akıllı Ev otomasyon sistemidir.

Tüm sistemi bir ana kontrolcü (Ekran ve Joystickli ESP32) veya basit web istekleri üzerinden kontrol edebilirsiniz.

---

## 🚀 Proje Hikayesi ve Nasıl Yaptım? (Instagram İçin)

Herkese selam! Bugün size odamı nasıl "akıllı" hale getirdiğimi anlatacağım. Toplamda 3 farklı ESP kullandım.

**1. Avize Kontrolü:**
Ama bize mi söktüm? Hayır! Eski bir adaptörün dış kılıfını çıkarıp içindeki devreyi aldım. Bu kart ile 220 volt beslemesini bağladım ve adaptörün çıkışındaki 5 voltu ESP'ye besledim. Bir röle kullanarak avizemi kontrol edecek sistemi kurdum ve tüm sistemi avizenin kapağının içine gizleyerek kapattım. Dışarıdan hiçbir şey belli olmuyor!

**2. LED ve Havalandırma Kontrolü:**
Odamdaki şerit LED ve havalandırma fanı aynı ESP'den kontrol ediliyor. 
- LED'i sürmek için **BC serisi mosfet** kullandım.
- Havalandırma fanımızı ise **L298N motor sürücü** ile sürdüm.
Bu sayede her iki donanımı da sorunsuz ve güvenli bir şekilde kontrol edebiliyorum.

**3. Ana Kontrolcü:**
Tüm bu sistemi yönetecek beyin ise **ESP32**. Üzerinde bir ekran ve joystick bulunuyor. Joystick ile menüler arasında gezip avizeyi açıp kapatabiliyor, fanı veya LED'leri kontrol edebiliyorum.

İşte her şey bu kadar basit ve ucuz! Sen de yapmak istersen tüm kodlar ve bağlantı şeması repo'da mevcut. 👇

---

## 🛠️ Kullanılan Malzemeler

- 1x ESP32 (Ana Kontrolcü için)
- 2x ESP8266 (NodeMCU veya Wemos D1 Mini - Avize ve Led/Fan için)
- 1x 5V Röle Modülü (Avize için)
- 1x Eski 5V Adaptör İçi (Avize içi besleme için)
- 1x BC Serisi N-Kanal Mosfet (BC337 vb. LED için)
- 1x L298N Motor Sürücü (Fan için)
- 1x OLED Ekran (I2C)
- 1x Joystick Modülü
- Şerit LED, 12V PC Fanı (Havalandırma için)

## 📁 Klasör Yapısı

* `ESP1_Avize/`: Röle ile avize kontrol kodları.
* `ESP2_LedFan/`: Mosfet ve L298N sürücülü LED ve Fan kodları.
* `ESP3_AnaKontrolcu/`: Joystick ve ekranlı Ana ESP32 kodları.

## ⚙️ Adım Adım Kurulum

### Adım 1: Kütüphaneleri Kurun
Arduino IDE üzerinde şu kütüphaneleri kurmanız gereklidir:
- `ESP8266WiFi` / `WiFi` (Dahili gelir)
- `ESP8266WebServer` / `WebServer` (Dahili gelir)
- `Adafruit SSD1306` ve `Adafruit GFX` (Ekran için)

### Adım 2: Kodları Düzenleyin
İndirdiğiniz dosyalardaki `.ino` uzantılı kodları açın. Kod içerisinde yer alan:
```cpp
const char* ssid = "WIFI_ISMI_GIR";
const char* password = "WIFI_SIFRE_GIR";
```
kısımlarına kendi evinizdeki WiFi adını ve şifresini yazın.

### Adım 3: ESP'lere Kodu Yükleyin
1. **ESP1_Avize.ino** kodunu birinci ESP'ye yükleyin. (Seri Port Ekranından aldığı IP'yi not edin, örn: 192.168.1.100)
2. **ESP2_LedFan.ino** kodunu ikinci ESP'ye yükleyin. (Seri Port Ekranından aldığı IP'yi not edin, örn: 192.168.1.101)
3. **ESP3_AnaKontrolcu.ino** kodunu açın, ESP1 ve ESP2'nin IP adreslerini koddaki ilgili yerlere girip Ana ESP32'ye kodu yükleyin.

### Adım 4: Bağlantıları Yapın
Kodların içerisindeki yorum satırlarında (Pin Tanımlamaları kısmında) hangi pinin nereye bağlanacağı detaylıca yazılmıştır.

- **Avize:** Rölenin sinyal pinini ESP'nin GPIO pinine bağlayın.
- **Led:** Mosfet'in Gate bacağını ESP'nin PWM destekli pinine bağlayın.
- **Fan:** L298N'in IN1 pinini ESP'ye bağlayın.
- **Ana Kontrolcü:** I2C Ekranı (SDA, SCL) ve Joystick'in (VRX, VRY, SW) analog pinlerini ESP32'ye bağlayın.

## 🤝 Katkıda Bulunma
Her türlü geliştirme ve PR'a açıktır.

## 📄 Lisans
Bu proje MIT lisansı ile lisanslanmıştır. Detaylar için `LICENSE` dosyasına bakabilirsiniz.
