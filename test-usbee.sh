#!/bin/bash
echo "=== USBee AX-Pro Diagnostic Script ==="
echo ""

echo "[1/5] Checking USB device..."
lsusb | grep 08a9 || echo "❌ Device not found"
echo ""

echo "[2/5] Scanning for Sigrok devices..."
sigrok-cli --scan 2>/dev/null | grep "CWAV USBee" || echo "❌ Sigrok detection failed"
echo ""

echo "[3/5] Checking power management..."
for dev in /sys/bus/usb/devices/*/idVendor; do
    if [ "$(cat $dev 2>/dev/null)" = "08a9" ]; then
        devpath=$(dirname $dev)
        echo "Control: $(cat $devpath/power/control 2>/dev/null)"
        echo "Autosuspend: $(cat $devpath/power/autosuspend 2>/dev/null)"
    fi
done
echo ""

echo "[4/5] Checking firmware files..."
ls /usr/share/sigrok-firmware/fx2lafw-cwav-usbeeax.fw 2>/dev/null && echo "✓ Firmware found" || echo "❌ Firmware missing"
echo ""

echo "[5/5] Testing capture..."
sigrok-cli -d fx2lafw --config samplerate=1MHz --samples 10 2>/dev/null && echo "✓ Capture successful" || echo "❌ Capture failed"
echo ""

echo "=== Diagnostic Complete ==="
