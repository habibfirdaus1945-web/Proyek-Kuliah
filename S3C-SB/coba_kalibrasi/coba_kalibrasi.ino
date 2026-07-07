#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTTYPE DHT22
#define Relay1 2
#define Relay2 3
#define Relay3 4
#define DHTPIN 8

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 20, 4);

// =======================
// SETTING
// =======================
float targetSuhu = 20.0;

// Nilai kalibrasi sensor
// contoh:
// jika sensor kurang 1.5 derajat
// maka tambah +1.5
float offsetKalibrasi = 1.5;

float eror = 0;
float t;
float h;

void setup() {

  Serial.begin(9600);

  dht.begin();

  lcd.init();
  lcd.backlight();

  pinMode(Relay1, OUTPUT);
  pinMode(Relay2, OUTPUT);
  pinMode(Relay3, OUTPUT);

  // Relay OFF awal
  // aktif LOW
  digitalWrite(Relay1, HIGH);
  digitalWrite(Relay2, HIGH);
  digitalWrite(Relay3, HIGH);
}

void loop() {

  // =======================
  // BACA SENSOR
  // =======================
  h = dht.readHumidity();

  // suhu + kalibrasi
  t = dht.readTemperature() + offsetKalibrasi;

  if (isnan(h) || isnan(t)) {

    Serial.println("Failed to read from DHT sensor!");

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!");

    delay(2000);
    return;
  }

  // =======================
  // HITUNG ERROR
  // =======================
  eror = targetSuhu - t;

  // =======================
  // TAMPIL LCD
  // =======================
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Suhu : ");
  lcd.print(t);
  lcd.print((char)223);
  lcd.print("C");

  lcd.setCursor(0, 1);
  lcd.print("Hum   : ");
  lcd.print(h);
  lcd.print("%");

  lcd.setCursor(0, 2);
  lcd.print("Error : ");
  lcd.print(eror);

  // =======================
  // KONTROL RELAY
  // =======================

  // suhu dingin
  if (t <= 28) {

    lcd.setCursor(0, 3);
    lcd.print("Adem woi!");

    digitalWrite(Relay1, HIGH);
    digitalWrite(Relay2, HIGH);
    digitalWrite(Relay3, HIGH);
  }

  // suhu panas
  else if (t >= 30) {

    lcd.setCursor(0, 3);
    lcd.print("Puanass cak");

    digitalWrite(Relay1, LOW);
    digitalWrite(Relay2, LOW);
    digitalWrite(Relay3, LOW);
  }

  // =======================
  // SERIAL MONITOR
  // =======================
  Serial.println("===== DATA SUHU =====");

  Serial.print("Target Suhu : ");
  Serial.println(targetSuhu);

  Serial.print("Suhu Sensor : ");
  Serial.println(t);

  Serial.print("Humidity    : ");
  Serial.println(h);

  Serial.print("Error       : ");
  Serial.println(eror);

  Serial.println("=====================");

  delay(2000);
}