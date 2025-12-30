"""
Debug script to show all running processes
Use this to find the exact process name for games that aren't being detected
"""

import psutil

print("\n" + "="*80)
print(" 🔍 RUNNING PROCESSES (sorted by CPU usage)")
print("="*80 + "\n")

# Get all processes with their info
processes = []
for proc in psutil.process_iter(['name', 'pid', 'cpu_percent']):
    try:
        processes.append(proc.info)
    except (psutil.NoSuchProcess, psutil.AccessDenied):
        pass

# Sort by CPU usage (highest first)
processes.sort(key=lambda x: x.get('cpu_percent', 0), reverse=True)

# Print top 30 processes
print(f"{'PROCESS NAME':<40} {'PID':<10} {'CPU %':<10}")
print("-" * 80)

for proc in processes[:30]:
    name = proc['name']
    pid = proc['pid']
    cpu = proc.get('cpu_percent', 0)
    print(f"{name:<40} {pid:<10} {cpu:.1f}%")

print("\n" + "="*80)
print("\nIf you see your game in the list above, add it to the game_processes")
print("dictionary in monitor.py with the exact process name shown.")
print("="*80 + "\n")
