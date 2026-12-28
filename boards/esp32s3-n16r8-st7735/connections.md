# ESP32-S3 N16R8 + ST7735 1.8" (128x160)

| TFT pin        | ESP32-S3 |
|----------------|----------|
| GND            | GND      |
| VCC            | 5V (J1 open) |
| SCK / SCL      | 12       |
| SDA / MOSI     | 11       |
| RES / RST      | 14       |
| A0 / DC / RS   | 13       |
| CS             | 10       |
| LED            | 3V3      |

| SD slot (full-size SD) | ESP32-S3 |
|---------|----------|
| SD_CS   | 15 |
| SCK     | 16 |
| MISO    | 17 |
| MOSI    | 18 |

Buttons (other leg to GND): Prev=1, Next=2, Up=4, Down=6, Sel=5, Esc=7

Optional modules (SPI: SCK=16, MISO=17, MOSI=18):
CC1101 CS=41 GDO0=40 | NRF24 CS=42 CE=39 | PN532 (SPI) CS=42
IR TX=47, IR RX=38 | RF TX=39, RF RX=40 | I2C SDA=8 SCL=9 | UART/GPS RX=44 TX=43
Shared pins (39, 40, 42) mean only one of those modules can be wired at a time.
