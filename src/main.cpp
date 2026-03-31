#include <SPI.h>
#include <MFRC522.h>


// Affectation des broches
#define RST_PIN 0
#define SS_PIN 5

MFRC522 mfrc522(SS_PIN, RST_PIN);

// Init array that will store new NUID 
byte nuidPICC[4];

// 👉 UID ADMIN (à modifier avec ton badge)
byte adminUID[4] = {0xDB, 0x7B, 0xD6, 0x00};

// Fonction de comparaison UID
bool compareUID(byte *uid1, byte *uid2, byte size) {
  for (byte i = 0; i < size; i++) {
    if (uid1[i] != uid2[i]) return false;
  }
  return true;
}

void printHex(byte *buffer, byte bufferSize) {
  for (byte i = 0; i < bufferSize; i++) {
    Serial.print(buffer[i] < 0x10 ? " 0" : " ");
    Serial.print(buffer[i], HEX);
  }
}

void printDec(byte *buffer, byte bufferSize) {
  for (byte i = 0; i < bufferSize; i++) {
    Serial.print(' ');
    Serial.print(buffer[i], DEC);
  }
}

void setup() {
  Serial.begin(9600);
  while (!Serial);
  SPI.begin();
  mfrc522.PCD_Init();
  mfrc522.PCD_DumpVersionToSerial();
  Serial.println(F("Scan PICC to see UID, type, and data blocks..."));
}

void loop() {

  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  if (mfrc522.uid.uidByte[0] != nuidPICC[0] || 
      mfrc522.uid.uidByte[1] != nuidPICC[1] || 
      mfrc522.uid.uidByte[2] != nuidPICC[2] || 
      mfrc522.uid.uidByte[3] != nuidPICC[3]) {

    Serial.println(F("A new card has been detected."));

    // Stockage UID
    for (byte i = 0; i < 4; i++) {
      nuidPICC[i] = mfrc522.uid.uidByte[i];
    }

    Serial.println(F("The NUID tag is:"));
    Serial.print(F("In hex: "));
    printHex(mfrc522.uid.uidByte, mfrc522.uid.size);
    Serial.println();

    Serial.print(F("In dec: "));
    printDec(mfrc522.uid.uidByte, mfrc522.uid.size);
    Serial.println();

    // 👉 AJOUT DU ROLE ADMIN
    if (compareUID(mfrc522.uid.uidByte, adminUID, 4)) {
      Serial.println(F("👑 ADMIN reconnu - Accès total"));
    } else {
      Serial.println(F("👤 Employé 1"));
    } 

    
  }

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
}