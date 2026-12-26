/*
 * Love Me Not ("I Wish You Come Here") — Full-Color 320x240 @ 30 FPS Video Player
 * No SD card! Deduplicated baseline MJPEG stored directly in internal flash.
 *
 * Compatible Hardware (brand doesn't matter — only drivers & flash matter):
 * - MCU:     Any ESP32 / ESP32-S3 / ESP32-C5 / ESP32-C6 board with enough flash
 *            (this clip's JPEG payload is ~1.20 MB -> needs a >= 3MB APP partition;
 *             8 MB PSRAM / 16-32 MB flash recommended for longer clips or headroom)
 * - Display: Any ILI9341-based 320x240 SPI TFT display
 * - Touch:   Optional XPT2046 resistive touch sharing SPI (kept deselected;
 *            set TOUCH_CS to -1 if your screen has no touch controller wired)
 *
 * Required Libraries (Arduino Library Manager):
 * - Adafruit GFX Library
 * - Adafruit ILI9341
 * - JPEGDEC (by Larry Bank, v1.8.2 or newer)
 *
 * Arduino IDE Tools Settings (adjust Board/Flash to match your specific board):
 * - Board:            ESP32C5 Dev Module / ESP32S3 Dev Module / ESP32 Dev Module
 * - CPU Frequency:    240MHz
 * - Flash Frequency:  80MHz
 * - Flash Mode:       QIO
 * - Flash Size:       Match your board (e.g. 32MB (256Mb) on N32R8, NOT 4MB (32Mb)!)
 * - Partition Scheme: Any scheme with >= 3MB APP (e.g. Huge APP 3MB or 16M Flash 3MB APP)
 * - PSRAM:            Enabled (if your board has PSRAM, e.g. 8 MB)
 * - Erase All Flash:  Enabled (first upload if replacing other firmware; Disabled after)
 */

#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <JPEGDEC.h>

#include "video_data.h"

// ===================== PIN CONFIGURATION =====================
// Default active preset: Waveshare ESP32-C5-WIFI6-KIT (N32R8)
// (SCK uses GPIO 8 instead of GPIO 6 to avoid the onboard BAT_ADC 100 nF cap)
#define TFT_SCK   8
#define TFT_MOSI  7
#define TFT_MISO  2
#define TFT_CS    23
#define TFT_DC    24
#define TFT_RST   -1    // Set to -1 if tied to board RST / EN
#define TFT_BL    25    // Set to -1 if backlight is hardwired to 3.3V
#define TOUCH_CS  1     // Set to -1 if XPT2046 touch isn't wired

// Example preset — Classic ESP32 (VSPI):
// #define TFT_SCK   18
// #define TFT_MOSI  23
// #define TFT_MISO  19
// #define TFT_CS    5
// #define TFT_DC    2
// #define TFT_RST   -1
// #define TFT_BL    15
// #define TOUCH_CS  -1

// Example preset — ESP32-S3 (FSPI):
// #define TFT_SCK   12
// #define TFT_MOSI  11
// #define TFT_MISO  13
// #define TFT_CS    10
// #define TFT_DC    9
// #define TFT_RST   -1
// #define TFT_BL    21
// #define TOUCH_CS  -1

// ===================== DISPLAY CONFIG ========================
#define SCREEN_W   320
#define SCREEN_H   240
#define OFFSET_X   ((SCREEN_W - VIDEO_WIDTH) / 2)   // 0 (full width!)
#define OFFSET_Y   ((SCREEN_H - VIDEO_HEIGHT) / 2)  // 0 (full height!)

// 27 MHz is rock-solid on jumper wires.
// Raise to 40000000 if your wires are short for fastest frame flips!
#define SPI_HZ     27000000

// ===================== GLOBALS ===============================
Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);
JPEGDEC jpeg;

// ===================== JPEG MCU CALLBACK =====================
// Called inside a single tft.startWrite()/endWrite() transaction per frame
int JPEGDraw(JPEGDRAW *pDraw) {
  if (pDraw->x >= SCREEN_W || pDraw->y >= SCREEN_H) return 1;
  tft.setAddrWindow(pDraw->x, pDraw->y, pDraw->iWidth, pDraw->iHeight);
  tft.writePixels(pDraw->pPixels, (uint32_t)pDraw->iWidth * (uint32_t)pDraw->iHeight);
  return 1;
}

// ===================== SETUP =================================
void setup() {
  Serial.begin(115200);

  // Backlight ON (if controlled by a GPIO)
  if (TFT_BL >= 0) {
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);
  }

  // Keep optional XPT2046 touch controller deselected on the shared SPI bus
  if (TOUCH_CS >= 0) {
    pinMode(TOUCH_CS, OUTPUT);
    digitalWrite(TOUCH_CS, HIGH);
  }

  // Start hardware SPI on the configured pins
  SPI.begin(TFT_SCK, TFT_MISO, TFT_MOSI, TFT_CS);
  tft.begin(SPI_HZ);
  tft.setRotation(1);  // 320x240 landscape
  tft.fillScreen(ILI9341_WHITE);

  Serial.printf("Love Me Not ready: %ux%u @ %u FPS, %u timeline -> %u unique frames (%.2f MB)\n",
                VIDEO_WIDTH, VIDEO_HEIGHT, VIDEO_FPS,
                VIDEO_TIMELINE_LEN, VIDEO_UNIQUE_COUNT,
                sizeof(VIDEO_DATA) / 1048576.0f);
}

// ===================== MAIN LOOP =============================
void loop() {
  uint32_t loopStartMs = millis();
  uint16_t lastUnique  = 0xFFFF;
  uint16_t drawnCount  = 0;

  for (uint16_t i = 0; i < VIDEO_TIMELINE_LEN; i++) {
    uint16_t u = pgm_read_word(&FRAME_MAP[i]);

    // Only decode & push when the visual frame actually changes!
    if (u != lastUnique) {
      uint32_t offset = pgm_read_dword(&FRAME_OFFSETS[u]);
      uint32_t length = pgm_read_dword(&FRAME_LENGTHS[u]);

      if (jpeg.openFLASH((uint8_t *)(VIDEO_DATA + offset), (int)length, JPEGDraw)) {
        jpeg.setPixelType(RGB565_LITTLE_ENDIAN);
        tft.startWrite();
        jpeg.decode(OFFSET_X, OFFSET_Y, 0);
        tft.endWrite();
        jpeg.close();
      }
      lastUnique = u;
      drawnCount++;
    }

    // Lock playback to exact real-time 30 FPS timeline (press RST to sync to song!)
    uint32_t targetMs = loopStartMs + (((uint32_t)(i + 1) * 1000UL) / VIDEO_FPS);
    int32_t waitMs = (int32_t)(targetMs - millis());
    if (waitMs > 0) {
      delay(waitMs);
    }
  }

  uint32_t elapsedMs = millis() - loopStartMs;
  Serial.printf("Loop done in %.2fs (%u redraws)\n", elapsedMs / 1000.0f, drawnCount);
}
