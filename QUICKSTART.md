# Quick Start Guide - Desktop Launch Control System

This guide will get you up and running in under 30 minutes!

## ⚡ Quick Setup (5 Steps)

### 1. Get Your RFID Tag UID

First, we need to identify your RFID tag(s):

```bash
cd firmware
```

Create a temporary test file to read tag UIDs:

**Option A:** Use Arduino IDE's built-in RFID example
- File → Examples → MFRC522 → DumpInfo
- Upload and open Serial Monitor
- Scan your tag and note the UID

**Option B:** Use this quick test code in `main.cpp`:
- Upload the firmware as-is
- Open Serial Monitor (115200 baud)
- Scan your RFID tag
- The UID will be printed (e.g., `DE AD BE EF`)

### 2. Update Configuration

Edit `firmware/include/config.h` and update your tag UIDs:

```cpp
const byte AUTHORIZED_TAGS[NUM_AUTHORIZED_TAGS][4] = {
    {0xDE, 0xAD, 0xBE, 0xEF},  // Replace with YOUR tag UID
    {0xCA, 0xFE, 0xBA, 0xBE}   // Add more tags here
};
```

### 3. Wire Everything

Follow the [Wiring Guide](docs/WIRING.md) or use this quick reference:

**RC522 RFID:**
- SDA → GPIO 5
- SCK → GPIO 18
- MOSI → GPIO 23
- MISO → GPIO 19
- RST → GPIO 22
- 3.3V & GND

**OLED Displays (both share I2C):**
- SDA → GPIO 21
- SCL → GPIO 22
- 3.3V & GND

**LED Strip (SK9822):**
- DATA → GPIO 13
- CLOCK → GPIO 14
- 5V → External power supply
- GND → Common ground

### 4. Upload Firmware

```bash
cd firmware
pio run --target upload
pio device monitor  # Optional: view debug output
```

### 5. Run PC Monitor

```bash
cd host
pip install -r requirements.txt
python monitor.py --auto
```

## 🎮 First Test

1. **Power on** ESP32 (plug in USB)
2. **Check displays** - Should show "SYSTEM LOCKED"
3. **Check LEDs** - Should be solid red
4. **Scan RFID tag** - System should unlock
5. **Run Python script** - Stats should appear on displays
6. **Watch LEDs** - Should change to CPU meter mode

## 🔧 Common Issues

### "Port already in use"
- Close Arduino IDE or other serial monitors
- Check Task Manager for Python processes

### "No COM port found"
- Install CH340/CP2102 drivers
- Try different USB cable
- Check Device Manager

### "Tag not recognized"
- Verify UID in config.h matches your tag
- Check RFID wiring (especially MISO/MOSI)
- Try holding tag closer (within 3cm)

### "LEDs not working"
- Verify external 5V power supply connected
- Check common ground connection
- Verify LED_COUNT in config.h

## 📊 Understanding the Display

**Primary OLED (0.96"):**
- Shows CPU and RAM usage with progress bars
- Updates every second when unlocked

**Secondary OLED (0.91"):**
- Shows GPU temperature in large text
- Can be customized for other metrics

**LED Strip:**
- **Red**: System locked
- **Blue (breathing)**: Unlocked, idle
- **Green→Red gradient**: Active monitoring (CPU meter)

## 🎨 Customization Ideas

### Change LED Count
Edit `firmware/include/config.h`:
```cpp
#define LED_COUNT 120  // Change to your strip length
```

### Change Update Rate
Edit `host/monitor.py`:
```python
UPDATE_INTERVAL = 0.5  # Update every 500ms instead of 1s
```

### Add More Tags
Edit `firmware/include/config.h`:
```cpp
#define NUM_AUTHORIZED_TAGS 5  // Increase count

const byte AUTHORIZED_TAGS[5][4] = {
    {0xDE, 0xAD, 0xBE, 0xEF},
    {0xCA, 0xFE, 0xBA, 0xBE},
    {0x01, 0x02, 0x03, 0x04},
    {0xAA, 0xBB, 0xCC, 0xDD},
    {0x11, 0x22, 0x33, 0x44}
};
```

### Change LED Brightness
Edit `firmware/include/config.h`:
```cpp
#define LED_BRIGHTNESS 200  // 0-255 (default: 128)
```

## 📝 Next Steps

1. ✅ **Working?** → Read the full [README.md](README.md)
2. 🔌 **Wiring issues?** → Check [docs/WIRING.md](docs/WIRING.md)
3. 🚀 **Ready to deploy?** → Set up GitHub with `setup-git.ps1`
4. 🎨 **Want more features?** → Explore the code and customize!

## 🆘 Need Help?

- Check Serial Monitor output for debug messages
- Verify all connections match the wiring guide
- Try components individually before full integration
- Open an issue on GitHub if stuck

---

**Time to unlock?** Let's go! 🚀

*Last Updated: December 22, 2025*
