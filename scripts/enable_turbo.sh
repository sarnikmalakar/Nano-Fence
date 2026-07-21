#!/usr/bin/env bash
# Restores Intel Turbo Boost, Returns Governor to Powersave, and Re-enables ASLR

if [ "$EUID" -ne 0 ]; then
  echo "[-] Please run as root (sudo ./scripts/enable_turbo.sh)"
  exit 1
fi

echo "[*] Restoring CPU Governors to 'powersave'..."
for dev in /sys/devices/system/cpu/cpu*/cpufreq/scaling_governor; do
  if [ -f "$dev" ]; then
    echo "powersave" > "$dev"
  fi
done

if [ -f /sys/devices/system/cpu/intel_pstate/no_turbo ]; then
  echo "[*] Re-enabling Intel Turbo Boost..."
  echo "0" > /sys/devices/system/cpu/intel_pstate/no_turbo
  echo "[+] Intel Turbo Boost re-enabled."
fi

echo "[*] Re-enabling ASLR..."
echo 2 > /proc/sys/kernel/randomize_va_space
echo "[+] ASLR re-enabled."

echo "[+] Default OS settings restored."