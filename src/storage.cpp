#include "storage.h"
#include "pins.h"

#include <Arduino.h>
#include <FS.h>
#include <SD_MMC.h>
#include <stdio.h>
#define XPOWERS_CHIP_AXP2101
#include "XPowersLib.h"

XPowersPMU PMU;

void appendFile(fs::FS &fs, const char *path, const char *message)
{
    Serial.printf("Appending to file: %s\n", path);

    File file = fs.open(path, FILE_APPEND);
    if (!file) {
        Serial.println("Failed to open file for appending");
        return;
    }
    if (file.print(message)) {
        Serial.println("Message appended");
    } else {
        Serial.println("Append failed");
    }

    file.close();
}

void sdBegin(){
    PMU.setALDO3Voltage(3300);   // SD Card VDD 3300
    PMU.enableALDO3();
    PMU.disableTSPinMeasure();

    SD_MMC.setPins(SDMMC_CLK, SDMMC_CMD, SDMMC_DATA); 

        if (!SD_MMC.begin("/sdcard", true)) {
        Serial.println("Card Mount Failed");
        while (1) {
            delay(1000);
        }

    }

    uint8_t cardType = SD_MMC.cardType();
    if (cardType == CARD_NONE) {
        Serial.println("No SD_MMC card attached");
        while (1) {
            delay(1000);
        }
    }
    
}

String readLastLine(fs::FS &fs, const char *path) {
    File file = fs.open(path, FILE_READ);

    if (!file) return "";

    String lastLine = "";
    while (file.available()){
        String line = file.readStringUntil('\n');
        line.trim();
        if (line.length() > 0) lastLine = line;
    }

    file.close();
    return lastLine;
}