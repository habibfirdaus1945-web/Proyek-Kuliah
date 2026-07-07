#include <SPI.h>
#include <MFRC522.h>

#define RST_PIN    22
#define SS_PIN     5
#define RELAY_PIN  27

MFRC522 mfrc522(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key;
MFRC522::StatusCode status;

int numBlock = 2;
byte bacaBlokData[18];
byte bufferLen = 18;

void bacaKartu(int numBlock, byte bacaBlockData[]) {
  // Default key FF FF FF FF FF FF
  for (byte i = 0; i < 6; i++) {
    key.keyByte[i] = 0xFF;
  }

  // Autentikasi
  status = mfrc522.PCD_Authenticate(
             MFRC522::PICC_CMD_MF_AUTH_KEY_A,
             numBlock,
             &key,
             &(mfrc522.uid)
           );

  if (status != MFRC522::STATUS_OK) {
    Serial.print("Authentication failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return;
  }

  // Baca blok
  status = mfrc522.MIFARE_Read(numBlock, bacaBlockData, &bufferLen);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Reading failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return;
  }

  Serial.println("Block read success");

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH); // relay OFF awal
}

void loop() {

  // Cek kartu
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  Serial.println("\nReading RFID...");

  bacaKartu(numBlock, bacaBlokData);

  Serial.print("Data block ");
  Serial.print(numBlock);
  Serial.print(" : ");

  for (byte i = 0; i < 16; i++) {
    Serial.write(bacaBlokData[i]);
  }
  Serial.println();

  // Relay ON
  digitalWrite(RELAY_PIN, LOW);
  Serial.println("Relay ON");

  delay(6000); // aktif 5 detik

  // Relay OFF
  digitalWrite(RELAY_PIN, HIGH);
  Serial.println("Relay OFF");

  delay(6000); // jeda agar tidak double read
}
