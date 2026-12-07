# Indikator Toilet — Reed Switch + LED Besar — ESP32

Pintu toilet tertutup, isinya ada atau tidak? Alat kecil ini menjawabnya
dari luar: magnet kecil ditempel di daun pintu, reed switch ditempel di
kusen sejajar magnet. Saat pintu TERTUTUP, magnet mendekat, kontak reed
switch menyambung, dan LED merah besar bertuliskan ISI menyala. Saat
pintu TERBUKA, magnet menjauh, kontak reed switch terbuka, dan LED hijau
besar bertuliskan KOSONG menyala. Orang yang antre di ujung lorong pun
langsung tahu toilet kosong atau isi — tanpa mengetuk pintu.

Video penjelasan (60 detik):
https://www.youtube.com/shorts/eOp9OP5-REA

## Komponen

| Bagian | Keterangan |
|---|---|
| ESP32 DevKit | Otak alat |
| Reed switch NO | Kontak menutup saat magnet dekat, di kusen pintu |
| Magnet neodymium kecil | Di daun pintu, sejajar reed switch |
| LED merah besar + resistor 220 Ω | Tanda ISI, menyala saat pintu tertutup |
| LED hijau besar + resistor 220 Ω | Tanda KOSONG, menyala saat pintu terbuka |

## Wiring

| Dari | Ke |
|---|---|
| Reed switch kaki 1 | ESP32 GPIO14 (INPUT_PULLUP) |
| Reed switch kaki 2 | GND |
| LED merah anoda | ESP32 GPIO25 via resistor 220 Ω |
| LED hijau anoda | ESP32 GPIO26 via resistor 220 Ω |
| LED merah + hijau katoda | GND (digabung) |
| ESP32 GND | GND (digabung) |
| ESP32 | Dicatu via USB 5V |

Skema lengkap: [schematic.png](schematic.png)

Catatan: reed switch memakai pull-up internal ESP32, jadi tidak perlu
resistor pull-up eksternal. Tidak ada komponen yang butuh 3V3 — skema
hanya punya rel GND.

## Cara kerja

1. Magnet ditempel di daun pintu, reed switch di kusen, sejajar saat
   pintu tertutup (jarak magnet ke reed switch sekitar 1 cm saat pintu
   tertutup rapat).
2. Pintu tertutup: magnet mendekat, kontak reed switch (tipe NO)
   menyambung, pin GPIO14 terbaca LOW.
3. Pintu terbuka: magnet menjauh, kontak membuka, pin GPIO14 terbaca
   HIGH karena pull-up internal.
4. ESP32 membaca pin tiap loop dan menyaring getar kontak (debounce
   50 ms) supaya status tidak berkedip saat pintu baru saja digerakkan.
5. Status stabil ditampilkan: pintu tertutup = LED merah ISI menyala,
   pintu terbuka = LED hijau KOSONG menyala. Kedua LED tidak pernah
   menyala bersamaan — selalu tepat satu yang menyala.
6. Setiap perubahan status juga dicetak ke Serial (115200) untuk debug.

## Konfigurasi (di awal sketch)

- `PIN_REED` (14) — reed switch, INPUT_PULLUP, LOW = pintu tertutup.
- `PIN_LED_MERAH` (25) — LED merah ISI, HIGH = menyala.
- `PIN_LED_HIJAU` (26) — LED hijau KOSONG, HIGH = menyala.
- `WAKTU_DEBOUNCE_MS` (50) — saring getar kontak reed switch.

## Library yang dibutuhkan

Tidak ada library eksternal — sketch hanya memakai Arduino core ESP32.

## Compile

```sh
arduino-cli compile --fqbn esp32:esp32:esp32 IndikatorToiletReedSwitch
```

Terverifikasi 7 Des 2026: sketch 291.769 byte (22% flash),
RAM 23.216 byte (7%), ESP32 core 4.0.0.

## Lisensi

MIT — lihat [LICENSE](LICENSE).
