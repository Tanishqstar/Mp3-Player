# Tanishq OS MP3 Player

A compact, horizontal, Tangara-inspired handheld MP3 player powered by an **ESP32 WROOM-32 DevKit V1** running **Tanishq OS** — a lightweight custom OLED interface designed for crisp one-handed navigation and tactile feedback.

[![Open in Wokwi](https://img.shields.io/badge/Wokwi-Live%20Simulation-blue?style=flat-square)](https://wokwi.com/projects/458733317848013825)
[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg?style=flat-square)](LICENSE)

---

## Live Simulation

Try the OLED UI, rotary encoder navigation, and tactile buttons directly in your browser using Wokwi:

**[Launch Tanishq OS MP3 Player on Wokwi](https://wokwi.com/projects/458733317848013825)**

---

## Key Features

- **Compact Sandwich Enclosure:** Horizontal Tangara-inspired layout inside a **90 mm × 60 mm × 18 mm** internal Z-depth 3D-printed PLA shell.
- **Minimalist OLED Interface (Tanishq OS):**
  - Clean status header and dynamic scrollbar menu navigation
  - **Now Playing** screen with real-time playback progress bar
- **Snapshot-Based Rotary Encoder Logic:** Reads the KY-040 rotary encoder using state snapshots to eliminate directional scrolling bugs and debounce glitches.
- **Haptic Feedback Engine:** Triggers tactile feedback on user inputs for a responsive handheld feel.
- **Power Management:**
  - Short-press power button for low-power **sleep mode**
  - Long-press power button for a smooth **shutdown animation**
- **Dedicated Audio Pipeline:** PCM5102A I2S DAC driving a 3.5 mm headphone jack, reading tracks from a MicroSD card.

---

## Hardware Stack

| Component | Specification |
| --- | --- |
| **Microcontroller** | ESP32 WROOM-32 DevKit V1 (30-pin, USB Type-C) |
| **Display** | 0.96" I2C OLED display |
| **Navigation** | KY-040 rotary encoder (~10 mm shaft chop for low-profile fit) |
| **Buttons** | 3× tactile push buttons (`Previous`, `Next`, `Power/Sleep`) |
| **Audio DAC** | PCM5102A I2S DAC module with 3.5 mm audio jack |
| **Storage** | MicroSD card module |
| **Charging** | TP4056 USB-C Li-Po charging module |
| **Battery** | 783048 Li-Po battery (48 × 30 × 7.8 mm) |

See [hardware/bom.md](hardware/bom.md) for the full Bill of Materials, [hardware/wiring-guide.md](hardware/wiring-guide.md) for the GPIO pinout table, and [hardware/enclosure/README.md](hardware/enclosure/README.md) for enclosure assembly tips.

---

## Repository Structure

```text
tanishq-os-mp3/
├── README.md
├── LICENSE                    # MIT License
├── .gitignore                 # Arduino / PlatformIO / macOS ignores
├── firmware/
│   ├── tanishq_os/
│   │   └── tanishq_os.ino     # Main ESP32 sketch (paste your code here)
│   └── wokwi/
│       ├── diagram.json       # Wokwi circuit diagram (paste your JSON here)
│       └── wokwi.toml         # Wokwi CLI / VS Code config template
├── hardware/
│   ├── bom.md                 # Bill of Materials
│   ├── wiring-guide.md        # GPIO pinout table & assembly notes
│   └── enclosure/
│       └── README.md          # 90×60×18 mm PLA shell & flat-wiring guide
└── docs/
    └── assets/                # Blueprints, photos, and demo GIFs
```

---

## Getting Started

### 1. Run in Wokwi (No Hardware Required)

- **In the browser:** Open the [Wokwi project](https://wokwi.com/projects/458733317848013825).
- **Locally in VS Code / CLI:** Paste your `tanishq_os.ino` and `diagram.json` into `firmware/tanishq_os/` and `firmware/wokwi/`, build the firmware, and launch with the Wokwi extension or CLI using [`firmware/wokwi/wokwi.toml`](firmware/wokwi/wokwi.toml).

### 2. Flash to ESP32

1. Paste your sketch into [`firmware/tanishq_os/tanishq_os.ino`](firmware/tanishq_os/tanishq_os.ino).
2. Open the sketch in the **Arduino IDE** (or PlatformIO) and select your **ESP32 Dev Module** board (30-pin WROOM-32 DevKit V1).
3. Install any required libraries referenced by the sketch: `Adafruit_GFX` and `Adafruit_SSD1306` (`SD`, `SPI`, and `Wire` are included with the ESP32 core).
4. Connect the board over USB Type-C and click **Upload**.

---

## Documentation & Media

Place enclosure blueprints, wiring photos, and UI demo GIFs in [`docs/assets/`](docs/assets/) and embed them here once uploaded.

---

## License

This project is released under the [MIT License](LICENSE) — Copyright (c) 2026 Tanishq Dipak Gohil.
