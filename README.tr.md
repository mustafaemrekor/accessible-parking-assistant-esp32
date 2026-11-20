# 🚗 İşitme Engelliler İçin Görsel Park Asistanı (ESP32)

![Platform](https://img.shields.io/badge/Platform-ESP32-blue.svg)
![Dil](https://img.shields.io/badge/Dil-C%2B%2B%20%2F%20Arduino-green.svg)
![Simülasyon](https://img.shields.io/badge/Simülasyon-Wokwi-orange.svg)

🌐 **[English Documentation (README.md)](README.md)**

Geleneksel sesli park sensörlerinin işitme engelli sürücüler için oluşturduğu erişilebilirlik engelini ortadan kaldırmak amacıyla tasarlanmış; **grafiksel TFT radar ekranı ve 16 LED'li NeoPixel uyarı halkası** kullanan gömülü park asistanı prototipidir.

---

## 🎯 Canlı Simülasyon ve Önizleme

* 🔗 **[Wokwi Üzerinde Canlı Simülasyonu Çalıştır](https://wokwi.com/projects/481063601789469697)**

| Genel Devre ve Bağlantı Şeması | TFT Ekran ve LED Halka Yakın Çekim |
| :---: | :---: |
| ![Circuit Overview](docs/circuit_overview.png) | ![Display Close-Up](docs/display_closeup.png) |

---

## 🛠️ Sistem Özeti ve Teknik Detaylar

Sistem, arka tamponda konumlandırılan üç ultrasonik sensörden (Sol, Orta, Sağ) gelen mesafe verilerini gerçek zamanlı işleyerek görsel uyarılara dönüştürür:

1. **Grafiksel Radar Ekranı (ILI9341 2.8" TFT):** Her sensörün santimetre cinsinden mesafesini, renk kodlu yaklaşım yaylarını ve durum uyarılarını gösterir.
2. **Çevresel LED Uyarı Halkası (WS2812 16-LED):** En yakın engele göre renk değiştiren (`Yeşil` $\rightarrow$ `Sarı` $\rightarrow$ `Kırmızı`) yüksek görünürlüklü görsel uyarı sağlar.
3. **Vites Duyarlı Çalışma (`D` / `R` Anahtarı):** Araç geri vitese (`R`) alındığında radar ekranını aktif eder, ileri sürüş (`D`) konumunda bekleme moduna geçer.

### Temel Yazılım ve Donanım Kararları
* **Optimize Ekran Güncellemesi (Dirty-Rectangle):** SPI veri yolu yükünü ve ekran titremesini önlemek için önceki sensör durumları (`prevZone`, `prevDist`) takip edilir; yalnızca değer değiştiğinde ilgili alan yeniden çizilir.
* **Bloklamayan Zamanlama (`millis()`):** Ana döngüde işlemciyi kilitleyen `delay()` komutları yerine zamanlayıcı tabanlı yapı kullanılarak sensör okumalarının ve uyarı animasyonlarının kesintisiz çalışması sağlanmıştır.
* **Doğru Pin Seçimi:** ESP32 üzerindeki yalnızca giriş (input-only) destekli `GPIO 34, 35, 36, 39` pinleri sensör `ECHO` ve vites sinyallerine atanarak açılış (boot) çakışmaları önlenmiştir.

---

## 📊 Mesafe Uyarı Tablosu

| Mesafe Aralığı | Bölge Durumu | TFT Ekran Uyarısı | NeoPixel LED Halka |
| :--- | :--- | :--- | :--- |
| **`> 120 cm`** | Güvenli (`GUVENLI`) | Yeşil Radar Yayları | Sabit Yeşil |
| **`41 cm – 120 cm`** | Dikkat (`DIKKAT`) | Sarı Uyarı Kutusu | Kademeli Sarı |
| **`≤ 40 cm`** | Kritik (`DUR!`) | Kırmızı/Beyaz Flaşör | Yanıp Sönen Kırmızı |

---

## 🔌 Donanım Pin Bağlantıları

| Bileşen | Pin | ESP32 GPIO | Açıklama |
| :--- | :--- | :--- | :--- |
| **ILI9341 TFT** | `CS` / `DC` / `RST` | `15` / `2` / `4` | Donanımsal SPI Kontrol |
| **ILI9341 TFT** | `MOSI` / `SCK` | `23` / `18` | Donanımsal SPI Veri |
| **Sol Ultrasonik** | `TRIG` / `ECHO` | `13` / `34` | Sadece Giriş (Input-only) Echo |
| **Orta Ultrasonik** | `TRIG` / `ECHO` | `14` / `35` | Sadece Giriş (Input-only) Echo |
| **Sağ Ultrasonik** | `TRIG` / `ECHO` | `27` / `39` | Sadece Giriş (Input-only) Echo |
| **WS2812 LED Halka** | `DIN` | `16` | 16-LED Görsel Uyarı Halkası |
| **Vites Seçici** | `OUT` | `36` | `HIGH` = Geri (`R`), `LOW` = İleri (`D`) |
