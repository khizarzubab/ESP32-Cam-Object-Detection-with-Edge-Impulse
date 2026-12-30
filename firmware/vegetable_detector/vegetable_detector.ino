// Vegetable detector: AI Thinker ESP32-CAM + Edge Impulse object detection
#include <Vegetable_Identification_inferencing.h>  // CHANGE to your library's header
#include "edge-impulse-sdk/dsp/image/image.hpp"
#include "esp_camera.h"
#include "img_converters.h"
#include "camera_pins.h"

#define USE_OLED 1  // 0 = serial monitor only

#if USE_OLED
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
#endif

#if EI_CLASSIFIER_OBJECT_DETECTION != 1
#error "This sketch needs an object detection model"
#endif

const uint32_t FRAME_W = 320;
const uint32_t FRAME_H = 240;
uint8_t *frame = nullptr;  // RGB888 working buffer

bool startCamera() {
  camera_config_t c = {};
  c.pin_pwdn = PWDN_GPIO_NUM;
  c.pin_reset = RESET_GPIO_NUM;
  c.pin_xclk = XCLK_GPIO_NUM;
  c.pin_sscb_sda = SIOD_GPIO_NUM;
  c.pin_sscb_scl = SIOC_GPIO_NUM;
  c.pin_d0 = Y2_GPIO_NUM;
  c.pin_d1 = Y3_GPIO_NUM;
  c.pin_d2 = Y4_GPIO_NUM;
  c.pin_d3 = Y5_GPIO_NUM;
  c.pin_d4 = Y6_GPIO_NUM;
  c.pin_d5 = Y7_GPIO_NUM;
  c.pin_d6 = Y8_GPIO_NUM;
  c.pin_d7 = Y9_GPIO_NUM;
  c.pin_vsync = VSYNC_GPIO_NUM;
  c.pin_href = HREF_GPIO_NUM;
  c.pin_pclk = PCLK_GPIO_NUM;
  c.xclk_freq_hz = 20000000;
  c.ledc_timer = LEDC_TIMER_0;
  c.ledc_channel = LEDC_CHANNEL_0;
  c.pixel_format = PIXFORMAT_JPEG;
  c.frame_size = FRAMESIZE_QVGA;
  c.jpeg_quality = 12;
  c.fb_count = 2;
  c.fb_location = CAMERA_FB_IN_PSRAM;
  c.grab_mode = CAMERA_GRAB_LATEST;  // avoid classifying an old frame
  return esp_camera_init(&c) == ESP_OK;
}

// Edge Impulse reads pixels through this. The buffer is stored as BGR.
int readPixels(size_t offset, size_t length, float *out) {
  const uint8_t *p = frame + offset * 3;
  for (size_t i = 0; i < length; i++, p += 3) {
    out[i] = (p[2] << 16) | (p[1] << 8) | p[0];
  }
  return 0;
}

bool captureImage() {
  camera_fb_t *fb = esp_camera_fb_get();
  if (!fb) return false;
  bool ok = fmt2rgb888(fb->buf, fb->len, fb->format, frame);
  esp_camera_fb_return(fb);
  if (!ok) return false;
  ei::image::processing::crop_and_interpolate_rgb888(
      frame, FRAME_W, FRAME_H, frame,
      EI_CLASSIFIER_INPUT_WIDTH, EI_CLASSIFIER_INPUT_HEIGHT);
  return true;
}

void stopWith(const char *message) {
  while (true) {
    Serial.println(message);
    delay(2000);
  }
}

void setup() {
  Serial.begin(115200);
#if USE_OLED
  Wire.begin(15, 14);  // SDA, SCL
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) stopWith("OLED not found");
  oled.setTextColor(SSD1306_WHITE);
  oled.clearDisplay();
  oled.println("Starting...");
  oled.display();
#endif
  if (!startCamera()) stopWith("Camera init failed");
  frame = (uint8_t *)ps_malloc(FRAME_W * FRAME_H * 3);
  if (!frame) stopWith("Buffer allocation failed (check PSRAM)");
}

void loop() {
  if (!captureImage()) {
    Serial.println("Capture failed");
    delay(500);
    return;
  }

  signal_t signal;
  signal.total_length = EI_CLASSIFIER_INPUT_WIDTH * EI_CLASSIFIER_INPUT_HEIGHT;
  signal.get_data = &readPixels;

  ei_impulse_result_t result = {};
  EI_IMPULSE_ERROR err = run_classifier(&signal, &result, false);
  if (err != EI_IMPULSE_OK) {
    Serial.printf("Classifier error %d\n", err);
    delay(500);
    return;
  }

#if USE_OLED
  oled.clearDisplay();
  oled.setCursor(0, 0);
#endif

  int found = 0;
  for (size_t i = 0; i < result.bounding_boxes_count; i++) {
    auto box = result.bounding_boxes[i];
    if (box.value == 0) continue;
    found++;
    int percent = (int)(box.value * 100);
    Serial.printf("%s %d%% at x=%u y=%u\n", box.label, percent,
                  (unsigned)box.x, (unsigned)box.y);
#if USE_OLED
    oled.printf("%s %d%%\n", box.label, percent);
#endif
  }

  if (found == 0) {
    Serial.println("No objects found");
#if USE_OLED
    oled.println("No objects found");
#endif
  }
#if USE_OLED
  oled.display();
#endif
  delay(200);
}
