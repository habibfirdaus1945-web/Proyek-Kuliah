#pragma once
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

class Ambil_Api {
private:
  const char* ssid = "Infinix HOT 30i";
  const char* password = "habibauliafirdaus";
  bool parsing_json = false;

public:
  String url = "https://api.aladhan.com/v1/timingsByCity?city=Surabaya&country=Indonesia&method=11";
  StaticJsonDocument<4096> doc;
  String payload = "";
  String dhuhur;
  String ashar;
  String maghrib;
  String isya;
  String subuh;

  void connect_wifi() {
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
      delay(500);
      Serial.print(".");
    }

    Serial.println("\nWiFi Terhubung");
  }

  void ambil_waktu() {
    if (WiFi.status() == WL_CONNECTED) {
      HTTPClient http;
      http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
      http.begin(url);
      int httpCode = http.GET();
      Serial.print("HTTP Code: ");
      Serial.println(httpCode);

      if (httpCode > 0) {
        // char c = http.read();

        // if (c == '|') {
        //   parsing_json = true;
        // }

        // if (parsing_json) {
        //   payload += c;
        // }

        payload = http.getString();

        if (!payload.isEmpty()) {
          parsing_json = true;

          if (parsing_json) {

            DeserializationError error = deserializeJson(doc, payload);

            if (error) {
              Serial.println("Eror Json INVALID!!");
            }

            else {
              subuh  = doc["data"]["timings"]["Fajr"].as<String>();
              dhuhur = doc["data"]["timings"]["Dhuhr"].as<String>();;
              ashar = doc["data"]["timings"]["Asr"].as<String>();;
              maghrib = doc["data"]["timings"]["Maghrib"].as<String>();;
              isya   = doc["data"]["timings"]["Isha"].as<String>();
              Serial.print("Dhuhur: ");
              Serial.print(dhuhur);
              Serial.print("\tAshar: ");
              Serial.print(ashar);
              Serial.print("\tMaghrib: ");
              Serial.println(maghrib);
              delay(10);
            }
          }
        }

        // if (payload == ""){
        // }
      }
      http.end();
    }
  }
};