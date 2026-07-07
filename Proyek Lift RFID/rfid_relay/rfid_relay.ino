#include <SPI.h>
#include <MFRC522.h>

#define RST_PIN 22
#define SS_PIN  5
#define relay_pin 15

MFRC522 mfrc522(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key;
MFRC522::StatusCode status;

int numBlock = 2;
byte bacaBlokData[18];
byte bufferLen = 18;

bool state_relay = false;

void bacaKartu(int numBlock, byte bacaBlockData[]){
  for (byte i = 0; i < 6; i++) {
    key.keyByte[i] = 0xFF;
  }
  status = mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, numBlock, &key, &(mfrc522.uid));
  if (status != MFRC522::STATUS_OK){
    Serial.print("Authentication failed for Read: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return;
  }
  else{
    Serial.println("Authentication success");
  }
  status = mfrc522.MIFARE_Read(numBlock, bacaBlokData, &bufferLen);
  if (status != MFRC522::STATUS_OK){
    Serial.print("Reading failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return;
  }
  else{
    Serial.println("Block was read successfully");
  }
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();
  for (byte i = 0; i < 6; i++) {
    key.keyByte[i] = 0xFF;
  }
  pinMode(relay_pin, OUTPUT);
  digitalWrite(relay_pin, state_relay);
}

void loop() {
  // put your main code here, to run repeatedly:
  if (!state_relay){
    if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()){
      return;
    }
    state_relay = true;
    Serial.println();
    Serial.println(F("Reading last data from RFID..."));
    bacaKartu(numBlock, bacaBlokData);
    Serial.println();
    Serial.print(F("Last data in RFID:"));
    Serial.print(numBlock);
    Serial.print(F(" --> "));
    for (int j = 0; j < 16; j++) {
      Serial.write(bacaBlokData[j]);
    }
    digitalWrite(relay_pin, state_relay);
  }
  delay(5000);
  status_relay = false;
}
