# rgbled
A compact 2-layer PCB for controlling a **12V non-addressable  RGB LED strip** using a **LuatOS AIRM2M ESP32-C3** module and three low-side **AO3400A** MOSFET channels.

> *Placeholder for 3D PCB render / finished assembly photo*  
> <img width="640" height="460" alt="Снимок экрана 2026-11-27 205710" src="https://github.com/user-attachments/assets/046d2a90-1173-4972-9513-c191edf8b3cc" />


---

## Project Status

* [x] Schematic & 2-layer PCB layout completed (EasyEDA)
* [x] DRC & pinout verification completed
* [ ] PCB manufacturing order 
* [ ] Manual assembly & soldering 
* [ ] Firmware development 
* [ ] Load & thermal testing

---

## Hardware Overview

* **Microcontroller:** LuatOS AIRM2M ESP32-C3
* **Power Supply:** 12V DC input, stepped down via a **Mini360** DC-DC buck converter module to power the ESP32-C3
* **Power Filtering:** 330 µF 16V electrolytic capacitor (THT) + 100 nF 50V ceramic capacitor  on the buck converter output
* **Switching Stage:** 3× **AO3400A** N-channel Logic-Level MOSFETs, driven directly from 3.3V ESP32-C3 GPIOs
* **PCB Specs:** 2-layer FR-4, 1.6 mm thickness, 1 oz copper, mounting holes included

### Design Notes
* **Direct 3.3V Gate Drive:** Each MOSFET channel includes a **220 Ω** series gate resistor to limit GPIO inrush current during PWM switching and a **10 kΩ**  pull-down resistor to keep the channels off during boot/reset.


---

## Pinout

| ESP32-C3 Pin | Channel | Function |
| :--- | :--- | :--- |
| `GPIO2` | Blue (B) | Low-side MOSFET gate |
| `GPIO3` | Red (R) | Low-side MOSFET gate  |
| `GPIO4` | Green (G) | Low-side MOSFET gate  |

---

## Bill of Materials (BOM)

| Component | Value / Part | Package | Qty | LCSC / Notes |
| :--- | :--- | :--- | :---: | :--- |
| MCU Board | LuatOS AIRM2M ESP32-C3 | Module (THT) | 1 | — |
| DC-DC Buck | Mini360 | Module (THT) | 1 | Steps down 12V input |
| MOSFETs (R, G, B) | AO3400A | SOT-23 | 3 | `C20917` (N-ch, 30V, 5.7A) |
| Gate Resistors | 220 Ω (±1%) | 0805 | 3 | `C17557` |
| Pull-down Resistors | 10 kΩ (±1%) | 0805 | 3 | `C17414` |
| Decoupling Cap | 100 nF 50V X7R | 0805 | 1 | `C49678` |
| Bulk Cap | 330 µF 16V | THT | 1 | Output buffer for Mini360 |
| Connectors | THT | [N] | 12V power input & 4-pin RGB output |

---

## Firmware

*Firmware is not yet implemented.*  
Planned features:
* High-frequency hardware PWM on `GPIO2`, `GPIO3`, and `GPIO4` for flicker-free dimming
* Gamma correction for smooth color transitions
* Wireless control interface over Wi-Fi / ESP-NOW

---

## Repository Structure

```text
├── hardware/
│   ├── schematic.pdf      # Circuit schematic
│   ├── gerber.zip         # Manufacturing files
│   └── bom.csv            # Bill of Materials
├── firmware/              # Upcoming ESP32-C3 firmware
└── images/                # PCB renders and build photos
