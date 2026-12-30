# Collect data and train

## Photos
1. Install **EloquentEsp32cam** from Library Manager.
2. Open *Examples > EloquentEsp32cam > Collect_Images_for_EdgeImpulse*.
3. Enter your Wi-Fi name and password (2.4 GHz only), then upload.
4. Open the IP address shown on the Serial Monitor (115200).
5. Collect at least 50 images per vegetable and download each set with its label.
6. Unzip into `dataset/tomato`, `dataset/potato`, `dataset/onion`.

Use good light and a plain background. Vary angle, distance and position,
and include some photos with several vegetables together.

## Edge Impulse
1. Create a project named **Vegetable Identification**.
   For bounding boxes, set the labeling method to bounding boxes (object detection) if asked.
2. *Data acquisition*: upload the photos.
3. *Labeling queue*: draw a box around every vegetable.
4. *Create impulse*: 96 x 96, Image block, Object Detection block.
5. *Image*: Grayscale, save, generate features.
6. *Object detection*: choose a **FOMO** model (small enough for the ESP32), then train.
7. Check the F1 score and test on photos the model has not seen.
8. *Deployment*: Arduino library, target **ESP-EYE (ESP32 240MHz)**, Build.
9. Save the ZIP in `model/`.

Grayscale removes color, which helps tell tomatoes from onions. If they get confused,
try RGB and compare the accuracy and speed.
