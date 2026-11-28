# Radio Hawk S2

MeshCore USB companion firmware for the Radio Hawk S2 board.

## Radio and MCU

- ESP32-S2-WROVER
- SX1262
- SPI SCLK: GPIO37
- SPI MISO: GPIO39
- SPI MOSI: GPIO38
- NSS: GPIO36
- DIO1: GPIO2
- RESET: GPIO45
- BUSY: GPIO46
- TX/RX switch: GPIO40
- I2C SDA/SCL: GPIO34/GPIO33

## US 900 MHz preset

- Frequency: 910.525 MHz
- Bandwidth: 62.5 kHz
- Spreading factor: 7
- Coding rate: 8
- TX power: 22 dBm
- Path hash mode: 2-byte

## Build

```sh
pio run -e Radio_Hawk_S2_companion_radio_usb
```

## Flash

Hold the ESP32-S2 boot button, connect or reset the board, and run:

```sh
pio run -e Radio_Hawk_S2_companion_radio_usb -t upload --upload-port /dev/ttyACM0
```

After flashing, reset the board or use the ESP32-S2 watchdog reset command. The firmware provides the MeshCore USB companion protocol on 115200 baud.
