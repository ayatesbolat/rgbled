# rgbled
A compact 2-layer PCB for controlling a **12V non-addressable (analog) RGB LED strip** using a **LuatOS AIRM2M ESP32-C3** module and three low-side **AO3400A** MOSFET channels.

> *Placeholder for 3D PCB render / finished assembly photo*  
> <img width="640" height="460" alt="Снимок экрана 2026-11-27 205710" src="https://github.com/user-attachments/assets/046d2a90-1173-4972-9513-c191edf8b3cc" />


---

## Project Status

* [x] Schematic & 2-layer PCB layout completed (EasyEDA)
* [x] DRC & pinout verification completed
* [ ] PCB manufacturing order (JLCPCB)
* [ ] Manual assembly & soldering (SMD + THT)
* [ ] Firmware development (PWM dimming, Wi-Fi / color control)
* [ ] Load & thermal testing

---

## Hardware Overview

* **Microcontroller:** LuatOS AIRM2M ESP32-C3
* **Power Supply:** 12V DC input, stepped down via a **Mini360** DC-DC buck converter module to power the ESP32-C3
* **Power Filtering:** 330 µF 16V electrolytic capacitor (THT) + 100 nF 50V ceramic capacitor (`0805`) on the buck converter output
* **Switching Stage:** 3× **AO3400A** N-channel Logic-Level MOSFETs (`SOT-23`, 30V, 5.7A, $R_{DS(on)} \le 48\text{ m}\Omega$ at $V_{GS} = 2.5\text{V}$), driven directly from 3.3V ESP32-C3 GPIOs
* **PCB Specs:** 2-layer FR-4, 1.6 mm thickness, 1 oz copper, mounting holes included

### Design Notes
* **Direct 3.3V Gate Drive:** Each MOSFET channel includes a **220 Ω** (`0805`) series gate resistor to limit GPIO inrush current during PWM switching and a **10 kΩ** (`0805`) pull-down resistor to keep the channels off during boot/reset.
* **Thermal & High-Current Routing:** Each MOSFET drain (`Pin 3`) is connected via `Direct Connect` to a **675 × 75 mil** (~17.1 × 1.9 mm) copper pour for heat dissipation, rated comfortably for up to 3A continuous per channel (with headroom for brief spikes up to 5A). Polygon clearance is set to **15 mil**.

---

## Pinout

| ESP32-C3 Pin | Channel | Function |
| :--- | :--- | :--- |
| `GPIO2` | Blue (B) | Low-side MOSFET gate (PWM) |
| `GPIO3` | Red (R) | Low-side MOSFET gate (PWM) |
| `GPIO4` | Green (G) | Low-side MOSFET gate (PWM) |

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
| Connectors | [Terminal blocks / JST] | THT | [N] | 12V power input & 4-pin RGB output |

---

## Firmware

*Firmware is not yet implemented.*  
Planned features:
* High-frequency hardware PWM (`LEDC`) on `GPIO2`, `GPIO3`, and `GPIO4` for flicker-free dimming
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
