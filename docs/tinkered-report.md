# DeskBuddy â€” Tinkered Update Report

Project: [DeskBuddy TFT Simulation (Tinkered Studio)](https://app.tinkered.ai/projects/6086c082-4a7b-48db-a86f-56d95eb1c490/studio)  
Environment: **Seeed XIAO ESP32-S3 (Sense)** (`seeed_xiao_esp32s3`, Arduino / PlatformIO)  
No Tinkered AI credits spent. Nothing ordered, paid for, or published. Camera, microphone, and SD card remain unused.

---

## 1. Circuit & Wiring Table

The original `ESP32-S3-WROOM (Freenove)` (`esp32_1`), 7 leftover TFT display wires (rows `29â€“35`), and 7 old-ESP32 wires were removed. The duplicate schematic designator `U4` was fixed by renaming `BME280 Weather Sensor` to `U2` (Schematic Rules: **0 errors, 0 warnings**, 1 informational SPICE suggestion for `U3`).

| Part (Schematic Ref) | Component Pin | XIAO ESP32-S3 Sense / Rail | Breadboard / Notes |
|---|---|---|---|
| **XIAO ESP32-S3 Sense** (`U5`) | `3V3` | Top `+` rail (`rail_top_positive_26`) | Main 3.3 V rail |
| **XIAO ESP32-S3 Sense** (`U5`) | `GND` | Top `-` rail (`rail_top_negative_25`) | Common ground rail |
| **OLED 128Ã—64 SSD1306** (`U4`) | `VCC` | Top `+` rail (`rail_top_positive_46`) | `56j -> 56i` |
| **OLED 128Ã—64 SSD1306** (`U4`) | `GND` | Top `-` rail (`rail_top_negative_46`) | `55j -> 55i` |
| **OLED 128Ã—64 SSD1306** (`U4`) | `SDA` | `D0 / GPIO1` | Shared I2C (`58j -> 58h -> 60b`) |
| **OLED 128Ã—64 SSD1306** (`U4`) | `SCL` | `D1 / GPIO2` | Shared I2C (`57j -> 57h -> 59b`) |
| **BME280 Sensor** (`U2`) *(SHT40 substitute)* | `VCC` | Top `+` rail (`rail_top_positive_47`) | `57c -> 57a` |
| **BME280 Sensor** (`U2`) *(SHT40 substitute)* | `GND` | Top `-` rail (`rail_top_negative_48`) | `58c -> 58a` |
| **BME280 Sensor** (`U2`) *(SHT40 substitute)* | `SDA / SDI` | `D0 / GPIO1` | Shared I2C (`60c` linked to OLED `SDA`) |
| **BME280 Sensor** (`U2`) *(SHT40 substitute)* | `SCL / SCK` | `D1 / GPIO2` | Shared I2C (`59c` linked to OLED `SCL`) |
| **BME280 Sensor** (`U2`) *(SHT40 substitute)* | `CSB` | Top `+` rail (`rail_top_positive_50`) | `61c -> 61a` (keeps I2C mode enabled) |
| **BME280 Sensor** (`U2`) *(SHT40 substitute)* | `SDO` | Top `-` rail (`rail_top_negative_47`) | `62c -> 62a` (selects `0x76`, clears floating warning) |
| **Push Button** (`SW1`) *(TTP223 substitute)* | `B2` / `A1` | `D3 / GPIO4` / GND (`rail_top_negative_37`) | Active-low with `INPUT_PULLUP` (`TOUCH_STANDIN 1`) |
| **Push Button** (`SW2`) *(Page button)* | `B2` / `A1` | `D4 / GPIO5` / GND (`rail_top_negative_40`) | Active-low with `INPUT_PULLUP` |
| **Resistor 220Î©** (`R1`) | `pin1` / `pin2` | `D5 / GPIO6` / `U3 plus` | `24f` (`D5`) â†’ `28f -> 40a` |
| **Piezo Buzzer** (`U3`) | `plus` / `minus` | `R1 pin2` / GND (`rail_top_negative_36`) | `40f` / `42f -> 42j` |

### Simulation Substitutes Documented
Both `SHT40` and `TTP223` were searched across Tinkered's 204-part library (including all 44 Sensors) and returned **`No parts found`**:
- **`BME280 Weather Sensor`** (`0x76`) substitutes for **SHT40** (`#define USE_BME280 1`).
- **Tactile `Push Button` (`SW1`)** (active-low) substitutes for **TTP223** (`#define TOUCH_STANDIN 1`).

---

## 2. Firmware (`platformio.ini` & `src/main.cpp`)

### `platformio.ini` (in Tinkered)
```ini
[env:seeed_xiao_esp32s3]
platform = espressif32
board = seeed_xiao_esp32s3
framework = arduino
lib_deps =
  adafruit/Adafruit SSD1306
  adafruit/Adafruit GFX Library
  adafruit/Adafruit BME280 Library
  bblanchon/ArduinoJson @ ^7
```

### `src/main.cpp` change
- Removed the 4-line `#if defined(TINKERED_NET)` / `#undef Serial` / `#define Serial Serial0` / `#endif` block added in the prior uncompiled edit so it uses standard `Serial`.
- All remaining features and non-blocking `millis()` logic are preserved (matches local [Tinkered/src/main.cpp](../Tinkered/src/main.cpp); physical hardware sketch remains in [DeskBuddy.ino](../DeskBuddy.ino)).

### Compile / Verify Result (`Seeed XIAO ESP32-S3 (Sense)`)
- **Before Serial remap removal:** `[SUCCESS]` in `10.94 s`, 0 errors â€” RAM `14.1%` (`46,116 / 327,680` bytes), Flash `27.4%` (`917,089 / 3,342,336` bytes).
- **After Serial remap removal:** `[SUCCESS]` in `11.32 s`, 0 errors â€” RAM `14.1%` (`46,116 / 327,680` bytes), Flash `27.4%` (`917,089 / 3,342,336` bytes).

---

## 3. Simulation Test Results

| Test Case | Method | Observed Result | Status |
|---|---|---|---|
| **OLED boot (SSD1306 I2C)** | Power on (`D0=SDA`, `D1=SCL`) | Initialized cleanly, animated blinking neutral eyes | **PASS** |
| **BME280 indoor sensor (I2C)** | Page `INDOOR` | Displays `25.0 C` and `50.0 % RH` (not `No sensor`) | **PASS** |
| **1 tap â†’ happy + 5 s calm-down** | `SW1` click (`D3/GPIO4`) | Happy eyes shown, returned to neutral after â‰¥5.5 s | **PASS** |
| **2 rapid taps â†’ surprised + 5 s calm-down** | `SW1` double click (`D3/GPIO4`) | Taller wide-open eyes shown, returned to neutral after ~6 s | **PASS** |
| **4 rapid taps (600 ms grouping, cap 3) â†’ angry** | `SW1` 4Ã— click (`D3/GPIO4`) | Angry eyes (inward slanted brows), returned to neutral after calm-down | **PASS** |
| **All 5 pages** | `SW2` clicks (`D4/GPIO5`) | Cycled `eyes` â†’ `clock` (`--:--:-- Waiting for NTP`) â†’ `weather` (`MADURAI / No weather`) â†’ `indoor` (`25.0 C / 50.0 % RH`) â†’ `timer` (`01:00 Hold PAGE: start`) â†’ `eyes` | **PASS** |
| **60 s countdown timer** | Long-press `SW2` (â‰¥700 ms) on `timer` | Counted down `01:00` â†’ `00:59` (`Hold PAGE: cancel`) â†’ `00:00` (`Done - hold PAGE`) | **PASS** |
| **Passive buzzer (`D5/GPIO6`)** | Timer reaching `00:00` | Firmware triggered `tone()`/`noTone()` at `~183715 ms`, printing `E (183715) ledc: ledc_get_duty(745): LEDC is not initialized`. Audio/vibration not observable in headless browser; no 3D buzzer animation exists in Tinkered. | **PARTIAL** |
| **Serial commands (`test 1/2/4`, `night`)** | Serial Monitor input box | Sketch `Serial` output/input did **not** appear with either `Serial0` remap or standard `Serial` (only ROM boot lines 1â€“18 and ESP-IDF `ledc` error appeared). | **BLOCKED (Sim Serial)** |
| **Night mode** | `night` Serial command | Could not trigger without working Serial input or live NTP time (`23:00â€“06:00`). | **NOT TESTED** |

---

## 4. CAD Status

Both STEP files are now stored separately under `Files â†’ Manufacturing â†’ cad/STEP` and shown in `CAD â†’ Models Â· 2 â†’ Assemblies Â· 2`:
- **`assembly.step`**: Renamed back from `assembly.step.bak` â†’ `assembly.step` (`4 parts Â· 60.0 Ã— 60.0 Ã— 60.0 mm`: `front-shell`, `back-cover`, `screen-bezel`, `page-plunger`).
- **`fit-check.step`**: Imported separately from local [CAD/exports/fit-check.step](../CAD/exports/fit-check.step) (`20 parts Â· 60.0 Ã— 60.0 Ã— 60.0 mm`). Because Tinkered hides `Import a model` whenever a CAD file already exists, `assembly.step` was temporarily renamed to `.bak`, `fit-check.step` was imported, and `assembly.step.bak` was renamed back to `assembly.step`. No substitute case was used.

---

## 5. Verified Screenshots

### Before: Original Dual-Board Circuit (5 Pre-flight Warnings)
![Original circuit with both ESP32-S3-WROOM and XIAO ESP32-S3 Sense](screenshots/01-before-dual-board.png)

### After: XIAO ESP32-S3 Sense Rewired (Multi-board, I2C, GND & Buzzer Warnings Cleared)
![Rewired circuit using only XIAO ESP32-S3 Sense](screenshots/02-after-xiao-rewired.png)

### Simulation Running: Countdown Complete (`00:00 Done - hold PAGE`) & Serial Monitor
![Simulation showing OLED countdown completion and LEDC serial line](screenshots/03-simulation-timer-complete.png)

### CAD View: Both `assembly` & `fit-check` Loaded (`fit-check` X-ray, 20 parts, 60Ã—60Ã—60 mm)
![CAD view showing both assembly and fit-check STEP models](screenshots/04-cad-fit-check.png)

---

## 6. Remaining Issues & Action Items

1. **Tinkered Serial Monitor routing:** Sketch `Serial` output and input did not work on `seeed_xiao_esp32s3` in simulation either with `#define Serial Serial0` (`-DTINKERED_NET=1`) or with standard `Serial` (only ROM boot logs and ESP-IDF `ESP_LOGE` appeared). Adding `-DARDUINO_USB_CDC_ON_BOOT=1` (as used in [XIAO/platformio.ini](../XIAO/platformio.ini)) or testing on physical hardware is recommended; until then, Serial commands (`test 1/2/4`, `night`, `wifi`, `sleep`, `mood sad`) cannot be driven in Tinkered's Serial pane.
2. **Night mode untested:** Because Serial input didn't reach `serialInput()` and NTP time isn't connected, `night` mode wasn't observed.
3. **Buzzer `LEDC` warning & frequency difference:** At `00:00`, `E (183715) ledc: ledc_get_duty(745): LEDC is not initialized` printed when `tone()` ran (harmless on first attach in some ESP32 cores, but audibility could not be verified headlessly). Also note `Tinkered/src/main.cpp` uses `2000` Hz whereas physical [DeskBuddy.ino](../DeskBuddy.ino) uses `4000` Hz (for the TDK PS1240P02CT3).
4. **4 cosmetic breadboard warnings:** Rows `57â€“58` (around OLED/BME280) still show `"This wire's end is under a part. Move it to a free hole in the same row."` Electrical connectivity works in simulation.
5. **Local backup zip download:** Triggering `Export as ZIP` returned HTTP `200` (`deskbuddy-tft-simulation.tinkered.zip`) in Tinkered, but the browser sandbox did not save it to your Windows `Downloads` folder (`dl.path()` returned `null`). Please click `DeskBuddy TFT Simulation` â†’ `Export as ZIP` in your browser to save a local copy alongside `deskbuddy-tft-simulation.tinkered (2).zip`.
6. **Unused `src/config.h` in Tinkered:** Still contains legacy TFT SPI defines; `src/main.cpp` does not include it.
7. **Live Wi-Fi / NTP / Open-Meteo:** Not configured during simulation (no credentials embedded), so `CLOCK` shows `Waiting for NTP` and `MADURAI` shows `No weather`.

