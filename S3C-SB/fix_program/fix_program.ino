#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTTYPE DHT22
#define Relay1 2   // Kipas
#define Relay2 3   // Lampu 1
#define Relay3 4   // Lampu 2
#define DHTPIN 8

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 20, 4);

void setup() {
  Serial.begin(9600);

  dht.begin();

  lcd.init();
  lcd.backlight();

  pinMode(Relay1, OUTPUT);
  pinMode(Relay2, OUTPUT);
  pinMode(Relay3, OUTPUT);

  // Semua mati saat startup (relay NC aktif-LOW)
  digitalWrite(Relay1, HIGH);
  digitalWrite(Relay2, HIGH);
  digitalWrite(Relay3, HIGH);
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Gagal membaca DHT22!");
    return;
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Suhu : ");
  lcd.print(t);
  lcd.print(" C");

  lcd.setCursor(0, 1);
  lcd.print("Hum  : ");
  lcd.print(h);
  lcd.print(" %");

  if (t > 32.0) {
    // PANAS -> Lampu ON, Kipas OFF
    digitalWrite(Relay1, LOW); // Kipas mati
    digitalWrite(Relay2, HIGH);  // Lampu 1 nyala
    digitalWrite(Relay3, HIGH);  // Lampu 2 nyala

    lcd.setCursor(0, 2);
    lcd.print("Status: PANAS");
  }
  else {
    // DINGIN/NORMAL -> Kipas ON, Lampu OFF
    digitalWrite(Relay1, HIGH);   // Kipas nyala
    digitalWrite(Relay2, LOW);  // Lampu 1 mati
    digitalWrite(Relay3, LOW);  // Lampu 2 mati
    delay(10000);
    lcd.setCursor(0, 2);
    lcd.print("Status: DINGIN");
  }

  Serial.print("Suhu: ");
  Serial.print(t);
  Serial.print(" C | Humidity: ");
  Serial.print(h);
  Serial.println(" %");

  delay(2000);
}