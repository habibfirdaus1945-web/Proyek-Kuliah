// #include <WiFiUdp.h>
// #include <NTPClient.h>
// #include <TimeLib.h>
#pragma once

// #include <ESP32Servo.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
#include "buat_rtc.h"
#include "api_waktu.h"
#include <Wire.h>

#define pin_btn 27
#define pin_pirSensor 25
// #define pin_servo 18
#define pin_btnRelay 33
#define pin_buzzer 32
#define pin_relay 18

class Tampilan_Oled {
private:
  // WiFiUDP ntpUDP;
  // NTPClient timeClient;
  String strjam, strmenit, strdetik, strday, strmonth, stryear, str_sameTime;
  String Jadwal_sholat[5] = { "Subuh", "Dhuhur", "Ashar", "Maghrib", "Isya" };
  Adafruit_SSD1306 layar;
  // Servo myservo;
  Rtc_Module* RTC;
  Ambil_Api* API;
  int halaman = 1;
  // int prevBtnSelect = 1;
  // int currBtnSelect = 0;
  int prevSelect_Btn = 1;
  unsigned long lastwaktu_select = 0;
  int prevRelay_Btn = 1;
  unsigned long lastwaktu_btnRelay = 0;
  const unsigned long debounce = 200;

  // unsigned long lastwaktu_servo = 0;
  bool relayState = false;
  // int SELECT = 1;

  bool Select_Ditekan() {
    int currSelect_Btn = digitalRead(pin_btn);
    if (currSelect_Btn == 0 && prevSelect_Btn == 1) {
      unsigned long waktusek_select = millis();
      if (waktusek_select - lastwaktu_select >= 200) {4  
        lastwaktu_select = millis();
        prevSelect_Btn = currSelect_Btn;
        return true;
      }
    }
    prevSelect_Btn = currSelect_Btn;
    return false;
  }

  bool btnRelay_ditekan() {
    // int currRelay_btn = digitalRead(pin_btnRelay);
    // if (currRelay_btn == 0 && prevRelay_Btn == 1) {
    //   unsigned long waktusek_btnServo = millis();
    //   if (waktusek_btnServo - lastwaktu_btnServo >= 200) {
    //     lastwaktu_btnServo = millis();
    //     prevRelay_Btn = currRelay_btn;
    //     return true;
    //   }
    // }
    // prevRelay_Btn = currRelay_btn;
    // return false;
    int currRelay_Btn = digitalRead(pin_btnRelay);

    if (currRelay_Btn == 0 && prevRelay_Btn == 1){
      unsigned long waktuSek_relay = millis();
      if (waktuSek_relay - lastwaktu_btnRelay >= 200){
        lastwaktu_btnRelay = millis();
        prevRelay_Btn = currRelay_Btn;
        return true;
      }
    }

    prevRelay_Btn = currRelay_Btn;
    return false;

    // Deteksi falling edge + debounce
      // if (now - lastwaktu_btnRelay >= debounce) {
      //   lastwaktu_btnRelay = now;
      //   prevRelay_Btn = curr;
      //   Serial.println(">>> BTN RELAY DITEKAN (debounce OK)");
      //   return true;
      // }

  }

  void halaman_jam() {
    if (!RTC) return;
    strjam = (RTC->get_jam() < 10 ? "0" : "") + String(RTC->get_jam());
    strmenit = (RTC->get_menit() < 10 ? "0" : "") + String(RTC->get_menit());
    strdetik = (RTC->get_detik() < 10 ? "0" : "") + String(RTC->get_detik());
    strday = (RTC->get_day() < 10 ? "0" : "") + String(RTC->get_day());
    strmonth = (RTC->get_month() < 10 ? "0" : "") + String(RTC->get_month());
    stryear = String(RTC->get_year());

    layar.clearDisplay();
    // Tanggal
    layar.setTextSize(1);
    layar.setCursor(24, 0);
    layar.print(strday + "/" + strmonth + "/" + stryear);

    // Jam besar
    layar.setTextSize(3);
    layar.setCursor(6, 20);
    layar.print(strjam + ":" + strmenit + ":" + strdetik);

    layar.display();
  }

  void menu_kedua() {
    layar.clearDisplay();

    layar.setTextSize(1);
    // layar.setCursor(20, 0);
    // layar.print("== MENU ==");

    // Kotak pilihan
    layar.drawRect(0, 14, 128, 16, SSD1306_WHITE);
    layar.setCursor(3, 18);
    layar.print("> Jadwal Sholat");

    // layar.setCursor(3, 36);
    // layar.print("  Kembali");
    layar.display();
  }

  void menu_jadwal_sholat() {
    layar.clearDisplay();

    layar.setTextSize(1);
    layar.setCursor(16, 0);
    layar.print("Jadwal Sholat");
    layar.drawLine(0, 10, 128, 10, SSD1306_WHITE);

    if (API) {
      layar.setCursor(0, 14);
      layar.print("Subuh  : " + API->subuh);
      layar.setCursor(0, 24);
      layar.print("Dhuhur : " + API->dhuhur);
      layar.setCursor(0, 34);
      layar.print("Ashar  : " + API->ashar);
      layar.setCursor(0, 44);
      layar.print("Maghrib: " + API->maghrib);
      layar.setCursor(0, 54);
      layar.print("Isya   : " + API->isya);
    } else {
      layar.setCursor(10, 30);
      layar.print("Data tidak ada!");
    }
    layar.display();
  }

public:
  unsigned long waktuseb = 0;
  int last_second = 0;
  // int value_btn = digitalRead(pin_btn);
  // Adafruit_SSD1306 layar(128, 64, &Wire, -1);

  // Tampilan_Oled() : timeClient(ntpUDP) {}

  Tampilan_Oled()
    : layar(128, 64, &Wire, -1), RTC(nullptr), API(nullptr) {}
  void setRTC(Rtc_Module* r) {
    RTC = r;
  }
  void setAPI(Ambil_Api* a) {
    API = a;
  }
  // void real_time() {
  //   timeClient.begin();
  // }
  void setup_button() {
    pinMode(pin_btn, INPUT_PULLUP);
    pinMode(pin_btnRelay, INPUT_PULLUP);
    pinMode(pin_pirSensor, INPUT);
    pinMode(pin_buzzer, OUTPUT);
    pinMode(pin_relay, OUTPUT);
    digitalWrite(pin_relay, HIGH);
    // delay(2000);
    // digitalWrite(pin_relay, LOW);
    // myservo.attach(pin_servo);
    // prevBtnSelect = digitalRead(pin_btn);
  }

  // void callBack_BtnSelect(){
  //   if (currBtnSelect == 1 && prevBtnSelect == 0){
  //     SELECT = 0;

  //   } else SELECT = 1;
  //   currBtnSelect = prevBtnSelect;
  //   Serial.println(currBtnSelect);
  // }

  void setup_oled() {
    if (!layar.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
      Serial.println("Gagal menginisialisasi OLED");
      while (1)
        ;
    }
    layar.clearDisplay();
    layar.setTextColor(SSD1306_WHITE);
    layar.setTextSize(1);
    layar.display();
  }

  String get_jam() {
    return strjam;
  }
  String get_menit() {
    return strmenit;
  }
  String get_detik() {
    return strdetik;
  }

  // void update_time() {
  // unsigned long waktusek = millis();
  // if (waktusek - waktuseb >= 100) {
  //   timeClient.update();
  //   // Serial.println(timeClient.getFormattedTime());
  //   // Serial.println(timeClient.getEpochTime());
  //   unsigned long waktu_now = timeClient.getEpochTime() + 25200; // 7x3600
  //   if (waktu_now != last_second){
  //     time_t Time = waktu_now;
  //     int jam = hour(Time);
  //     int menit = minute(Time);
  //     int detik = second(Time);
  //     strjam = jam < 10 ? "0" + String(jam) : String(jam);
  //     strmenit = menit < 10 ? "0" + String(menit) : String(menit);
  //     strdetik = detik < 10 ? "0" + String(detik) : String(detik);

  //     Serial.print(strjam); Serial.print(":"); Serial.print(strmenit); Serial.print(":"); Serial.println(strdetik);
  //   }
  //   waktuseb = millis();
  // }
  // }

  // void debugButtons() {
  //   int value = digitalRead(pin_btnRelay);
  //   if (value == 0){
  //     Serial.println("Ditekan");
  //     // digitalWrite(pin_buzzer, HIGH);
  //     // delay(2000);
  //     // delay(500);
  //   }
  //   else{
  //     Serial.println("OFF....");
  //     // digitalWrite(pin_buzzer, LOW);
  //   }
  //   // Serial.print("Btn Servo: ");
  //   // Serial.println(value);
  // }

  void debugButtons() {
    if (btnRelay_ditekan()) {
      // relayState = !relayState;
      // digitalWrite(pin_relay, relayState);
      // if (relayState){
      //   Serial.println("Relay ON");
      // }
      // else{
      //   Serial.println("Relay OFF");
      // }
      // Serial.println("tombol ditekan...!!!");
      // delay(1000);
      digitalWrite(pin_relay, LOW);
      delay(50);
      digitalWrite(pin_relay, HIGH);
      // digitalWrite(pin_buzzer, HIGH); delay(100); digitalWrite(pin_buzzer, LOW);
    }
    else {
      Serial.println("Tidak ada"); 
    }
    // delay(20);  // kecil saja
  }

  void Show_Page() {
    switch (halaman) {
      case 1:
        halaman_jam();
        break;
      case 2:
        menu_kedua();
        break;
      case 3:
        menu_jadwal_sholat();
        break;
    }

    if (Select_Ditekan()) {
      halaman++;
      if (halaman > 3) halaman = 1;
    }
  }

  void Display_Oled() {
    if (!RTC) return;
    strjam = (RTC->get_jam() < 10 ? "0" : "") + String(RTC->get_jam());
    strmenit = (RTC->get_menit() < 10 ? "0" : "") + String(RTC->get_menit());
    strdetik = (RTC->get_detik() < 10 ? "0" : "") + String(RTC->get_detik());
    strday = String(RTC->get_day());
    strmonth = String(RTC->get_month());
    stryear = String(RTC->get_year());
    layar.clearDisplay();
    layar.setCursor(5, 0);
    layar.setTextSize(1);
    layar.print(strday + "/" + strmonth + "/" + stryear);
    layar.setCursor(16, 15);
    layar.setTextSize(2);
    layar.print(strjam + ":" + strmenit + ":" + strdetik);
    layar.display();
    // else if (value_btn == 1){
    //   tampilan_kedua();
    // }
    // delay(10);
  }

  void DislayRTC_And_API() {
    // str_sameTime = strjam + ":" + strmenit;
    str_sameTime = (RTC->get_jam() < 10 ? "0" : "") + String(RTC->get_jam()) + ":" + (RTC->get_menit() < 10 ? "0" : "") + String(RTC->get_menit());
    int value_pir = digitalRead(pin_pirSensor);
    String* jadwal[] = { &API->subuh, &API->dhuhur, &API->ashar, &API->maghrib, &API->isya };
    // if ( ((str_sameTime == API->subuh())
    //       || (str_sameTime == API->dhuhur())
    //       || (str_sameTime == API->ashar())
    //       || ((str_sameTime == API->maghrib))
    //       || (str_sameTime == API->isya())) && (value_pir == 1)
    //     )
    // {
    // }
    for (int i = 0; i <= 4; i++) {
      if (str_sameTime == *jadwal[i] && (value_pir == HIGH)) {
        layar.clearDisplay();
        layar.setTextSize(1);
        layar.setCursor(20, 10);
        layar.print("Waktunya Sholat!");

        layar.setTextSize(2);
        layar.setCursor(15, 32);
        layar.print(Jadwal_sholat[i]);
        layar.display();
        digitalWrite(pin_relay, LOW);
        delay(50);
        digitalWrite(pin_relay, HIGH);
        Serial.printf("🛎 %s - PIR: %d\n", Jadwal_sholat[i].c_str(), value_pir);
        delay(10);
        return;
      }
    }

    if (value_pir == 0) {
      Serial.println("Nothing Object!!");
    } else {
      Serial.println("Object Detection!!");
    }
    Serial.println(str_sameTime);
    // Serial.println(btnRelay_ditekan());
    // delay(100);
  }

  // void tampilan_kedua(){
  //   halaman = 2;
  //   if (halaman == 2){
  //     layar.clearDisplay();
  //     layar.setCursor(0, 0);
  //     layar.setTextSize(1);
  //     layar.print("Jadwal Sholat");
  //     layar.display();
  //   }
  // }

  // void Move_Servo() {
  // unsigned long waktu_servo = millis();
  // if (waktu_servo - lastwaktu_servo >= 200) {
  // if (btnRelay_ditekan()) {
  //   myservo.write(90);
  //   delay(500);
  //   myservo.write(0);
  // }
  // lastwaktu_servo = millis();
  // }
  // }

  void Test_Buzzer() {
    digitalWrite(pin_buzzer, HIGH);
    delay(1000);
    digitalWrite(pin_buzzer, LOW);
    delay(1000);
  }
};