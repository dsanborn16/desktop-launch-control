/**
 * Desktop Launch Control System - Configuration File
 * 
 * Hardware Pin Definitions and System Constants
 * Author: Senior IoT Engineer
 * Date: December 22, 2025
 */

#ifndef CONFIG_H
#define CONFIG_H

// ============================================
// RFID RC522 Pin Configuration (SPI)
// ============================================
#define RFID_SS_PIN     5
#define RFID_RST_PIN    4     // Changed from 22 to avoid conflict with OLED_SCL
// SPI Pins (default for ESP32):
// MOSI = GPIO 23
// MISO = GPIO 19
// SCK  = GPIO 18

// ============================================
// OLED Display Pin Configuration (Software I2C)
// ============================================
// OLED 1 - Primary Display (128x64)
#define OLED1_SDA_PIN   21
#define OLED1_SCL_PIN   22
#define OLED1_ADDRESS   0x3C  // JMD0.96D-1 OLED (0.96" 128x64 - Primary Stats Display)

// OLED 2 - Secondary Display (128x32)
#define OLED2_SDA_PIN   27
#define OLED2_SCL_PIN   26
#define OLED2_ADDRESS   0x3C  // 0.91" VER:1.6 OLED (128x32 - Secondary Display)

// ============================================
// LED Strip Configuration (SK9822)
// ============================================
#define LED_DATA_PIN    13
#define LED_CLOCK_PIN   14
#define LED_COUNT       60     // Adjust based on your strip length
#define LED_BRIGHTNESS  128    // 0-255

// ============================================
// Serial Communication
// ============================================
#define SERIAL_BAUD     115200
#define JSON_BUFFER_SIZE 256

// ============================================
// Authorized RFID Tags (UIDs in HEX)
// ============================================
// Add your RFID tag UIDs here
// Format: {0xAA, 0xBB, 0xCC, 0xDD}
#define NUM_AUTHORIZED_TAGS 1

const byte AUTHORIZED_TAGS[NUM_AUTHORIZED_TAGS][4] = {
    {0xF3, 0xFB, 0x53, 0x94},  // Example Tag 1 - Replace with your actual tag UID
};

// ============================================
// Timing Constants (milliseconds)
// ============================================
#define RFID_CHECK_INTERVAL     500   // Check RFID every 500ms
#define DISPLAY_UPDATE_INTERVAL 1000  // Update displays every 1 second
#define LED_UPDATE_INTERVAL     50    // Update LED animations every 50ms
#define SERIAL_TIMEOUT          300000 // Lock system if no data for 5 minutes (300 seconds)

// ============================================
// System States
// ============================================
enum SystemState {
    STATE_LOCKED,
    STATE_UNLOCKED,
    STATE_AUTHENTICATING
};

// ============================================
// LED Animation Modes
// ============================================
enum LedMode {
    LED_MODE_LOCKED,      // Red static
    LED_MODE_IDLE,        // Blue breathing
    LED_MODE_CPU_METER,   // Green to Red gradient based on CPU usage
    LED_MODE_RAINBOW      // Rainbow animation
};

#endif // CONFIG_H
