# rgbled
A compact 2-layer PCB for controlling a **12V non-addressable RGB LED strip** using a **LuatOS AIRM2M ESP32-C3** module and three low-side **AO3400A** MOSFET channels. Designed for easy hand-soldering using `0805` SMD passives and THT modules.

<img width="640" height="460" alt="PCB Layout Preview" src="https://github.com/user-attachments/assets/046d2a90-1173-4972-9513-c191edf8b3cc" />

---

## Project Status

- [x] Schematic & 2-layer PCB layout completed (EasyEDA)
- [x] DRC & pinout verification completed
- [ ] Bare PCB fabrication order
- [ ] Hand soldering & assembly
- [ ] Firmware development
- [ ] Load & thermal testing

---

## Hardware Overview

- **Microcontroller:** LuatOS AIRM2M ESP32-C3
- **Power Supply:** 12V DC input, stepped down via a **Mini360** DC-DC buck converter module to power the ESP32-C3
- **Power Filtering:** 330 µF 16V Low-ESR electrolytic capacitor (THT) + 100 nF 50V ceramic capacitor (`0805`) on the buck converter output
- **Switching Stage:** 3× **AO3400A** N-channel Logic-Level MOSFETs (`SOT-23`), driven directly from 3.3V ESP32-C3 GPIOs
- **PCB Specs:** 2-layer FR-4, 1.6 mm thickness, 1 oz copper, mounting holes included

### Design Notes
- **Direct 3.3V Gate Drive:** Each MOSFET channel includes a **220 Ω** series gate resistor to limit GPIO inrush current during PWM switching and a **10 kΩ** pull-down resistor to keep the channels off during boot/reset.
- **Hand-Soldering Friendly:** All SMD components use `0805` and `SOT-23` footprints for straightforward manual assembly without a stencil or hot air rework station.

---

## Pinout

| ESP32-C3 Pin | Channel | Function |
| :--- | :--- | :--- |
| `GPIO2` | Blue (B) | Low-side MOSFET gate |
| `GPIO3` | Red (R) | Low-side MOSFET gate |
| `GPIO10` | Green (G) | Low-side MOSFET gate |

---

## Bill of Materials (BOM)

Parts list for manual assembly:

| Component | Value / Part | Package | Qty | Notes |
| :--- | :--- | :--- | :---: | :--- |
| MCU Board | LuatOS AIRM2M ESP32-C3 | Module (THT) | 1 | Mount via 2.54 mm pin headers |
| DC-DC Buck | Mini360 | Module (THT) | 1 | Adjust output to 3.3V/5V before soldering |
| MOSFETs (R, G, B) | AO3400A | SOT-23 | 3 | N-ch, 30V, 5.7A (Logic-level) |
| Gate Resistors | 220 Ω (±1%) | 0805 | 3 | Limits GPIO switching current |
| Pull-down Resistors | 10 kΩ (±1%) | 0805 | 3 | Prevents floating gates on boot |
| Decoupling Cap | 100 nF 50V X7R | 0805 | 1 | High-frequency noise filtering |
| Bulk Cap | 330 µF 16V | THT | 1 | Output buffer for Mini360 |
| Connectors | Screw Terminals / Pin Headers | THT | 2 | 12V power input & 4-pin RGB output |

---

## Firmware

*Firmware is not yet implemented.*  
Planned features:
- High-frequency hardware PWM on `GPIO2`, `GPIO3`, and `GPIO10` for flicker-free dimming
- Gamma correction for smooth color transitions
- Wireless control interface over Wi-Fi / ESP-NOW

---

## Repository Structure

```text
├── hardware/
│   ├── schematic.pdf      # Circuit schematic
│   ├── gerber.zip         # PCB fabrication files
│   └── source/            # EasyEDA project source files
├── firmware/              # Upcoming ESP32-C3 firmware
└── LICENSE                # Project license
