# SimRacing Button Box – Maliyet tahmini (v0.2, 2026-12-25)

Fiyatlar DigiKey liste fiyatıdır (USD, KDV/gümrük/kargo hariç), 1 adet kart için. "Tahmini" yazanlar tipik DigiKey fiyatıdır, tek tek doğrulanmadı. Son sütun Serhat'ın gerçek alış fiyatlarıdır: buton 0.20 $, LED 0.0925 $ (2026-12-25), diğer Würth parçalarında ~%40 indirim varsayıldı.

| # | Parça | Adet | Birim $ | Toplam $ | Serhat'ın fiyatıyla $ | Kaynak |
|---|---|---|---|---|---|---|
| 1 | PCB (JLCPCB vb.) | 1 | – | 4.00 | 4.00 | Serhat: 3–5 $ |
| 2 | ATmega32U4-AU (TQFP-44) | 1 | 5.29 | 5.29 | 5.29 | DigiKey 1914602 |
| 3 | Würth WS-TATV 430466073726 tact switch | 20 | 0.438 (25 adet fiyatı) | 8.76 | 4.00 (20 × 0.20) | DigiKey (stok 19 adet!) / Serhat |
| 4 | Würth WL-ICLED 1312020030000 | 100 | ≈0.49 (€0.4227) | 49.50 | 9.25 (100 × 0.0925) | DigiKey 100'lük / Serhat |
| 5 | Encoder Bourns PEC11R-4220F-S0024 | 2 | 2.69 | 5.38 | 5.38 | DigiKey 4499660 (PEC11H biraz daha pahalı) |
| 6 | Knitter-Switch TSSJ-5 (5 yönlü D-pad) | 1 | ≈2.40 (€2.08) | 2.40 | 2.40 | DigiKey 15296435 |
| 7 | 1N4148W diyot (SOD-123) | 30 | ≈0.08 | 2.40 | 2.40 | Tahmini |
| 8 | 100 nF 0603 kondansatör (LED + MCU) | 100 | ≈0.02 | 2.00 | 1.20* | Tahmini |
| 9 | Diğer kondansatörler (10 µF, 100 µF, 1 µF, 22 pF, 10 nF) | ~12 | – | 1.50 | 0.90* | Tahmini |
| 10 | Dirençler (5.1k, 22Ω, 10k, 330Ω, 1k) | ~15 | – | 0.50 | 0.30* | Tahmini |
| 11 | USB-C 16 pin dişi konnektör | 1 | ≈0.80 | 0.80 | 0.48* | Tahmini |
| 12 | USBLC6-2SC6 ESD | 1 | ≈0.50 | 0.50 | 0.50 | Tahmini |
| 13 | 16 MHz kristal 3225 | 1 | ≈0.60 | 0.60 | 0.60 | Tahmini |
| 14 | PTC sigorta 750 mA | 1 | ≈0.35 | 0.35 | 0.35 | Tahmini |
| 15 | Reset butonu (SMD) + ferrit | 1+1 | – | 0.40 | 0.25* | Tahmini |
| | **Toplam** | | | **≈ 84.4 $** | **≈ 37.3 $** | |

\* Würth muadili seçilirse indirimli fiyat.

## Notlar

- Serhat'ın fiyatlarıyla LED'ler artık küçük bir kalem. 100 adet hesaplandı (16 yedek); tam 84 adet alınırsa toplam ≈ 35.8 $.
- **En büyük kalemler** şimdi 32U4 (5.29 $), encoder'lar (5.38 $) ve PCB (4 $).
- **Buton stoğu:** DigiKey'de 430466073726 şu an 19 adet görünüyor, 20 gerekiyor. Würth'ten doğrudan alıyorsan sorun yok, değilse B3F-4055 yedek seçenek.
- **D-pad:** RKJXT1F42001 (Mouser 8.05 $) yerine Knitter-Switch TSSJ-5 seçildi. Döndürme yok; kasadaki funky deliği için yeni 3D baskı kapak gerekiyor.
- **Dahil olmayanlar:** kargo/gümrük, PCB montajı (84 adet 2020 LED'i elle lehimlemek zor; JLCPCB montajı + parça gönderimi ayrıca hesaplanmalı), kasa filamenti, encoder/funky düğmeleri, USB kablosu.
- FZ2812-0807 alternatifi: 1 adet 0.66 $, 2000 adet 0.239 $; 100 adet fiyatı listede net değil, Würth indirimiyle 1312020030000 muhtemelen daha ucuz.
