"""
Desktop Launch Control System - PC Monitor Script

This script runs on your Windows PC and:
1. Collects real-time system stats (CPU, RAM, GPU temperature)
2. Sends data to ESP32 via Serial in JSON format
3. Listens for ESP32 status messages

Requirements:
    - Python 3.7+
    - psutil (pip install psutil)
    - pyserial (pip install pyserial)
    - GPUtil (pip install gputil) [Optional, for GPU stats]

Usage:
    python monitor.py [COM_PORT]
    
Example:
    python monitor.py COM3

Author: Senior IoT Engineer
Date: December 22, 2025
"""

import sys
import time
import json
import serial
import serial.tools.list_ports
import psutil
import argparse
from datetime import datetime
from typing import Optional, Dict

# Try to import GPUtil for GPU monitoring (optional)
try:
    import GPUtil
    GPU_AVAILABLE = True
except ImportError:
    GPU_AVAILABLE = False
    print("⚠ GPUtil not installed. GPU temperature will default to 0.")
    print("  Install with: pip install gputil")

# ============================================
# Configuration
# ============================================
SERIAL_BAUD = 115200
UPDATE_INTERVAL = 1.0  # Send data every 1 second
RECONNECT_DELAY = 5.0  # Wait 5 seconds before reconnecting

# ============================================
# Helper Functions
# ============================================
def find_esp32_port() -> Optional[str]:
    """Auto-detect ESP32 COM port"""
    print("\n🔍 Searching for ESP32...")
    ports = list(serial.tools.list_ports.comports())
    
    for port in ports:
        # Common ESP32 USB-to-Serial chips
        if any(chip in port.description.upper() for chip in ['CH340', 'CP210', 'FTDI', 'USB']):
            print(f"✓ Found potential ESP32 on {port.device}: {port.description}")
            return port.device
    
    # If no ESP32-like device found, list all ports
    if ports:
        print("\nAvailable COM Ports:")
        for idx, port in enumerate(ports, 1):
            print(f"  {idx}. {port.device} - {port.description}")
        return None
    else:
        print("✗ No COM ports detected")
        return None


def get_current_game() -> str:
    """
    Detect the currently running game or active application
    Returns game name or 'Idle' if none detected
    """
    # List of common game executables to look for
    game_processes = {
        # Ubisoft Games
        'rainbowsix.exe': 'Rainbow Six',
        'rainbowsix_be.exe': 'Rainbow Six',
        'rainbowsix_vulkan.exe': 'Rainbow Six',
        'r6s.exe': 'Rainbow Six',
        'uplay.exe': 'Ubisoft',
        'ubisoftconnect.exe': 'Ubisoft',
        # Riot Games
        'valorant.exe': 'Valorant',
        'valorant-win64-shipping.exe': 'Valorant',
        'league of legends.exe': 'League of Legends',
        'riotclientservices.exe': 'Riot Game',
        # Rockstar
        'gta5.exe': 'GTA V',
        'rdr2.exe': 'RDR2',
        # Valve
        'csgo.exe': 'CS:GO',
        'cs2.exe': 'CS2',
        'dota2.exe': 'Dota 2',
        'hl2.exe': 'Half-Life',
        # Bungie
        'destiny2.exe': 'Destiny 2',
        # Blizzard
        'overwatch.exe': 'Overwatch',
        'wow.exe': 'World of Warcraft',
        'diablo iii.exe': 'Diablo 3',
        'diablo iv.exe': 'Diablo 4',
        # Epic/Fortnite
        'fortnite.exe': 'Fortnite',
        'fortniteclient-win64-shipping.exe': 'Fortnite',
        # Minecraft
        'minecraft.exe': 'Minecraft',
        'javaw.exe': 'Minecraft',
        # EA
        'apex_legends.exe': 'Apex Legends',
        'r5apex.exe': 'Apex Legends',
        'battlefield.exe': 'Battlefield',
        # Call of Duty
        'warzone.exe': 'Warzone',
        'cod.exe': 'Call of Duty',
        'modernwarfare.exe': 'COD MW',
        # FromSoftware
        'elden ring.exe': 'Elden Ring',
        'eldenring.exe': 'Elden Ring',
        'darksouls3.exe': 'Dark Souls 3',
        # CD Projekt Red
        'cyberpunk2077.exe': 'Cyberpunk',
        'witcher3.exe': 'Witcher 3',
        # Launchers
        'steam.exe': 'Steam',
        'epicgameslauncher.exe': 'Epic Games',
        'battlnet.exe': 'Battle.net',
    }
    
    try:
        # First pass: look for known games
        for proc in psutil.process_iter(['name', 'cpu_percent']):
            proc_name = proc.info['name'].lower()
            # Check if it's a known game
            if proc_name in game_processes:
                return game_processes[proc_name]
        
        # Second pass: check for other high-usage apps (for unknown games)
        for proc in psutil.process_iter(['name', 'cpu_percent']):
            if proc.info.get('cpu_percent', 0) > 3:  # Lowered threshold to 3%
                name = proc.info['name']
                # Filter out system processes
                excluded = ['system', 'idle', 'dwm.exe', 'svchost.exe', 'python.exe', 
                           'system idle process', 'explorer.exe', 'searchindexer.exe',
                           'runtimebroker.exe', 'taskhostw.exe', 'audiodg.exe',
                           'conhost.exe', 'fontdrvhost.exe', 'csrss.exe']
                if not name.lower() in excluded:
                    return name.replace('.exe', '')[:16]  # Limit to 16 chars
                    
    except Exception as e:
        pass
    
    return 'Idle'


def get_system_stats() -> Dict:
    """
    Collect system statistics
    Returns dict with cpu, ram, and game values
    """
    # CPU usage (percentage)
    cpu_percent = int(psutil.cpu_percent(interval=0.1))
    
    # RAM usage (percentage)
    ram_percent = int(psutil.virtual_memory().percent)
    
    # Current game or app
    current_game = get_current_game()
    
    return {
        "cpu": cpu_percent,
        "ram": ram_percent,
        "game": current_game
    }


def format_stats_display(stats: Dict) -> str:
    """Format stats for console display"""
    cpu_bar = create_bar(stats['cpu'], 20)
    ram_bar = create_bar(stats['ram'], 20)
    
    return (
        f"CPU: {stats['cpu']:3d}% [{cpu_bar}]  "
        f"RAM: {stats['ram']:3d}% [{ram_bar}]  "
        f"Game: {stats['game']}"
    )


def create_bar(value: int, length: int = 20) -> str:
    """Create a text-based progress bar"""
    filled = int((value / 100) * length)
    bar = '█' * filled + '░' * (length - filled)
    return bar


def print_header():
    """Print application header"""
    print("\n" + "="*70)
    print(" 🚀 DESKTOP LAUNCH CONTROL SYSTEM - PC Monitor")
    print("="*70)
    print(f" Started: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")
    print(f" Update Interval: {UPDATE_INTERVAL}s")
    print(f" GPU Monitoring: {'Enabled' if GPU_AVAILABLE else 'Disabled'}")
    print("="*70 + "\n")


# ============================================
# Main Monitoring Loop
# ============================================
def main(port: str):
    """
    Main monitoring loop
    
    Args:
        port: COM port name (e.g., 'COM3')
    """
    print_header()
    
    # Connect to ESP32
    print(f"📡 Connecting to ESP32 on {port} @ {SERIAL_BAUD} baud...")
    
    try:
        ser = serial.Serial(
            port=port,
            baudrate=SERIAL_BAUD,
            timeout=1,
            write_timeout=1
        )
        
        # Wait for ESP32 to initialize
        time.sleep(2)
        
        print("✓ Connected successfully!\n")
        print("📊 Monitoring system stats... (Press Ctrl+C to stop)\n")
        
        # Main loop
        packet_count = 0
        last_update = 0
        
        while True:
            current_time = time.time()
            
            # Read any incoming data from ESP32 (non-blocking)
            if ser.in_waiting > 0:
                try:
                    line = ser.readline().decode('utf-8', errors='ignore').strip()
                    if line:
                        # Check for JSON status messages
                        if line.startswith('{') and line.endswith('}'):
                            try:
                                data = json.loads(line)
                                if 'status' in data:
                                    print(f"\n🔓 ESP32 Status: {data['status'].upper()}\n")
                            except json.JSONDecodeError:
                                pass
                        else:
                            # Print ESP32 debug messages
                            print(f"[ESP32] {line}")
                except Exception as e:
                    print(f"⚠ Read error: {e}")
            
            # Send stats at regular intervals
            if current_time - last_update >= UPDATE_INTERVAL:
                last_update = current_time
                packet_count += 1
                
                try:
                    # Collect system stats
                    stats = get_system_stats()
                    
                    # Create JSON packet
                    json_packet = json.dumps(stats)
                    
                    # Send to ESP32
                    ser.write((json_packet + '\n').encode('utf-8'))
                    ser.flush()
                    
                    # Display stats in console
                    timestamp = datetime.now().strftime('%H:%M:%S')
                    print(f"[{timestamp}] #{packet_count:04d} | {format_stats_display(stats)}")
                    
                except serial.SerialException as e:
                    print(f"\n✗ Serial error: {e}")
                    print(f"Reconnecting in {RECONNECT_DELAY}s...")
                    time.sleep(RECONNECT_DELAY)
                    raise  # Trigger reconnection
                    
                except Exception as e:
                    print(f"\n✗ Unexpected error: {e}")
            
            # Small delay to prevent CPU spinning
            time.sleep(0.05)
    
    except serial.SerialException as e:
        print(f"\n✗ Could not open {port}: {e}")
        print("Please check:")
        print("  1. ESP32 is connected via USB")
        print("  2. Correct COM port is specified")
        print("  3. No other program is using the port")
        return 1
    
    except KeyboardInterrupt:
        print("\n\n⏹ Monitoring stopped by user")
        print("Closing connection...")
        if 'ser' in locals() and ser.is_open:
            ser.close()
        print("✓ Disconnected. Goodbye!")
        return 0
    
    except Exception as e:
        print(f"\n✗ Fatal error: {e}")
        return 1
    
    finally:
        if 'ser' in locals() and ser.is_open:
            ser.close()


# ============================================
# Command-Line Interface
# ============================================
if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        description="Desktop Launch Control System - PC Monitor",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""
Examples:
  python monitor.py COM3           Connect to ESP32 on COM3
  python monitor.py --auto         Auto-detect ESP32 port
  python monitor.py --list         List all available COM ports
        """
    )
    
    parser.add_argument(
        'port',
        nargs='?',
        help='COM port name (e.g., COM3, COM4)'
    )
    
    parser.add_argument(
        '--auto',
        action='store_true',
        help='Auto-detect ESP32 COM port'
    )
    
    parser.add_argument(
        '--list',
        action='store_true',
        help='List all available COM ports and exit'
    )
    
    args = parser.parse_args()
    
    # List ports mode
    if args.list:
        print("\n📋 Available COM Ports:")
        ports = list(serial.tools.list_ports.comports())
        if ports:
            for idx, port in enumerate(ports, 1):
                print(f"  {idx}. {port.device} - {port.description}")
        else:
            print("  No COM ports detected")
        sys.exit(0)
    
    # Determine COM port
    com_port = None
    
    if args.auto:
        com_port = find_esp32_port()
        if not com_port:
            print("\n✗ Could not auto-detect ESP32")
            print("Please specify the COM port manually:")
            print("  python monitor.py COM3")
            sys.exit(1)
    elif args.port:
        com_port = args.port
    else:
        # No arguments provided - try auto-detect
        com_port = find_esp32_port()
        if not com_port:
            print("\n✗ No COM port specified")
            print("\nUsage:")
            print("  python monitor.py COM3       # Specify COM port")
            print("  python monitor.py --auto     # Auto-detect")
            print("  python monitor.py --list     # List available ports")
            sys.exit(1)
    
    # Run main monitoring loop
    exit_code = main(com_port)
    sys.exit(exit_code)
