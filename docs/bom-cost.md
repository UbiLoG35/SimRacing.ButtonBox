# SimRacing Button Box – Maliyet tahmini (v0.1, 2026-12-18)

Fiyatlar DigiKey liste fiyatıdır (USD, KDV/gümrük/kargo hariç), 1 adet kart için. "Tahmini" yazanlar tipik DigiKey fiyatıdır, tek tek doğrulanmadı. Würth parçalarında Serhat'ın ~%40 indirimi ayrı sütunda.

| # | Parça | Adet | Birim $ | Toplam $ | Würth −%40 ile $ | Kaynak |
|---|---|---|---|---|---|---|
| 1 | PCB (JLCPCB vb.) | 1 | – | 4.00 | 4.00 | Serhat: 3–5 $ |
| 2 | ATmega32U4-AU (TQFP-44) | 1 | 5.29 | 5.29 | 5.29 | DigiKey 1914602 |
| 3 | Würth WS-TATV 430466073726 tact switch | 20 | 0.438 (25 adet fiyatı) | 8.76 | 5.26 | DigiKey (stok 19 adet!) |
| 4 | Würth WL-ICLED 1312020030000 | 100 | ≈0.49 (€0.4227) | 49.50 | 29.70 | DigiKey, 100'lük fiyat |
| 5 | Encoder Bourns PEC11R-4220F-S0024 | 2 | 2.69 | 5.38 | 5.38 | DigiKey 4499660 (PEC11H biraz daha pahalı) |
| 6 | Alps RKJXT1F42001 funky switch | 1 | 8.05 | 8.05 | 8.05 | Mouser 688-RKJXT1F42001 (DigiKey ≈10.70) |
| 7 | 1N4148W diyot (SOD-123) | 30 | ≈0.08 | 2.40 | 2.40 | Tahmini |
| 8 | 100 nF 0603 kondansatör (LED + MCU) | 100 | ≈0.02 | 2.00 | 1.20* | Tahmini |
| 9 | Diğer kondansatörler (10 µF, 100 µF, 1 µF, 22 pF, 10 nF) | ~12 | – | 1.50 | 0.90* | Tahmini |
| 10 | Dirençler (5.1k, 22Ω, 10k, 330Ω, 1k) | ~15 | – | 0.50 | 0.30* | Tahmini |
| 11 | USB-C 16 pin dişi konnektör | 1 | ≈0.80 | 0.80 | 0.48* | Tahmini |
| 12 | USBLC6-2SC6 ESD | 1 | ≈0.50 | 0.50 | 0.50 | Tahmini |
| 13 | 16 MHz kristal 3225 | 1 | ≈0.60 | 0.60 | 0.60 | Tahmini |
| 14 | PTC sigorta 750 mA | 1 | ≈0.35 | 0.35 | 0.35 | Tahmini |
| 15 | Reset butonu (SMD) + ferrit | 1+1 | – | 0.40 | 0.25* | Tahmini |
| | **Toplam** | | | **≈ 90.0 $** | **≈ 64.7 $** | |

\* Würth muadili seçilirse indirimli fiyat.

## Notlar

- **En büyük kalem LED'ler** (toplamın yarısı). 84 adet yerine 100 adet almak birim fiyatı düşürdüğü için daha ucuz, ayrıca 16 yedek LED kalıyor.
- **Buton stoğu:** DigiKey'de 430466073726 şu an 19 adet görünüyor, 20 gerekiyor. Würth'ten doğrudan alıyorsan sorun yok, değilse B3F-4055 yedek seçenek.
- **Funky switch** Mouser'da 8.05 $ (DigiKey ~10.7 $). Aynı işlevi (4 yön + basma + döndürme) veren ucuz bir marka muadili yok; Çin klonları ~2-3 $ ama kalite belirsiz. Daha ucuz seçenekler: Alps SKRHABE010 (5 yön, döndürme yok) veya funky yerine 3. bir EC11 encoder (kasa düğmesi değişir).
- **Dahil olmayanlar:** kargo/gümrük, PCB montajı (84 adet 2020 LED'i elle lehimlemek zor; JLCPCB montajı + parça gönderimi ayrıca hesaplanmalı), kasa filamenti, encoder/funky düğmeleri, USB kablosu.
- FZ2812-0807 alternatifi: 1 adet 0.66 $, 2000 adet 0.239 $; 100 adet fiyatı listede net değil, Würth indirimiyle 1312020030000 muhtemelen daha ucuz.
