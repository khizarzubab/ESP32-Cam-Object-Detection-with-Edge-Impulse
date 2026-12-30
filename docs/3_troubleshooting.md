# Troubleshooting

| Problem | Check |
|---|---|
| Upload fails to connect | IO0 to GND, press reset, TX/RX crossed |
| Board keeps restarting | Use a stable 5V supply able to give about 1A |
| Camera init failed | Ribbon cable seated, board is AI Thinker |
| Buffer allocation failed | PSRAM enabled in the board settings |
| OLED blank | SDA 15, SCL 14, address 0x3C |
| Header not found | `#include` name must match the installed library |
| Wrong or no detections | More photos, same lighting and distance as training |
