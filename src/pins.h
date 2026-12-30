#ifndef PINS_H
#define PINS_H

//GPS Modem
#define I2C_SDA              (15)
#define I2C_SCL              (7)
#define BOARD_MODEM_PWR_PIN  (41)
#define BOARD_MODEM_RXD_PIN  (4)
#define BOARD_MODEM_TXD_PIN  (5)

//SD Reader
#define SDMMC_CMD            (39)
#define SDMMC_CLK            (38)
#define SDMMC_DATA           (40)

//SEN55
#define SEN55_SDA            (1)
#define SEN55_SCL            (2)

//Display
#define EPD_BUSY             (9)
#define EPD_RST              (45)
#define EPD_DC               (0)
#define EPD_CS               (14)
#define EPD_CLK              (3)
#define EPD_MOSI             (46)

//Encoder
#define ENC_SW               (12)
#define ENC_DT               (11)
#define ENC_CLK              (10)

#endif