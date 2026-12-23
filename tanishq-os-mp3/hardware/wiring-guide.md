# Wiring Guide & GPIO Pinout

This document maps every connection derived directly from:

- Firmware: [`../firmware/tanishq_os/tanishq_os.ino`](../firmware/tanishq_os/tanishq_os.ino) (`TANISHQ OS v2.6.1`)
- Wokwi Simulation: [`../firmware/wokwi/diagram.json`](../firmware/wokwi/diagram.json) · [Open live in Wokwi](https://wokwi.com/projects/458733317848013825)

---

## Complete GPIO Pinout Table

| Peripheral | Module Pin | ESP32 Pin | Firmware Constant / Wokwi ID | Mode / Bus | Notes |
| --- | --- | --- | --- | --- | --- |
| **0.96" I2C OLED (SSD1306, `0x3C`)** | `VCC` | `3V3` | `oled:VCC` | Power | Regulated 3.3 V |
| **0.96" I2C OLED (SSD1306, `0x3C`)** | `GND` | `GND` | `oled:GND` (`GND.1`) | Ground | Common ground |
| **0.96" I2C OLED (SSD1306, `0x3C`)** | `SDA` | `GPIO 21` (`D21`) | `oled:SDA` | I2C Data | Default ESP32 `Wire` SDA |
| **0.96" I2C OLED (SSD1306, `0x3C`)** | `SCL` | `GPIO 22` (`D22`) | `oled:SCL` | I2C Clock | Default ESP32 `Wire` SCL |
| **KY-040 Rotary Encoder** | `VCC` / `+` | `3V3` | `encoder:VCC` | Power | Common 3.3 V logic rail |
| **KY-040 Rotary Encoder** | `GND` | `GND` | `encoder:GND` (`GND.1`) | Ground | Common ground |
| **KY-040 Rotary Encoder** | `CLK` | `GPIO 32` (`D32`) | `CLK` / `encoder:CLK` | `INPUT_PULLUP` | Snapshot-based direction reading |
| **KY-040 Rotary Encoder** | `DT` | `GPIO 33` (`D33`) | `DT` / `encoder:DT` | `INPUT_PULLUP` | Snapshot-based direction reading |
| **KY-040 Rotary Encoder** | `SW` | `GPIO 25` (`D25`) | `SW` / `encoder:SW` | `INPUT_PULLUP` | Short press: select/play-pause; long press (>1 s): home menu |
| **Button: Vol+** | Pin 1 | `GPIO 26` (`D26`) | `VOL_UP` / `btn_vol_up:1.l` | `INPUT_PULLUP` | Active-LOW (`volume += 5`, shows overlay) |
| **Button: Vol+** | Pin 2 | `GND` | `btn_vol_up:2.l` (`GND.1`) | Ground | Tie to common ground |
| **Button: Vol-** | Pin 1 | `GPIO 27` (`D27`) | `VOL_DN` / `btn_vol_dn:1.l` | `INPUT_PULLUP` | Active-LOW (`volume -= 5`, shows overlay) |
| **Button: Vol-** | Pin 2 | `GND` | `btn_vol_dn:2.l` (`GND.1`) | Ground | Tie to common ground |
| **Button: Power / Sleep** | Pin 1 | `GPIO 14` (`D14`) | `POWER_BTN` / `btn_power:1.l` | `INPUT_PULLUP` | Short press: sleep mode; long press (>1 s): CRT shutdown/boot animation |
| **Button: Power / Sleep** | Pin 2 | `GND` | `btn_power:2.l` (`GND.2`) | Ground | Tie to common ground |
| **MicroSD Card Module** | `CS` | `GPIO 5` (`D5`) | `SD_CS` / `sd:CS` | SPI CS | Passed to `SD.begin(SD_CS)` |
| **MicroSD Card Module** | `SCK` | `GPIO 18` (`D18`) | `sd:SCK` | SPI Clock | Default ESP32 VSPI SCK |
| **MicroSD Card Module** | `MISO` | `GPIO 19` (`D19`) | `sd:MISO` | SPI Data In | Default ESP32 VSPI MISO |
| **MicroSD Card Module** | `MOSI` | `GPIO 23` (`D23`) | `sd:MOSI` | SPI Data Out | Default ESP32 VSPI MOSI |
| **MicroSD Card Module** | `VCC` | `3V3` | `sd:VCC` | Power | Check your physical breakout if it requires 5 V via an onboard regulator |
| **MicroSD Card Module** | `GND` | `GND` | `sd:GND` (`GND.2`) | Ground | Common ground |
| **Haptic Motor** *(LED in Wokwi)* | Signal / `A` | `GPIO 4` (`D4`) | `MOTOR_PIN` / `motor_led:A` | `OUTPUT` | 25 ms `HIGH` pulse on input (`triggerHaptic()`) |
| **Haptic Motor** *(LED in Wokwi)* | `GND` / `C` | `GND` | `motor_led:C` (`GND.2`) | Ground | Use a transistor/MOSFET driver + flyback diode for a physical vibration motor |

> **Button mapping & enclosure placement note:** In `tanishq_os.ino` and `diagram.json`, the two buttons on `GPIO 26` and `GPIO 27` are implemented as **Vol+** (`VOL_UP`) and **Vol-** (`VOL_DN`). In the parametric Fusion 360 enclosure (`Mp3_Player.py`), there are **no front-face tactile buttons** — `Vol+`/`Vol-` are actuated by the front-edge (`-Y`) captive **`Volume_Bar_Locking`** (`18.0 × 4.2 mm` cap) and `Power / Sleep` by **`Power_Button_Locking`** (`5.2 mm` cap, `9.6 mm` internal flange).

---

## Hardware-Only Power & Audio Modules (Not in Wokwi Simulation)

The following components are part of the physical handheld build but are **not yet wired** in `diagram.json` or assigned pins in `tanishq_os.ino` v2.6.1:

| Peripheral | Module Pin | Connection | Notes |
| --- | --- | --- | --- |
| **PCM5102A I2S DAC** | `BCK` / `LCK` / `DIN` | Unassigned in v2.6.1 sketch | Add your chosen I2S GPIOs when integrating audio decoding |
| **PCM5102A I2S DAC** | `VCC` / `GND` | `3V3` or `5V` / `GND` | Check your specific PCM5102A board regulator marking |
| **TP4056 Charger** | `B+` / `B-` | **783048 Li-Po** `+` / `-` | Double-check polarity before connecting the battery |
| **TP4056 Charger** | `OUT+` / `OUT-` | System power rail / switch | Feeds the ESP32 power input |

---

## Required Arduino Libraries

From `#include` directives in `tanishq_os.ino`:

- `Adafruit_GFX`
- `Adafruit_SSD1306`
- `SD` (built-in ESP32 Arduino core)
- `SPI` (built-in ESP32 Arduino core)
- `Wire` (built-in ESP32 Arduino core)

---

## Assembly & Safety Notes

1. **Test in Wokwi first:** Verify UI navigation, encoder direction, volume overlay, and power/sleep behavior before soldering.
2. **Test-fit captive button clearances:** Verify the internal flanges on `Power_Button_Locking` (`9.6 mm`) and `Volume_Bar_Locking` clear the front-right M2 corner screw boss and internal stop pockets inside `Top_Cover` before closing the shell — printing a quick test slice is recommended.
3. **Drive the physical haptic motor safely:** In Wokwi, `motor_led` connects directly to `GPIO 4`. On real hardware, drive a vibration motor through a low-side NPN transistor or logic-level MOSFET with a flyback diode so you don't overload the ESP32 GPIO pin.
4. **Keep a single common ground (`GND`)** across the ESP32, OLED, encoder, buttons, MicroSD module, haptic driver, and PCM5102A DAC to minimize audio noise.
5. **Insulate exposed solder joints** with Kapton tape or heat-shrink tubing, especially around the **783048 Li-Po battery**.
6. **Pre-flight continuity check:** Use a multimeter to confirm there are no shorts between `3V3`, `5V`/`VBUS`, `B+`, and `GND` before powering the build from the battery.
