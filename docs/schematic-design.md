# SimRacing Button Box – Şema Tasarımı (taslak v0.1)

Bu doküman Altium'da çizilecek şemanın bağlantı tarifidir. Çizim dosyaları Serhat tarafından hazırlanır.

## 1. Genel bakış

| Blok | Parça | Adet |
|---|---|---|
| MCU | ATmega32U4-AU (TQFP-44), 5 V / 16 MHz, Caterina (Pro Micro) bootloader | 1 |
| Buton | Würth WS-TATV 430466073726 (12x12 THT, 7.3 mm) – B3F-4055 muadili | 20 |
| Encoder | Bourns PEC11H veya EC11 (basmalı, 5 pinli) – **karar bekleniyor** | 2 |
| Yön tuşu (D-pad) | Knitter-Switch TSSJ-5 (4 yön + orta basma, SMD, döndürme yok) | 1 |
| RGB LED | Würth WL-ICLED 1312020030000 (2020, tek data hattı, 5 V) | 84 |
| USB | USB-C 16 pin (yalnız USB 2.0) | 1 |

Kasa: MakerWorld 493051 VI-CWBB. 84 LED = buton başına 4 adet (80) + 4 ekstra.

## 2. Güç

```
USB-C VBUS ── F1 (PTC, 750 mA hold) ── +5V ──┬── MCU (VCC, AVCC, UVCC)
                                             ├── LED zinciri (+5V_LED)
                                             └── C_bulk 100 µF + 10 µF
USB-C GND  ── GND
```

- **LED akımı:** 1312020030000 kanal başına en fazla ~6.5 mA → LED başına ~19.5 mA, 84 LED tam beyazda **~1.64 A**. USB 2.0 portu 500 mA garanti eder. Firmware'de toplam parlaklık sınırı konulacak (hedef < 400 mA LED akımı). Sigorta bu sınırın üstündeki hataları korur.
- **LED dekuplaj:** Her LED'in VDD–VSS arasına 100 nF (0402/0603), LED'e mümkün olduğunca yakın. Zincirin başına ve ortasına birer 10 µF.
- İsteğe bağlı: +5V_LED hattını MCU beslemesinden ayırmak için ferrit boncuk (FB1, 600 Ω @100 MHz). LED'ler aniden yandığında MCU'nun resetlenmesini önler.

## 3. USB-C ve ESD

| USB-C pin | Bağlantı |
|---|---|
| A4/A9/B4/B9 (VBUS) | F1 girişi |
| A1/A12/B1/B12 (GND), shell | GND (shell'i 1 MΩ ‖ 4.7 nF ile GND'ye bağlamak isteğe bağlı) |
| A5 (CC1) | 5.1 kΩ → GND |
| B5 (CC2) | 5.1 kΩ → GND (ayrı direnç, ortak kullanma) |
| A6/B6 (D+) | birleştir → U2 ESD → 22 Ω → MCU D+ (pin 4) |
| A7/B7 (D−) | birleştir → U2 ESD → 22 Ω → MCU D− (pin 3) |
| SBU1/SBU2 | boşta |

- U2: USBLC6-2SC6 (veya muadil 2 hatlı USB ESD). VBUS pini F1 sonrası +5V'ye.
- D+/D− 90 Ω diferansiyel, kısa ve eşit uzunlukta çizilmeli.

## 4. ATmega32U4 çekirdeği

| MCU pini | Bağlantı |
|---|---|
| 2 UVCC, 14/34 VCC, 24/44 AVCC | +5V, her pine 100 nF; ayrıca 1 adet 10 µF |
| 7 VBUS | +5V (USB algılama için gerekli) |
| 5 UGND, 15/23/35/43 GND | GND |
| 6 UCAP | 1 µF → GND |
| 3 D−, 4 D+ | 22 Ω seri dirençler üzerinden USB |
| 16 XTAL2, 17 XTAL1 | 16 MHz kristal (3225), her uçta 22 pF → GND |
| 13 RESET | 10 kΩ → +5V, RESET butonu → GND, ISP pin 5. (İsteğe bağlı: 1N4148 +5V'ye ters) |
| 33 PE2/HWB | 10 kΩ → GND |
| 42 AREF | 100 nF → GND (kullanılmıyor) |

**ISP konnektörü (2x3, 2.54 mm veya pogo pad):** 1 MISO(PB3) · 2 +5V · 3 SCK(PB1) · 4 MOSI(PB2) · 5 RESET · 6 GND. Bootloader ilk kez buradan yüklenecek.

**Butonlar:** RESET (SMD tact). Caterina bootloader'a girmek için RESET'e çift basmak yeterli, ayrı BOOT butonu gerekmez.

**Durum LED'leri (isteğe bağlı):** PB0 (RXLED) ve PD5 (TXLED) → 1 kΩ → LED → +5V (aktif düşük, Pro Micro ile aynı).

## 5. Pin ataması

| Fonksiyon | Port | Pro Micro adı | MCU pini |
|---|---|---|---|
| ROW0 | PF0 | A5 | 41 |
| ROW1 | PF1 | A4 | 40 |
| ROW2 | PF4 | A3 | 39 |
| ROW3 | PF5 | A2 | 38 |
| ROW4 | PF6 | A1 | 37 |
| ROW5 | PF7 | A0 | 36 |
| COL0 | PB4 | D8 | 28 |
| COL1 | PB5 | D9 | 29 |
| COL2 | PB6 | D10 | 30 |
| COL3 | PD7 | D6 | 27 |
| COL4 | PC6 | D5 | 31 |
| ENC1_A / ENC1_B | PD1 / PD0 | D2 / D3 | 19 / 18 |
| ENC2_A / ENC2_B | PD3 / PD2 | D1 / D0 | 21 / 20 |
| LED_DIN | PC7 | D13 | 32 |
| Boş (yedek) | PE6, PD4, PB7, PD6, PB1-PB3 (ISP ile ortak) | D7, D4, D11, D12, D15/D16/D14 | 1, 25, 12, 26, 9-11 |

Notlar:
- Encoder pinleri harici kesme (INT0-3, INT6) destekleyen pinlere verildi, hızlı çevirmede adım kaçırmaz.
- Encoder A/B ortak ucu (C) GND'ye. A ve B'ye MCU dahili pull-up yeterli; gürültüye karşı her uçta 10 kΩ pull-up + 10 nF → GND RC filtre önerilir.
- LED_DIN: MCU → 330 Ω seri direnç → LED1 DIN.

## 6. Buton matrisi (6 satır x 5 sütun = 30 konum, 27 kullanılıyor)

Bağlantı yönü (COL2ROW): **COLx ── switch ── diyot anot → katot ── ROWy**. Sütunlar pull-up'lı giriş, taranan satır LOW sürülür. Her switch'e bir diyot: 1N4148W (SOD-123), toplam 27 adet.

| | COL0 | COL1 | COL2 | COL3 | COL4 |
|---|---|---|---|---|---|
| ROW0 | SW1 | SW2 | SW3 | SW4 | SW5 |
| ROW1 | SW6 | SW7 | SW8 | SW9 | SW10 |
| ROW2 | SW11 | SW12 | SW13 | SW14 | SW15 |
| ROW3 | SW16 | SW17 | SW18 | SW19 | SW20 |
| ROW4 | ENC1_SW | ENC2_SW | yedek | yedek | yedek |
| ROW5 | DPAD_UP | DPAD_DOWN | DPAD_LEFT | DPAD_RIGHT | DPAD_CENTER |

SW1–SW20 kasadaki fiziksel dizilimle aynı (üst sol SW1, sağa doğru). **TSSJ-5 bağlantısı:** 5 kontağın ortak ucu (COM) doğrudan ROW5'e gider. Her yön kontağı kendi diyotu üzerinden sütuna bağlanır: **COLx → diyot anot → katot → TSSJ-5 yön pini**, COM → ROW5. Akım yönü diğer butonlarla aynı kalır, sadece diyot switch'in sütun tarafına geçer. TSSJ-5'in ortak ucu yoksa (5 ayrı switch ise) her switch'in bir ucunu birleştirip COM olarak kullan. Pin numaraları datasheet'ten doğrulanacak.

Firmware'de ROW5 USB gamepad'in **D-pad'i (hat switch)** olarak gönderilir, DPAD_CENTER ayrı bir buton olur.

Toplam diyot: 20 + 2 + 5 = 27.

## 7. LED zinciri

- 84 LED tek hatta seri: LEDn DOUT → LEDn+1 DIN.
- Buton başına 4 LED, butonun köşelerinde. Sıra: sol üst → sağ üst → sağ alt → sol alt (saat yönü).
- Butonlar arası sıra satır satır, yılan (serpentine) değil düz: satır 0 soldan sağa, sonra satır 1 soldan sağa... Firmware'de eşleme tablosu olduğu için sıra serbest, yerleşimde en kısa yol hangisiyse o seçilebilir. Seçilen sıra bu dokümana yazılmalı.
- LED81–84: 4 ekstra LED. Konumu (encoder'lar/D-pad çevresi?) **karar bekleniyor**.
- Son LED'in DOUT ucu bir test pad'ine çıkarılabilir.
- 1312020030000 pinleri (datasheet uygulama devresine göre, çizimde tekrar kontrol et): 1 VSS, 2 DOUT, 3 VDD, 4 DIN.
- Zamanlama: bit süresi 1.2 µs, T0H 0.3 µs, T1H 0.9 µs → WS2812 (800 kHz) kütüphaneleriyle çalışması beklenir; prototipte doğrulanacak.

## 8. Açık konular

1. Encoder seçimi: PEC11H mi EC11 mi? (Şema ikisinde de aynı: A, B, C + 2 switch pini.)
2. TSSJ-5 pin numaraları ve ortak uç yapısı datasheet'ten doğrulanacak. Kasadaki funky deliği için yeni bir 3D baskı kapak gerekiyor (switch daha alçak ve döndürme yok).
3. Ekstra 4 LED'in konumu.
4. Kasanın PCB ölçüleri ve montaj delikleri (MakerWorld STEP/3MF dosyasından alınacak).
5. USB-C mi, kasanın arka konnektörüne kablo ile mi bağlanacak? (Orijinal tasarımda "rear connector" var.)
