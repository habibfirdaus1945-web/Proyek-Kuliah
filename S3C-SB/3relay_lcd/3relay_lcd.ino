#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTTYPE DHT22
#define Relay1 2
#define Relay2 3
#define Relay3 4
#define DHTPIN 8

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27,20,4);

// float targetSuhu = 20.0;
// float eror = 0;
// float t;
// float h;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  dht.begin();
  lcd.init();
  lcd.backlight();
  pinMode(Relay1, OUTPUT);
  pinMode(Relay2, OUTPUT);
  pinMode(Relay3, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    return;
  }
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("suhu:");
  lcd.setCursor(6,0);
  lcd.print(t);
  lcd.setCursor(0,1);
  lcd.print("humidity:");
  lcd.print(h);
  delay(1000);
  if (t <= 25){
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Dingin");
    lcd.setCursor(0,1);
    // lcd.setCursor(0,0);
    lcd.print("suhu:");
    lcd.print(t);
    digitalWrite(Relay1, 1); // kipas 
    digitalWrite(Relay2, 0);// lampu
    digitalWrite(Relay3, 0);// lampu
    delay(2000);
    // digitalWrite(Relay1, LOW);
    // digitalWrite(Relay2, LOW);
    // digitalWrite(Relay3, HIGH);
    // delay(7000);
    // if (h > 60){
    //   digitalWrite(Relay1, LOW);
    //   digitalWrite(Relay2, HIGH);
    //   digitalWrite(Relay3, LOW);
    // }
  }
  else if (t >= 35){
    digitalWrite(Relay1, 0); // kipas 
    digitalWrite(Relay2, 1); // lampu
    digitalWrite(Relay3, 1); // lampu
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Panas");
    delay(2000);
  }

  // Kalibrasi();
  Serial.print("Suhu: ");
  Serial.println(t);
}

// void Kalibrasi(){
//   eror = targetSuhu - t;
//   Serial.print("eror: ");
//   Serial.println(eror);
// }