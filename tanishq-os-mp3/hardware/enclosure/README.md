# Enclosure Design & Print Guide

The **Tanishq OS MP3 Player** uses a compact, horizontal, Tangara-inspired **two-piece PLA enclosure** generated parametrically via **`Mp3_Player.py`** (Fusion 360 Python API, with single-component fallback to `rootComponent`).

---

## Exported 3D-Printable Parts

The exported STL meshes are located directly in this folder (`hardware/enclosure/`). The organized [`../models/`](../models/) directory (`shell/`, `controls/`, `fixtures/`) is also ready for future `.step`, `.3mf`, and `.f3d` exports.

| Part | File | Role | Print & Assembly Notes |
| --- | --- | --- | --- |
| **Bottom Tray** | [`bottom case.stl`](bottom%20case.stl) | Lower shell half (`90 × 60 × 18 mm` assembly) | Print flat on base; houses `783048` battery retention ribs, `+X` 3.5 mm jack cutout, `-X` MicroSD slot, and four M2 corner pilot holes (`1.8 mm`). |
| **Top Cover** | [`top case.stl`](top%20case.stl) | Upper shell half | Print face-down or flat with minimal supports for the `-Y` USB-C collar and internal button stop pockets; `2.3 mm` M2 through-holes. |
| **Rotary Wheel** | [`wheel.stl`](wheel.stl) | `Tangara_Wheel` (`32.0 mm` OD + `1.6 mm` grip lip) | `0.16 mm` recommended for smooth outer grip edge; press-fits onto the chopped KY-040 shaft (`6.2 mm` bore) inside the `34.4 × 1.6 mm` pocket. |
| **Power Button** | [`power button.stl`](power%20button.stl) | `Power_Button_Locking` (`5.2 mm` cap, `9.6 mm` flange) | Drop into its `-Y` internal stop pocket **from inside `Top_Cover`** before closing the shell so the flange locks it in place. |
| **Volume Bar** | [`volume button.stl`](volume%20button.stl) | `Volume_Bar_Locking` (`18.0 × 4.2 mm` cap) | Drop into its `-Y` internal stop pocket **from inside `Top_Cover`** before fastening with M2 screws. |

---

## Outer Shell & Fastening Specs

| Feature | Specification |
| --- | --- |
| **Outer Envelope** | `90.0 × 60.0 × 18.0 mm` (horizontal sandwich stack) |
| **Wall Thickness** | `2.0 mm` |
| **Corner Fillets** | `4.0 mm` |
| **Material** | Matte PLA recommended |
| **Fasteners** | 4× M2 corner screws — `1.8 mm` pilot holes in `Bottom_Tray`, `2.3 mm` through-holes in `Top_Cover` |
| **Shell Alignment** | Male alignment lip + recessed mating groove between `Bottom_Tray` and `Top_Cover` |

---

## Front Face & Edge Geometry

- **0.96" I2C OLED Window (`Top_Cover`):** Shifted left (`OLED_X = -22.5`), `25.0 × 14.0 mm` cutout framed by a raised perimeter bezel (`1.8 mm` wide, `1.0 mm` tall).
- **Tangara-Style Rotary Wheel (`Top_Cover`):** Right side (`ENC_X = 22.0`), `32.0 mm` OD + `1.6 mm` grip lip seated in a recessed `34.4 mm` diameter × `1.6 mm` deep pocket. No front-face tactile buttons.
- **USB-C Port (`-Y` edge):** Pill/stadium cutout (`USBC_X = -24.0`, `10.2 × 4.0 mm`) with a subtle outer collar for the TP4056 charger.
- **Side I/O:** `3.5 mm` audio jack (`+X`, PCM5102A I2S DAC) and MicroSD card slot (`-X`).
- **Internal Layout:** Retention ribs for a `783048` Li-Po battery (`48 × 30 × 7.8 mm`) alongside the ESP32 WROOM-32 DevKit V1, PCM5102A DAC, chopped KY-040 encoder, and TP4056 module.

---

## Assembly Notes

> **Clearance Check:** Before closing the shell, verify internal flange clearance on `power button.stl` (`9.6 mm` flange) and `volume button.stl` against the **front-right M2 screw boss**. Printing a quick test slice of the `-Y` wall is recommended to confirm smooth button travel.

1. **Seat captive buttons first:** Drop `power button.stl` and `volume button.stl` into their internal stop pockets inside `Top_Cover` before lowering it onto `Bottom_Tray` and tightening the four M2 corner screws.
2. **Chop the KY-040 shaft (~10 mm):** Tape over the encoder body, trim ~10 mm from the shaft, and deburr before fitting `wheel.stl` into the `6.2 mm` bore.
3. **Remove male pin headers & route flat:** Desolder unnecessary DuPont headers from the ESP32, OLED, encoder, DAC, and MicroSD boards. Run 28–30 AWG silicone wires flat around the perimeter of the `783048` Li-Po battery and secure with Kapton tape.
4. **Insulate the battery:** Place Kapton tape or a thin insulating layer between the Li-Po pouch and any exposed solder joints.

---

## Recommended Print Settings

- **Material:** Matte PLA
- **Layer height:** `0.2 mm` (`0.16 mm` optional for `wheel.stl`, `power button.stl`, and `volume button.stl`)
- **Walls / perimeters:** `3`
- **Infill:** `20%` gyroid or grid
- **Supports:** Minimal / as needed for the USB-C pill collar, side I/O cutouts, and internal stop pockets
