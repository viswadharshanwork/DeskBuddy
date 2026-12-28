# Preliminary 60 mm DeskBuddy enclosure

## Status

This is a new enclosure layout based on the supplied case, not a scaled copy. The case is a 60 × 60 × 60 mm cube with a front shell, removable rear cover, flush screen bezel and separate page-button plunger. It is preliminary and must be measured and test-fitted before a battery is installed.

## Original STEP inspection

The supplied case imports as three valid solids. One solid has a 44 × 44 × 37.05 mm bounding box. Another has a 46.16 × 50.42 × 39.60 mm bounding box including protrusions. The bezel is 31 × 20 × 3 mm. The bezel opening boundary measures 23.4 × 12.0 mm. The rear opening boundary measures 13.4 × 7.8 mm in the STEP coordinate planes. The 44 mm figure describes the main nominal body, and the complete geometry extends beyond it. The exact usable internal space varies with ribs and cutouts. A uniform 40 × 40 × 37 mm cavity was not established.

The original 44 mm case was not approved for this parts set. The battery, 27.8 mm OLED PCB, wiring and USB plug need a verified layout. The new 60 mm case has 2.4 mm walls and a nominal 55.2 mm internal width and height. Its open battery bay is 27.5 × 39.5 × 11.5 mm between rails.

## India sourcing and dimensions

These are candidate products, subject to stock and revision changes. Dimensions are in mm. Confirm with the seller before ordering.

| Part and India source | Published size or basis | CAD assumption |
|---|---|---|
| [Seeed XIAO ESP32-S3, Willron](https://willronelectronics.com/product/seeed-studio-xiao-esp32s3) | 21 × 17.8 PCB; [Seeed specifies 21 × 17.8 × 5](https://files.seeedstudio.com/wiki/XIAO/Seeed_Studio_XIAO_ESP32-S3_Series_Datasheet-26.11.3.pdf) | Board plane perpendicular to rear cover, USB facing back. Solder and wire clearance extra. |
| [0.96 inch SSD1306 OLED, Makestore](https://www.makestore.in/product/oled-ssd1306-0-96-inch-4-pin-i2c-iic-128x64-display-module-white/) | 27.8 × 27.3 × 4.3 | Window 22.4 × 11.6. Active area approximately 21.8 × 10.9 from the nominal diagonal and aspect ratio. Active-area offset and mounting holes unverified. |
| [TTP223, Rytronics](https://www.rytronics.in/product/ttp223-capacitive-touch-sensor-module/) | 15 × 11 PCB, 11 × 10.5 touch pad | 4 mm total thickness including solder assumed. Electrode behind 1.5 mm plastic. Test sensitivity. |
| [7Semi SHT40 nano header, Evelta](https://evelta.com/7semi-sht40-temperature-humidity-sensor-2-54mm-header/) | [14.82 × 9.75 per ES-12168 manual](https://evelta.com/content/datasheets/7Semi%20_ES-12168_SHT40_BREAKOUT_1.0.pdf) | 4 mm depth including pins assumed. Verify header orientation. |
| [TDK PS1240P02CT3 passive piezo, Mouser India](https://www.mouser.in/en/ProductDetail/TDK/PS1240P02CT3?qs=d7g9p1yFhWaOLjub80XcMw%3D%3D%3D) | Ø12.2 × 3.5 body; 4 kHz rated | Side-facing grille. Leads and insulating mount extra. |
| [6 × 6 × 5 tactile button, RoboPro](https://robopro.in/shop/6x6x5mm-4-pin-tactile-push-button-switch/) | 6 × 6 × 5 | Button tip and travel assumed. Printed plunger and seat need adjustment. |
| [C&K OS202011MA0QN1 DPDT, element14 India](https://in.element14.com/c-k-components/os202011ma0qn1/switch-dpdt-0-1a-12vdc-pcb-r-a/dp/2319955) | [TME drawing listing](https://www.tme.com/in/en/details/os202011ma0qn1/slide-switches/c-k/) gives 8.6 × 4.3 × 4 body, knob height 4 | Slot 8 × 3. Confirm actuator travel, body and solder pins. |
| [Protected 402535 500 mAh 1S LiPo, Simple Electronics](https://www.simpleelectronics.in/product/lipo-battery-3-7v-500mah-rechargeable-lithium-polymer-cell-with-jst-connector) | Seller states 35 × 25 × 9, 4.2 V charge, 1C, built-in protection | Use the stated 9 mm thickness despite model-number ambiguity. Verify actual pack, PCM, leads, charge limit and peak current capability. 500 mA continuous may be marginal for Wi-Fi peaks. Select a higher-current protected pack if needed and resize the bay. |
| [Seeed A-02 FPC antenna](https://www.seeedstudio.com/2-4GHz-FPC-Antenna-1-16dBi-for-XIAO-ESP32S3-p-6440.html) | 37.4 × 17.5 FPC, 65 mm cable per [drawing](https://files.seeedstudio.com/wiki/XIAO_WiFi/antenna/FPC_Antenna_2.4GHz_1.16dbi_for_XIAO_ESP32S3/res/Datasheet_2.4GHz_FPC_Antenna_1.16dbi_for_XIAO_ESP32S3.pdf) | Confirm the antenna supplied with the board. 0.8 mm envelope assumed. Mount flat on the inside top away from metal and battery. |

## What the fit check covers

The STEP fit-check contains approximate solid envelopes for the components and 0.7 mm radius straight-segment wire corridors. The generator checked shell intersections and component envelope overlaps. The latest run reported zero shell overlap for the modeled envelopes and corridors. The wire paths are illustrative and do not establish actual connector clearance, bend radius, solder access or wire-to-wire clearance. The model omits detailed plug bodies, antenna connector, battery protection board shape and mounting hole locations. Measure all of these before printing.

The assumed battery sits flat in the open tray with 1–1.5 mm nominal side clearance, 1.5 mm at the closed end and 1.5 mm above the pack, with 1 mm beneath it. Leads exit the open end. Use a soft, noncompressive retention method. Never bend, clamp or screw into a pouch. Check swelling allowance with the cell manufacturer and enlarge the bay if needed. Keep all screws and sharp solder joints away from the pouch.

## Printing and assembly

Print individual STL files from exports, in mm. The shell front can face the build plate with the open rear upward. Check bridging and support needs around the tray, guides and mounts in the slicer. Print the rear cover flat, and the bezel and plunger separately. Start with a small touch-wall and USB opening test piece. Use M2 screws into the rear pilot holes after checking your printer's fit. The bezel fits a 32.2 × 21.2 recess. Retain it and the OLED with removable tape or a suitable edge retainer. Do not press on the glass.

The XIAO rests on edge rails. Use a nonconductive retainer and check underside solder clearance. Align the actual USB connector to the rear opening and test the plug housing. Attach the button to its seat with its tip facing the plunger. Check plunger travel and remove any preload. Fit the buzzer facing the right grille and the switch actuator through the side slot. Mount the SHT40 near the left vents, away from the XIAO and battery. Verify the actual sensor is exposed to room air. Mount the antenna on the top interior and avoid folding its coax sharply. Route wires through the open central volume and tray exit. Use short insulated wires and check their bend radius with the cover fitted.

## Editing

The editable source is [generate.py](generate.py), using CadQuery 2.8. Install CadQuery in a Python environment and run `python generate.py`. It writes the individual STEP and STL files, assembly.step and fit-check.step into exports. The initial constants control wall thickness, screen and USB apertures, battery bay and component envelopes. Positions and wire paths are also editable in the script. The layout is designed for SIZE=60. Reducing SIZE requires repositioning the fixed mounts and paths. Change dimensions and rerun the collision checks after measuring the actual parts.

For FreeCAD, open the STEP for the part to modify. Use Part workbench primitives and Boolean Cut for apertures, or import the CadQuery-generated replacement. Export each selected solid as STL with an appropriate mesh tolerance. The STEP files are boundary representations, so the CadQuery script is the preferred source for changing dimensions.

## Validation

All four printable solids passed CadQuery validity checks. The generated STL edge check found no edges with a count other than two after rounding coordinates to 0.00001 mm. STEP files were reimported and checked for valid solids. No physical print or hardware assembly has been tested.

[Wiring and firmware](../README.md) includes the charging and standby-switch arrangement. Verify the switch and XIAO revision on the bench before connecting a LiPo.
