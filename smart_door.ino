#define BLYNK_PRINT Serial 
#define BLYNK_TEMPLATE_ID "TMPL6ecsVcX1x"
#define BLYNK_TEMPLATE_NAME "smart door lock"
#define BLYNK_AUTH_TOKEN "FCwjnExrWx2FsNChP0rkr_D5RiK7cJkk"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "BINANGKIT";
char pass[] = "karangampel2";

#define RELAY_PIN 18

BLYNK_WRITE(V1) {
  int value = param.asInt();
  if (value == 1) {
    // Tombol di aplikasi ON
    digitalWrite(RELAY_PIN, LOW); // Relay ditarik ke GND -> Pintu TERBUKA
    Serial.println("Blynk: Pintu TERBUKA");
  } else {
    // Tombol di aplikasi OFF
    digitalWrite(RELAY_PIN, HIGH); // Koneksi dilepas -> Relay OFF (5V) -> Pintu TERKUNCI
    Serial.println("Blynk: Pintu TERKUNCI");
  }
}

void setup() {
  Serial.begin(115200); 
  delay(100);

  // --- KUNCI UTAMANYA ADA DI BARIS INI ---
  // Kita gunakan mode OUTPUT_OPEN_DRAIN untuk mengakali perbedaan tegangan
  pinMode(RELAY_PIN, OUTPUT_OPEN_DRAIN); 
  
  // Default saat ESP32 baru menyala: Pintu Terkunci
  digitalWrite(RELAY_PIN, HIGH); 
  
  Blynk.begin(auth, ssid, pass);
}

void loop() {
  Blynk.run();
}