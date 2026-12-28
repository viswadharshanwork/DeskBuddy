# DeskBuddy XIAO preliminary build

The physical sketch is [DeskBuddy.ino](DeskBuddy.ino) with [root_ca.h](root_ca.h).
The [XIAO PlatformIO project](XIAO/platformio.ini) includes that same sketch.
The prior Tinkered DevKit simulation remains in Tinkered and was not rerun on a XIAO.

## Wiring

| Part | Connection |
|---|---|
| OLED VCC, GND | Switched 3V3, GND |
| OLED SDA, SCL | D0/GPIO1, D1/GPIO2 |
| SHT40 3V3, GND | Switched 3V3, GND |
| SHT40 SDA, SCL | D0/GPIO1, D1/GPIO2 |
| TTP223 VCC, GND, OUT | Switched 3V3, GND, D3/GPIO4 |
| Momentary page button | D4/GPIO5 and GND |
| Passive piezo | D5/GPIO6 and GND |
| Protected 1S 4.2 V LiPo pack | Protected pack + to XIAO BAT+, pack − to BAT− |
| 2.4 GHz antenna | XIAO U.FL connector |

Use 3.3 V I2C pull-ups. TTP223 must be active-high and momentary. The OLED and SHT40 share the bus. Check the actual breakout pin labels. The sketch uses GPIO numbers and defaults to the physical SHT40 and touch module.

## Charging and switch

The XIAO charges the connected single-cell LiPo from USB-C. Check polarity with a meter before soldering. Verify the cell's charge limit and peak discharge capability against the board revision and system load. The XIAO S3 v1.3 schematic indicates approximately 110 mA charge current. Verify your revision.

The preliminary switch uses a DPDT slide switch as a standby control. Identify the common and throw terminals with a continuity meter.

- Pole A common goes to the XIAO reset/EN net at the reset button. OFF throw goes to GND. ON throw stays unconnected.
- Pole B common goes to the peripherals' 3V3 rail. ON throw goes to XIAO 3V3. OFF throw stays unconnected.
- Keep the battery connected to BAT± in both positions. The charger remains connected when OFF. The MCU is held in reset and the peripheral rail is disconnected. The board still draws some current and this is not a true battery disconnect. Unplug the battery for long storage.
- Confirm the reset net and switch operation on the actual board before wiring. Never connect 3V3 to the reset net through a switch throw. Check for backfeeding and verify charging in both positions on the bench. If a true zero-current off state is needed, redesign the power path. A switch in the battery lead interrupts charging when open.

## Build and use

Select Seeed XIAO ESP32S3 in Arduino IDE and install Adafruit SSD1306, GFX, SHT4x and ArduinoJson 7. Or build the XIAO PlatformIO project. Enable USB CDC on boot for Serial. Use 115200 baud and newline ending. Send `wifi-open NETWORK` for an open network, or `wifi NETWORK` followed by the password on the next line. The sketch does not embed credentials.

Press the touch pad once, twice or three or more times within 600 ms between taps. The eyes become happy, surprised or angry and return to neutral after five seconds. The page button cycles eyes, clock, weather, indoor and timer. Hold and release PAGE on the timer page to start or cancel a 60-second countdown. The timer beeps at 4 kHz on the physical sketch. The night command toggles a test condition and sleep and mood sad demonstrate the other expressions.

## Preliminary case

See [CAD and parts guide](CAD/README.md). Print only the individual STL files in CAD/exports. The fit-check STEP contains illustrative component envelopes. Measure the parts and wires before printing the final case.
