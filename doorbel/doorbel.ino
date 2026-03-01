#include <Arduino.h>
#include <LittleFS.h> // Library untuk membaca memori internal ESP32
#include "AudioGeneratorMP3.h"
#include "AudioOutputI2S.h"
#include "AudioFileSourceLittleFS.h"

// Deklarasi objek yang dibutuhkan oleh library ESP8266Audio
AudioGeneratorMP3 *mp3;
AudioFileSourceLittleFS *file;
AudioOutputI2S *out;

void setup() {
  Serial.begin(115200);

  // 1. Memulai sistem memori internal (LittleFS)
  if (!LittleFS.begin()) {
    Serial.println("Gagal memuat LittleFS! Pastikan file sudah di-upload.");
    return;
  }
  Serial.println("LittleFS berhasil dimuat.");

  pinMode(4, INPUT_PULLUP); // Misal tombol dicolok ke GPIO 4 dan GND

  // 2. Membuat objek output audio untuk I2S
  out = new AudioOutputI2S();

  // TODO 1: Atur pin I2S yang terhubung ke MAX98357A!
  // Ingat kembali diskusi kita: BCLK ke GPIO 27, LRC ke GPIO 26, DIN ke GPIO 25.
  // Format kodenya: out->SetPinout(BCLK_PIN, LRC_PIN, DIN_PIN);
  out->SetPinout( 27, 26, 25 );

  // 3. Membuka file MP3 yang ada di memori internal ESP32
  // Pastikan nama file di sini sama persis dengan yang Anda upload!
  file = new AudioFileSourceLittleFS("/benkirb-electronic-doorbell.mp3");

  // 4. Membuat objek generator MP3
  mp3 = new AudioGeneratorMP3();

  // TODO 2: Perintahkan mp3 untuk mulai memutar file ke output I2S!
  // Petunjuk kodenya: mp3->begin(sumber_file, output_suara);
  mp3->begin( file , out);
  
  Serial.println("Mulai memutar audio...");
}

void loop() {
  // TODO 3: Buat logika agar lagu terus berputar sampai selesai!
  // Petunjuk:
  // - Cek apakah mp3 sedang berjalan menggunakan: mp3->isRunning()
  // - Jika berjalan, panggil fungsi: mp3->loop()
  // - Jika mp3->loop() bernilai salah (false) yang artinya lagu habis, hentikan lagu dengan: mp3->stop()
  
  /* Tulis logika IF Anda di bawah ini: */
  
  
  int statusTombol = digitalRead(4);

  // --- BLOK 1: PEMICU (Trigger) ---
  // Jika tombol ditekan DAN lagu sedang TIDAK berputar
  if (statusTombol == HIGH && !mp3->isRunning()) {
    
    Serial.println("Tombol ditekan! Memulai lagu...");
    
    // PENTING: Kita harus memuat ulang file agar lagunya kembali ke detik 0 (awal)
    file = new AudioFileSourceLittleFS("/tifa.mp3");
    
    // Mulai putar lagu!
    mp3->begin(file, out);
  }



  // Mengecek apakah mp3 sedang dalam status berjalan
if (mp3->isRunning()) {
    // Memompa data audio terus-menerus
  if (!mp3->loop()) {
      // Jika mp3->loop() bernilai false (artinya lagu sudah habis/selesai)
    mp3->stop(); // Hentikan pemutar
    Serial.println("Lagu selesai diputar!");
  }
  
}
  
  
}