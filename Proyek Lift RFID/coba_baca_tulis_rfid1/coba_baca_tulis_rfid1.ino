#include <SPI.h>
#include <MFRC522.h>

#define RST_PIN 22
#define SS_PIN  5

MFRC522 mfrc522(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key;

String text = "nama saya jokowi widodo";
int textPos = 0;
int blocks[] = {1, 2};     // blok data
int jumlahBlock = 2;
int trailerBlock = 3;       // trailer block sektor 0

byte buffer[18];            // buffer baca/tulis
byte size = sizeof(buffer);

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();

  // Key A default: FF FF FF FF FF FF
  for (byte i = 0; i < 6; i++) {
    key.keyByte[i] = 0xFF;
  }

  Serial.println("Tempelkan kartu RFID...");
}

void loop() {

  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  Serial.println("\nKartu terdeteksi!");

  MFRC522::StatusCode status;

  // ------------------------------
  // AUTENTIKASI
  // ------------------------------
  status = mfrc522.PCD_Authenticate(
             MFRC522::PICC_CMD_MF_AUTH_KEY_A,
             trailerBlock,
             &key,
             &(mfrc522.uid));

  if (status != MFRC522::STATUS_OK) {
    Serial.print("Autentikasi gagal: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return;
  }

  Serial.println("Menulis data...");

  // ------------------------------
  // LOOP TULIS + BACA
  // ------------------------------
  for (int a = 0; a < jumlahBlock; a++) {

    // isi buffer 16 byte
    for (int b = 0; b < 16; b++) {
      if (textPos < text.length()) {
        buffer[b] = text[textPos++];
      } else {
        buffer[b] = 0x00;  // spasi
      }
    }

    // tampilkan isi teks sebelum ditulis
    Serial.print("Block ");
    Serial.print(blocks[a]);
    Serial.print(" => ");
    for (int i = 0; i < 16; i++) {
      Serial.write(buffer[i]);
    }
    Serial.println();

    // tulis
    status = mfrc522.MIFARE_Write(blocks[a], buffer, 16);
    if (status != MFRC522::STATUS_OK) {
      Serial.print("❌ Gagal menulis: ");
      Serial.println(mfrc522.GetStatusCodeName(status));
    } else {
      Serial.println("✔ Berhasil menulis");
    }


    // ------------------------------
    // BACA BLOCK YANG BARU DITULIS
    // ------------------------------
    size = sizeof(buffer); // reset size
    status = mfrc522.MIFARE_Read(blocks[a], buffer, &size);

    Serial.print("Membaca block ");
    Serial.print(blocks[a]);
    Serial.println(" ...");

    if (status != MFRC522::STATUS_OK) {
      Serial.print("❌ Gagal membaca: ");
      Serial.println(mfrc522.GetStatusCodeName(status));
    } else {
      // tampilkan dalam HEX
      Serial.print("HEX : ");
      dump_byte_array(buffer, 16);
      Serial.println();

      // tampilkan dalam karakter
      Serial.print("TEXT: ");
      for (int i = 0; i < 16; i++) {
        Serial.write(buffer[i]);
      }
      Serial.println("\n");
    }
  }

  Serial.println("Selesai menulis & membaca!");

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
  
}

void dump_byte_array(byte *buffer, byte bufferSize) {
  for (byte i = 0; i < bufferSize; i++) {
    Serial.print(buffer[i] < 0x10 ? " 0" : " ");
    Serial.print(buffer[i], HEX);
  }
}
