#include "api_waktu.h"
#include "tampilan_oled.h"
#include "buat_rtc.h"

Ambil_Api api;
Tampilan_Oled oled;
Rtc_Module rtc;

unsigned long waktuSeb_loop = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  oled.setup_button();
  api.connect_wifi();
  // oled.real_time();
  oled.setup_oled();
  oled.setRTC(&rtc);
  oled.setAPI(&api);
  api.ambil_waktu();
  rtc.setup_rtc();
  rtc.sync_ntp();
  // pinMode(pin_btn, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  unsigned long waktuSek_loop = millis();
  if (waktuSek_loop - waktuSeb_loop >= 10){
    // oled.update_time();
    // RTC.display_rtc();
    // oled.Display_Oled();
    // oled.callBack_BtnSelect();
    oled.debugButtons();
    oled.Show_Page();
    oled.DislayRTC_And_API();
    // oled.Move_Servo();
    // oled.Test_Buzzer();
    waktuSeb_loop = millis();
  }
}
