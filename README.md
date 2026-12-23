<div align="center">
  <img src="tanishq-os-mp3/docs/assets/hero.png" alt="Tanishq OS MP3 Player assembled render" width="100%">
  <p><sub>Assembled 90 × 60 × 18 mm matte PLA enclosure with recessed Tangara-style rotary wheel, raised OLED bezel, pill USB-C collar, and captive front-edge controls.</sub></p>

  <h1>Tanishq OS MP3 Player</h1>
  <p>A horizontal, open-source ESP32 handheld MP3 player with a custom monochrome OLED interface and parametric 3D-printed enclosure.</p>

  <p>
    <img src="https://img.shields.io/badge/MCU-ESP32_WROOM--32-1f2937?style=flat-square" alt="ESP32">
    <img src="https://img.shields.io/badge/Firmware-Arduino_/_C++-1f2937?style=flat-square" alt="Arduino / C++">
    <a href="https://wokwi.com/projects/458733317848013825"><img src="https://img.shields.io/badge/Wokwi-Live_Sim-2563eb?style=flat-square" alt="Wokwi Live Sim"></a>
    <a href="#hardware--enclosure-gallery"><img src="https://img.shields.io/badge/Enclosure-3D_Printable_STLs-4b5563?style=flat-square" alt="3D Printable STLs"></a>
    <a href="tanishq-os-mp3/LICENSE"><img src="https://img.shields.io/badge/License-MIT-4b5563?style=flat-square" alt="MIT License"></a>
  </p>

  <p>
    <a href="https://wokwi.com/projects/458733317848013825">
      <img src="https://img.shields.io/badge/Try_Live_in_Browser_(Wokwi)-0f172a?style=for-the-badge&logo=wokwi&logoColor=white" alt="Try Live in Browser (Wokwi)">
    </a>
  </p>
</div>

---

## Key Features

- **Interface:** Minimalist status header, dynamic scrollbar menu navigation, and a Now Playing screen with a real-time playback progress bar on a `0.96"` I2C SSD1306 OLED (`128 × 64`, `0x3C`).
- **Controls & Firmware:** Snapshot-based KY-040 rotary encoder reading to prevent directional scrolling errors, haptic feedback pulse triggers (`GPIO 4`), short-press sleep mode, and a long-press CRT shutdown/boot animation.
- **Enclosure:** `90 × 60 × 18 mm` parametric Fusion 360 shell (`2.0 mm` walls, `4.0 mm` corner fillets) with a raised OLED bezel (`1.8 × 1.0 mm`), recessed Tangara-style rotary wheel (`32.0 mm` OD + `1.6 mm` grip lip), pill-shaped USB-C collar (`10.2 × 4.0 mm`), and captive/locking front-edge power button and volume bar.

---

## Hardware & Enclosure Gallery

<div align="center">
  <img src="tanishq-os-mp3/docs/assets/exploded.png" alt="Tanishq OS MP3 Player exploded enclosure parts" width="100%">
  <p><sub>Exploded view: <code>Top_Cover</code>, <code>Bottom_Tray</code>, <code>Tangara_Wheel</code>, <code>Power_Button_Locking</code>, and <code>Volume_Bar_Locking</code>.</sub></p>
</div>

| Part | STL File | Notes |
| --- | --- | --- |
| **Bottom Tray** | [`bottom case.stl`](tanishq-os-mp3/hardware/enclosure/bottom%20case.stl) | `783048` battery retention ribs, `+X` 3.5 mm jack, `-X` MicroSD slot, M2 pilot holes (`1.8 mm`) |
| **Top Cover** | [`top case.stl`](tanishq-os-mp3/hardware/enclosure/top%20case.stl) | Raised OLED bezel, `34.4 × 1.6 mm` wheel pocket, `-Y` USB-C collar & button stop pockets |
| **Tangara Wheel** | [`wheel.stl`](tanishq-os-mp3/hardware/enclosure/wheel.stl) | `32.0 mm` OD + `1.6 mm` grip lip, `6.2 mm` bore for chopped KY-040 shaft |
| **Power Button** | [`power button.stl`](tanishq-os-mp3/hardware/enclosure/power%20button.stl) | Captive/locking round button (`5.2 mm` cap, `9.6 mm` internal flange) |
| **Volume Bar** | [`volume button.stl`](tanishq-os-mp3/hardware/enclosure/volume%20button.stl) | Captive/locking bar (`18.0 × 4.2 mm` cap, internal flange) |

> **Print Notes:** Matte PLA recommended, `0.2 mm` layer height (`0.16 mm` optional for wheel and locking buttons), 3 walls, 20% infill. Drop the captive button flanges into `Top_Cover` from the inside and verify clearance against the front-right M2 screw boss before tightening the shell.

---

## Hardware Overview

Core stack built around an **ESP32 WROOM-32 DevKit V1** (30-pin, USB-C), `0.96"` I2C OLED, chopped KY-040 rotary encoder, 3 tactile push buttons (`Vol+`, `Vol-`, `Power/Sleep`), PCM5102A I2S DAC with `3.5 mm` jack, MicroSD card module, TP4056 USB-C charger, and a `783048` Li-Po battery (`48 × 30 × 7.8 mm`).

- [Bill of Materials](tanishq-os-mp3/hardware/bom.md) — full part specifications, quantities, and fasteners
- [Wiring Guide & GPIO Pinout](tanishq-os-mp3/hardware/wiring-guide.md) — pin mappings derived from `tanishq_os.ino` and `diagram.json`
- [Enclosure Design & Print Guide](tanishq-os-mp3/hardware/enclosure/README.md) — tolerances, assembly order, and print settings

---

## Firmware & Dependencies

Open [`tanishq_os.ino`](tanishq-os-mp3/firmware/tanishq_os/tanishq_os.ino) (`TANISHQ OS v2.6.1`) in the Arduino IDE targeting **ESP32 Dev Module**.

**Required Libraries:**
- `Adafruit_GFX`
- `Adafruit_SSD1306`

**Built-in ESP32 Core Libraries:**
- `SD`
- `SPI`
- `Wire`

---

## Wokwi Simulation

Test the OLED UI, rotary encoder scrolling, volume overlay, and power/sleep states without physical hardware:

- **Browser:** [wokwi.com/projects/458733317848013825](https://wokwi.com/projects/458733317848013825)
- **Local (VS Code / CLI):** Configured via [`diagram.json`](tanishq-os-mp3/firmware/wokwi/diagram.json) and [`wokwi.toml`](tanishq-os-mp3/firmware/wokwi/wokwi.toml)

---

## Repository Structure

```text
tanishq-os-mp3/
├── LICENSE                         # MIT License
├── .gitignore                      # Ignores build/OS/Fusion temp files; tracks STLs/CAD
├── docs/
│   └── assets/
│       ├── hero.png                # Assembled studio render
│       └── exploded.png            # Exploded parts studio render
├── firmware/
│   ├── tanishq_os/
│   │   └── tanishq_os.ino          # Main ESP32 sketch (TANISHQ OS v2.6.1)
│   └── wokwi/
│       ├── diagram.json            # Wokwi circuit schematic
│       └── wokwi.toml              # Wokwi CLI / VS Code config
└── hardware/
    ├── bom.md                      # Bill of Materials
    ├── wiring-guide.md             # GPIO pinout table & safety notes
    ├── enclosure/
    │   ├── README.md               # Enclosure specs, STL table & print guide
    │   ├── bottom case.stl
    │   ├── top case.stl
    │   ├── wheel.stl
    │   ├── power button.stl
    │   └── volume button.stl
    └── models/                     # Drop-in folder for future .step / .3mf / .f3d exports
        ├── shell/
        ├── controls/
        └── fixtures/
```

---

## License

Released under the [MIT License](tanishq-os-mp3/LICENSE) — Copyright (c) 2026 Tanishq Dipak Gohil.
