<p align="center">
  <img width="1280" height="400" alt="banner" src="https://github.com/user-attachments/assets/fc66201e-8a27-471e-9161-87f29fca36c8" />
</p>

<h1 align="center">Love Me Not ("I Wish You Come Here") — ESP32 Color TFT</h1>

<p align="center">
  The viral <em>Love Me Not</em> (Ravyn Lenae) / <em>"I Wish You Come Here"</em> animation — in <strong>full color</strong> on any <strong>ESP32 / ESP32-S3 / ESP32-C5</strong> + <strong>ILI9341 320×240 SPI TFT</strong>.<br>
  <strong>320×240 @ 30 FPS</strong> · <strong>1.20 MB in flash</strong> · <strong>No SD card</strong> · Built with <a href="https://pokemonarmy360.github.io/esp32-video2h/"><strong>ESP32 Video2H</strong></a> (<a href="https://github.com/Pokemonarmy360/esp32-video2h">repo</a>)
</p>

---

## Preview

<table align="center">
  <tr>
    <th align="center">Muted Looping Preview (GIF)</th>
    <th align="center">Real-Life Hardware Demo (with Music)</th>
  </tr>
  <tr>
    <td align="center" width="50%">
      <img width="320" height="240" alt="preview" src="https://github.com/user-attachments/assets/43da7ba9-d384-4b17-99f8-691a22c8da06" />
    </td>
    <td align="center" width="50%">
      <video src="https://github.com/user-attachments/assets/16563062-2a05-4cb3-86e0-ad02d23daf63" controls preload="metadata" width="320"></video>
      <br>
      <a href="demo.mp4">▶ Open <code>demo.mp4</code> (with music)</a>
    </td>
  </tr>
</table>

### Source Reference Video

<table align="center">
  <tr>
    <td align="center">
      <video src="https://github.com/user-attachments/assets/91f90212-f7a0-4330-b226-251974aee563" controls preload="metadata" width="480"></video>
      <br>
      <a href="reference_video.mp4">🎬 Open <code>reference_video.mp4</code> (960×720, 4:3)</a>
    </td>
  </tr>
</table>

> [!TIP]
> **Made with [ESP32 Video2H](https://pokemonarmy360.github.io/esp32-video2h/) ([GitHub repo](https://github.com/Pokemonarmy360/esp32-video2h))!**
> This project's `video_data.h` was generated using the free, browser-based **ESP32 Video2H** web app — no installs, no Python, no FFmpeg, and zero uploads. Drop in any MP4 / WebM / MOV / GIF to convert your own clip for OLED, Color TFT, or E-Paper in seconds.

---

## What You Need

- **MCU:** Any **ESP32 / ESP32-S3 / ESP32-C5 / ESP32-C6** board with a **`≥ 3MB APP`** flash partition *(8 MB PSRAM / 16–32 MB flash recommended for extra headroom; this clip only uses **1.20 MB** in flash)*
- **Display:** Any **ILI9341 320×240 SPI TFT** *(brand doesn't matter)*
- **Touch:** Optional **XPT2046** resistive touch sharing SPI *(not needed; kept deselected in code)*

---

## Wiring Diagram

### Default Pinout (Waveshare ESP32-C5-WIFI6-KIT N32R8)

| Display Pin | ESP32-C5 GPIO | Touch Pin | ESP32-C5 GPIO |
| :--- | :--- | :--- | :--- |
| **VCC** | **3.3V** *(or 5V if `J1` open)* | **T_CLK** | **GPIO 8** *(shared)* |
| **GND** | **GND** | **T_DIN** | **GPIO 7** *(shared)* |
| **RESET** | **RST / EN** | **T_DO** | **GPIO 2** *(shared)* |
| **DC** | **GPIO 24** | **T_CS** | **GPIO 1** *(held `HIGH`)* |
| **CS** | **GPIO 23** | **T_IRQ** | *Not connected* |
| **SCK** | **GPIO 8** *(not `6`!)* | | |
| **SDI (MOSI)** | **GPIO 7** | | |
| **SDO (MISO)** | **GPIO 2** | | |
| **LED (BL)** | **GPIO 25** | | |

```text
ESP32-C5 (N32R8)                    ILI9341 320x240 SPI TFT
----------------                    -----------------------
3.3V     -------------------------> VCC
GND      -------------------------> GND
RST / EN -------------------------> RESET
GPIO 24  -------------------------> DC
GPIO 23  -------------------------> CS
GPIO 8   ---+---------------------> SCK       (not GPIO 6 — avoids BAT_ADC cap)
            +---------------------> T_CLK     (optional touch)
GPIO 7   ---+---------------------> SDI(MOSI)
            +---------------------> T_DIN     (optional touch)
GPIO 2   ---+---------------------> SDO(MISO)
            +---------------------> T_DO      (optional touch)
GPIO 25  -------------------------> LED (Backlight)
GPIO 1   -------------------------> T_CS      (optional touch, kept HIGH)
                                    T_IRQ     (leave empty)
```

- Wire directly (no 10kΩ resistors needed on 3.3V ESP32 logic).
- **Never use `GPIO 15`** on ESP32-C5 N32R8 (internal PSRAM).
- **Using Classic ESP32 or ESP32-S3?** Uncomment the matching preset at the top of `love-me-not-esp32-tft.ino` (and set `TFT_BL` / `TOUCH_CS` to `-1` if unused).

---

## How to Upload (Arduino IDE)

### 1. Board Package & Libraries
- **Additional Boards Manager URL** (**File → Preferences**):
  ```text
  https://espressif.github.io/arduino-esp32/package_esp32_index.json
  ```
- **Boards Manager:** install **`esp32`** by Espressif Systems (`3.3.x`+ for ESP32-C5).
- **Library Manager:** install:
  - **`Adafruit GFX Library`**
  - **`Adafruit ILI9341`**
  - **`JPEGDEC`** *(by Larry Bank, `v1.8.2`+)*

### 2. **Tools** Menu Settings (ESP32-C5 N32R8)

| Setting | Value |
| :--- | :--- |
| **Board** | `ESP32C5 Dev Module` *(pick your board for ESP32 / S3)* |
| **Port** | *COM port for UART USB-C* |
| **USB CDC On Boot** | `"Disabled"` |
| **CPU Frequency** | `"240MHz (WiFi)"` |
| **Flash Frequency** | `"80MHz"` |
| **Flash Mode** | `"QIO"` |
| **Flash Size** | **`"32MB (256Mb)"`** *(match your board — `32Mb` lowercase = 4 MB!)* |
| **Partition Scheme** | **`"16M Flash (3MB APP/9.9MB FATFS)"`** *(or any `≥ 3MB APP` option)* |
| **PSRAM** | `"Enabled"` *(if your board has PSRAM)* |
| **Erase All Flash Before Sketch Upload** | `"Enabled"` *(first upload over other firmware; `"Disabled"` after)* |
| **Upload Speed** | `"921600"` |

### 3. Flash & Sync
1. Open **`love-me-not-esp32-tft.ino`** (`video_data.h` opens as the second tab automatically).
2. Click **Upload (→)**. *(Stuck on `Connecting........`? Hold **`BOOT`**, tap **`RST`**, release **`BOOT`**.)*
3. Press **`RST`** right when you hit Play on *Love Me Not* to sync.

---

## Quick Fixes

- **Sketch too big:** Pick a Partition Scheme with **`3MB APP`** or larger (don't leave on default `1.25 MB`).
- **White/blank screen:** Check `LED → GPIO 25`, `SCK → GPIO 8` (not `GPIO 6`), and `RESET → RST / EN`.
- **Glitchy pixels:** Lower `#define SPI_HZ 27000000` to `16000000` for longer jumper wires *(or raise to `40000000` on short wires)*.
- **Upside down:** Change `tft.setRotation(1);` to `tft.setRotation(3);`.

---

## Files

| File | Description |
| :--- | :--- |
| `love-me-not-esp32-tft.ino` | Arduino sketch (deduplicated 320×240 @ 30 FPS MJPEG player) |
| `video_data.h` | 97 unique baseline JPEGs mapped to 316 timeline frames (`1.20 MB` payload) |
| `demo.mp4` | Real-life hardware demo with music |
| `reference_video.mp4` | Original `960×720` (`4:3`) source edit used to generate `video_data.h` |
| `LICENSE` | MIT License (code & docs only — see below) |

---

## License

Code and documentation are released under the **MIT License** — see [LICENSE](LICENSE).

> **Third-party media exclusion:** The MIT License covers the code and documentation only. It does **not** grant rights to the song, `demo.mp4`, `reference_video.mp4`, the preview GIF, the banner, or the embedded frames in `video_data.h`. All rights to the original song and animation belong to their respective owners.

---

## Author

Created and developed by [@Pokemonarmy360](https://github.com/Pokemonarmy360) — Concept, design, testing, and development.

---

## 💖 Support / Contact

Want to test builds, share feedback, or support this project? Connect directly:

[![GitHub](https://img.shields.io/badge/GitHub-Pokemonarmy360-%23121011.svg?style=flat&logo=github&logoColor=white)](https://github.com/Pokemonarmy360) [![Instagram](https://img.shields.io/badge/Instagram-Pokemonarmy360-%23E4405F.svg?style=flat&logo=instagram&logoColor=white)](https://www.instagram.com/pokemonarmy360/) [![Discord](https://img.shields.io/badge/Discord-Pokemonarmy360%20Server-%235865F2.svg?style=flat&logo=discord&logoColor=white)](https://discord.gg/gxNmbHDCXB)

- 🐙 **GitHub:** [@Pokemonarmy360](https://github.com/Pokemonarmy360)
- 📸 **Instagram:** [Pokemonarmy360](https://www.instagram.com/pokemonarmy360/)
- 💬 **Discord Server:** [Pokemonarmy360](https://discord.gg/gxNmbHDCXB)
