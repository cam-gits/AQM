#define TINY_GSM_RX_BUFFER 1024
#define SerialAT Serial1
#define TINY_GSM_MODEM_SIM7080

#include <SD_MMC.h>
#include <TinyGsmClient.h>

#include "src/display.h"
#include "src/GPS.h"
#include "src/hashing.h"
#include "src/pins.h"
#include "src/record.h"
#include "src/sen55.h"
#include "src/storage.h"

record lastRec = {};
int seqCounter = 0;
char deviceId[9] = { 0 };
TinyGsm modem(SerialAT);

void setup() {
  Serial.begin(115200);
  displayBegin(); 
  showBoot("Booting...");

  if (gpsBegin() == false) {
    Serial.println("GPS Initialising");
    showBoot("GPS Initialising");
    while (1) delay(5000);
  }

  //SD to boot after GPS, needs to set working voltage after modem power cycle
  sdBegin();
  senBegin();

  //Device ID generation
  String imei = modem.getIMEI();
  uint8_t imeiHash[HASH_SIZE];
  hashRecord((uint8_t*)imei.c_str(), imei.length(), imeiHash);
  char imeiHex[HASH_SIZE * 2 + 1];
  hashToHex(imeiHash, imeiHex);
  strncpy(deviceId, imeiHex, 8);

  //chain restoration from boot
  String lastLine = readLastLine(SD_MMC, RECORD_PATH);
  if (lastLine.length() > 0) {
    JsonDocument rebootRec;
    deserializeJson(rebootRec, lastLine);
    const char* hashHex = rebootRec["hash"];
    hexToBytes(hashHex, lastRec.hash, HASH_SIZE);
  } else {
    memcpy(lastRec.hash, GENESIS_HASH, HASH_SIZE);
  }
}

void loop() {
  GpsReading gps;
  Sen55Reading sen;

  if (gpsRead(gps)) {

    record rec = {};
    char hex[HASH_SIZE * 2 + 1];
    char serialised[512];

    strcpy(rec.id, deviceId);
    rec.seq = ++seqCounter;
    rec.lat = gps.lat;
    rec.lon = gps.lon;
    rec.year = gps.year;
    rec.month = gps.month;
    rec.day = gps.day;
    rec.hour = gps.hour;
    rec.min = gps.min;
    rec.sec = gps.sec;
    memcpy(rec.previousHash, lastRec.hash, HASH_SIZE);

    if (senRead(sen)) {
      rec.pm1p0 = sen.pm1p0;
      rec.pm2p5 = sen.pm2p5;
      rec.pm10p0 = sen.pm10p0;
      rec.humidity = sen.humidity;
      rec.temperature = sen.temperature;
    }

    size_t jsonLen = serialiseRecordJson(rec, serialised, sizeof(serialised), false);
    hashRecord((uint8_t*)serialised, jsonLen, rec.hash);

    char jsonForStorage[512];
    serialiseRecordJson(rec, jsonForStorage, sizeof(jsonForStorage), true);
    appendFile(SD_MMC, RECORD_PATH, jsonForStorage);
    appendFile(SD_MMC, RECORD_PATH, "\n");

    Serial.println(jsonForStorage);

    hashToHex(rec.hash, hex);
    Serial.print("\nHash: ");
    Serial.println(hex);
    showReading(rec);

    lastRec = rec;
  }

  delay(5000);
}