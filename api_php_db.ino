#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <DHT.h>

// =================================================================
// --- GANTI BAGIAN INI SESUAI PENGATURAN ANDA ---
const char* ssid = "Asd";
const char* password = "11111111";

// Ganti 192.168.X.X dengan IP Address KOMPUTER Anda
const char* serverIP = "10.110.209.232"; 
// =================================================================

// Path ke file PHP di server Anda
String getStatusPath = "/IOT/json/get_status.php";
String saveDataPath = "/IOT/json/simpan_data.php";

// Definisi Pin Sesuai Rangkaian Anda
const int led_satu = 13;
const int led_dua = 12;
#define DHTTYPE DHT11
#define DHTPIN 4

// Inisialisasi objek DHT
DHT dht(DHTPIN, DHTTYPE);

// Timer untuk non-blocking delay
unsigned long previousMillis_GetStatus = 0;
unsigned long previousMillis_SaveData = 0;
const long interval_GetStatus = 3000;  // Cek status lampu setiap 3 detik
const long interval_SaveData = 15000; // Simpan data suhu setiap 15 detik

// --- FUNGSI SETUP ---
void setup() {
  Serial.begin(115200);
  pinMode(led_satu, OUTPUT);
  pinMode(led_dua, OUTPUT);
  dht.begin();

  // Koneksi ke WiFi
  WiFi.begin(ssid, password);
  Serial.print("Menghubungkan ke WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nTerhubung!");
  Serial.print("Alamat IP ESP32: ");
  Serial.println(WiFi.localIP());
}

// --- FUNGSI LOOP UTAMA ---
void loop() {
  unsigned long currentMillis = millis();

  // Jalankan fungsi untuk cek status lampu sesuai interval
  if (currentMillis - previousMillis_GetStatus >= interval_GetStatus) {
    previousMillis_GetStatus = currentMillis;
    Serial.println("\nMemeriksa status lampu...");
    getLedStatus(led_satu);
    getLedStatus(led_dua);
  }

  // Jalankan fungsi untuk simpan data sensor sesuai interval
  if (currentMillis - previousMillis_SaveData >= interval_SaveData) {
    previousMillis_SaveData = currentMillis;
    Serial.println("\nMembaca & mengirim data sensor...");
    saveSensorData();
  }
}

// --- FUNGSI UNTUK MENDAPATKAN STATUS & KONTROL LED ---
void getLedStatus(int pin) {
  HTTPClient http;
  String serverUrl = "http://" + String(serverIP) + getStatusPath + "?id=" + String(pin);
  
  http.begin(serverUrl.c_str());
  int httpResponseCode = http.GET();

  if (httpResponseCode == 200) {
    String payload = http.getString();
    Serial.println("Pin " + String(pin) + " menerima JSON: " + payload);

    DynamicJsonDocument doc(128);
    DeserializationError error = deserializeJson(doc, payload);
    if (error) {
      Serial.println("Gagal parsing JSON!");
      return;
    }
    int status = doc["statusSensor"];
    digitalWrite(pin, status == 1 ? HIGH : LOW);
  } else {
    Serial.println("Error saat GET status: " + String(httpResponseCode));
  }
  http.end();
}

// --- FUNGSI UNTUK MENYIMPAN DATA SENSOR ---
void saveSensorData() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Gagal membaca dari sensor DHT!");
    return;
  }
  
  Serial.printf("Suhu: %.2f C, Kelembapan: %.2f %%\n", t, h);

  HTTPClient http;
  String serverUrl = "http://" + String(serverIP) + saveDataPath + "?id=4&nilai=" + String(t); // Mengirim suhu (nilaiData)
  
  http.begin(serverUrl.c_str());
  int httpResponseCode = http.GET();

  if (httpResponseCode == 200) {
    String payload = http.getString();
    Serial.println("Respons server: " + payload);
  } else {
    Serial.println("Error saat SAVE data: " + String(httpResponseCode));
  }
  http.end();
}