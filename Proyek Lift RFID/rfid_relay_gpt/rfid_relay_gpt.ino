#include <SPI.h>
#include <MFRC522.h>

#define RST_PIN 22
#define SS_PIN  5
#define relay_pin 27
#define proximity_pin 34

MFRC522 mfrc522(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key;
MFRC522::StatusCode status;

int numBlock = 2;
byte bacaBlokData[18];
byte bufferLen = 18;

bool state_relay = false;
int state_proximity = 0;

// -----------------------------
// FUNGSI BACA BLOCK RFID
// -----------------------------
void bacaKartu(int numBlock) {
  bufferLen = 18;   // reset buffer

  // autentikasi block
  status = mfrc522.PCD_Authenticate(
              MFRC522::PICC_CMD_MF_AUTH_KEY_A,
              numBlock,
              &key,
              &(mfrc522.uid)
           );

  if (status != MFRC522::STATUS_OK) {
    Serial.print("Authentication READ failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return;
  }

  // baca block
  status = mfrc522.MIFARE_Read(numBlock, bacaBlokData, &bufferLen);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Reading failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return;
  }

  Serial.println("Block read successfully!");

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();

  // set key A = FF FF FF FF FF FF
  for (byte i = 0; i < 6; i++) key.keyByte[i] = 0xFF;

  pinMode(relay_pin, OUTPUT);
  pinMode(proximity_pin, INPUT);

  digitalWrite(relay_pin, LOW);

  Serial.println("Tempelkan kartu RFID...");
}

void loop() {

  // Jika relay OFF → tunggu kartu
  if (!state_relay) {

    // Perbaikan: gunakan OR (||)
    if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
      return;
    }

    // Relay ON
    state_relay = true;
    digitalWrite(relay_pin, HIGH);

    Serial.println("\nKartu terdeteksi!");
    Serial.println("Membaca data block...");

    // Baca block RFID
    bacaKartu(numBlock);

    Serial.print("Data dalam block ");
    Serial.print(numBlock);
    Serial.print(" : ");

    for (int j = 0; j < 16; j++) {
      Serial.write(bacaBlokData[j]);
    }
    Serial.println();

    // Baca proximity
    state_proximity = digitalRead(proximity_pin);
    if (digitalRead(relay_pin) == HIGH){
      if (state_proximity == 0) {
        Serial.println("Proximity: TERDETEKSI");
      } 
      // else {
      //   Serial.println("Proximity: TIDAK TERDETEKSI");
      // }
    }
  }

  // Jika relay ON → matikan setelah delay
  if (state_relay) {
    delay(1500);  // durasi relay ON
    state_relay = false;
    digitalWrite(relay_pin, LOW);
    Serial.println("\nRelay OFF, silakan tap lagi...");
    
  }
}
