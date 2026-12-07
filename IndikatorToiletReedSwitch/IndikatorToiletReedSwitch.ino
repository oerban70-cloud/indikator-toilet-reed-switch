// Indikator Toilet — reed switch + LED besar + ESP32.
//
// Cara kerja: magnet kecil ditempel di daun pintu toilet, reed switch
// ditempel di kusen sejajar magnet. Saat pintu TERTUTUP, magnet mendekat,
// kontak reed switch menyambung, dan LED merah besar "ISI" menyala.
// Saat pintu TERBUKA (atau hanya disandarkan), magnet menjauh, kontak
// reed switch terbuka, dan LED hijau besar "KOSONG" menyala. Jadi orang
// yang antre di luar langsung tahu toilet kosong atau isi tanpa mengetuk
// pintu.
//
// Reed switch yang dipakai adalah tipe NO (normally open): kontak
// terbuka bila tidak ada magnet, tertutup bila ada magnet di dekatnya.
// Satu kaki reed switch ke GPIO14, kaki satunya ke GND. ESP32 memakai
// pull-up internal, jadi TIDAK perlu resistor pull-up eksternal:
//   pintu tertutup (magnet dekat) -> kontak menutup -> pin LOW  -> ISI
//   pintu terbuka  (magnet jauh)  -> kontak membuka -> pin HIGH -> KOSONG
//
// Wiring:
//   Reed switch kaki 1 -> GPIO14 (INPUT_PULLUP), kaki 2 -> GND
//   LED merah anoda    -> GPIO25 via resistor 220 ohm ke GND (HIGH = nyala)
//   LED hijau anoda    -> GPIO26 via resistor 220 ohm ke GND (HIGH = nyala)
//   ESP32 dicatu via USB 5V
//
// Catatan: reed switch bergetar (bouncing) saat kontak membuka/menutup,
// jadi bacaannya disaring debounce 50 ms. LED merah dan hijau tidak
// pernah menyala bersamaan — selalu tepat satu yang menyala.

// ---------------- Konfigurasi pin ----------------
const uint8_t PIN_REED = 14;        // reed switch, INPUT_PULLUP, LOW = pintu tertutup
const uint8_t PIN_LED_MERAH = 25;   // LED merah "ISI", HIGH = menyala
const uint8_t PIN_LED_HIJAU = 26;   // LED hijau "KOSONG", HIGH = menyala

// ---------------- Konfigurasi debounce ----------------
const unsigned long WAKTU_DEBOUNCE_MS = 50;  // saring getar kontak reed switch

// Keadaan pintu (true = pintu tertutup = toilet ISI)
bool toiletTerisi = false;          // status stabil yang ditampilkan LED
bool bacaanTerakhir = HIGH;         // bacaan mentah reed switch sebelumnya
unsigned long waktuPerubahanTerakhir = 0;  // kapan bacaan mentah terakhir berubah

// Baca reed switch dengan debounce (non-blocking, pakai millis).
// Mengembalikan status stabil terbaru: true = pintu tertutup (ISI).
bool bacaReedStabil() {
  bool bacaan = digitalRead(PIN_REED);  // LOW = magnet dekat = pintu tertutup
  if (bacaan != bacaanTerakhir) {
    // Bacaan berubah — mulai hitung ulang waktu stabil.
    waktuPerubahanTerakhir = millis();
    bacaanTerakhir = bacaan;
  }
  if (millis() - waktuPerubahanTerakhir >= WAKTU_DEBOUNCE_MS) {
    // Bacaan sudah stabil selama waktu debounce: pintu tertutup bila LOW.
    return bacaan == LOW;
  }
  return toiletTerisi;  // belum stabil — pertahankan status lama
}

// Nyalakan tepat satu LED sesuai status: merah bila ISI, hijau bila KOSONG.
void tampilkanStatus(bool terisi) {
  digitalWrite(PIN_LED_MERAH, terisi ? HIGH : LOW);
  digitalWrite(PIN_LED_HIJAU, terisi ? LOW : HIGH);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_REED, INPUT_PULLUP);
  pinMode(PIN_LED_MERAH, OUTPUT);
  pinMode(PIN_LED_HIJAU, OUTPUT);

  // Status awal: baca sekali tanpa debounce supaya LED langsung menyala
  // benar begitu alat dinyalakan, bukan menunggu perubahan pertama.
  toiletTerisi = (digitalRead(PIN_REED) == LOW);
  bacaanTerakhir = digitalRead(PIN_REED);
  waktuPerubahanTerakhir = millis();
  tampilkanStatus(toiletTerisi);

  Serial.print("Indikator toilet siap. Status awal: ");
  Serial.println(toiletTerisi ? "ISI" : "KOSONG");
}

void loop() {
  bool statusBaru = bacaReedStabil();
  if (statusBaru != toiletTerisi) {
    toiletTerisi = statusBaru;
    tampilkanStatus(toiletTerisi);
    Serial.print("Pintu ");
    Serial.print(toiletTerisi ? "tertutup" : "terbuka");
    Serial.print(" -> toilet ");
    Serial.println(toiletTerisi ? "ISI (LED merah)" : "KOSONG (LED hijau)");
  }
}
