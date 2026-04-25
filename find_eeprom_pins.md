# Finding EEPROM Pins on USBee AX-Pro

## Method 1: Visual Inspection

Look for these on your USBee board:

### 1. Unpopulated EEPROM Footprint
- Look for empty 8-pin SOIC pads
- Usually labeled U2, U3, or "EEPROM"
- Often near the FX2LP chip

### 2. Test Points
- Small circular pads labeled:
  - SDA, SCL
  - I2C
  - EEPROM
  - Sometimes just "S" and "C"

### 3. Through-Holes
- Unpopulated holes for EEPROM socket
- Usually 8 holes in DIP-8 pattern

## Method 2: Trace from FX2LP Chip

### FX2LP Package Identification

The CY7C68013A comes in different packages:
- **56-pin QFN** (most common on USBee)
- **100-pin TQFP** (larger boards)
- **128-pin TQFP** (full-featured)

### 56-pin QFN Pinout (Most Likely Your Chip)

```
         Top View (looking down at chip)

    Pin 1 marker (dot or notch)
         ↓
    ┌─────────────────┐
    │                 │
  8 │                 │ 1
    │   CY7C68013A    │
 16 │     FX2LP       │ 9
    │    56-QFN       │
 24 │                 │ 17
    │                 │
 32 │ • Pin 31: SDA   │ 25
    │ • Pin 32: SCL   │
    └─────────────────┘
       40          33

Key EEPROM pins:
- Pin 31: SDA (I2C Data)
- Pin 32: SCL (I2C Clock)
- Pin 1: VCC (+3.3V, or nearby)
- Pin 28: GND (or nearby)
```

### How to Count Pins

1. Find Pin 1 (marked with dot or notch)
2. Count counter-clockwise
3. Pins 31 and 32 are near Pin 1 (opposite side)

## Method 3: Use Multimeter Continuity Test

If your USBee has test points but they're not labeled:

1. Set multimeter to continuity mode (beep)
2. Touch one probe to FX2LP chip Pin 31
3. Touch other probe to test points until you hear beep
4. That test point is SDA!
5. Repeat for Pin 32 (SCL)

## Method 4: Check Existing EEPROM

Some USBee boards already have an EEPROM installed!

Look for:
- 8-pin chip near FX2LP
- Part number starting with "24"
- Example: 24LC64, 24AA64, AT24C64

If found:
- EEPROM is already connected!
- Just use `cycfx2prog` to write firmware
- No wiring needed!

## Method 5: Ask the Manufacturer

Your USBee is from CWAV Inc.

Check:
- CWAV website for schematics
- User forums (EEVblog, Sigrok mailing list)
- Reverse engineering communities

## Recommended Test Setup (No Board Modification)

If you can't find accessible pins, use this approach:

### Plan A: SOIC Test Clip
```
Buy: SOIC-8 test clip (~$5-10)
     + 24LC64 EEPROM
     + Breadboard + pull-ups

Attach test clip directly to FX2LP chip
Connect to breadboard with EEPROM
Test without soldering!
```

### Plan B: CH341A Programmer
```
Buy: CH341A USB programmer (~$5)
     + 24LC64 EEPROM

1. Program EEPROM with CH341A
2. Desolder FX2LP from USBee (advanced!)
3. Build custom board
```

### Plan C: Use Arduino/ESP32 as Master
```
Don't boot from EEPROM at all!

Instead:
- Arduino controls FX2LP via UART
- FX2LP boots in USB mode
- Arduino sends commands via GPIO
- No EEPROM needed!
```

## Easiest Method for Testing

**Use UART control instead of EEPROM boot:**

1. Keep FX2LP in USB mode (no EEPROM)
2. Load firmware via USB (as you do now)
3. Firmware listens on UART pins
4. Connect Arduino/ESP32 to D0/D1 (UART)
5. Control FX2LP from Arduino

**Advantage:** No hardware modification needed!

---

## Next Steps

What's your comfort level?

**Option 1 (Easiest):** Use UART control via existing probe pins
- No soldering
- Works immediately
- Still requires USB for power

**Option 2 (Moderate):** Use SOIC test clip
- Temporary connection
- Can test EEPROM boot
- Reversible

**Option 3 (Advanced):** Solder EEPROM permanently
- Professional solution
- Fully standalone
- Requires identifying pins

Let me know which approach interests you!
