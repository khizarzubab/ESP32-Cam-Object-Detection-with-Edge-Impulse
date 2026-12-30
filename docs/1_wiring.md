# Wiring

## Parts
ESP32-CAM (AI Thinker), USB-to-serial (FTDI) adapter, breadboard, jumper wires,
0.96" I2C OLED (optional), tomatoes, potatoes, onions.

## Programmer
| FTDI | ESP32-CAM |
|---|---|
| 5V | 5V |
| GND | GND |
| TX | U0R |
| RX | U0T |

Set the FTDI logic level to 3.3V if it has a jumper.
For uploading only: connect **IO0 to GND**.

## OLED
| OLED | ESP32-CAM |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | IO15 |
| SCL | IO14 |

IO14 and IO15 are shared with the SD card slot, so do not use the SD card with this setup.
