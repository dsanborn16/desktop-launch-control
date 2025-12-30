# Desktop Launch Control System

A professional IoT command deck for your desktop that provides physical security and real-time PC monitoring through RFID authentication, dual OLED displays, and dynamic LED feedback.

![System Status](https://img.shields.io/badge/status-production-brightgreen)
![Platform](https://img.shields.io/badge/platform-ESP32-blue)
![License](https://img.shields.io/badge/license-MIT-orange)

## 🎯 Features

### Security
- **RFID Authentication**: System remains locked until a valid RFID tag is scanned
- **Auto-Lock**: Automatically locks if PC connection is lost for more than 5 seconds
- **Visual Feedback**: Red LEDs indicate locked state

### Monitoring
- **Real-Time Stats**: Displays CPU usage, RAM usage, and GPU temperature
- **Dual OLED Displays**: Dedicated screens for different metrics
- **Dynamic LED Strip**: Visual representation of system load with color-coded animations

### Communication
- **JSON Protocol**: Clean, extensible data format over Serial USB
- **Non-Blocking Architecture**: Smooth animations and responsive controls
- **Auto-Reconnect**: Python script handles disconnections gracefully

## 🛠️ Hardware Requirements

| Component | Model | Quantity | Notes |
|-----------|-------|----------|-------|
| Microcontroller | ESP32 Dev Kit | 1 | Any ESP32 with USB |
| RFID Reader | RC522 | 1 | 13.56MHz MIFARE |
| OLED Display (Primary) | JMD0.96D-1 (128x64) | 1 | 0.96" I2C |
| OLED Display (Secondary) | 0.91" VER:1.6 (128x32) | 1 | 0.91" I2C |
| LED Strip | SK9822 | 1 strip | APA102 compatible |
| Power Supply | 5V 3A | 1 | For LED strip |

## 📁 Project Structure

```
desktop-launch-control/
├── firmware/                 # ESP32 Firmware (PlatformIO)
│   ├── src/
│   │   └── main.cpp         # Main firmware code
│   ├── include/
│   │   └── config.h         # Hardware pin definitions
│   └── platformio.ini       # PlatformIO configuration
│
├── host/                    # PC Software (Python)
│   ├── monitor.py          # Main monitoring script
│   └── requirements.txt    # Python dependencies
│
├── docs/                   # Documentation
│   └── WIRING.md          # Wiring diagrams
│
├── .gitignore
└── README.md
```

## 🔌 Wiring Guide

See [docs/WIRING.md](docs/WIRING.md) for detailed wiring diagrams.

### Quick Reference

**RC522 RFID (SPI)**
- SDA → GPIO 5
- SCK → GPIO 18
- MOSI → GPIO 23
- MISO → GPIO 19
- RST → GPIO 22
- 3.3V → 3.3V
- GND → GND

**OLED Displays (I2C)**
- SDA → GPIO 21
- SCL → GPIO 22
- VCC → 3.3V
- GND → GND
- Primary OLED: I2C Address `0x3C`
- Secondary OLED: I2C Address `0x3D`

**SK9822 LED Strip**
- DATA → GPIO 13
- CLOCK → GPIO 14
- 5V → External 5V Power Supply
- GND → Common Ground (ESP32 + Power Supply)

## 🚀 Getting Started

### Step 1: Configure Your RFID Tags

1. Open `firmware/include/config.h`
2. Upload a test sketch to read your RFID tag UIDs
3. Update the `AUTHORIZED_TAGS` array with your tag UIDs:

```cpp
const byte AUTHORIZED_TAGS[NUM_AUTHORIZED_TAGS][4] = {
    {0xDE, 0xAD, 0xBE, 0xEF},  // Replace with your tag UID
    {0xCA, 0xFE, 0xBA, 0xBE}   // Add more tags as needed
};
```

### Step 2: Build and Upload Firmware

```bash
cd firmware
pio run --target upload
pio device monitor  # Optional: View serial output
```

### Step 3: Install Python Dependencies

```bash
cd host
python -m venv venv
venv\Scripts\activate  # Windows
# source venv/bin/activate  # Linux/Mac
pip install -r requirements.txt
```

### Step 4: Run the Monitor Script

```bash
# Auto-detect ESP32 port
python monitor.py --auto

# Or specify COM port manually
python monitor.py COM3  # Windows
python monitor.py /dev/ttyUSB0  # Linux
```

## 🎮 Usage

1. **Power On**: Connect ESP32 to your PC via USB
2. **Wait for Boot**: OLEDs will display "SYSTEM LOCKED"
3. **Authenticate**: Scan your RFID tag on the RC522 reader
4. **Start Monitoring**: Run `python monitor.py --auto` on your PC
5. **Enjoy**: Watch real-time stats on the displays and LED strip!

## 📊 Data Protocol

The PC sends JSON packets to the ESP32 every second:

```json
{
  "cpu": 45,  // CPU usage percentage (0-100)
  "ram": 60,  // RAM usage percentage (0-100)
  "gpu": 75   // GPU temperature in Celsius
}
```

The ESP32 sends status updates:

```json
{
  "status": "unlocked"
}
```

## 🎨 LED Modes

| Mode | Description | Trigger |
|------|-------------|---------|
| **Locked** | Solid Red | System is locked |
| **Idle** | Breathing Blue | Unlocked, low CPU usage (<20%) |
| **CPU Meter** | Green→Red Gradient | Active monitoring, gradient based on CPU load |
| **Rainbow** | Cycling Colors | Can be triggered manually (future feature) |

## 🔧 Configuration

### Firmware Settings (`firmware/include/config.h`)

```cpp
#define LED_COUNT       60     // Number of LEDs in strip
#define LED_BRIGHTNESS  128    // LED brightness (0-255)
#define SERIAL_TIMEOUT  5000   // Auto-lock timeout (ms)
```

### Python Settings (`host/monitor.py`)

```python
UPDATE_INTERVAL = 1.0  # Send stats every 1 second
RECONNECT_DELAY = 5.0  # Reconnection wait time
```

## 🐛 Troubleshooting

### ESP32 Not Detected
- Check USB cable (must support data, not just power)
- Install CH340/CP2102 drivers if needed
- Try different USB ports

### OLED Displays Not Working
- Verify I2C addresses with an I2C scanner
- Check SDA/SCL connections
- Ensure both displays have different addresses

### RFID Not Reading
- Check SPI connections (especially MISO/MOSI)
- Ensure tag is within 3cm of reader
- Verify 3.3V power to RC522

### GPU Temperature Shows 0
- Install GPUtil: `pip install gputil`
- Check if your GPU is supported by GPUtil
- May require NVIDIA GPU with proper drivers

## 📦 Dependencies

### Firmware (PlatformIO)
- `olikraus/U8g2` - OLED display driver
- `fastled/FastLED` - LED strip control
- `bblanchon/ArduinoJson` - JSON parsing
- `miguelbalboa/MFRC522` - RFID reader

### Host (Python 3.7+)
- `psutil` - System stats
- `pyserial` - Serial communication
- `gputil` - GPU monitoring (optional)

## 🤝 Contributing

Contributions welcome! Please feel free to submit a Pull Request.

## 📄 License

This project is licensed under the MIT License - see the LICENSE file for details.

## 🙏 Acknowledgments

- FastLED library for excellent LED control
- U8g2 library for OLED support
- psutil for cross-platform system monitoring

## 📧 Support

If you encounter issues or have questions:
1. Check the troubleshooting section above
2. Review the wiring guide in `docs/WIRING.md`
3. Open an issue on GitHub

---

**Built with ❤️ by a Senior IoT Engineer**

*Last Updated: December 22, 2025*
