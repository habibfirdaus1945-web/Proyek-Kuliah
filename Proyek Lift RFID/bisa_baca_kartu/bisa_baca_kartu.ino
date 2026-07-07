#include <SPI.h>
#include <MFRC522.h>

/*
  sda 5
  rst 22
  sck 18
  mosi 23
  miso 19
*/
#define RST_PIN 22
#define SS_PIN  5
#define relay_pin 27
#define buzzer_pin 26
// #define proximity_pin 34

MFRC522 mfrc522(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key;
MFRC522::StatusCode status;

byte bacaID[4];
byte bacaBlockData[18];
int maxBlock = 15;
int awalBlock = 2;
String cardData = "";

bool state_relay = false;
// int state_proximity;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  SPI.begin();          
  mfrc522.PCD_Init();
  for (byte i = 0; i < 6; i++) {
    key.keyByte[i] = 0xFF;
  }
  pinMode(relay_pin, OUTPUT);
  pinMode(buzzer_pin, OUTPUT);
  // pinMode(proximity_pin, INPUT);
  digitalWrite(relay_pin, false);
}

void loop() {
  // put your main code here, to run repeatedly:
  if ( ! mfrc522.PICC_IsNewCardPresent()) { 
    return;
  }
  if ( ! mfrc522.PICC_ReadCardSerial()) {   
    return;
  }
  Serial.println(F("Scan ID Kartu RFID:"));
  for (uint8_t i = 0; i<4; i++){
    bacaID[i] = mfrc522.uid.uidByte[i];
    Serial.print(bacaID[i], HEX);
  }
  Serial.println("");
  cardData = prosesBlock();
  if (cardData == "kartu VIP"){
    if (!state_relay){
      state_relay = true;
      digitalWrite(relay_pin, state_relay);
      digitalWrite(buzzer_pin, 1);
      delay(100);
      digitalWrite(buzzer_pin, 0);
      delay(100);
      digitalWrite(buzzer_pin, 1);
      delay(100);
      digitalWrite(buzzer_pin, 0);
      delay(100);
      // state_proximity = digitalRead(proximity_pin);
      // if (state_proximity == 0){
      //   Serial.println();
      //   Serial.println("Ada Objek!!");
      // }
      // else{
      //   Serial.println("Tidak ada objek");
      // }
    }
    else if(state_relay){
      state_relay = false;
      digitalWrite(relay_pin, state_relay);
      digitalWrite(buzzer_pin, 1);
      delay(100);
      digitalWrite(buzzer_pin, 0);
      delay(100);
    }
  }
  else{
      digitalWrite(buzzer_pin, 1);
      delay(1000);
      digitalWrite(buzzer_pin, 0);
  }
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
}

int baca_blok(int blockNumber, byte alamatArray[]){
  int panjang_blokNumber = blockNumber / 4 *4;
  int trailerBlock = panjang_blokNumber + 3;
  status = mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, trailerBlock, &key, &(mfrc522.uid));
  if (status != MFRC522::STATUS_OK){
    Serial.print("Authentication failed for Read: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return 1;
  }
  else{
    Serial.println("Authentication success");
  }
  byte bufferSize = 18;
  status = mfrc522.MIFARE_Read(blockNumber, bacaBlockData, &bufferSize);
  if (status != MFRC522::STATUS_OK){
    Serial.print("Reading failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return 1;
  }
  else{
    Serial.println("Block was read successfully");
  }
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
  return 0;
}

String prosesBlock(){
  for (int i = 0; i < maxBlock; i++){
    int blockNumber = awalBlock + i;
    int bacaStatus = baca_blok(blockNumber, bacaBlockData);
    if (bacaStatus == 0){
      cardData = "";  
      for (int j = 0; j < 16; j++){
        if (bacaBlockData[j] == 0x00){
          break;
        }
        else{
          cardData += (char)bacaBlockData[j];
        }
      }
      Serial.println();
      Serial.print("Baca Block data: ");
      Serial.println(cardData);
    }
    return cardData;
  }
}