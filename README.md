# openSPA — 2003–2011 Saab 9-3 (9440) Saab Parking Assistance Protocol & Specification

<p>
  <a href="https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD"><img src="https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white" alt="Donate via PayPal" /></a>
  <a href="#table-of-contents"><img src="https://img.shields.io/badge/Docs-Table_of_Contents-1f6feb?style=for-the-badge" alt="Table of Contents" /></a>
  <a href="include/open_spa.h"><img src="https://img.shields.io/badge/C99_Header-open__spa.h-238636?style=for-the-badge" alt="C99 Reference Header" /></a>
  <a href="images/ng93_bus_architecture.jpg"><img src="https://img.shields.io/badge/Bus_Diagram-Click_to_Zoom-8957e5?style=for-the-badge" alt="Zoomable Bus Architecture Diagram" /></a>
  <a href="https://github.com/jbsanderson92/openLAN93ng"><img src="https://img.shields.io/badge/Suite-27_Open_Specs-30363d?style=for-the-badge" alt="openLAN93ng 27-Repo Suite" /></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-MIT-d29922?style=for-the-badge" alt="MIT License" /></a>
</p>

> ### A Quick Note From My Workbench
>
> Hey everyone — if you've ever chased a weird electrical gremlin on a 2003–2011 Saab 9-3, stared at a dead module wishing these networks weren't locked inside a black box, or wanted to build your own hardware for this platform, you already know why I started mapping all of this out. Every bitfield, memory table, pinout, and C99 header across these 27 `open*` repositories came out of hundreds of late nights and 3 AM sessions in the garage and at the bench—probing harnesses, logging CAN frames one switch press at a time, and buying spare modules from salvage yards so the Saab community never loses these cars to undocumented electronics.
>
> Everything here is 100% free and open-source—no paywalls, no gatekeeping, just the real numbers. If these specs saved your weekend, helped you rescue a car, or gave your own build a head start, please consider tossing a few bucks into the tip jar below. It goes straight toward coffee, spare bench modules, test leads, and keeping more 3 AM Saab projects coming. Seriously—thank you for reading, tinkering, and helping keep these cars on the road.
>
> [![Donate via PayPal](https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white)](https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD)

---

Open-source, clean-room technical specification for the **Saab Parking Assistance (`SPA`)** ultrasonic rear obstacle detection module on the **2003–2011 Saab 9-3 (`9440`)** (`SW Rev. 12782474 AA` & `12787795 VA`, Freescale `HCS12`, I-Bus `0x25B` / `0x65B`). Defines `0x500` ultrasonic distance/bargraph and `0x183` acoustic chime request broadcasts, all `15` verified `$1A` live-data DIDs, `2` `$AE` (`DeviceControl`) actuators, and the verified HCS12 SPS flash memory map (`0x000500` RAM loader, `0x001000` & `0x00DEC0` app regions, `rd34_size = 0` / `td36_sub = 0x00` GBF-stream quirk, `128 B` chunks, and opaque `$27` security ID `0xFF00`).

> [!CAUTION]
> **Safety & Hardware Note:** This specification is provided "as is" without warranty of any kind; use at your own risk. Ultrasonic parking aid telemetry is a supplemental maneuvering aid only and cannot detect all low, thin, or moving obstacles. Always visually inspect behind the vehicle when reversing and maintain battery voltage `>= 12.2 V` during GMLAN programming.

---

## Vehicle Network Architecture Diagram (Click to Blow Up / Zoom)

<p align="center">
  <a href="images/ng93_bus_architecture.jpg">
    <img src="images/ng93_bus_architecture.jpg" alt="Saab 9-3 (9440) Complete P-Bus, I-Bus, and O-Bus Vehicle Network Architecture Diagram" width="100%" />
  </a>
  <br />
  <sub><b>Saab 9-3 (9440) Master Vehicle Bus Architecture (<code>P-BUS</code> · <code>I-BUS</code> · <code>O-BUS</code>)</b> — <a href="images/ng93_bus_architecture.jpg"><b>Click the diagram (or click here) to open the full-resolution zoomable view</b></a></sub>
</p>

---

## Table of Contents

- [Vehicle Network Architecture Diagram (Click to Blow Up / Zoom)](#vehicle-network-architecture-diagram-click-to-blow-up--zoom)
- [1. System Architecture & Node Identity](#1-system-architecture--node-identity)
- [2. HCS12 SPS Flash Memory Map & GBF-Stream Quirk (`12782474 AA` / `12787795 VA`)](#2-hcs12-sps-flash-memory-map--gbf-stream-quirk-12782474-aa--12787795-va)
  - [2.1 Detailed Segment Layout & `rd34_size = 0` / `td36_sub = 0x00` Wire Quirk](#21-detailed-segment-layout--rd34_size--0--td36_sub--0x00-wire-quirk)
- [3. I-Bus Broadcast Frames (`0x500` & `0x183`)](#3-i-bus-broadcast-frames-0x500--0x183)
- [4. GMLAN Diagnostics (`0x25B` → `0x65B` / `0x55B`)](#4-gmlan-diagnostics-0x25b--0x65b--0x55b)
  - [4.1 Verified `$1A` Live-Data & Identification DIDs (`15` Entries)](#41-verified-1a-live-data--identification-dids-15-entries)
  - [4.2 Verified `$AE` (`DeviceControl`) Actuators (`2` Entries)](#42-verified-ae-devicecontrol-actuators-2-entries)
- [5. Platform-Agnostic C99 Reference Implementation](#5-platform-agnostic-c99-reference-implementation)
- [6. Saab 9-3 (9440) Open-Source Ecosystem](#6-saab-9-3-9440-open-source-ecosystem)
- [7. Support, Legal Notice & Disclaimer](#7-support-legal-notice--disclaimer)

---

## 1. System Architecture & Node Identity

Mounted in the rear luggage compartment, the `SPA` excites and samples four rear bumper ultrasonic transducers when reverse gear is engaged (`0x370` / `0x380` / `0x230`), broadcasting obstacle proximity (`0x500`) and variable-cadence rear chime commands (`0x183`) to `ICM`/`SID`/`EHU`/`MIU`.

| Parameter | Value |
| :--- | :--- |
| **Module / Folder ID** | `SPA` (`09_SPA`, Diagnostic Address `0x61`) |
| **MCU Architecture** | **Freescale `HCS12`** (16-bit Big-Endian, internal flash + RAM flash driver) |
| **Verified Software PNs** | **`12782474 AA`** (`ECU_5460`) & **`12787795 VA`** (`ECU_57`) |
| **Physical Bus** | **I-Bus** (`33.333 kbps` GMLAN SWCAN + `0x100` HVWU, 11-bit standard IDs) |
| **GMLAN Diagnostics** | Physical RX **`0x25B`** → USDT **`0x65B`**, UUDT **`0x55B`**; Functional **`0x101`** |
| **I-Bus Broadcasts** | **`0x500`** (distance / sensor bargraph & SID status), **`0x183`** (rear acoustic chime cadence) |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 2. HCS12 SPS Flash Memory Map & GBF-Stream Quirk (`12782474 AA` / `12787795 VA`)

| SPS Package | Part Number | Bus & CAN IDs (`TX` / `RX`) | Diag Addr | Protocol | Chunk (B) | `$27` Algo ID | Segments (Order: Role @ Base, Size) |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| `SPA_12782474AA_SPS` | **`12782474AA`** | `I-BUS` (`0x25B` / `0x65B`) | `0x61` | `HCS12_GBF_STREAM` | `128` | **`0xFF00`** | `M0` utility (`881 B`); `M2` driver @ `0x000500` (`542 B`); `M1` app @ `0x001000` (`50343 B`); `M1` app @ `0x00DEC0` (`60 B`) |
| `SPA_12787795VA_SPS` | **`12787795VA`** | `I-BUS` (`0x25B` / `0x65B`) | `0x61` | `HCS12_GBF_STREAM` | `128` | **`0xFF00`** | `M0` utility (`881 B`); `M2` driver @ `0x000500` (`542 B`); `M1` app @ `0x001000` (`49877 B`); `M1` app @ `0x00DEC0` (`60 B`) |

### 2.1 Detailed Segment Layout & `rd34_size = 0` / `td36_sub = 0x00` Wire Quirk
1. **Programming Speed & Entry:** `00_MOD5375_DDI3.bin` (`43` Type-C steps, `max_msg_bytes = 134`) contains zero `$A5 $02` high-speed requests; programming stays at **`33.333 kbps` SWCAN** following functional `0x101 [FE 02 A5 01]` → `0x65B [01 E5]` and `0x101 [FE 02 A5 03]`, then unlocks post-`$A5` `$27` Level `0x01` using opaque GM security algorithm **`0xFF00`** (`utility_sec_byte = 0x01`).
2. **Segment Map:**
   - **Module 2 (`loader.bin`, `12798818`):** `542 B` (`0x021E`) HCS12 RAM flash driver loaded at **`0x000500`–`0x00071D`** (`20 B` GBF header `csum = 0x16AB`).
   - **Module 1 (`app`, 2 regions, `28 B` GBF header):**
     - Region 0: **`0x001000`** (`50,343 B` on `12782474 AA`; `49,877 B` on `12787795 VA`) — main SPA application & ultrasonic DSP routines.
     - Region 1: **`0x00DEC0`–`0x00DEFB`** (`60 B`) — upper configuration/vector descriptor table (resident bootloader above `0xE000` preserved).
3. **`rd34_size = 0` & `td36_sub = 0x00` GBF-Stream Quirk:**
   - Both `RequestDownload` (`$34`) steps send a **6-byte zero-size request** `34 00 00 00 00 00` (`xfer_base = 0`, `rd34_size = 0`, `rd34_size_bytes = 4`).
   - Unlike `ACC`/`REC` (`$36 80`), `SPA`'s `$B0` transfer step leaves `td36_sub = 0x00` with `4` stream-offset address bytes (`134 - 2 - 4 = 128 B` payload chunks): Packet #1 transmits `[36 00 00 00 00 00 <20B or 28B GBF header>]` so the resident bootloader parses the embedded GBF region descriptors (`0x000500` or `0x001000` + `0x00DEC0`) directly from the stream!

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 3. I-Bus Broadcast Frames (`0x500` & `0x183`)

| CAN ID | DLC | Period / Trigger | Role & Consumers | Signal Summary |
| :--- | :---: | :---: | :--- | :--- |
| **`0x500`** | `4` | `100 ms` active / `1000 ms` idle | **SPA Distance & System Status** (`ICM2`, `SID`, `ACC`, `MIU`) | `b0`: SPA state (`ON` / `OFF` / trailer inhibit / fault → SID Icons `97..100`); `b1..b3`: outer-left, inner-left, inner-right, outer-right obstacle range zones (`0..255 cm` / bargraph steps) |
| **`0x183`** | `3` | Event / cadence | **SPA Rear Acoustic Chime Request** (`ICM2` / `EHU` rear speaker chime generator) | `b0`: tone enable & frequency band; `b1`: repetition cadence (`1..8 Hz` intermittent → solid tone `< 30 cm`); `b2`: attenuation/volume |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 4. GMLAN Diagnostics (`0x25B` → `0x65B` / `0x55B`)

### 4.1 Verified `$1A` Live-Data & Identification DIDs (`15` Entries)

| Service | DID / PID | Parameter Name | Byte.Bit | Width (b) | Sign | Scaling / Decode | Unit |
| :---: | :---: | :--- | :---: | :---: | :---: | :--- | :---: |
| `0x1A` | **`0x90`** | Vehicle Identification Number (VIN) | `0.0` | `136` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x97`** | System Name / Engine Type | `0.0` | `128` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0xC1`** | Hardware Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xCB`** | End Model Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xC2`** | Software Module Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xCC`** | Base Model Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xDB`** | Calibration Alpha Code | `0.0` | `16` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x99`** | Programming Date | `0.0` | `32` | `U` | `bcd_date` | — |
| `0x1A` | **`0x98`** | Repair Shop / Tester Serial | `0.0` | `80` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x9A`** | Diagnostic Data / State | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0xB0`** | ECU GMLAN Diagnostic Address | `0.0` | `8` | `U` | `hex` | — |
| `0x1A` | **`0x92`** | ECU Supplier Code ($92) | `0.0` | `72` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0xB2`** | ECU Manufacturing Data ($B2) | `0.0` | `40` | `U` | `hex` | — |
| `0x1A` | **`0xD1`** | ECU Software Version ($D1) | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0xDC`** | Base Calibration Alpha Code ($DC) | `0.0` | `16` | `U` | ASCII / Hex string | — |

### 4.2 Verified `$AE` (`DeviceControl`) Actuators (`2` Entries)

| CPID | Actuator / Control Function | `param_len` | Activate Bytes | Release Bytes | Session | `$27` Gate | `0x3E` Keep-Alive |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **`0x10`** | SPA Parking Assist Constant Chime Test | `1` | `0x01` | `0x00` | `0x10:0x02` | No | `2000 ms` |
| **`0x10`** | SPA Parking Assist Distance Tone Test | `1` | `0x02` | `0x00` | `0x10:0x02` | No | `2000 ms` |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 5. Platform-Agnostic C99 Reference Implementation

See [`include/open_spa.h`](include/open_spa.h) for the standalone C99 header.

```c
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define SPA_DIAG_RX_ID       0x25Bu
#define SPA_DIAG_TX_ID       0x65Bu
#define SPA_UUDT_TX_ID       0x55Bu
#define SPA_IBUS_CHIME_ID    0x183u
#define SPA_IBUS_DIST_ID     0x500u
#define SPA_FLASH_CHUNK_LEN  128u

typedef struct {
    uint8_t status_flags;
    uint8_t zone_left_outer;
    uint8_t zone_center;
    uint8_t zone_right_outer;
    bool    active_reverse;
    bool    fault_active;
} spa_status_t;

static inline bool spa_decode_0x500(const uint8_t *d, uint8_t dlc, spa_status_t *out) {
    if (!d || !out || dlc < 4u) return false;
    out->status_flags     = d[0];
    out->active_reverse   = (d[0] & 0x01u) != 0u;
    out->fault_active     = (d[0] & 0x80u) != 0u;
    out->zone_left_outer  = d[1];
    out->zone_center      = d[2];
    out->zone_right_outer = d[3];
    return true;
}

static inline void spa_build_rd34_zero(uint8_t pdu[6]) {
    memset(pdu, 0, 6u);
    pdu[0] = 0x34u; /* SPA quirk: 6-byte $34 with dfi=0x00 and 4-byte size=0 */
}
```

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 6. Saab 9-3 (9440) Open-Source Ecosystem

This specification is part of the **openLAN93ng** clean-room vehicle network documentation suite (27 public repositories):

| Repository | Target Module / Specification | Bus(es) | Focus |
| :--- | :--- | :---: | :--- |
| **[`openLAN93ng`](https://github.com/jbsanderson92/openLAN93ng)** | Master Vehicle Network & Diagnostic Guide | P + I + O + HPD | Topology, Tech 2 / CANdi architecture, GMLAN timing, `$27` flow & full CAN signal matrix |
| **[`openICM2`](https://github.com/jbsanderson92/openICM2)** | Infotainment Control Module 2 (`12782531 AA`) | P + I + O + HPD | Dual-bus gateway, `0x310` customization, `0x535` fuel & Virtual O-Bus coexistence |
| **[`openSID`](https://github.com/jbsanderson92/openSID)** | Saab Information Display (`SID` / `SID-HPD`) | I-Bus + HPD | Pre-MOST `0x241` I-Bus SID & `115.2 kbps` differential UART `SID-HPD` display protocol |
| **[`openCIM`](https://github.com/jbsanderson92/openCIM)** | Column Integration Module (`12842079 AA`) | P + I | P/I gateway, `M16C` 3-bank CRC, `93LC66A` NVM architecture, SAS `0x130` & stalks |
| **[`openECU`](https://github.com/jbsanderson92/openECU)** | Trionic 8 Engine Control Module (`55569581`) | P-Bus | Dual-`MC68332` T8 telemetry, `0x301` boost, `$23` SRAM / Mode `$01` polling & `$AE` CPIDs |
| **[`openTCM`](https://github.com/jbsanderson92/openTCM)** | Aisin `AW55-50SN` / `AF40` TCM (`55560822 AA`) | P-Bus | `SH7055` 512 KB map, `0x070000` shift/TCC calibration spec, `0x020B60` checksum & Module-03 flash |
| **[`openTCS`](https://github.com/jbsanderson92/openTCS)** | ABS / TCS / ESP Stability Module (`0x243`) | P-Bus | `0x280` wheel speeds, `0x380`/`0x091` brake/ESP telemetry & `0x210`/`0x310` ESP-OFF handshake |
| **[`openEHPS`](https://github.com/jbsanderson92/openEHPS)** | Electro-Hydraulic Power Steering (`0x244`) | P-Bus | Vehicle-speed & steering-angle pump current/RPM regulation & 15 `$1A` DIDs |
| **[`openAHL`](https://github.com/jbsanderson92/openAHL)** | Automatic Headlamp Leveling / AFL (`0x249`) | P-Bus | Bi-Xenon axle height & steering swivel telemetry, `CPID 0x01` (`0x0102` release) & `$3B` coding |
| **[`openRDCM`](https://github.com/jbsanderson92/openRDCM)** | Haldex XWD Rear Diff & `SCM` (`0x24F` / `0x7E3`) | P-Bus | XWD clutch / eLSD hydraulic pressure telemetry, 17+17 `$1A` DIDs & `$3B` coding |
| **[`openBCM`](https://github.com/jbsanderson92/openBCM)** | Body Control Module (`12779988 AA`) | I + P | Exterior lamps `0x300`, blink master `0x211`, RTC `0x520`, active-low `0xFF` `$AE` release & 20 `$3B` |
| **[`openMIU`](https://github.com/jbsanderson92/openMIU)** | Main Instrument Unit (`12763132 AA`) | I-Bus | Cluster gauges, odometer `0x450`, `0x535` `2.6 mL/tick` fuel integration, 8 `$AE` & 67 `$3B` |
| **[`openUEC`](https://github.com/jbsanderson92/openEUC)** | Underhood Electrical Center (`12783250 BE`) | I-Bus | Front lamps `0x370`, 4-stage `78K0` output pipeline, 20 `$AE` (`$AE F0` reset) & 13 `$3B` |
| **[`openREC`](https://github.com/jbsanderson92/openREC)** | Rear Electrical Center (`12772126 AE`) | I-Bus | Rear lamps/brake `0x380`, `PROFET` PWM banks, 22 `$AE` (`$AE F0` reset) & 4 `$3B` |
| **[`openACC`](https://github.com/jbsanderson92/openACC)** | Automatic Climate Control (`12758248 CA`) | I-Bus | `0x310` `DLC=7` getters, auto heated-seat engine (`0x070` SRS), `0x400`/`0x545` & 63-entry `$AE` table |
| **[`openDDM`](https://github.com/jbsanderson92/openDDM)** | Driver Door Module (`12772005 BA`) | I-Bus | Master window/mirror/lock arbitration `0x320`, 30 `$1A` DIDs, 15 `$AE` CPIDs & SPS map |
| **[`openPDM`](https://github.com/jbsanderson92/openPDM)** | Passenger Door Module (`12772004 BA`) | I-Bus | Passenger window/curb-mirror/lock status `0x330`, 30 `$1A` DIDs, 15 `$AE` CPIDs & SPS map |
| **[`openRDM`](https://github.com/jbsanderson92/openRDM)** | Rear Left & Right Door Modules (`0x24A` / `0x24B`) | I-Bus | `RLDM` (`0x340`) & `RRDM` (`0x350`) anti-pinch window/lock nodes, 31/30 DIDs & 6 `$AE` CPIDs |
| **[`openDSM`](https://github.com/jbsanderson92/openDSM)** | Driver & Passenger Seat Modules (`0x244` / `0x25A`) | I-Bus | Memory/power seat hall positioning, `AC3=0x20` 2-byte `$34` SPS quirk & 10 `$AE` motor CPIDs |
| **[`openSPA`](https://github.com/jbsanderson92/openSPA)** | Saab Parking Assistance (`12782474 AA`) | I-Bus | *(This repository)* HCS12 `rd34_size=0`/`td36_sub=0x00` GBF stream, `0x500`/`0x183` distance/chime & `$AE` actuators |
| **[`openACM`](https://github.com/jbsanderson92/openACM)** | Airbag / Sensing & Diagnostic Module (`0x257`) | I-Bus | `0x070` SRS telltale & `b0[5]` passenger occupancy, 36 squib/sensor DIDs & 52 `$3B` `THALIS` configs |
| **[`openSRM`](https://github.com/jbsanderson92/openSRM)** | Sunroof Module (`12755983 EA`, `0x24D`) | I-Bus | `0x470` roof position/comfort-close broadcast, 28 `$1A` DIDs, 5 `$AE` CPIDs & HCS12 SPS map |
| **[`openSTC`](https://github.com/jbsanderson92/openSTC)** | Convertible Soft-Top Controller (`0x24E`) | I-Bus | Hydraulic pump/tonneau/bow latch state machine, 20 `$1A` DIDs, 2 `$AE` CPIDs & 7 `$3B` configs |
| **[`openTPMM`](https://github.com/jbsanderson92/openTPMM)** | Tire Pressure Monitoring Module (`0x25F`) | I-Bus | `0x530` 4-corner RF sensor ID/pressure/temp/battery telemetry, 24 `$1A` DIDs & 9 `$3B` placard configs |
| **[`openSLM`](https://github.com/jbsanderson92/openSLM)** | Shift Lock / Selector Lever Module (`0x25C`) | I-Bus | `0x230` PRNDM & Sentronic `M`/`+`/`-` gate broadcast, key/shift-lock solenoids & 2 `$AE` CPIDs |
| **[`openEHU`](https://github.com/jbsanderson92/openEHU)** | Entertainment Head Unit & Telematics (`0x258`+) | I-Bus + O-Bus | MY07+ `EHU` (`0x258`), `UHP` (`0x259`), `SDAR` (`0x253`), `OnStar` (`0x24D`/`0x25D`) & MOST coexistence |
| **[`openAHM`](https://github.com/jbsanderson92/openAHM)** | Additional / Parking Heater Module (`0x25E`) | I-Bus | Fuel-fired combustion fan/glow-pin/metering-pump/coolant-pump telemetry, ACC wake & 15 `$1A` DIDs |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 7. Support, Legal Notice & Disclaimer

If you find this specification useful and want to fuel more 3AM clean-room builds, consider donating via PayPal:

[![Donate via PayPal](https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white)](https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD)

### Legal Notice & Trademark Disclaimer
- **License:** Released under the **[MIT License](LICENSE)** — free to use, study, modify, and redistribute with attribution.
- **Independent Clean-Room Interoperability Specification:** Created solely for vehicle diagnostics, repair, education, bench testing, and aftermarket hardware interoperability (consistent with lawful interoperability analysis principles such as 17 U.S.C. § 1201(f) and right-to-repair).
- **No OEM Assets Distributed:** No OEM firmware images, calibration archives, copyrighted code, or proprietary diagnostic software tools are hosted, distributed, or linked in this repository.
- **Security Exclusion:** Anti-theft, vehicle security, key-authentication, seed-to-key algorithms, and immobilizer access-control secrets are intentionally excluded from this documentation.
- **Trademarks:** `Saab`, `General Motors`, `GMLAN`, `Tech 2`, `TIS2000`, `GlobalTIS`, `Trionic`, `Aisin`, `Haldex`, `Valeo`, `Delphi`, `Bosch`, `Lear`, `Continental`, `Hella`, `Webasto`, `Eberspächer`, `Freescale`/`NXP`, `Renesas`, `NEC`, `Motorola`, and all referenced part numbers are trademarks or property of their respective owners and are used nominatively solely for compatibility identification. This project is independent and not affiliated with or endorsed by any manufacturer.
- **Warranty & Safety Disclaimer:** Provided strictly **"AS IS"** without warranty of any kind, express or implied. Users are solely responsible for verifying vehicle wiring, bus termination, fusing, safety interlocks, emissions compliance, lighting/restraint/brake regulations, and off-road or bench validation before operation. Always verify rear obstacle clearance visually before reversing.
