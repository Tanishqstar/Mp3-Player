# Enclosure Design & Assembly Notes

The **Tanishq OS MP3 Player** uses a compact, horizontal, Tangara-inspired **sandwich enclosure** printed in **PLA** with an internal **90 mm × 60 mm × 18 mm** Z-depth envelope.

---

## Target Dimensions

- **Internal cavity:** `90 mm × 60 mm × 18 mm` (Z-depth)
- **Form factor:** Horizontal handheld (two-shell sandwich stack)
- **Material:** PLA

---

## Key Fit & Clearance Notes

### 1. Low-Profile KY-040 Rotary Encoder (~10 mm Shaft Chop)
- The stock KY-040 encoder shaft is too tall for a sleek pocketable shell.
- Trim approximately **10 mm** off the shaft using flush cutters or a rotary cutoff wheel (protect the encoder body from metal dust with tape while cutting).
- Lightly deburr the cut edge before mounting the knob so it seats smoothly and spins without scraping the top shell.

### 2. Header-Pin Removal & Direct Soldering
- Remove pre-soldered **male header pins** and DuPont plastic shrouds from the ESP32 DevKit V1, OLED, KY-040, PCM5102A, and MicroSD modules wherever possible.
- Solder thin flexible wire (e.g., 28–30 AWG silicone wire) directly to the breakout pads, lying flat against the PCB plane.
- Removing vertical pin headers saves substantial Z-height inside the 18 mm sandwich stack and prevents intermittent DuPont connector disconnects.

### 3. Flat-Wiring & Z-Depth Management
- Keep wire bundles **flat and single-layer** rather than twisted into thick round harnesses.
- Route wires around the perimeter of the **783048 Li-Po battery (48 × 30 × 7.8 mm)** instead of stacking them directly over the thickest cell area.
- Use small strips of Kapton tape to hold flat wire runs in place before closing the sandwich halves.
- Avoid pinching any wires along screw bosses, button stems, or the 3.5 mm jack cutout.

### 4. Battery Safety & Isolation
- Place a layer of **Kapton tape** or thin insulating sheet between the 783048 Li-Po pouch and any exposed solder joints from neighboring boards.
- Ensure there are no sharp clipped component leads facing the battery surface.
- Leave clean access to the **TP4056 USB-C** port cutout and verify the charger sits flush without stressing the solder pads when plugging/unplugging a cable.

---

## Recommended Print Settings (Starting Point)

- **Layer height:** `0.2 mm` (or `0.16 mm` for cleaner button chamfers and encoder ring tolerances)
- **Wall loops / perimeters:** `3`
- **Infill:** `20%` gyroid or grid
- **Supports:** Minimal / as needed for the USB-C and 3.5 mm jack cutouts

> Add exported `.stl` / `.step` files here and place enclosure blueprints or assembly photos in [`../../docs/assets/`](../../docs/assets/).
