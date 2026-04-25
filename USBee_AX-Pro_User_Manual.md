# USBee AX-Pro Logic Analyzer - Complete User Manual

**Device:** CWAV USBee AX-Pro (USB ID: 08a9:0014)
**Chip:** Cypress CY7C68013A (FX2LP)
**Date:** January 20, 2026
**System:** Ubuntu 24.04 Noble

---

## Table of Contents

1. [Device Overview](#device-overview)
2. [Initial Setup](#initial-setup)
3. [Software Installation](#software-installation)
4. [Device Verification and Testing](#device-verification-and-testing)
5. [Troubleshooting Guide](#troubleshooting-guide)
6. [Using PulseView](#using-pulseview)
7. [FX2LP Reprogramming Guide](#fx2lp-reprogramming-guide)
8. [Custom Firmware Projects and Experiments](#custom-firmware-projects-and-experiments)
9. [Technical Specifications](#technical-specifications)
10. [Resources](#resources)

---

## Device Overview

### What is the USBee AX-Pro?

The USBee AX-Pro is a USB-based logic analyzer for digital signal analysis. It's perfect for:
- Debugging digital circuits
- Analyzing communication protocols (I2C, SPI, UART, etc.)
- Reverse engineering digital signals
- Educational electronics projects

### Hardware Specifications

- **Chip:** Cypress CY7C68013A (FX2LP)
- **Digital Channels:** 8 (D0-D7)
- **Additional Channel:** A0 (limited functionality)
- **Max Sample Rate:** 24 MHz
- **USB Interface:** USB 2.0 Full Speed
- **Firmware:** Loaded via USB (fx2lafw)

### Key Features

- 8 digital logic channels
- Up to 24 MHz sampling rate
- Protocol decoders (I2C, SPI, UART, CAN, etc.)
- Cross-platform support (Linux, Windows, Mac)
- Open-source software (Sigrok/PulseView)
- Reprogrammable FX2LP chip

---

## Initial Setup

### Step 1: Identify the Device

Plug in the USBee AX-Pro and verify detection:

```bash
lsusb | grep -i usbee
```

Expected output:
```
Bus 004 Device 002: ID 08a9:0014 CWAV Inc. USBee AX-Pro
```

### Step 2: Check USB Connection

```bash
lsusb -v -d 08a9:0014
```

You should see device details including:
- Vendor: CWAV Inc.
- Product: USBee AX-Pro
- bcdDevice: 1b.00

---

## Software Installation

### Required Packages

Install Sigrok, PulseView, and firmware:

```bash
sudo apt update
sudo apt install -y sigrok-cli pulseview libsigrok4t64 libsigrokdecode4 sigrok-firmware-fx2lafw
```

**Package descriptions:**
- **sigrok-cli**: Command-line tool for device control
- **pulseview**: Graphical user interface
- **libsigrok4t64**: Sigrok library
- **libsigrokdecode4**: Protocol decoder library
- **sigrok-firmware-fx2lafw**: FX2 firmware files

### Optional: FX2 Programming Tools

For custom firmware development:

```bash
sudo apt install -y cycfx2prog fxload sdcc
```

**Tool descriptions:**
- **fxload**: Upload firmware to FX2LP RAM (temporary)
- **cycfx2prog**: Program FX2LP EEPROM (permanent)
- **sdcc**: Small Device C Compiler for 8051/FX2

### Verify Installation

Check if the device is detected:

```bash
sigrok-cli --scan
```

Expected output:
```
fx2lafw:conn=4.X - CWAV USBee AX [S/N: CWAV USBee AX] with 9 channels: D0 D1 D2 D3 D4 D5 D6 D7 A0
```

### Check Device Details

```bash
sigrok-cli -d fx2lafw:conn=4.X --show
```

This displays:
- Channel configuration (D0-D7, A0)
- Supported sample rates (20 kHz - 24 MHz)
- Trigger capabilities

---

## Device Verification and Testing

This section documents comprehensive verification steps to ensure your USBee AX-Pro is working correctly.

### Step 1: Verify USB Detection

First, confirm the device is properly connected and recognized by the system:

```bash
lsusb
```

Look for this line in the output:
```
Bus 002 Device 017: ID 08a9:0014 CWAV Inc. USBee AX-Pro
```

To filter specifically for the USBee device:
```bash
lsusb | grep -i usbee
```

Or search by USB ID:
```bash
lsusb | grep 08a9
```

### Step 2: Check Detailed USB Information

Get detailed device descriptor information:

```bash
lsusb -v -d 08a9:0014 2>/dev/null | head -40
```

**What to verify:**
- **Vendor:** CWAV Inc.
- **Product:** USBee AX-Pro
- **Manufacturer string:** "sigrok"
- **Product string:** "fx2lafw"
- **Serial Number:** "CWAV USBee AX"
- **bDeviceClass:** 255 (Vendor Specific)
- **Configuration:** Bus Powered, 100mA

Example output:
```
Device Descriptor:
  bLength                18
  bDescriptorType         1
  bcdUSB               2.00
  bDeviceClass          255 Vendor Specific Class
  idVendor           0x08a9 CWAV Inc.
  idProduct          0x0014 USBee AX-Pro
  iManufacturer           1 sigrok
  iProduct                2 fx2lafw
  iSerial                 3 CWAV USBee AX
```

### Step 3: View USB Device Tree

Check the device's position in the USB hierarchy:

```bash
lsusb -t
```

Look for the USBee device. Example:
```
/:  Bus 002.Port 001: Dev 001, Class=root_hub, Driver=ehci-pci/8p, 480M
    |__ Port 005: Dev 017, If 0, Class=Vendor Specific Class, Driver=[none], 480M
```

**Important notes:**
- The device should appear on a USB 2.0 (480M) bus
- Driver shows `[none]` - this is normal! Sigrok uses userspace drivers via libusb
- Device number may change on reconnection (e.g., Dev 017)

### Step 4: Scan for Sigrok Devices

Use sigrok-cli to detect the logic analyzer:

```bash
sigrok-cli --scan
```

**Expected output:**
```
The following devices were found:
demo - Demo device with 13 channels: D0 D1 D2 D3 D4 D5 D6 D7 A0 A1 A2 A3 A4
fx2lafw:conn=2.17 - CWAV USBee AX [S/N: CWAV USBee AX] with 9 channels: D0 D1 D2 D3 D4 D5 D6 D7 A0
```

**Notes:**
- The `demo` device is a virtual device (always present, ignore it)
- Your device connection string may differ (e.g., `2.17`, `4.5`, etc.)
- You should see **9 channels:** D0-D7 (8 digital) + A0 (1 additional)

### Step 5: Check Device Capabilities

Display full device capabilities and configuration options:

```bash
sigrok-cli -d fx2lafw:conn=2.17 --show
```

**What this shows:**

**Driver Functions:**
- Logic analyzer

**Supported Sample Rates:**
- 20 kHz (default)
- 25 kHz, 50 kHz, 100 kHz, 200 kHz, 250 kHz, 500 kHz
- 1 MHz, 2 MHz, 3 MHz, 4 MHz, 6 MHz, 8 MHz
- 12 MHz, 16 MHz, 24 MHz, 48 MHz

**Supported Triggers:**
- `0` - Trigger on LOW level
- `1` - Trigger on HIGH level
- `r` - Rising edge
- `f` - Falling edge
- `e` - Either edge

**Channel Groups:**
- Logic: D0 D1 D2 D3 D4 D5 D6 D7
- A0: channel A0

### Step 6: Verify Power Management Settings

Check USB power management configuration (critical for stability):

```bash
# Find your device path (replace 2-5 with your actual device path)
ls /sys/bus/usb/devices/ | grep "^2-"

# Check power control (should be "on")
cat /sys/bus/usb/devices/2-5/power/control

# Check autosuspend (should be "-1" = disabled)
cat /sys/bus/usb/devices/2-5/power/autosuspend
```

**Expected values:**
- `control`: `on` (device stays powered)
- `autosuspend`: `-1` (autosuspend disabled)

**If values are incorrect, apply fixes from the Troubleshooting Guide (Problem 1).**

### Step 7: Check Installed Packages

Verify all required packages are installed:

```bash
dpkg -l | grep -E "sigrok|fx2"
```

**Required packages:**
```
ii  cycfx2prog                    0.47-1.1           FX2 programmer
ii  libsigrok4t64                 0.5.2-5.1build2    sigrok library
ii  libsigrokcxx4t64              0.5.2-5.1build2    sigrok C++ library
ii  libsigrokdecode4              0.5.3-4build3      protocol decoder library
ii  pulseview                     0.4.2-3build4      GUI application
ii  sigrok-cli                    0.7.2-1build2      CLI tool
ii  sigrok-firmware-fx2lafw       0.1.7-1            FX2 firmware files
```

### Step 8: Verify Firmware Files

Check that FX2 firmware files are installed:

```bash
ls -lh /usr/share/sigrok-firmware/
```

**You should see these firmware files:**

**Logic Analyzer Firmware:**
- `fx2lafw-cwav-usbeeax.fw` - **Your device (8 channels)**
- `fx2lafw-cwav-usbeedx.fw` - USBeeDX variant
- `fx2lafw-cwav-usbeesx.fw` - USBeeSX variant
- `fx2lafw-cwav-usbeezx.fw` - USBeeZX variant
- `fx2lafw-sigrok-fx2-8ch.fw` - Generic 8-channel
- `fx2lafw-sigrok-fx2-16ch.fw` - Generic 16-channel
- `fx2lafw-saleae-logic.fw` - Saleae Logic clone

**Oscilloscope Firmware (FX2LP can be reprogrammed):**
- `fx2lafw-hantek-6022be.fw` - Hantek 6022BE
- `fx2lafw-hantek-6022bl.fw` - Hantek 6022BL
- `fx2lafw-sainsmart-dds120.fw` - SainSmart DDS120

### Step 9: Test Data Capture

Perform a test capture to verify the device is working:

```bash
sigrok-cli -d fx2lafw:conn=2.17 --config samplerate=1MHz --samples 100 --channels D0,D1,D2,D3 -O ascii
```

**What this command does:**
- Captures on channels D0, D1, D2, D3
- Sample rate: 1 MHz
- Captures 100 samples
- Output format: ASCII waveform

**Expected output:**
```
libsigrok 0.5.2
Acquisition with 4/9 channels at 1 MHz
D0:"""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""
D1:""\...../"\...../"\...../"\..../"\...../"\...../"\...../"\....
D2:"""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""
D3:"""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""
```

**Interpretation:**
- Flat lines (`""""`) = no signal or constant level
- Waveforms (`/"\`) = active digital signals
- If you see activity on any channel, the device is capturing correctly!

**Note:** If no probes are connected, you may see random noise or flat signals. This is normal.

### Step 10: Verify Protocol Decoders

Check available protocol decoders:

```bash
ls /usr/share/libsigrokdecode/decoders/ | grep -E "^(i2c|spi|uart|can|jtag|usb)" | sort
```

**Common decoders you should see:**
- `can` - CAN bus
- `i2c` - I2C protocol
- `i2cdemux` - I2C demultiplexer
- `i2cfilter` - I2C filter
- `jtag` - JTAG debugger protocol
- `jtag_ejtag` - EJTAG variant
- `jtag_stm32` - STM32-specific JTAG
- `spi` - SPI protocol
- `spiflash` - SPI flash memory
- `uart` - UART/serial
- `usb_packet` - USB packet decoder
- `usb_power_delivery` - USB-PD
- `usb_request` - USB requests
- `usb_signalling` - USB signaling

### Step 11: Test PulseView (Optional)

Launch the GUI application to ensure it works:

```bash
pulseview
```

**What should happen:**
1. PulseView window opens
2. Device dropdown shows: "CWAV USBee AX"
3. You can select the device and see channels D0-D7, A0
4. No crashes or errors

**If PulseView crashes:** See Troubleshooting Guide - Problem 1 (USB power management)

### Verification Checklist

Use this checklist to confirm your device is fully operational:

- [ ] Device appears in `lsusb` output (ID 08a9:0014)
- [ ] Device descriptor shows "sigrok" and "fx2lafw"
- [ ] `sigrok-cli --scan` detects "CWAV USBee AX"
- [ ] Device shows 9 channels (D0-D7, A0)
- [ ] All sample rates available (20 kHz - 48 MHz)
- [ ] Trigger types supported (0, 1, r, f, e)
- [ ] USB power control = "on"
- [ ] USB autosuspend = "-1" (disabled)
- [ ] All required packages installed
- [ ] Firmware files present in `/usr/share/sigrok-firmware/`
- [ ] Test capture completes successfully
- [ ] Protocol decoders available (i2c, spi, uart, etc.)
- [ ] PulseView launches without crashing

**If all items are checked:** ✅ Your USBee AX-Pro is fully operational!

**If any items fail:** See the Troubleshooting Guide below.

### Quick Diagnostic Script

Save this as `test-usbee.sh` for quick verification:

```bash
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
```

Run it with:
```bash
chmod +x test-usbee.sh
./test-usbee.sh
```

---

## Troubleshooting Guide

### Problem 1: PulseView Crashes on Startup

**Symptoms:**
- PulseView opens then immediately closes
- Error: "Unable to claim USB interface"
- Logs show: "Another program or driver has already claimed it"

**Root Cause:**
USB power management was causing the device to disconnect/reconnect repeatedly.

**Solution:**

1. **Disable USB autosuspend:**
   ```bash
   sudo sh -c 'echo -1 > /sys/bus/usb/devices/4-1/power/autosuspend'
   ```

2. **Force USB device to stay powered:**
   ```bash
   sudo sh -c 'echo on > /sys/bus/usb/devices/4-1/power/control'
   ```

3. **Make permanent (optional):**
   Create `/etc/udev/rules.d/99-usbee-power.rules`:
   ```
   # Disable autosuspend for USBee AX-Pro
   ACTION=="add", SUBSYSTEM=="usb", ATTR{idVendor}=="08a9", ATTR{idProduct}=="0014", ATTR{power/control}="on", ATTR{power/autosuspend}="-1"
   ```

   Then reload rules:
   ```bash
   sudo udevadm control --reload-rules
   sudo udevadm trigger
   ```

### Problem 2: "No drivers" or "Device not found"

**Symptoms:**
- PulseView shows no device
- "No supported device detected"

**Solutions:**

1. **Check device connection:**
   ```bash
   lsusb | grep 08a9
   ```

2. **Verify firmware loaded:**
   ```bash
   sigrok-cli --scan
   ```

3. **Check permissions:**
   ```bash
   ls -la /dev/bus/usb/004/*  # Check your bus number
   groups | grep plugdev      # Verify you're in plugdev group
   ```

4. **Add user to plugdev group (if needed):**
   ```bash
   sudo usermod -a -G plugdev $USER
   ```
   Then **log out and back in** for changes to take effect.

5. **Reload udev rules:**
   ```bash
   sudo udevadm control --reload-rules
   sudo udevadm trigger
   ```

### Problem 3: Device Keeps Disconnecting

**Symptoms:**
- Kernel log shows: "disabled by hub (EMI?), re-enabling..."
- Device number changes frequently
- Intermittent connection

**Solutions:**

1. **Check USB cable quality** - use a shielded cable
2. **Try a different USB port** - preferably USB 2.0
3. **Apply power management fix** (see Problem 1)
4. **Check for electrical interference** - move away from noisy devices

### Problem 4: Permission Denied Errors

**Symptoms:**
- "Permission denied" when accessing device
- Can't claim USB interface

**Solution:**

The udev rules should already be installed, but verify:

```bash
ls -la /lib/udev/rules.d/*sigrok*
```

Expected files:
- `60-libsigrok.rules`
- `61-libsigrok-plugdev.rules`
- `61-libsigrok-uaccess.rules`

If missing, reinstall:
```bash
sudo apt install --reinstall libsigrok4t64
```

### Problem 5: Firmware Upload Failed

**Symptoms:**
- "Failed to open resource 'fx2lafw-cwav-usbeeax.fw'"
- Firmware upload errors

**Solution:**

Install firmware package:
```bash
sudo apt install sigrok-firmware-fx2lafw
```

Verify firmware exists:
```bash
ls -la /usr/share/sigrok-firmware/fx2lafw-cwav-usbeeax.fw
```

### Quick Diagnostic Commands

```bash
# Check device presence
lsusb | grep 08a9

# Scan for sigrok devices
sigrok-cli --scan

# Check USB power status
cat /sys/bus/usb/devices/4-1/power/control
cat /sys/bus/usb/devices/4-1/power/autosuspend

# View recent USB events
sudo dmesg | tail -50 | grep -i usb

# Check user groups
groups

# Test device access
sigrok-cli -d fx2lafw --show
```

---

## Using PulseView

### Launching PulseView

**GUI Launch:**
```bash
pulseview
```

**Command line with logging:**
```bash
pulseview --loglevel 3 > /tmp/pulseview.log 2>&1 &
```

**Launch with specific device:**
```bash
pulseview --driver fx2lafw:conn=4.X
```

### Connecting to Device

1. Open PulseView
2. Click the **device dropdown** at the top (or plug icon)
3. Click **"Connect to Device"**
4. Expand **"fx2lafw"** driver
5. Select **"CWAV USBee AX"**
6. Click **OK**

### Basic Usage

#### Configure Channels

1. **Enable channels** you want to use (D0-D7)
2. **Right-click channel names** to rename them (e.g., "CLK", "DATA", "CS")
3. **Set voltage threshold** if needed (default is TTL: 1.4V)

#### Set Sample Rate

1. Click the **sample rate dropdown**
2. Select from: 20 kHz to 24 MHz
3. Higher rates = shorter capture time

**Recommended rates:**
- **I2C, UART:** 1-2 MHz
- **SPI:** 4-8 MHz
- **High-speed digital:** 12-24 MHz

#### Configure Triggers

1. Click a channel's **trigger icon** (small triangle)
2. Options:
   - **0**: Trigger on LOW level
   - **1**: Trigger on HIGH level
   - **r**: Rising edge (LOW to HIGH)
   - **f**: Falling edge (HIGH to LOW)
   - **e**: Either edge (any change)

#### Capture Data

1. Set **sample count** or enable **continuous mode**
2. Click **Run** button (▶ play icon)
3. Wait for trigger condition
4. View captured waveforms

#### Using Protocol Decoders

1. Click **"Add protocol decoder"** (stack icon)
2. Select protocol (e.g., I2C, SPI, UART)
3. **Configure decoder:**
   - Assign channels (CLK, DATA, etc.)
   - Set parameters (baud rate, bit order, etc.)
4. Decoder output appears below waveforms

**Common Protocols:**
- **I2C**: Assign SDA and SCL channels
- **SPI**: Assign CLK, MOSI, MISO, CS
- **UART**: Assign TX/RX, set baud rate
- **CAN**: Assign CAN_RX, set bit rate

#### Saving and Exporting

- **Save session:** File → Save As (.sr file)
- **Export data:** File → Export → Choose format
  - CSV
  - VCD (Value Change Dump)
  - Analog data

### PulseView Tips

- **Zoom:** Mouse wheel or Ctrl + Plus/Minus
- **Pan:** Click and drag waveform area
- **Measure:** Click and drag cursors
- **Stack decoders:** Add multiple protocol layers (e.g., I2C → EEPROM)
- **Color coding:** Right-click channel to change colors

---

## FX2LP Reprogramming Guide

### Overview

The Cypress CY7C68013A (FX2LP) chip in your USBee is **fully reprogrammable**. It's essentially a blank USB canvas that can become almost any USB device.

### How Firmware Loading Works

**Current Setup:**
- Chip boots in **unconfigured mode**
- Sigrok uploads **fx2lafw** firmware to **RAM** via USB
- Firmware loads on every power cycle
- Nearly **unbrickable** (unplug to reset)

**Alternative Setup:**
- Program firmware to **EEPROM** (permanent)
- Chip boots directly with custom firmware
- Can still be reprogrammed

### Available Firmware Options

Located in `/usr/share/sigrok-firmware/`:

#### Logic Analyzers
- `fx2lafw-cwav-usbeeax.fw` - **Current, 8 channels**
- `fx2lafw-sigrok-fx2-16ch.fw` - 16 channel version
- `fx2lafw-saleae-logic.fw` - Saleae Logic clone
- `fx2lafw-cwav-usbeedx.fw` - USBeeDX variant
- `fx2lafw-cwav-usbeesx.fw` - USBeeSX variant

#### Oscilloscopes
- `fx2lafw-hantek-6022be.fw` - 20MHz 2-channel oscilloscope
- `fx2lafw-hantek-6022bl.fw` - Hantek 6022BL
- `fx2lafw-sainsmart-dds120.fw` - SainSmart DDS120

### Loading Alternative Firmware (Temporary)

Load firmware to RAM (lost on unplug):

```bash
# First, unplug the device, then plug it back in
# Find the device path
lsusb | grep 08a9

# Load firmware (example: 16-channel version)
sudo fxload -t fx2lp -D /dev/bus/usb/004/XXX -I /usr/share/sigrok-firmware/fx2lafw-sigrok-fx2-16ch.fw
```

**Note:** Device will re-enumerate with new firmware. Check with `sigrok-cli --scan`.

### Programming EEPROM (Permanent)

**Warning:** This makes firmware permanent until reprogrammed.

```bash
# Install programming tool
sudo apt install cycfx2prog

# Write firmware to EEPROM (requires .ihx format)
cycfx2prog prg:firmware.ihx run
```

**To restore to USB-bootable mode:**
```bash
cycfx2prog erase
```

### Custom Firmware Development

#### Prerequisites

Installed tools:
- **sdcc**: C compiler for 8051
- **fx2lib**: FX2 library (download separately)
- Text editor

#### Example: Blink LED Firmware

```c
/* blink.c - Simple FX2LP LED blinker */
#include <fx2regs.h>
#include <delay.h>

void main() {
    // Set Port A as output
    OEA = 0xFF;

    // Blink forever
    while(1) {
        IOA = 0xFF;  // All pins HIGH
        DELAY_MS(500);
        IOA = 0x00;  // All pins LOW
        DELAY_MS(500);
    }
}
```

#### Compile Custom Firmware

```bash
# Clone fx2lib
git clone https://github.com/djmuhlestein/fx2lib.git
cd fx2lib

# Compile your code
sdcc -mmcs51 -I./include blink.c fx2.lib

# Convert to Intel HEX format
objcopy -I ihex -O binary blink.ihx blink.bin

# Load to device
sudo fxload -t fx2lp -D /dev/bus/usb/004/XXX -I blink.ihx
```

### FX2LP Capabilities

**Hardware Features:**
- **CPU:** 48 MHz 8051 core
- **RAM:** 16 KB
- **USB:** 2.0 High Speed (480 Mbps capable)
- **GPIO:** 4 programmable 8-bit ports (A, B, C, D)
- **Peripherals:** I2C, SPI, UART capable
- **Interrupts:** Multiple interrupt sources
- **Timers:** 8051 timers available

**What You Can Build:**
- USB to UART/SPI/I2C/JTAG bridges
- Custom HID devices (keyboards, mice, game controllers)
- Data acquisition systems
- Protocol analyzers
- Software-defined radio interfaces
- High-speed data loggers
- USB mass storage devices
- Audio devices
- Custom USB peripherals

### Development Resources

**FX2 Libraries and Examples:**
- [fx2lib](https://github.com/djmuhlestein/fx2lib) - FX2LP development library
- [fx2lafw source](https://github.com/sigrokproject/fx2lafw) - Sigrok firmware
- [fx2_samples](https://github.com/hansiglaser/fx2_samples) - Example projects

**Documentation:**
- Cypress EZ-USB FX2LP Datasheet
- TRM (Technical Reference Manual): EZ-USB FX2LP
- AN2131 / AN2135 datasheets (older but similar)

**Tutorials:**
- [FX2LP Tutorial](http://www.triplespark.net/elec/periph/USB-FX2/) by TripleSpark
- Sigrok wiki: https://sigrok.org/wiki/Fx2lafw

**Online Communities:**
- Sigrok mailing list
- EEVblog forums
- Reddit: r/embedded, r/electronics

### Advanced: EEPROM Boot and 2-Wire Control

This section covers two advanced topics:
1. **EEPROM Boot Mode** - Running FX2LP completely standalone without USB
2. **UART 2-Wire Control** - Controlling FX2LP via serial communication (easier to implement)

#### Understanding EEPROM Boot Mode

The FX2LP can boot firmware from an external I2C EEPROM, allowing it to operate **completely standalone** without any USB host connection.

**How it works:**

When the FX2LP powers on, it follows this sequence:
```
Power On
   ↓
Check for I2C EEPROM at address 0x51
   ↓
   ├─→ EEPROM Found → Load firmware → Run autonomously
   └─→ No EEPROM → USB boot mode → Wait for PC to upload firmware
```

**EEPROM Connection - Specific Pins:**

The FX2LP has dedicated I2C pins for EEPROM boot:

| FX2LP Pin | Function | EEPROM Pin (24LC64/128/256) |
|-----------|----------|------------------------------|
| **Pin 31 (SDA)** | I2C Data | Pin 5 (SDA) |
| **Pin 32 (SCL)** | I2C Clock | Pin 6 (SCL) |
| **VCC** | +3.3V | Pin 8 (VCC) |
| **GND** | Ground | Pins 1,2,3,4,7 (GND, A0, A1, A2) |

**Complete EEPROM Connection Diagram:**

```
FX2LP CY7C68013A                    24LC64/128/256 EEPROM
(56-pin QFN package)                (8-pin DIP or SOIC)

Pin 31 (SDA) ──────────┬─────────── Pin 5 (SDA)
                       │
                     4.7kΩ ← Pull-up to +3.3V
                       │
Pin 32 (SCL) ──────────┼─────────── Pin 6 (SCL)
                       │
                     4.7kΩ ← Pull-up to +3.3V

VCC (+3.3V) ───────────────────────── Pin 8 (VCC)

GND ───────────────────────────────── Pins 1,2,3,4,7 (GND/Addr)
                                       Set A0=A1=A2=GND for address 0x51
```

**Critical Requirements:**

⚠️ **Must have pull-up resistors!**
- 4.7kΩ resistor from SDA to +3.3V
- 4.7kΩ resistor from SCL to +3.3V
- Without these, I2C communication will fail!

⚠️ **EEPROM must be at address 0x51**
- Connect A0, A1, A2 pins to GND
- This sets the I2C address to 0x51 (factory default)
- FX2LP only looks for EEPROM at this specific address

**Finding EEPROM Pins on Your USBee Board:**

**Method 1: Visual Inspection**

Look for these on your USBee board:
- Unpopulated 8-pin SOIC pads (often labeled "U2" or "EEPROM")
- Test points labeled SDA, SCL, I2C
- Through-holes for EEPROM socket

**Method 2: Check if EEPROM Already Installed**

Some USBee boards come with an EEPROM already installed!

Look for:
- 8-pin chip near the FX2LP
- Part number: 24LC64, 24AA64, AT24C64, or similar

If found, you can reprogram it directly:
```bash
# Check if EEPROM is present
cycfx2prog

# Write firmware to existing EEPROM
cycfx2prog prg:firmware.ihx run
```

**Method 3: FX2LP Pin Identification**

The CY7C68013A-56 (56-pin QFN package - most common) pinout:

```
        Top View of FX2LP Chip
        (looking down at chip)

    Pin 1 marker (dot) →
         ↓
    ┌─────────────────┐
  8 │                 │ 1
    │   CY7C68013A    │
 16 │     FX2LP       │ 9
    │    56-QFN       │
 24 │                 │ 17
    │                 │
 32 │ ← Pin 32 (SCL)  │ 25
    │ ← Pin 31 (SDA)  │
    └─────────────────┘
       40          33

To find pins:
1. Locate Pin 1 (marked with dot or notch)
2. Count counter-clockwise
3. Pin 31 and 32 are on the opposite side from Pin 1
```

**Connection Options:**

**Option 1: Permanent Connection (Soldered)**

Pros:
- Reliable, professional solution
- Compact, embedded product
- Auto-boots on power-up

Cons:
- Requires soldering skills
- Permanent board modification
- Need to identify correct pins

**Option 2: Temporary Connection (Test Clip)**

Pros:
- No permanent modification
- Easy to test
- Reversible

Cons:
- Less reliable connection
- Need SOIC test clip ($5-10)

**Option 3: Pre-programmed EEPROM**

Pros:
- Program EEPROM separately (safe)
- Use CH341A programmer or Arduino
- Verify contents before connecting

Cons:
- Two-step process
- Need EEPROM programmer

**Programming the EEPROM:**

```bash
# Write firmware permanently to EEPROM
cycfx2prog prg:firmware.ihx run

# Or write .iic format file
cycfx2prog write:firmware.iic

# Erase EEPROM to return to USB boot mode
cycfx2prog erase

# Verify EEPROM contents
cycfx2prog dump
```

**Standalone EEPROM Boot Applications:**

Once configured, the FX2LP can run completely standalone:
- Battery-powered data logger
- Embedded sensor hub
- LED controller with pre-programmed animations
- CNC/motor controller
- Industrial automation controller
- Automotive diagnostics tool
- Remote monitoring station

#### UART 2-Wire Control (Recommended Alternative)

**Why UART is easier than EEPROM boot:**

If you want to control the FX2LP via just 2 wires but don't want to deal with EEPROM connections, **UART control is much simpler**:

✅ Uses existing D0/D1 pins (already accessible on probe connector)
✅ No soldering or board modification needed
✅ Load firmware via USB (as you normally do)
✅ Control from Arduino/ESP32/Raspberry Pi
✅ Can test **immediately** with no extra hardware

**How UART Control Works:**

```
┌──────────────┐         ┌──────────────┐
│   Arduino    │         │  USBee       │
│   ESP32      │ TX ───> │  D0 (RX)     │
│   RPi        │ RX <─── │  D1 (TX)     │
│              │ GND ─── │  GND         │
└──────────────┘         └──────────────┘
                              │
                        USB (power only)
                         or battery
```

**Connection:**
- Arduino/ESP32 TX → USBee D0 (UART RX)
- Arduino/ESP32 RX → USBee D1 (UART TX)
- Common GND
- USBee still powered via USB (data lines unused)

**Commands:**
- `'H'` - Set all GPIO high
- `'L'` - Set all GPIO low
- `'R'` - Read current GPIO state
- `'T'` - Toggle all pins
- `'0'-'7'` - Toggle individual pin
- `'S'` - Get status
- `'?'` - Help

**Complete Firmware Example:**

Save as `uart_control.c`:

```c
/*
 * FX2LP UART Control Firmware
 * Use D0 (RX) and D1 (TX) for serial communication
 */

#include <fx2regs.h>
#include <fx2macros.h>
#include <delay.h>

#define BAUD_RATE 115200

volatile unsigned char gpio_state = 0x00;

// Simplified bit-banged UART on PB0 (RX) and PB1 (TX)
void uart_init(void) {
    OEB &= ~0x01;  // PB0 input (RX)
    OEB |= 0x02;   // PB1 output (TX)
    IOB |= 0x02;   // TX idle high
}

void uart_putchar(char c) {
    unsigned char bit;
    // Start bit
    IOB &= ~0x02; DELAY_US(9);
    // Data bits
    for (bit = 0; bit < 8; bit++) {
        if (c & (1 << bit)) IOB |= 0x02; else IOB &= ~0x02;
        DELAY_US(9);
    }
    // Stop bit
    IOB |= 0x02; DELAY_US(9);
}

void uart_puts(const char *str) {
    while (*str) uart_putchar(*str++);
}

char uart_getchar(void) {
    unsigned char c = 0, bit;
    // Wait for start bit
    while (IOB & 0x01);
    DELAY_US(4); // Wait to middle
    // Read data bits
    for (bit = 0; bit < 8; bit++) {
        DELAY_US(9);
        if (IOB & 0x01) c |= (1 << bit);
    }
    DELAY_US(9); // Stop bit
    return c;
}

unsigned char uart_available(void) {
    return !(IOB & 0x01); // Start bit detected
}

void process_command(char cmd) {
    unsigned char pin;

    switch (cmd) {
        case 'H': // All high
            gpio_state = 0xFF;
            IOB = gpio_state;
            uart_puts("OK: All HIGH\n");
            break;

        case 'L': // All low
            gpio_state = 0x00;
            IOB = gpio_state;
            uart_puts("OK: All LOW\n");
            break;

        case 'R': // Read GPIO
            gpio_state = IOB;
            uart_puts("GPIO: 0x");
            uart_putchar((gpio_state >> 4) < 10 ?
                        (gpio_state >> 4) + '0' :
                        (gpio_state >> 4) - 10 + 'A');
            uart_putchar((gpio_state & 0x0F) < 10 ?
                        (gpio_state & 0x0F) + '0' :
                        (gpio_state & 0x0F) - 10 + 'A');
            uart_putchar('\n');
            break;

        case 'T': // Toggle all
            gpio_state = ~gpio_state;
            IOB = gpio_state;
            uart_puts("OK: Toggled\n");
            break;

        case '0': case '1': case '2': case '3':
        case '4': case '5': case '6': case '7':
            pin = cmd - '0';
            gpio_state ^= (1 << pin);
            IOB = gpio_state;
            uart_puts("OK: D");
            uart_putchar(cmd);
            uart_puts(" toggled\n");
            break;

        case 'S': // Status
            uart_puts("USBee UART Control v1.0\n");
            uart_puts("GPIO: 0x");
            uart_putchar((gpio_state >> 4) < 10 ?
                        (gpio_state >> 4) + '0' :
                        (gpio_state >> 4) - 10 + 'A');
            uart_putchar((gpio_state & 0x0F) < 10 ?
                        (gpio_state & 0x0F) + '0' :
                        (gpio_state & 0x0F) - 10 + 'A');
            uart_putchar('\n');
            break;

        case '?': // Help
            uart_puts("Commands: H=HIGH L=LOW R=Read T=Toggle 0-7=Pin S=Status\n");
            break;

        default:
            uart_puts("ERR: Unknown\n");
            break;
    }
}

void main(void) {
    char cmd;

    // Initialize
    uart_init();
    OEB = 0xFC; // PB7-PB2 outputs, PB1=TX, PB0=RX
    IOB = 0x00;
    gpio_state = 0x00;

    // Startup message
    DELAY_MS(100);
    uart_puts("\n\nUSBee UART Control Ready\n");
    uart_puts("Baud: 115200\n");
    uart_puts("> ");

    // Main loop
    while (1) {
        if (uart_available()) {
            cmd = uart_getchar();
            uart_putchar(cmd); uart_putchar('\n');
            process_command(cmd);
            uart_puts("> ");
        }
        DELAY_MS(1);
    }
}
```

**Compilation:**

```bash
# Compile firmware
cd ~/fx2lib
sdcc -mmcs51 -I./include uart_control.c fx2.lib

# This creates uart_control.ihx

# Load to USBee
sudo fxload -t fx2lp -D /dev/bus/usb/002/017 -I uart_control.ihx
```

**Arduino Control Example:**

Save as `arduino_usbee_control.ino`:

```cpp
/*
 * Arduino USBee Control
 *
 * Connections:
 *   Arduino TX (Pin 1) -> USBee D0 (RX)
 *   Arduino RX (Pin 0) -> USBee D1 (TX)
 *   Arduino GND -> USBee GND
 */

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println("Arduino controlling USBee...");
}

void loop() {
  // Set all high
  Serial.write('H');
  delay(1000);

  // Set all low
  Serial.write('L');
  delay(1000);

  // Toggle each pin
  for (int i = 0; i < 8; i++) {
    Serial.write('0' + i);
    delay(300);
  }

  // Read state
  Serial.write('R');
  delay(500);

  // Print any responses
  while (Serial.available()) {
    char c = Serial.read();
    // Could forward to Serial Monitor via Serial1 if available
  }
}
```

**Testing with Serial Terminal:**

If you have a USB-to-serial adapter:

```bash
# Connect:
#   Adapter TX -> USBee D0
#   Adapter RX -> USBee D1
#   Adapter GND -> USBee GND

# Open terminal
screen /dev/ttyUSB0 115200

# Or
minicom -D /dev/ttyUSB0 -b 115200

# Type commands:
H     # All high
L     # All low
R     # Read state
T     # Toggle
0     # Toggle D0
?     # Help
S     # Status
```

**ESP32 WiFi Control Example:**

```cpp
#include <WiFi.h>
#include <WebServer.h>

WebServer server(80);

void setup() {
  Serial2.begin(115200); // TX=17, RX=16 to USBee

  WiFi.begin("YourSSID", "YourPassword");
  while (WiFi.status() != WL_CONNECTED) delay(500);

  server.on("/high", []() {
    Serial2.write('H');
    server.send(200, "text/plain", "All HIGH");
  });

  server.on("/low", []() {
    Serial2.write('L');
    server.send(200, "text/plain", "All LOW");
  });

  server.on("/read", []() {
    Serial2.write('R');
    delay(50);
    String response = "";
    while (Serial2.available()) {
      response += (char)Serial2.read();
    }
    server.send(200, "text/plain", response);
  });

  server.begin();
}

void loop() {
  server.handleClient();
}
```

Now you can control USBee from a web browser!

**Raspberry Pi Python Example:**

```python
import serial
import time

# Open UART connection
uart = serial.Serial('/dev/ttyUSB0', 115200, timeout=1)
time.sleep(2)

# Send commands
uart.write(b'H')  # All high
print(uart.readline().decode())

uart.write(b'R')  # Read state
print(uart.readline().decode())

uart.close()
```

**Advantages of UART Control vs EEPROM Boot:**

| Feature | UART Control | EEPROM Boot |
|---------|--------------|-------------|
| Ease of setup | ✅ Very easy | ⚠️ Requires finding pins |
| Hardware modification | ✅ None needed | ⚠️ Soldering required |
| Testing | ✅ Immediate | ⚠️ Must program EEPROM |
| Firmware updates | ✅ Load via USB | ⚠️ Reprogram EEPROM |
| Control source | Arduino/ESP32/RPi | Autonomous |
| USB dependency | ⚠️ Needs USB power | ✅ Fully standalone |
| Complexity | ✅ Simple | ⚠️ More complex |

**Recommendation:**

- **Start with UART control** - Easiest to test, uses existing pins
- **Use EEPROM boot later** - If you need truly standalone operation

**UART Control Use Cases:**

1. **WiFi Logic Analyzer** - ESP32 + USBee, view captures on web browser
2. **Raspberry Pi GPIO Expansion** - Add 8 more GPIO pins to RPi
3. **Arduino Project** - Use USBee for high-speed GPIO operations
4. **Remote Control** - Control via serial terminal over SSH
5. **Automated Testing** - Script-driven hardware testing

#### Comparison: Control Methods

| Method | Wires | Setup Difficulty | Best For |
|--------|-------|------------------|----------|
| **USB (normal)** | USB cable | Easy | Development, PulseView |
| **UART** | 2 (TX/RX/GND) | Easy | External MCU control |
| **I2C** | 2 (SDA/SCL/GND) | Medium | Multi-device sensor networks |
| **EEPROM Boot** | Internal (soldered) | Hard | Fully autonomous products |
| **SPI** | 4 (MOSI/MISO/SCK/CS) | Medium | High-speed data transfer |

**Quick Start Guide:**

**Want to test 2-wire control TODAY?**

1. Compile UART control firmware (above)
2. Load via USB: `sudo fxload -t fx2lp -D /dev/bus/usb/002/017 -I uart_control.ihx`
3. Connect Arduino TX→D0, RX→D1, GND→GND
4. Upload Arduino sketch (above)
5. Watch USBee pins toggle!

**No extra hardware needed - uses existing probe connector pins!**

### Safety Notes

1. **Voltage levels:** FX2LP is 3.3V I/O (5V tolerant on some pins - check datasheet)
2. **Current limits:** Max 10mA per GPIO pin
3. **USB hotplug:** Safe to plug/unplug anytime
4. **RAM firmware:** Unplug to reset if something goes wrong
5. **EEPROM caution:** Can brick if EEPROM firmware is bad (but recoverable with fxload)

### Alternative Control Methods (Without USB Host)

The FX2LP can operate **without a USB host connection** using alternative control methods. This enables standalone operation, battery-powered projects, and integration with other microcontrollers.

#### Method 1: UART/Serial Communication (2 Wires)

**Most practical for simple control:**

Connect external device via UART:
```
External Device     FX2LP
    TX     ──────>   RX (GPIO pin)
    RX     <──────   TX (GPIO pin)
   GND     ──────>   GND
```

**Firmware example:**
```c
// FX2LP listens for UART commands
void main(void) {
    uart_init(115200);

    while(1) {
        char cmd = uart_getchar();
        switch(cmd) {
            case 'H': IOB = 0xFF; break;  // Set high
            case 'L': IOB = 0x00; break;  // Set low
            case 'R': uart_putchar(IOB); break;  // Read
        }
    }
}
```

**Use cases:**
- Arduino controlling FX2LP
- Raspberry Pi interface
- ESP32 for WiFi control
- Serial terminal control

#### Method 2: I2C Communication (2 Wires)

**Best for sensor networks:**

FX2LP has built-in I2C hardware support:
```
Master Device       FX2LP (I2C Slave)
   SDA     <──────>   SDA
   SCL     ──────>    SCL
   GND     ──────>    GND
```

**Features:**
- FX2LP acts as I2C slave (address 0x50 or configurable)
- Up to 400 kHz (standard mode)
- Hardware support (no bit-banging needed)
- Can share bus with other I2C devices

**Use cases:**
- Multi-sensor systems
- Integration with I2C masters
- Low pin-count control

#### Method 3: Standalone Mode with EEPROM Boot

**Completely autonomous operation:**

The FX2LP can boot firmware from external I2C EEPROM and run **without any USB host:**

```
Power Supply        FX2LP          External EEPROM (24LC64)
   +3.3V ─────>     VCC            ┌──────────┐
    GND  ─────>     GND            │ Firmware │
                    │              │  Storage │
                    └─I2C──────────┤ SDA/SCL  │
                                   └──────────┘
```

**How it works:**
1. Program EEPROM with firmware using cycfx2prog
2. On power-up, FX2LP automatically loads firmware from EEPROM
3. Runs completely standalone (no PC needed)
4. Can still connect USB for power only (D+/D- unused)

**Programming the EEPROM:**
```bash
# Write firmware permanently to EEPROM
cycfx2prog prg:firmware.ihx run

# Erase EEPROM to return to USB boot mode
cycfx2prog erase
```

**Standalone applications:**
- Battery-powered data logger
- Embedded sensor hub
- LED controller with pre-programmed patterns
- CNC/motor controller
- Industrial automation

#### Method 4: SPI Communication (3-4 Wires)

Faster than I2C, good for high-speed data transfer:
```
Master             FX2LP
  MOSI  ──────>    MOSI (GPIO)
  MISO  <──────    MISO (GPIO)
  SCK   ──────>    SCK (GPIO)
  CS    ──────>    CS (GPIO)
```

**Speed:** Up to 10 MHz (bit-banged) or 48 MHz (slave FIFO mode)

#### Method 5: External Microcontroller as Master

**Powerful combination architecture:**

```
┌──────────────────────┐
│ Arduino/STM32/ESP32  │ Master Controller
│  • WiFi/Bluetooth    │ • Complex processing
│  • More memory       │ • User interface
│  • Networking        │ • File systems
└───────────┬──────────┘
            │ UART/I2C/SPI
┌───────────┴──────────┐
│   FX2LP              │ Peripheral
│  • Fast GPIO (48MHz) │ • USB capability
│  • High-speed ADC    │ • Real-time ops
│  • Parallel I/O      │ • DMA transfers
└──────────────────────┘
```

**Example: ESP32 + FX2LP for WiFi Logic Analyzer:**
```c
// ESP32 firmware
void loop() {
    // ESP32 handles WiFi, controls FX2LP via UART
    if (WiFi_command_received()) {
        Serial2.write('C');  // Tell FX2LP to capture
    }

    // Read capture data from FX2LP
    if (Serial2.available()) {
        byte data = Serial2.read();
        // Send to web browser via WiFi
        websocket_send(data);
    }
}
```

#### Power Options Without USB

**1. External Power Supply:**
```
+3.3V regulator ──> VCC (Pin X)
GND             ──> GND (Pin Y)
```

**2. Battery Power:**
- 2x AA batteries + 3.3V LDO regulator
- LiPo battery (3.7V) + buck converter
- CR2032 coin cell (for ultra-low-power sleep modes)

**3. USB Power Only (No Data):**
- USB cable connected for +5V power
- D+/D- pins not connected
- Chip boots from EEPROM, runs standalone firmware

#### Communication Protocol Comparison

| Protocol | Wires | Max Speed | Complexity | Best For |
|----------|-------|-----------|------------|----------|
| UART | 2 | ~1 Mbps | Easy | Simple commands, debugging |
| I2C | 2 | 400 kHz | Medium | Sensor networks, multi-device |
| SPI | 4 | 10+ MHz | Medium | High-speed data transfer |
| Parallel | 8+ | 48 MHz | Hard | Maximum bandwidth |

#### Real-World Example: Standalone Temperature Logger

**Hardware:**
- FX2LP chip (from your USBee)
- External EEPROM (24LC256) for firmware
- I2C temperature sensor (BME280)
- MicroSD card module (SPI)
- 3.7V LiPo battery + 3.3V regulator

**Connections:**
```
Battery (+3.3V) ──> FX2LP VCC
                    │
    ┌───────────────┼─────────────┐
    │               │             │
  EEPROM       BME280 Sensor   SD Card
  (I2C)         (I2C)          (SPI)
  Firmware      Temp/RH        Data Storage
```

**Firmware (runs standalone):**
```c
void main(void) {
    // Boot from EEPROM (no USB!)
    i2c_init();
    spi_init();
    sd_init();

    while(1) {
        // Read sensor
        float temp = bme280_read_temp();
        float humidity = bme280_read_humidity();

        // Log to SD card with timestamp
        char buffer[64];
        sprintf(buffer, "%lu,%.2f,%.2f\n",
                get_timestamp(), temp, humidity);
        sd_write(buffer);

        // Sleep for 1 minute (save power)
        low_power_sleep(60000);
    }
}
```

**Result:** Autonomous data logger that runs for weeks on battery, no PC required!

#### Advantages of Standalone Operation

**Benefits:**
- **Battery powered** - Portable, no USB host needed
- **Embedded systems** - Integrate into products
- **Industrial control** - Reliable, no PC dependency
- **Remote operation** - Deploy in field locations
- **Lower power** - Sleep modes without USB overhead
- **Cost effective** - No need for PC or Raspberry Pi

**Applications:**
- Environmental monitoring stations
- Industrial sensor hubs
- LED display controllers
- CNC/motor controllers
- Data acquisition systems
- Security/access control
- Automotive diagnostics
- Home automation nodes

---

## Custom Firmware Projects and Experiments

The Cypress CY7C68013A (FX2LP) chip in your USBee AX-Pro is incredibly versatile and can be reprogrammed to become almost any USB device. This section explores 10 interesting custom firmware projects you can build with this hardware.

### Overview

Beyond its current role as a logic analyzer, the FX2LP chip can be transformed into various USB devices through custom firmware. Each project below includes a description, use cases, difficulty level, and learning outcomes.

### Understanding the Two-Part Architecture

When building projects with the FX2LP, you're actually writing **two separate programs**:

#### 1. Firmware (On the FX2LP Chip)

**Memory constraints:**
- **Program RAM:** 16 KB total
- **Practical limit:** ~12-14 KB for your code
- **USB buffers:** ~4 KB reserved
- **Stack:** ~512 bytes

**Typical firmware sizes:**
- Simple LED blinker: 1-2 KB
- USB HID keyboard: 3-5 KB
- Logic analyzer (fx2lafw): 8 KB
- Complex full-featured device: 12-15 KB

**What firmware does:**
- USB communication protocol
- GPIO pin control (microsecond timing)
- Data buffering and streaming
- Simple state machines
- Hardware interrupts
- Real-time operations

**What firmware CANNOT do:**
- Complex mathematics (no FPU, 48 MHz 8051 CPU)
- Large data storage
- GUI rendering
- File operations
- Heavy signal processing

#### 2. Host Program (On Your PC)

**Memory constraints:**
- **No limits!** Your PC has gigabytes of RAM

**Typical host program sizes:**
- Python script: 10-500 KB
- Python + NumPy/SciPy: 5-50 MB installed
- Full GUI application (like PulseView): 10-30 MB
- Octave/MATLAB with libraries: 100-500 MB

**What host program does:**
- Data visualization (graphs, waveforms)
- Complex signal processing (FFT, filtering)
- Protocol decoding (I2C, SPI analysis)
- User interface (GUI with buttons, menus)
- File I/O (save captures, load configs)
- Database operations
- Network communication
- Advanced algorithms

**Division of labor example:**
```
┌──────────────────────────────────────────┐
│ PC - Host Program                        │
│ • Python/C++/Octave (100 KB - 100 MB)   │
│ • Data processing & visualization        │
│ • Complex algorithms                     │
│ • User interface                         │
└──────────────┬───────────────────────────┘
               │ USB (480 Mbps)
┌──────────────┴───────────────────────────┐
│ FX2LP - Firmware                         │
│ • 8051 C code (2-16 KB maximum)          │
│ • GPIO control                           │
│ • USB protocol                           │
│ • Simple buffering                       │
└──────────────────────────────────────────┘
```

**Size comparison:**
- FX2LP firmware: 8 KB (logic analyzer)
- PulseView host program: 5.4 MB (**675x larger!**)
- With all dependencies: ~200 MB (**25,000x larger!**)

**Key takeaway:** The FX2LP does the fast, real-time, low-level work. Your PC does the heavy lifting for processing, analysis, and user interface. This split architecture lets you build powerful applications despite the chip's tiny 16 KB memory.

---

### Project 1: USB Keyboard Injector / Rubber Ducky Clone

**What it does:** Emulates a USB keyboard to send pre-programmed keystrokes automatically.

**Use Cases:**
- Automated login scripts
- Penetration testing tool (with proper authorization)
- Accessibility automation
- Quick text snippets and macros
- System administration tasks

**How it works:**
- FX2LP enumerates as a USB HID keyboard
- Pre-programmed scripts stored in firmware
- Button press triggers keystroke sequence
- Can inject complex multi-key combinations

**Difficulty:** Easy-Medium

**Skills learned:**
- USB HID protocol
- USB enumeration and descriptors
- Interrupt endpoints
- Keystroke timing

**Hardware needed:**
- USBee AX-Pro (no additional hardware required)
- Optional: External button for triggering

**Example applications:**
- Auto-login to secure systems
- Rapid configuration deployment
- Accessibility tools for users with disabilities
- CTF (Capture The Flag) competitions

---

### Project 2: Multi-Protocol Bus Analyzer

**What it does:** Simultaneously capture and analyze I2C, SPI, and UART on different GPIO pins with real-time decoding.

**Features:**
- Real-time protocol decoding on the FX2 itself
- Trigger on specific packet patterns
- Hardware timestamps
- Custom protocol support (Modbus, DMX512, 1-Wire)
- Multiple protocols captured simultaneously

**How it works:**
- Use different GPIO ports for different protocols
- Implement state machines for each protocol
- DMA transfers for high-speed capture
- On-chip buffering and filtering

**Difficulty:** Medium-Hard

**Skills learned:**
- State machine design
- Protocol parsing and decoding
- Buffering strategies
- Multi-channel data acquisition
- Trigger logic implementation

**Hardware needed:**
- USBee AX-Pro
- Test circuits with I2C/SPI/UART devices

**Improvements over standard fx2lafw:**
- Protocol-aware triggering
- On-chip filtering reduces USB bandwidth
- Real-time statistics and error detection

---

### Project 3: USB JTAG Debugger (OpenOCD Compatible)

**What it does:** Turn your USBee into a JTAG/SWD debugger for ARM, RISC-V, and other microcontrollers.

**Why interesting:**
- Debug embedded systems professionally
- Flash firmware to microcontrollers
- Access CPU registers and memory
- Set breakpoints and step through code
- Much cheaper than commercial debuggers ($10 vs $300+)

**How it works:**
- Implements JTAG protocol state machine
- Compatible with OpenOCD debugging software
- Bit-banged JTAG via GPIO pins
- High-speed mode using FX2 parallel interface

**Difficulty:** Hard

**Skills learned:**
- JTAG protocol and state machine
- Timing-critical operations
- OpenOCD integration
- ARM CoreSight debugging

**Hardware needed:**
- USBee AX-Pro
- Target microcontroller board
- JTAG/SWD connection cables

**Supported targets:**
- ARM Cortex-M (STM32, NXP, etc.)
- RISC-V processors
- AVR microcontrollers
- MIPS processors

---

### Project 4: Software-Defined Radio (SDR) Frontend

**What it does:** High-speed ADC data acquisition for radio signal processing and spectrum analysis.

**Applications:**
- FM radio receiver (with external ADC)
- AM/SSB demodulation
- Spectrum analyzer (DC to 20 MHz)
- Amateur radio experiments
- Signal intelligence and analysis
- RF debugging

**How it works:**
- Connect fast ADC to FX2 GPIO/FIFO
- Sample at up to 48 MSPS
- Stream I/Q data to PC via USB 2.0
- Process signals with GNU Radio or SDR#

**Difficulty:** Hard

**Skills learned:**
- High-speed USB transfers (isochronous/bulk)
- ADC interfacing
- Buffering and flow control
- Signal processing concepts
- RF fundamentals

**Hardware needed:**
- USBee AX-Pro
- External ADC (AD9283, MAX1437, LTC2245)
- RF frontend (mixer, LNA, filters)
- Antenna

**Performance:**
- Bandwidth: Up to 20 MHz
- Sample rate: 20-50 MSPS
- Resolution: 8-12 bits (depends on ADC)

---

### Project 5: LED Matrix Controller / POV Display

**What it does:** Drive large LED matrices or create persistence-of-vision displays with animations controlled from your PC.

**Features:**
- Control up to 64x64 LED matrix via shift registers
- Animations uploaded from PC in real-time
- Built-in effects engine
- Music visualizer (audio input via ADC)
- PWM brightness control

**How it works:**
- FX2 outputs SPI/parallel data to LED driver chips
- Double buffering for smooth animation
- Timer-based refresh for multiplexing
- USB bulk transfers for animation data

**Difficulty:** Medium

**Skills learned:**
- LED multiplexing techniques
- Timing and synchronization
- DMA and double buffering
- Visual effects programming
- Power management

**Hardware needed:**
- USBee AX-Pro
- LED matrix panel or strips
- LED driver chips (74HC595, MAX7219, HUB75 interface)
- 5V power supply

**Example projects:**
- Digital scoreboard
- Scrolling message display
- Music visualizer
- POV spinning display (with motor)

---

### Project 6: USB Game Controller with Custom Buttons

**What it does:** Create a fully custom gaming controller, macro pad, or fight stick with programmable buttons and analog inputs.

**Features:**
- 32+ programmable buttons
- Analog joystick support (via ADC)
- Macro recording and playback
- Profile switching for different games
- Force feedback (vibration motor control)
- Low latency (1ms USB polling)

**How it works:**
- Enumerate as USB HID gamepad
- GPIO inputs for buttons (with debouncing)
- ADC for analog sticks and triggers
- Configurable button mapping
- On-board macro storage

**Difficulty:** Easy-Medium

**Skills learned:**
- USB HID gamepad protocol
- GPIO interrupt handling
- ADC conversion and calibration
- Debouncing techniques
- User configuration storage

**Hardware needed:**
- USBee AX-Pro
- Arcade buttons / mechanical switches
- Analog joysticks (potentiometers)
- Optional: Vibration motors, RGB LEDs

**Applications:**
- Custom fighting game controller
- Macro pad for productivity
- Accessibility controller
- Rhythm game controller
- Flight simulator controls

---

### Project 7: Environmental Sensor Hub

**What it does:** USB interface for multiple I2C/SPI sensors, creating a comprehensive environmental monitoring station.

**Sensors you could connect:**
- **Environmental:** Temperature, humidity, pressure (BME280, BMP388)
- **Air Quality:** CO2, VOC, PM2.5 (CCS811, SCD30, PMS5003)
- **Light:** Lux, UV index, color (TSL2591, VEML6075)
- **Motion:** Accelerometer, gyroscope, magnetometer (MPU6050, LSM9DS1)
- **Position:** GPS modules (NEO-6M, NEO-M8N)
- **Other:** Current sensors, voltage monitors

**Features:**
- Support for 10+ sensors simultaneously
- Configurable sampling rates per sensor
- Data logging to PC with timestamps
- Alert thresholds and notifications
- Low-power sleep modes
- Web dashboard integration

**Difficulty:** Medium

**Skills learned:**
- I2C and SPI sensor interfacing
- Multi-sensor coordination
- Data formatting and packaging
- Calibration techniques
- Power optimization

**Hardware needed:**
- USBee AX-Pro
- Various I2C/SPI sensor modules
- Breadboard and connectors

**Example applications:**
- Weather station
- Indoor air quality monitor
- Greenhouse automation
- Laboratory data acquisition
- Home automation sensor node

---

### Project 8: USB-to-Parallel Printer Port Adapter

**What it does:** Revive old parallel port devices on modern PCs that no longer have LPT ports.

**Applications:**
- Drive CNC machines with parallel port control
- Use legacy EPROM/microcontroller programmers
- Control industrial equipment
- Drive old dot matrix printers
- Parallel port dongles and security keys
- Legacy data acquisition systems

**How it works:**
- FX2 presents as USB printer or custom device
- 8-bit parallel interface using GPIO Port A
- Control signals (STROBE, ACK, BUSY) on Port B
- Bidirectional communication support
- Centronics and EPP/ECP modes

**Difficulty:** Medium

**Skills learned:**
- Legacy parallel port protocols
- Timing and handshaking
- Bidirectional communication
- Hardware compatibility layers

**Hardware needed:**
- USBee AX-Pro
- DB25 parallel port connector
- Level shifters (if needed)
- Target parallel port device

**Performance:**
- Data rate: Up to 1 MB/s
- Fully compatible with most parallel port software
- Windows/Linux driver support

---

### Project 9: Custom Oscilloscope / Data Logger

**What it does:** Build a basic 2-channel oscilloscope with external ADC for real-time waveform viewing.

**Features:**
- 2-4 analog input channels
- Sample rate: 20-50 MSPS (depends on ADC)
- Resolution: 8-12 bits
- Streaming to PC via USB 2.0 high-speed
- Trigger on edge, level, or pattern
- Compatible with PulseView or custom software

**How it works:**
- Connect high-speed ADC (AD9283, MAX1437, ADS803)
- FX2 reads ADC via parallel interface
- FIFO buffering for continuous capture
- USB bulk transfers to PC
- Build custom viewer or use Sigrok

**Difficulty:** Hard

**Skills learned:**
- High-speed data acquisition
- ADC interfacing and configuration
- Synchronization and timing
- Trigger logic implementation
- Analog circuit design (input conditioning)
- Real-time data streaming

**Hardware needed:**
- USBee AX-Pro
- High-speed ADC chip
- Input amplifiers/attenuators
- Analog frontend circuit
- PCB design recommended

**Performance:**
- Bandwidth: DC to 20 MHz
- Sample rate: Up to 50 MSPS
- Input range: ±10V (with proper frontend)
- Memory depth: Limited by USB streaming

**Comparison to commercial scopes:**
- Much cheaper ($20 vs $300+)
- Lower bandwidth than pro scopes
- Great for digital signals and slow analog
- Educational value in building it yourself

---

### Project 10: USB Password Vault / Hardware Token

**What it does:** Secure password storage device that auto-types credentials when requested, with encryption and 2FA support.

**Features:**
- Store 50+ encrypted passwords
- Button-activated password auto-typing
- Master password protection
- Challenge-response authentication
- TOTP 2FA code generation (like Google Authenticator)
- Acts as FIDO U2F security key
- Encrypted storage in FX2 RAM (volatile, for security)

**How it works:**
- Passwords encrypted with AES-128
- Master key derived from user password
- Acts as HID keyboard to type passwords
- External button to select password slot
- Optional OLED display for password selection
- USB HID for communication with PC client

**Difficulty:** Medium-Hard

**Skills learned:**
- Cryptography implementation (AES, HMAC)
- Secure key storage
- HID protocol (keyboard + custom)
- Button interfaces and menus
- Security best practices
- TOTP algorithm (RFC 6238)

**Hardware needed:**
- USBee AX-Pro
- Push buttons for password selection
- Optional: Small OLED display (I2C)
- External EEPROM for encrypted storage (24LC256)

**Security considerations:**
- Passwords stored in external EEPROM (encrypted)
- Master key never stored, derived each session
- RAM-only mode for maximum security
- Physical security (tamper detection possible)

**Applications:**
- Personal password manager
- Corporate access control
- Hardware 2FA token
- Secure credential injection

---

## Bonus Project Ideas

### 11. Bit-Banged VGA Output
Generate VGA signals directly from GPIO pins for low-resolution displays (320x240, 256 colors).

### 12. USB MIDI Controller
Build a custom MIDI keyboard, drum pad, or control surface for music production software.

### 13. RetroPie USB Controller Adapter
Convert old console controllers (NES, SNES, Sega Genesis) to USB for use with emulators.

### 14. WiFi/Bluetooth Sniffer Interface
Interface with ESP32/nRF52 modules for wireless packet capture and analysis.

### 15. Stepper Motor Controller
4-axis CNC controller via USB with step/direction outputs and limit switch inputs.

### 16. USB Rubber Ducky Payload Generator
Create and test Rubber Ducky payloads with real-time execution and debugging.

### 17. Logic Probe with Bus Pirate Features
Combine logic analyzer with bus pirate functionality (I2C/SPI/UART master mode).

### 18. Capacitance/Inductance Meter
Measure capacitors and inductors using charge/discharge timing methods.

### 19. Frequency Counter
High-resolution frequency counter for RF and digital signals (up to 48 MHz).

### 20. USB KVM Switch
Control multiple computers with one keyboard/mouse via USB switching.

---

## Recommended Learning Path

If you're new to FX2LP firmware development, start with these projects in order:

### Beginner Level (Start Here)
1. **LED Blinker with USB Control** - Learn GPIO and USB basics
2. **USB Keyboard Injector** - Introduction to USB HID
3. **USB Game Controller** - More complex HID with analog inputs

### Intermediate Level
4. **Environmental Sensor Hub** - Practice I2C/SPI interfacing
5. **LED Matrix Controller** - Timing and multiplexing
6. **USB-to-Parallel Adapter** - Legacy protocols

### Advanced Level
7. **Multi-Protocol Analyzer** - State machines and buffering
8. **Custom Oscilloscope** - High-speed data acquisition
9. **USB JTAG Debugger** - Timing-critical operations
10. **SDR Frontend** - Maximum performance USB streaming

---

## Development Setup

### Required Tools

You already have these installed:
```bash
# Check what's installed
dpkg -l | grep -E "sdcc|fx2|cycfx2prog"
```

Installed:
- **sdcc** - C compiler for 8051/FX2
- **cycfx2prog** - FX2 EEPROM programmer
- **fxload** - Firmware loader

### Additional Recommended Tools

```bash
# Install helpful development tools
sudo apt install -y git build-essential libusb-1.0-0-dev

# For USB monitoring and debugging
sudo apt install -y usbutils wireshark

# For serial communication (UART projects)
sudo apt install -y minicom screen picocom
```

### Get FX2 Development Libraries

```bash
# Clone the main FX2 library
cd ~/
git clone https://github.com/djmuhlestein/fx2lib.git
cd fx2lib
make

# Clone fx2lafw source for reference
git clone https://github.com/sigrokproject/fx2lafw.git

# Clone example projects
git clone https://github.com/hansiglaser/fx2_samples.git
```

### Basic Firmware Template

Create `blink.c` - a simple LED blinker:

```c
// blink.c - Basic FX2LP firmware template
#include <fx2regs.h>
#include <fx2macros.h>
#include <delay.h>

// Called once at startup
void main(void) {
    // Set Port A as output
    OEA = 0xFF;  // All pins output

    // Main loop
    while(1) {
        IOA = 0xFF;  // All pins HIGH
        DELAY_MS(500);

        IOA = 0x00;  // All pins LOW
        DELAY_MS(500);
    }
}
```

### Compile and Load

```bash
# Compile
sdcc -mmcs51 -I/path/to/fx2lib/include blink.c /path/to/fx2lib/lib/fx2.lib

# Load to device (temporary, RAM only)
sudo fxload -t fx2lp -D /dev/bus/usb/002/017 -I blink.ihx

# Device will restart with new firmware
# Unplug to return to original firmware
```

---

## Hardware Connections Reference

### FX2LP GPIO Pinout (From USBee Probe Connector)

Based on your USBee AX-Pro, the 8 logic analyzer channels map to FX2LP pins:

| Channel | FX2 Port | Pin Name | Direction |
|---------|----------|----------|-----------|
| D0 | PB0 | Port B.0 | Configurable |
| D1 | PB1 | Port B.1 | Configurable |
| D2 | PB2 | Port B.2 | Configurable |
| D3 | PB3 | Port B.3 | Configurable |
| D4 | PB4 | Port B.4 | Configurable |
| D5 | PB5 | Port B.5 | Configurable |
| D6 | PB6 | Port B.6 | Configurable |
| D7 | PB7 | Port B.7 | Configurable |
| A0 | PA0 | Port A.0 | Configurable |

**Note:** Exact pinout may vary. Verify with multimeter or scope when developing custom firmware.

### GPIO Voltage Levels

- **Logic HIGH:** 3.3V
- **Logic LOW:** 0V
- **5V tolerance:** Check datasheet (some pins yes, some no)
- **Max current per pin:** 10mA
- **Max total current (all pins):** 100mA

### Safety Warnings

⚠️ **Before connecting external circuits:**
1. Verify voltage levels (3.3V logic)
2. Use current-limiting resistors
3. Protect against ESD (electrostatic discharge)
4. Never exceed max current ratings
5. Use proper decoupling capacitors

---

## Debugging and Testing

### USB Device Monitoring

```bash
# Monitor USB bus in real-time
sudo usbmon

# Or use Wireshark
sudo wireshark
# Capture on usbmonX interface
```

### Check Device Enumeration

```bash
# After loading custom firmware, check if it enumerates
lsusb

# Get detailed descriptor info
lsusb -v -d VENDOR:PRODUCT

# Check kernel messages
sudo dmesg | tail -20
```

### Serial Debugging

Many FX2 projects use UART on Port A for debugging:

```c
// In your firmware, send debug messages via UART
printf("Debug: value = %d\n", someValue);
```

Connect USB-to-serial adapter to FX2 UART pins and monitor:

```bash
# Open serial terminal
sudo minicom -D /dev/ttyUSB0 -b 115200
```

---

## Community and Support

### Where to Get Help

**Forums and Communities:**
- **EEVblog Forums** - Electronics enthusiasts
- **Reddit:** r/embedded, r/AskElectronics, r/FPGA
- **Sigrok mailing list** - Logic analyzer discussion
- **Stack Overflow** - Tag: [fx2] or [cypress-fx2]

**Discord/IRC:**
- ##electronics on Libera.Chat
- #sigrok on Libera.Chat

### Sharing Your Projects

Consider documenting and sharing your custom firmware projects:

- **GitHub** - Share source code and schematics
- **Hackaday.io** - Project logs and build details
- **Instructables** - Step-by-step tutorials
- **YouTube** - Demo videos and explanations

---

## Legal and Safety Considerations

### Authorization and Ethics

⚠️ **Important:** Some projects (USB keyboard injectors, packet sniffers) can be used maliciously.

**Legal use only:**
- Penetration testing: Only on systems you own or have written authorization
- Security research: Responsible disclosure of vulnerabilities
- Educational purposes: Lab environments, CTF competitions

**Never use for:**
- Unauthorized access to computer systems
- Credential theft or interception
- Malware deployment
- Privacy violations

### Electrical Safety

- Never connect to voltages above 5V without proper protection
- Use isolation when connecting to AC mains or high voltage
- Proper grounding to prevent damage
- ESD protection when handling chips

### RF and Radio Projects

For SDR and radio projects:
- Comply with local radio regulations
- Use appropriate shielding to prevent interference
- Amateur radio license may be required for transmission
- Don't interfere with emergency or commercial frequencies

---

## Next Steps

Ready to start building? Here's what to do:

1. **Choose a starter project** - Recommend LED blinker or USB keyboard injector
2. **Set up development environment** - Clone fx2lib and install tools
3. **Study example code** - Read through fx2lafw source code
4. **Build your first firmware** - Start with simple GPIO control
5. **Iterate and experiment** - Add features incrementally
6. **Share your results** - Document and share with the community

**Need help getting started?** The manual's "FX2LP Reprogramming Guide" section has detailed information on firmware compilation and loading.

---

## Technical Specifications

### Device Specifications

| Parameter | Value |
|-----------|-------|
| Vendor ID | 0x08a9 |
| Product ID | 0x0014 |
| Manufacturer | CWAV Inc. |
| Product Name | USBee AX-Pro |
| Chip | Cypress CY7C68013A (FX2LP) |
| USB Version | 2.0 Full Speed (12 Mbps bus) |
| Firmware | fx2lafw (open source) |

### Logic Analyzer Specifications

| Feature | Specification |
|---------|--------------|
| Digital Channels | 8 (D0-D7) |
| Additional Channel | 1 (A0) - limited use |
| Sample Rates | 20 kHz, 25 kHz, 50 kHz, 100 kHz, 200 kHz, 250 kHz, 500 kHz, 1 MHz, 2 MHz, 3 MHz, 4 MHz, 6 MHz, 8 MHz, 12 MHz, 16 MHz, 24 MHz, 48 MHz |
| Buffer Size | Limited by USB bandwidth and host PC memory |
| Trigger Types | Level (0/1), Edge (rising/falling/both) |
| Input Voltage | TTL/CMOS compatible (0-5V) |
| Threshold | ~1.4V (TTL standard) |
| Max Input Voltage | 5.5V (verify with hardware) |

### Protocol Decoder Support

Sigrok/PulseView includes 100+ protocol decoders:

**Common Protocols:**
- I2C, SPI, UART, 1-Wire
- CAN, LIN, FlexRay
- JTAG, SWD
- USB (Low Speed), PS/2
- MIDI, DMX512, DALI
- Parallel buses (8-bit, 16-bit)
- Many more...

**Stacked Decoders:**
Decode multiple protocol layers:
- I2C → EEPROM data
- SPI → SD Card commands
- UART → GPS NMEA sentences

---

## Resources

### Software

- **Sigrok Project:** https://sigrok.org/
- **PulseView Manual:** https://sigrok.org/doc/pulseview/
- **Protocol Decoders:** https://sigrok.org/wiki/Protocol_decoders
- **Firmware Downloads:** https://sigrok.org/wiki/Firmware

### Hardware

- **Cypress FX2LP Datasheet:** Search "CY7C68013A datasheet"
- **USBee Hardware:** https://www.usbee.com/

### Development

- **fx2lib:** https://github.com/djmuhlestein/fx2lib
- **fx2lafw Source:** https://github.com/sigrokproject/fx2lafw
- **SDCC Compiler:** http://sdcc.sourceforge.net/

### Community

- **Sigrok Mailing List:** https://sigrok.org/wiki/Communication
- **IRC:** #sigrok on Libera.Chat
- **Forums:** EEVblog, Reddit r/embedded

---

## Appendix A: Quick Reference Commands

### Device Identification
```bash
# List USB devices
lsusb

# Find USBee specifically
lsusb | grep 08a9

# Detailed device info
lsusb -v -d 08a9:0014

# USB device tree
lsusb -t
```

### Sigrok Commands
```bash
# Scan for devices
sigrok-cli --scan

# Show device capabilities
sigrok-cli -d fx2lafw --show

# Capture 1000 samples at 1MHz
sigrok-cli -d fx2lafw --config samplerate=1MHz --samples 1000 -o capture.sr

# Continuous capture
sigrok-cli -d fx2lafw --config samplerate=1MHz --continuous

# List protocol decoders
sigrok-cli --list-protocol-decoders

# Capture with I2C decoder
sigrok-cli -d fx2lafw -c samplerate=1MHz --samples 1000 \
  -P i2c:scl=D0:sda=D1 -A i2c
```

### PulseView
```bash
# Launch GUI
pulseview

# Launch with logging
pulseview --loglevel 5 > /tmp/pulseview.log 2>&1 &

# Launch with specific device
pulseview --driver fx2lafw:conn=4.X

# List available drivers
pulseview --list-drivers
```

### USB Power Management
```bash
# Disable autosuspend for USBee
sudo sh -c 'echo -1 > /sys/bus/usb/devices/4-1/power/autosuspend'
sudo sh -c 'echo on > /sys/bus/usb/devices/4-1/power/control'

# Check current power state
cat /sys/bus/usb/devices/4-1/power/control
cat /sys/bus/usb/devices/4-1/power/autosuspend
```

### Firmware Management
```bash
# List available firmware
ls -la /usr/share/sigrok-firmware/

# Load firmware manually
sudo fxload -t fx2lp -D /dev/bus/usb/004/XXX -I firmware.fw

# Erase EEPROM (return to USB boot mode)
cycfx2prog erase

# Program EEPROM
cycfx2prog prg:firmware.ihx run
```

### Troubleshooting
```bash
# Check kernel messages
sudo dmesg | grep -i usb

# Check sigrok logs
journalctl --user | grep sigrok

# Verify udev rules
ls -la /lib/udev/rules.d/*sigrok*

# Reload udev rules
sudo udevadm control --reload-rules
sudo udevadm trigger

# Check user groups
groups
id

# Add user to plugdev group
sudo usermod -a -G plugdev $USER
```

---

## Appendix B: Common Issues and Solutions

### Issue: PulseView won't start
**Solution:** Check if X11/Wayland session is active, verify Qt libraries installed

### Issue: No protocol decoders available
**Solution:** Install libsigrokdecode4 package

### Issue: Capture buffer too small
**Solution:** Reduce sample rate or capture duration, increase system RAM

### Issue: Signals look noisy
**Solution:**
- Check ground connection
- Use shorter probe wires
- Add ground spring on probes
- Reduce sample rate
- Check signal source quality

### Issue: Can't trigger on signal
**Solution:**
- Verify trigger settings match signal
- Check signal is reaching threshold voltage
- Try "either edge" trigger
- Use forced trigger (no trigger condition)

### Issue: USB device resets during capture
**Solution:**
- Apply power management fixes (see Troubleshooting section)
- Use powered USB hub
- Check USB cable quality

---

## Appendix C: Session Log

### Installation Session Summary

**Date:** January 20, 2026
**System:** Ubuntu 24.04 Noble (Kernel 6.8.0-90-generic)

**Packages Installed:**
1. sigrok-cli (0.7.2-1build2)
2. pulseview (0.4.2-3build4)
3. libsigrok4t64 (0.5.2-5.1build2)
4. libsigrokdecode4 (0.5.3-4build3)
5. sigrok-firmware-fx2lafw (0.1.7-1)
6. cycfx2prog (0.47-1.1)
7. fxload (0.0.20081013-2ubuntu1)
8. sdcc (4.2.0+dfsg-1)

**Issues Encountered:**
1. GRUB bootloader configuration error (unrelated, worked around)
2. PulseView crashing due to USB power management
3. Device disconnecting ("disabled by hub (EMI?)")

**Fixes Applied:**
1. Disabled USB autosuspend: `echo -1 > .../power/autosuspend`
2. Set USB power to always-on: `echo on > .../power/control`
3. Temporarily removed pl2303/usbserial drivers (later restored)

**Final Status:**
- ✅ Device detected and stable
- ✅ PulseView running without crashes
- ✅ Firmware loaded successfully
- ✅ 8 digital channels operational
- ✅ FX2 programming tools installed

---

## Document Information

**Title:** USBee AX-Pro Logic Analyzer - Complete User Manual
**Author:** Generated during setup session
**Date:** January 20, 2026
**Version:** 2.0
**Device:** CWAV USBee AX-Pro (USB ID: 08a9:0014)
**System:** Ubuntu 24.04 Noble

**License:** This document is provided as-is for educational and reference purposes.

**Disclaimer:** Hardware modifications and custom firmware development are performed at your own risk. Always verify electrical specifications before connecting to circuits. The FX2LP chip and USBee hardware have voltage and current limits that must be respected.

---

## Changelog

**v2.0 - January 20, 2026** - Major Update
- **NEW:** "Advanced: EEPROM Boot and 2-Wire Control" comprehensive section
- Complete EEPROM boot mode explanation with pinout diagrams
- FX2LP Pin 31 (SDA) and Pin 32 (SCL) connection details
- EEPROM connection diagram with pull-up resistors
- Methods to find EEPROM pins on USBee board
- Connection options (permanent, temporary, pre-programmed)
- **NEW:** Complete UART 2-wire control firmware example (uart_control.c)
- Full working firmware code with all commands (H/L/R/T/0-7/S/?)
- Arduino control example (arduino_usbee_control.ino)
- ESP32 WiFi control example with web interface
- Raspberry Pi Python control example
- Serial terminal testing instructions
- Comparison table: UART vs EEPROM boot
- Quick start guide for immediate testing
- Control methods comparison (USB/UART/I2C/EEPROM/SPI)
- Created separate code files: uart_control.c, arduino_usbee_control.ino
- Created find_eeprom_pins.md guide

**v1.4 - January 20, 2026**
- Added "Alternative Control Methods (Without USB Host)" section
- UART/Serial 2-wire communication method
- I2C 2-wire communication method
- Standalone EEPROM boot mode (no USB needed)
- SPI communication option
- External microcontroller as master architecture
- Power options (battery, external supply)
- Protocol comparison table
- Real-world standalone data logger example
- Advantages and applications of standalone operation

**v1.3 - January 20, 2026**
- Added "Understanding the Two-Part Architecture" section
- Explained firmware vs host program size differences
- Memory constraints and typical program sizes
- Division of labor between chip and PC
- Architecture diagram showing data flow

**v1.2 - January 20, 2026**
- Added major new section: "Custom Firmware Projects and Experiments"
- 10 detailed custom firmware project descriptions
- 10 bonus project ideas
- Recommended learning path for beginners to advanced
- Development setup guide with code examples
- Hardware connections reference and GPIO pinout
- Safety warnings and legal considerations
- Community resources and support information
- Updated table of contents

**v1.1 - January 20, 2026**
- Added comprehensive "Device Verification and Testing" section
- 11-step verification process with detailed commands
- Verification checklist for quick status check
- Quick diagnostic script for automated testing
- Updated table of contents

**v1.0 - January 20, 2026**
- Initial documentation
- Complete installation guide
- Troubleshooting section
- FX2LP reprogramming guide
- Quick reference commands
- Technical specifications

---

**End of Manual**

For questions, updates, or corrections, refer to the Sigrok project documentation or community forums.
