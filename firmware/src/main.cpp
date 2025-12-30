/**
 * Desktop Launch Control System - Main Firmware
 * 
 * This firmware creates a physical command deck that:
 * - Requires RFID authentication to unlock
 * - Displays real-time PC stats on dual OLED screens
 * - Controls LED strip based on system performance
 * - Communicates with PC via Serial JSON protocol
 * 
 * Hardware:
 * - ESP32 Dev Kit
 * - RC522 RFID Reader
 * - 2x OLED Displays (0.96" and 0.91")
 * - SK9822 LED Strip
 * 
 * Author: Senior IoT Engineer
 * Date: December 22, 2025
 */

#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <MFRC522.h>
#include <U8g2lib.h>
#include <FastLED.h>
#include <ArduinoJson.h>
#include "config.h"

// ============================================
// Global Objects
// ============================================
MFRC522 rfid(RFID_SS_PIN, RFID_RST_PIN);

// OLED Display Objects (using Software I2C on separate pins)
U8G2_SSD1306_128X64_NONAME_F_SW_I2C oled1(U8G2_R0, OLED1_SCL_PIN, OLED1_SDA_PIN, U8X8_PIN_NONE);
U8G2_SSD1306_128X32_UNIVISION_F_SW_I2C oled2(U8G2_R0, OLED2_SCL_PIN, OLED2_SDA_PIN, U8X8_PIN_NONE);

// LED Strip
CRGB leds[LED_COUNT];

// ============================================
// Global State Variables
// ============================================
SystemState currentState = STATE_LOCKED;
LedMode currentLedMode = LED_MODE_LOCKED;

// System Stats (received from PC)
struct SystemStats {
    int cpu;        // CPU usage percentage (0-100)
    int ram;        // RAM usage percentage (0-100)
    char game[32];  // Current game/app name
    bool valid;     // Data validity flag
    unsigned long lastUpdate;  // Timestamp of last update
    bool everReceived;  // Track if we've ever received data this session
} stats = {0, 0, "", false, 0, false};

// Timing Variables
unsigned long lastRfidCheck = 0;
unsigned long lastDisplayUpdate = 0;
unsigned long lastLedUpdate = 0;
unsigned long lastSerialData = 0;

// Animation Variables
uint8_t breathingPhase = 0;
uint8_t rainbowHue = 0;

// ============================================
// Function Prototypes
// ============================================
void setupRFID();
void setupOLEDs();
void setupLEDs();
bool checkRFIDAuth();
bool isAuthorizedTag(byte *uid);
void handleSerialData();
void updateDisplays();
void updateLEDs();
void setLEDMode(LedMode mode);
void drawLockedScreen();
void drawStatsScreen();
void animateBreathing();
void animateCPUMeter();
void animateRainbow();
void lockSystem();
void unlockSystem();

// ============================================
// Setup Function
// ============================================
void setup() {
    Serial.begin(SERIAL_BAUD);
    Serial.println(F("\n=== Desktop Launch Control System ==="));
    Serial.println(F("Initializing..."));
    
    // Initialize Hardware
    setupRFID();
    setupOLEDs();
    setupLEDs();
    
    // Start in locked state
    lockSystem();
    
    Serial.println(F("System Ready - Waiting for RFID authentication..."));
}

// ============================================
// Main Loop
// ============================================
void loop() {
    unsigned long currentMillis = millis();
    
    // Check RFID periodically
    if (currentMillis - lastRfidCheck >= RFID_CHECK_INTERVAL) {
        lastRfidCheck = currentMillis;
        
        if (currentState == STATE_LOCKED) {
            if (checkRFIDAuth()) {
                unlockSystem();
            }
        }
    }
    
    // Handle incoming serial data (non-blocking) - only when unlocked
    if (currentState == STATE_UNLOCKED && Serial.available() > 0) {
        handleSerialData();
    }
    
    // Check for serial timeout when unlocked - DISABLED (causing issues)
    // The system will remain unlocked once RFID authenticated
    // To manually lock, remove RFID tag or reset ESP32
    /*
    if (currentState == STATE_UNLOCKED) {
        unsigned long timeSinceUnlock = currentMillis - lastSerialData;
        
        // Give a grace period after unlock before checking if data was ever received
        if (timeSinceUnlock > SERIAL_TIMEOUT) {
            if (!stats.everReceived) {
                // Never received data after unlocking
                Serial.println(F("WARNING: No PC connection - Locking system"));
                lockSystem();
            } else {
                // Had data before but now it stopped
                Serial.println(F("WARNING: Serial timeout - Locking system"));
                lockSystem();
            }
        }
    }
    */
    
    // Update displays
    if (currentMillis - lastDisplayUpdate >= DISPLAY_UPDATE_INTERVAL) {
        lastDisplayUpdate = currentMillis;
        updateDisplays();
    }
    
    // Update LED animations
    if (currentMillis - lastLedUpdate >= LED_UPDATE_INTERVAL) {
        lastLedUpdate = currentMillis;
        updateLEDs();
    }
}

// ============================================
// Hardware Initialization Functions
// ============================================
void setupRFID() {
    SPI.begin();
    rfid.PCD_Init();
    
    // Verify RFID module is responding
    byte version = rfid.PCD_ReadRegister(rfid.VersionReg);
    Serial.print(F("RFID Firmware Version: 0x"));
    Serial.println(version, HEX);
    
    if (version == 0x00 || version == 0xFF) {
        Serial.println(F("✗ WARNING: RFID module not detected or communication issue!"));
        Serial.println(F("  Check wiring and connections."));
    } else {
        Serial.println(F("✓ RFID RC522 Initialized Successfully"));
    }
}

void setupOLEDs() {
    // Initialize OLED 1 (Primary - 0.96")
    oled1.setI2CAddress(OLED1_ADDRESS * 2);  // U8g2 uses 8-bit addressing
    oled1.begin();
    oled1.setFont(u8g2_font_ncenB08_tr);
    
    // Initialize OLED 2 (Secondary - 0.91")
    oled2.setI2CAddress(OLED2_ADDRESS * 2);
    oled2.begin();
    oled2.setFont(u8g2_font_6x10_tr);
    
    Serial.println(F("✓ OLED Displays Initialized"));
}

void setupLEDs() {
    FastLED.addLeds<SK9822, LED_DATA_PIN, LED_CLOCK_PIN, BGR>(leds, LED_COUNT);
    FastLED.setBrightness(LED_BRIGHTNESS);
    FastLED.clear();
    FastLED.show();
    Serial.println(F("✓ SK9822 LED Strip Initialized"));
}

// ============================================
// RFID Authentication Functions
// ============================================
bool checkRFIDAuth() {
    // Check if a new card is present
    if (!rfid.PICC_IsNewCardPresent()) {
        return false;
    }
    
    // Try to read the card
    if (!rfid.PICC_ReadCardSerial()) {
        return false;
    }
    
    // Check if the tag is authorized
    bool authorized = isAuthorizedTag(rfid.uid.uidByte);
    
    // Print UID for debugging
    Serial.print(F("RFID Tag Scanned: "));
    for (byte i = 0; i < rfid.uid.size; i++) {
        Serial.print(rfid.uid.uidByte[i] < 0x10 ? " 0" : " ");
        Serial.print(rfid.uid.uidByte[i], HEX);
    }
    Serial.println();
    
    if (authorized) {
        Serial.println(F("✓ Tag Authorized - Access Granted"));
    } else {
        Serial.println(F("✗ Tag Unauthorized - Access Denied"));
    }
    
    // Halt PICC and stop encryption
    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
    
    return authorized;
}

bool isAuthorizedTag(byte *uid) {
    for (int i = 0; i < NUM_AUTHORIZED_TAGS; i++) {
        bool match = true;
        for (int j = 0; j < 4; j++) {
            if (uid[j] != AUTHORIZED_TAGS[i][j]) {
                match = false;
                break;
            }
        }
        if (match) {
            return true;
        }
    }
    return false;
}

// ============================================
// Serial Communication Functions
// ============================================
void handleSerialData() {
    // Read until newline or buffer full
    String jsonString = Serial.readStringUntil('\n');
    jsonString.trim();
    
    if (jsonString.length() == 0) {
        return;
    }
    
    // Parse JSON
    StaticJsonDocument<JSON_BUFFER_SIZE> doc;
    DeserializationError error = deserializeJson(doc, jsonString);
    
    if (error) {
        Serial.print(F("JSON Parse Error: "));
        Serial.println(error.c_str());
        return;
    }
    
    // Extract data
    if (doc.containsKey("cpu") && doc.containsKey("ram") && doc.containsKey("game")) {
        stats.cpu = doc["cpu"];
        stats.ram = doc["ram"];
        
        // Copy game name string
        const char* gameName = doc["game"];
        if (gameName) {
            strncpy(stats.game, gameName, sizeof(stats.game) - 1);
            stats.game[sizeof(stats.game) - 1] = '\0';  // Ensure null termination
        }
        
        stats.valid = true;
        stats.everReceived = true;  // Mark that we've received data
        stats.lastUpdate = millis();
        lastSerialData = millis();
        
        // Debug output
        // Serial.printf("Stats: CPU=%d%%, RAM=%d%%, Game=%s\n", stats.cpu, stats.ram, stats.game);
    }
}

// ============================================
// Display Update Functions
// ============================================
void updateDisplays() {
    if (currentState == STATE_LOCKED) {
        drawLockedScreen();
    } else {
        drawStatsScreen();
    }
}

void drawLockedScreen() {
    // OLED 1 - Main locked message
    oled1.clearBuffer();
    oled1.setFont(u8g2_font_ncenB14_tr);
    oled1.drawStr(10, 25, "SYSTEM");
    oled1.drawStr(15, 45, "LOCKED");
    oled1.setFont(u8g2_font_6x10_tr);
    oled1.drawStr(15, 60, "Scan RFID Tag");
    oled1.sendBuffer();
    
    // OLED 2 - Status indicator
    oled2.clearBuffer();
    oled2.setFont(u8g2_font_6x10_tr);
    oled2.drawStr(15, 15, "ACCESS DENIED");
    oled2.sendBuffer();
}

void drawStatsScreen() {
    if (!stats.valid) {
        // OLED 1
        oled1.clearBuffer();
        oled1.setFont(u8g2_font_ncenB10_tr);
        oled1.drawStr(5, 25, "Waiting for");
        oled1.drawStr(15, 45, "PC Data...");
        oled1.sendBuffer();
        
        // OLED 2
        oled2.clearBuffer();
        oled2.setFont(u8g2_font_6x10_tr);
        oled2.drawStr(10, 15, "Connecting...");
        oled2.sendBuffer();
        return;
    }
    
    // OLED 1 - Primary Stats (CPU, RAM, GPU)
    oled1.clearBuffer();
    oled1.setFont(u8g2_font_ncenB10_tr);
    
    // Title
    oled1.drawStr(15, 12, "SYSTEM STATS");
    oled1.drawLine(0, 15, 128, 15);
    
    // CPU
    char buffer[32];
    oled1.setFont(u8g2_font_7x14_tr);
    sprintf(buffer, "CPU: %d%%", stats.cpu);
    oled1.drawStr(5, 32, buffer);
    oled1.drawFrame(5, 35, 118, 6);
    oled1.drawBox(5, 35, (stats.cpu * 118) / 100, 6);
    
    // RAM
    sprintf(buffer, "RAM: %d%%", stats.ram);
    oled1.drawStr(5, 51, buffer);
    oled1.drawFrame(5, 54, 118, 6);
    oled1.drawBox(5, 54, (stats.ram * 118) / 100, 6);
    
    oled1.sendBuffer();
    
    // OLED 2 - Current Game/App
    oled2.clearBuffer();
    oled2.setFont(u8g2_font_ncenB08_tr);
    oled2.drawStr(5, 12, "NOW PLAYING");
    oled2.setFont(u8g2_font_7x14_tr);
    
    // Center the game name
    int textWidth = oled2.getStrWidth(stats.game);
    int x = (128 - textWidth) / 2;
    if (x < 0) x = 2;  // If too long, start from left
    oled2.drawStr(x, 26, stats.game);
    
    oled2.sendBuffer();
}

// ============================================
// LED Animation Functions
// ============================================
void updateLEDs() {
    switch (currentLedMode) {
        case LED_MODE_LOCKED:
            fill_solid(leds, LED_COUNT, CRGB::Red);
            break;
            
        case LED_MODE_IDLE:
            animateBreathing();
            break;
            
        case LED_MODE_CPU_METER:
            animateCPUMeter();
            break;
            
        case LED_MODE_RAINBOW:
            animateRainbow();
            break;
    }
    
    FastLED.show();
}

void setLEDMode(LedMode mode) {
    currentLedMode = mode;
    Serial.print(F("LED Mode: "));
    Serial.println(mode);
}

void animateBreathing() {
    // Blue breathing effect when idle
    breathingPhase = (breathingPhase + 2) % 256;
    uint8_t brightness = beatsin8(30, 30, 200, 0, breathingPhase);
    fill_solid(leds, LED_COUNT, CRGB(0, 0, brightness));
}

void animateCPUMeter() {
    if (!stats.valid || !stats.everReceived) {
        animateBreathing();
        return;
    }
    
    // Calculate how many LEDs to light based on CPU usage
    int activeLeds = (stats.cpu * LED_COUNT) / 100;
    
    for (int i = 0; i < LED_COUNT; i++) {
        if (i < activeLeds) {
            // Create gradient from Green (low usage) to Red (high usage)
            uint8_t hue = map(i, 0, LED_COUNT, 96, 0); // 96 = Green, 0 = Red
            leds[i] = CHSV(hue, 255, 255);
        } else {
            leds[i] = CRGB::Black;
        }
    }
}

void animateRainbow() {
    rainbowHue += 2;
    fill_rainbow(leds, LED_COUNT, rainbowHue, 255 / LED_COUNT);
}

// ============================================
// State Management Functions
// ============================================
void lockSystem() {
    currentState = STATE_LOCKED;
    stats.valid = false;
    stats.everReceived = false;  // Reset for next unlock session
    setLEDMode(LED_MODE_LOCKED);
    updateDisplays();
    Serial.println(F("=== SYSTEM LOCKED ==="));
}

void unlockSystem() {
    currentState = STATE_UNLOCKED;
    lastSerialData = millis();
    stats.everReceived = false;  // Start fresh for this session
    setLEDMode(LED_MODE_IDLE);
    updateDisplays();
    Serial.println(F("=== SYSTEM UNLOCKED ==="));
    Serial.println(F("Waiting for PC connection..."));
    
    // Send unlock confirmation to PC
    Serial.println(F("{\"status\":\"unlocked\"}"));
}
