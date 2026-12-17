# ESP32 WebUI for ADF435x PLL
Controls ADF435x PLLs using an ESP32 webserver UI, access point (default: 192.168.4.1) or client mode can be setup in main.cpp.

Tested with ADF4350.

### Controls
- Enable
- Frequency (MHz)
- Power level
- Ref doubler *2
- Ref divider /2
- R Counter divider
- Channel Step
- Current status display

### SPI pinout
| **PLL** | **ESP32** |
|---------|-----------|
| CE      | D16       |
| LE      | D17       |
| CLK     | D18       |
| DAT     | D23       |

### Dependencies
- [ESPUI](https://github.com/s00500/ESPUI.git)
- [adf4351-ESP32Arduino](https://github.com/electronsjourney/adf4351-ESP32Arduino.git)
