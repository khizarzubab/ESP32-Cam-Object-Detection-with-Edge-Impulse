# ESP32-CAM Vegetable Detection

An AI Thinker ESP32-CAM recognizes **tomatoes, potatoes and onions** with a model trained in
Edge Impulse. Detection runs on the board itself. Results appear on the Serial Monitor and,
optionally, on a 0.96" OLED.

## Contents
1. [Project folder](#1-project-folder)
2. [Requirements](#2-requirements)
3. [Software setup](#3-software-setup)
4. [Wiring](#4-wiring)
5. [Collect photos](#5-collect-photos)
6. [Train the model](#6-train-the-model)
7. [Add the model to Arduino](#7-add-the-model-to-arduino)
8. [Upload the detector](#8-upload-the-detector)
9. [Test](#9-test)
10. [Deploy](#10-deploy)
11. [Troubleshooting](#11-troubleshooting)

## 1. Project folder
| Path | Contents |
|---|---|
| `firmware/vegetable_detector/` | Arduino sketch and camera pin file |
| `dataset/tomato`, `potato`, `onion` | Training photos |
| `model/` | Library ZIP from Edge Impulse |
| `docs/` | Short versions of wiring, training and troubleshooting |

## 2. Requirements
**Hardware**
- ESP32-CAM (AI Thinker, with PSRAM)
- USB-to-serial (FTDI) adapter and USB cable
- Breadboard and jumper wires
- 0.96" I2C OLED, SSD1306 128x64 (optional)
- 5V supply, about 1A, for running without the computer
- A few tomatoes, potatoes and onions
- Small tripod or stand

**Software and accounts**
- Arduino IDE
- Free Edge Impulse account
- 2.4 GHz Wi-Fi (only for collecting photos)

## 3. Software setup
1. Install the Arduino IDE.
2. In *Preferences > Additional boards manager URLs*, add:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. In *Boards Manager*, install **esp32** by Espressif Systems.
4. In *Library Manager*, install:
   - **EloquentEsp32cam** (photo collection)
   - **Adafruit SSD1306** and **Adafruit GFX** (OLED)

## 4. Wiring
Disconnect power before changing wires.

**Programmer**
| FTDI | ESP32-CAM |
|---|---|
| 5V | 5V |
| GND | GND |
| TX | U0R |
| RX | U0T |

Set the FTDI logic level to 3.3V if it has a selector.

**Upload mode:** connect **IO0 to GND** and press reset. Remove this link and press reset to run.

**OLED (optional)**
| OLED | ESP32-CAM |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | IO15 |
| SCL | IO14 |

IO14 and IO15 are shared with the SD card slot, so leave the SD card out.

## 5. Collect photos
1. Open *File > Examples > EloquentEsp32cam > Collect_Images_for_EdgeImpulse*.
2. Enter your Wi-Fi name and password.
3. Select the board **AI Thinker ESP32-CAM** and the correct port.
4. Put the board in upload mode, upload, then switch to run mode.
5. Open the Serial Monitor at **115200** and note the IP address.
6. Open that address in a browser on the same network.
7. Press **Start collecting**, then **Download**, and give the set its label.
8. Repeat for each vegetable and unzip into the matching `dataset/` folder.

**For better results**
- At least 50 photos of each vegetable; more is better
- Plain background and good, even light
- Different angles, positions and distances
- Some photos with several vegetables together
- The same camera height you will use at the end

## 6. Train the model
1. In Edge Impulse, create a project named **Vegetable Identification**.
2. Under *Data acquisition*, upload your photos and keep a portion (about 20%) for testing.
3. In *Labeling queue*, draw a box around every vegetable.
   Use exactly these labels: `tomato`, `potato`, `onion`.
4. In *Create impulse*: image size **96 x 96**, resize mode **Fit shortest axis**,
   processing block **Image**, learning block **Object Detection**. Save.
5. In *Image*: choose **Grayscale**, save parameters, generate features.
6. In *Object detection*: choose a **FOMO** model, which is small enough for the ESP32.
   Start training with the default settings.
7. Check the F1 score, then run *Model testing* on the unseen photos.

**If accuracy is low:** add more photos, fix loose boxes, or increase the training cycles.
If tomatoes and onions get confused, try **RGB** instead of Grayscale, since color helps
tell them apart. It uses more memory and runs slower.

## 7. Add the model to Arduino
1. In Edge Impulse, open *Deployment*.
2. Choose **Arduino library**, target **ESP-EYE (ESP32 240MHz)**, and press **Build**.
3. Save the downloaded ZIP in `model/`.
4. In Arduino IDE: *Sketch > Include Library > Add .ZIP Library*, and select it.

The ESP-EYE target is only for building the library. The sketch already uses AI Thinker pins.

## 8. Upload the detector
1. Open `firmware/vegetable_detector/vegetable_detector.ino`.
2. Change the first line to your library's header, for example:
   `#include <Vegetable_Identification_inferencing.h>`
   You can find the name under *File > Examples*.
3. No OLED? Change `#define USE_OLED 1` to `0`.
4. Select **AI Thinker ESP32-CAM** and the port.
5. Put the board in upload mode and click **Upload**. The first build can take several minutes.
6. Remove the IO0 link and press reset.

## 9. Test
Open the Serial Monitor at **115200**. Show one vegetable at a time, then several.
You should see lines like this (values are examples):

    tomato 87% at x=40 y=48
    No objects found

FOMO reports where each object's center area is, not a tight outline around it.

Write down your results to see what needs more training:

| Vegetable | Tries | Correct | Notes |
|---|---|---|---|
| Tomato | 10 | | |
| Potato | 10 | | |
| Onion | 10 | | |

## 10. Deploy
Once testing is good, the board can run on its own.
1. Disconnect the FTDI adapter and make sure IO0 is not connected to GND.
2. Power the board with a stable 5V supply on the **5V** and **GND** pins.
3. Mount it on the tripod at the same height and angle used for your photos.
4. Keep the lighting and background similar to training.
5. Power on. The OLED shows detections with no computer attached.

To update the model later, add photos, retrain, rebuild the library, remove the old library
folder from `Documents/Arduino/libraries`, add the new ZIP and upload again.

## 11. Troubleshooting
| Problem | What to check |
|---|---|
| Failed to connect during upload | IO0 to GND, press reset, TX and RX crossed |
| Board keeps restarting | Stronger 5V supply, shorter wires |
| Camera init failed | Camera ribbon fully seated, correct board |
| Buffer allocation failed | Board has PSRAM and it is enabled |
| OLED not found | SDA on IO15, SCL on IO14, address 0x3C |
| Header file not found | `#include` name matches the installed library |
| Wrong or no detections | More photos, same light and distance as training |
| Errors inside the Edge Impulse library | Copy the first error message and check the ESP32 board package version |

