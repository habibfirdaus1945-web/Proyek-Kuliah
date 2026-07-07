#pragma once
#include "RTClib.h"
#include <time.h>
class Rtc_Module{
  // private:
  //   int jam, menit, detik;

  public:
    RTC_DS1307 rtc;
    // DateTime sekarang = rtc.now();

    int get_jam(){
      // jam = sekarang.hour();
      return rtc.now().hour(); 
    }

    int get_menit(){
      // menit = sekarang.minute();
      return rtc.now().minute(); 
    }

    int get_detik(){
      // detik = sekarang.second();
      return rtc.now().second();
    }

    int get_day(){
      return rtc.now().day();
    }

    int get_month(){
      return rtc.now().month();
    }

    int get_year(){
      return rtc.now().year();
    }
    
    void setup_rtc(){
      if (! rtc.begin()) {
        Serial.println("Couldn't find RTC");
        Serial.flush();
        while (1) delay(10);
      }
      if (!rtc.isrunning()) {
        Serial.println("RTC mati, menunggu sync NTP...");
        // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
      }
    }

    void sync_ntp() {
      Serial.println("Sinkronisasi NTP...");

      // Set NTP server, timezone WIB UTC+7
      configTime(7 * 3600, 0, "pool.ntp.org", "time.nist.gov");

      // Tunggu sampai waktu NTP valid
      struct tm timeinfo;
      int retry = 0;
      while (!getLocalTime(&timeinfo) && retry < 10) {
        Serial.print(".");
        delay(1000);
        retry++;
      }

      if (retry >= 10) {
        Serial.println("\nGagal sync NTP! Pakai waktu RTC lama.");
        return;
      }

      // Simpan waktu NTP ke RTC
      rtc.adjust(DateTime(
        timeinfo.tm_year + 1900,
        timeinfo.tm_mon + 1,
        timeinfo.tm_mday,
        timeinfo.tm_hour,
        timeinfo.tm_min,
        timeinfo.tm_sec
      ));
      Serial.println("\nRTC berhasil disync!");
    }
    // void display_rtc(){
    //   DateTime sekarang = rtc.now();
      // Serial.print(sekarang.hour()); Serial.print(":");
      // Serial.print(sekarang.minute()); Serial.print(":");
      // Serial.println(sekarang.second());
      
    // }

};