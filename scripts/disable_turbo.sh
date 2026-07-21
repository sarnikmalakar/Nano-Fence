#!/usr/bin/env bash
# Silences Intel Turbo Boost, Locks Governor to Performance, and Disables ASLR

if [ "$EUID" -ne 0 ]; then
  echo "[-] Please run as root (sudo ./scripts/disable_turbo.sh)"
  exit 1
fi

echo "[*] Setting CPU Governors to 'performance'..."
for dev in /sys/devices/system/cpu/cpu*/cpufreq/scaling_governor; do
  if [ -f "$dev" ]; then
    echo "performance" > "$dev"
  fi
done

if [ -f /sys/devices/system/cpu/intel_pstate/no_turbo ]; then
  echo "[*] Disabling Intel Turbo Boost..."
  echo "1" > /sys/devices/system/cpu/intel_pstate/no_turbo
  echo "[+] Intel Turbo Boost disabled."
fi

echo "[*] Disabling ASLR (Address Space Layout Randomization)..."
echo 0 > /proc/sys/kernel/randomize_va_space
echo "[+] ASLR disabled."

echo "[+] System locked in deterministic profiling state."