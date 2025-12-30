# Wiring Guide - Desktop Launch Control System

This guide provides detailed wiring instructions for connecting all components to the ESP32.

## 📋 Bill of Materials

| Qty | Component | Specifications |
|-----|-----------|----------------|
| 1 | ESP32 Dev Kit | 30-pin or 38-pin |
| 1 | RC522 RFID Reader | 13.56MHz, SPI interface |
| 1 | OLED Display (Primary) | JMD0.96D-1, 128x64, I2C, 0x3C |
| 1 | OLED Display (Secondary) | 0.91" VER:1.6, 128x32, I2C, 0x3D |
| 1 | SK9822 LED Strip | APA102 compatible, 5V |
| 1 | 5V Power Supply | 3A minimum (for LEDs) |
| 1 | Breadboard | For prototyping |
| - | Jumper Wires | Male-to-Male, Male-to-Female |
| 1 | 1000µF Capacitor | Optional, for LED power stability |
| 1 | 470Ω Resistor | Optional, for LED data line protection |

## 🔌 Complete Wiring Diagram

### ESP32 Pinout Reference

```
                    ESP32 DevKit
         ┌─────────────────────────────┐
         │                             │
     EN  │●                           ●│ D23 (MOSI)
    VP   │●                           ●│ D22 (RST/SCL)
    VN   │●                           ●│ TX
    D34  │●                           ●│ RX
    D35  │●                           ●│ D21 (SDA)
    D32  │●                           ●│ D19 (MISO)
    D33  │●                           ●│ D18 (SCK)
    D25  │●                           ●│ D5  (SS)
    D26  │●                           ●│ D17
    D27  │●                           ●│ D16
    D14  │●                           ●│ D4
    D12  │●                           ●│ D2
    D13  │●                           ●│ D15
    GND  │●                           ●│ GND
    VIN  │●                           ●│ 3V3
         └─────────────────────────────┘
```

## 1️⃣ RC522 RFID Reader (SPI)

**Connection Table:**

| RC522 Pin | ESP32 Pin | Wire Color (Suggested) | Notes |
|-----------|-----------|------------------------|-------|
| SDA (SS) | GPIO 5 | Orange | Chip Select |
| SCK | GPIO 18 | Yellow | SPI Clock |
| MOSI | GPIO 23 | Green | Master Out Slave In |
| MISO | GPIO 19 | Blue | Master In Slave Out |
| IRQ | Not Connected | - | Not used |
| GND | GND | Black | Ground |
| RST | GPIO 22 | White | Reset Pin |
| 3.3V | 3.3V | Red | Power (3.3V only!) |

**⚠️ Important Notes:**
- RC522 operates at **3.3V only**. Do NOT connect to 5V!
- Keep wires short to avoid SPI communication issues
- RST pin shares GPIO 22 with I2C SCL (this works due to timing)

**Wiring Diagram:**

```
  RC522 Module              ESP32
  ┌──────────┐              
  │  RC522   │              
  │  ┌────┐  │              
  │  │RFID│  │              
  │  └────┘  │              
  │          │              
  │ SDA  ●───┼──────────────● GPIO 5
  │ SCK  ●───┼──────────────● GPIO 18
  │ MOSI ●───┼──────────────● GPIO 23
  │ MISO ●───┼──────────────● GPIO 19
  │ IRQ  ●   │ (not used)
  │ GND  ●───┼──────────────● GND
  │ RST  ●───┼──────────────● GPIO 22
  │ 3.3V ●───┼──────────────● 3.3V
  └──────────┘              
```

## 2️⃣ OLED Displays (I2C)

Both OLED displays share the same I2C bus but have different addresses.

**Primary OLED (JMD0.96D-1, 128x64) - Address: 0x3C**
**Secondary OLED (0.91" VER:1.6, 128x32) - Address: 0x3D**

**Connection Table:**

| OLED Pin | ESP32 Pin | Wire Color (Suggested) |
|----------|-----------|------------------------|
| VCC | 3.3V | Red |
| GND | GND | Black |
| SCL | GPIO 22 | Yellow |
| SDA | GPIO 21 | Green |

**⚠️ Important Notes:**
- Both OLEDs connect to the **same** SDA and SCL pins
- Use 3.3V power (some OLEDs tolerate 5V, but 3.3V is safer)
- If both displays have the same address, you'll need to modify one (check for address jumper on PCB)

**Wiring Diagram:**

```
  OLED 1 (0x3C)         OLED 2 (0x3D)         ESP32
  ┌──────────┐          ┌──────────┐          
  │  128x64  │          │  128x32  │          
  │  ██████  │          │  ██████  │          
  │  ██████  │          │  ██████  │          
  │          │          │          │          
  │ VCC  ●───┼────┬─────┼───● VCC  │          
  │          │    │     │          │          
  │ GND  ●───┼────┼─┬───┼───● GND  │          
  │          │    │ │   │          │          
  │ SCL  ●───┼────┼─┼─┬─┼───● SCL  │          
  │          │    │ │ │ │          │          
  │ SDA  ●───┼────┼─┼─┼─┼───● SDA  │          
  └──────────┘    │ │ │ └──────────┘          
                  │ │ │                       
                  │ │ └──────────────● GPIO 21 (SDA)
                  │ └────────────────● GPIO 22 (SCL)
                  ├──────────────────● GND
                  └──────────────────● 3.3V
```

## 3️⃣ SK9822 LED Strip (SPI-like, 4-wire)

The SK9822 (also known as APA102) uses a 4-wire interface: DATA, CLOCK, VCC, GND.

**Connection Table:**

| LED Strip Wire | Connection | Wire Color (Suggested) | Notes |
|----------------|------------|------------------------|-------|
| DATA (DI) | ESP32 GPIO 13 | Green | Data Input |
| CLOCK (CI) | ESP32 GPIO 14 | Blue | Clock Input |
| 5V | 5V Power Supply | Red | **External Power!** |
| GND | ESP32 GND + PSU GND | Black | **Common Ground!** |

**⚠️ CRITICAL Safety Notes:**
1. **DO NOT** power the LED strip from ESP32's 5V pin - it can't supply enough current
2. **MUST** use external 5V power supply (3A minimum for 60 LEDs)
3. **MUST** connect ESP32 GND to power supply GND (common ground)
4. Add a 1000µF capacitor between LED strip's 5V and GND (near the strip)
5. Optional: Add 470Ω resistor in series with DATA line for protection

**Wiring Diagram:**

```
  ESP32                    SK9822 LED Strip               5V Power Supply
                           ┌────┬────┬────┬────┐         ┌──────────┐
  GPIO 13 ●────[470Ω]──────┤ DI │    │    │    │         │   5V 3A  │
                           ├────┤    │    │    │         │   PSU    │
  GPIO 14 ●────────────────┤ CI │ LED│ LED│ LED│  ...    │          │
                           ├────┤    │    │    │         │  +   -   │
  GND ●────┬───────────────┤ GND│    │    │    │         └──┬───┬───┘
           │               ├────┤    │    │    │            │   │
           │          ┌────┤ 5V │    │    │    │            │   │
           │          │    └────┴────┴────┴────┘            │   │
           │          │      │                               │   │
           │          │  [1000µF]                            │   │
           │          │    ──┬──                             │   │
           │          └───────┴──────────────────────────────┘   │
           └────────────────────────────────────────────────────┘
                              (Common Ground)
```

## 🔋 Power Considerations

### ESP32 Power
- Can be powered via USB (5V) during development
- USB provides power to ESP32, RC522, and OLEDs
- **Do not** power LED strip from USB!

### LED Strip Power Calculation
- Each SK9822 LED: ~60mA at full white brightness
- 60 LEDs × 60mA = 3.6A maximum
- Recommended PSU: **5V 5A** for safety margin
- Default brightness in firmware is 128/255 (~50%), reducing power to ~1.8A

### Power Supply Options
1. **5V 3-5A Wall Adapter** (recommended for desktop use)
2. **USB Power Bank** (5V 2.4A minimum, portable setups)
3. **Bench Power Supply** (for testing, adjustable)

## 🧪 Testing Procedure

### Step 1: Test RFID Only
1. Connect only RC522 to ESP32
2. Upload test sketch to read tag UIDs
3. Scan tags and note the UIDs

### Step 2: Test OLEDs
1. Add OLED connections
2. Upload sketch to display text on both screens
3. Verify both displays work independently

### Step 3: Test LEDs (No Strip Yet)
1. Connect only DATA and CLOCK (no 5V yet)
2. Upload firmware with LED_COUNT set to 10
3. Connect LED strip (still no external power)
4. LEDs should be dim or not light (no power)

### Step 4: Add LED Power
1. Connect external 5V supply to LED strip
2. **Verify common ground connection!**
3. LEDs should now work at full brightness

### Step 5: Full Integration
1. Connect all components
2. Upload final firmware
3. Test all features

## 🛠️ Troubleshooting

### RFID Issues
- **No detection**: Check SPI wiring, especially MISO/MOSI
- **Wrong tags accepted**: Verify UIDs in config.h
- **Intermittent reads**: Keep wires short, avoid interference

### OLED Issues
- **Blank screen**: Check I2C address (use I2C scanner)
- **Only one works**: Address conflict, change address on one display
- **Garbled display**: Check SDA/SCL aren't swapped

### LED Strip Issues
- **No lights**: Check common ground, verify 5V supply
- **Flickering**: Insufficient power, add capacitor
- **Wrong colors**: Check LED type in code (BGR vs RGB)
- **First LED wrong**: Add 470Ω resistor to DATA line

### General Issues
- **ESP32 resets randomly**: Insufficient power, use powered USB hub
- **Serial port errors**: Check USB cable, install drivers
- **Compile errors**: Verify PlatformIO libraries installed

## 📸 Visual Aid: Complete Setup

```
         ┌──────────────────────────────────────────────┐
         │                                              │
         │              ESP32 Dev Kit                   │
         │                                              │
         └────┬──────┬──────┬──────┬──────┬──────┬─────┘
              │      │      │      │      │      │
      ┌───────┘      │      │      │      │      └────────┐
      │              │      │      │      │               │
   [RC522]     [OLED 1] [OLED 2]  │      │          [LED Strip]
    RFID         128x64   128x32   │      │            SK9822
   Reader                          │      │               │
                                   │      │               │
                              [Serial]  [5V PSU]──────────┘
                                USB     (3-5A)
                                 │
                            [Windows PC]
                           monitor.py
```

## ⚡ Quick Reference: Pin Summary

| Component | ESP32 Pins Used |
|-----------|----------------|
| RC522 RFID | 5, 18, 19, 22, 23 |
| OLED Displays | 21, 22 |
| LED Strip | 13, 14 |
| USB Serial | TX, RX (default) |

**Total GPIO used: 8 pins**
**Remaining GPIO: 22+ pins available for expansion**

## 🔄 Optional Enhancements

### Add a Status LED
- Connect an LED to GPIO 2 (built-in LED on most ESP32 boards)
- Modify firmware to blink on authentication

### Add a Buzzer
- Connect piezo buzzer to GPIO 4
- Add audio feedback for RFID scans

### Add a Button
- Connect button to GPIO 15 (with pull-up)
- Implement manual lock/unlock

### Add More RFID Readers
- Use different SS pins (e.g., GPIO 15, 16)
- Create multiple authentication points

---

**Pro Tip:** Take photos of your wiring before tidying up - it helps with troubleshooting later!

*Last Updated: December 22, 2025*
