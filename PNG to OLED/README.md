# PNG to OLED

[PNG_to_OLED.ino](PNG_to_OLED/PNG_to_OLED.ino) displays a picture of The Marías on a 1.44″ ST7735 color TFT. The ESP32 decodes the embedded 128 × 128 JPEG once at startup and leaves it on screen. No SD card or internet connection is needed.

## Wiring

Disconnect USB before wiring. Use the GPIO numbers printed on the ESP32 board.

| TFT pin | ESP32 connection | Purpose |
| --- | --- | --- |
| VCC | 3V3 | Display power |
| GND | GND | Common ground |
| CS | D5 (GPIO5) | Chip select |
| RESET / RST | D22 (GPIO22) | Hardware reset |
| A0 / DC | D21 (GPIO21) | Data or command |
| SDA / MOSI | D23 (GPIO23) | SPI data |
| SCK / SCL | D18 (GPIO18) | SPI clock |
| LED / BL | 3V3 through a 100 Ω resistor for this setup | Backlight |

## Upload with Arduino IDE

1. Install **esp32 by Espressif Systems** in Boards Manager.
2. In Library Manager, install **Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library**, and **JPEGDEC by Larry Bank**. Accept the required dependencies.
3. Open `PNG to OLED/PNG_to_OLED/PNG_to_OLED.ino`, select the ESP32 board and USB port, then click **Upload**.

The sketch uses `tft.setRotation(2)` to rotate the image 180°. Change the value to `0` for the original orientation. If the screen stays white, check that CS is connected to GPIO5 and open Serial Monitor at 115200 baud to check for JPEG errors.
