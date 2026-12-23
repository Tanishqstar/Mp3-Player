# Bill of Materials (BOM)

Hardware components required to build the **Tanishq OS MP3 Player** inside the **90 mm × 60 mm × 18 mm** internal Z-depth sandwich enclosure.

| # | Component | Specification / Model | Qty | Notes |
| --- | --- | --- | :---: | --- |
| 1 | Microcontroller | ESP32 WROOM-32 DevKit V1 (30-pin, USB Type-C) | 1 | Main controller running Tanishq OS; desolder/remove header pins for low-profile fit |
| 2 | Display | 0.96" I2C OLED display | 1 | Primary UI screen (status header, menu, Now Playing progress bar) |
| 3 | Rotary Encoder | KY-040 rotary encoder module | 1 | Trim shaft by ~10 mm for a low-profile flush fit; used with snapshot-based reading logic |
| 4 | Tactile Push Buttons | Momentary tactile push buttons | 3 | Mapped to `Previous`, `Next`, and `Power / Sleep` |
| 5 | Audio DAC | PCM5102A I2S DAC module (with 3.5 mm audio jack) | 1 | High-quality stereo I2S audio output |
| 6 | Storage Module | MicroSD card module | 1 | Stores audio files; pair with a FAT32-formatted MicroSD card |
| 7 | Charging Module | TP4056 USB-C Li-Po charging module | 1 | USB Type-C charging and battery protection (use DW01/FS8205 protected variant) |
| 8 | Battery | 783048 Li-Po battery (48 × 30 × 7.8 mm) | 1 | Fits inside the lower Z-depth cavity; insulate terminals with Kapton tape |
| 9 | Enclosure | 3D-printed PLA sandwich shell (90 × 60 × 18 mm internal Z-depth) | 1 set | See [`enclosure/README.md`](enclosure/README.md) for layout and print tips |
| 10 | Wiring & Consumables | Thin flexible silicone hookup wire (e.g., 28–30 AWG), heat-shrink / Kapton tape | — | Flat routing required to stay within the 18 mm Z-depth budget |

---

## Optional / Build Tools

- Soldering iron with fine tip and lead-free solder
- Flush cutters or rotary tool (for the ~10 mm KY-040 shaft chop)
- Desoldering pump or braid (for removing male header pins from breakout modules)
- Multimeter for continuity and polarity checks before connecting the Li-Po battery
