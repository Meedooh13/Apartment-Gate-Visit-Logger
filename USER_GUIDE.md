# User Guide - Apartment Gate & Visit Logger

## Table of Contents
1. [System Overview](#system-overview)
2. [Getting Started](#getting-started)
3. [How to Use](#how-to-use)
4. [LCD Display Messages](#lcd-display-messages)
5. [LED Indicators](#led-indicators)
6. [Buzzer Alerts](#buzzer-alerts)
7. [Access Modes](#access-modes)
8. [Security Features](#security-features)
9. [UART Logging](#uart-logging)
10. [Troubleshooting](#troubleshooting)

---

## System Overview

The Apartment Gate & Visit Logger is an access control system that allows residents to unlock the gate using their personal 4-digit code. The system features:

- **5 Resident Codes**: Pre-programmed access codes for residents
- **Visitor Mode**: Special mode for visitors to request access
- **Visit Tracking**: Counts and logs each resident's entries
- **Security Lockout**: Automatic 30-second lock after 3 failed attempts
- **Visual Feedback**: LCD display, LED indicators
- **Audio Alerts**: Buzzer for wrong codes
- **PC Monitoring**: UART logging of all events

---

## Getting Started

### Power On
1. Connect 5V power supply to the system
2. LCD will initialize and display welcome screen
3. System is ready when "Enter Code:" appears

### Initial Display
```
  Gate Access     ← Row 1
Enter Code:       ← Row 2
```

---

## How to Use

### Entering Your Access Code

1. **Type your 4-digit code** using the numeric keypad (0-9)
   - Each digit appears as an asterisk (*) on the LCD
   - Example: If you type "1234", LCD shows "Code: ****"

2. **Press # (ENTER)** to submit your code
   - System validates your code
   - Takes about 1 second to process

3. **Press * (CLEAR)** to erase and start over
   - Clears all entered digits
   - Returns to "Enter Code:" screen

### Keypad Layout
```
┌───┬───┬───┬───┐
│ 1 │ 2 │ 3 │ A │
├───┼───┼───┼───┤
│ 4 │ 5 │ 6 │ B │
├───┼───┼───┼───┤
│ 7 │ 8 │ 9 │ C │
├───┼───┼───┼───┤
│ * │ 0 │ # │ D │
└───┴───┴───┴───┘

* = CLEAR (erase code)
# = ENTER (submit code)
```

**Note**: Only digits 0-9, *, and # are used. Buttons A-D are not used in this system.

---

## LCD Display Messages

### Welcome Screen
```
  Gate Access     
Enter Code:       
```
**Meaning**: System ready for code entry.

### Code Entry
```
  Gate Access     
Code: **          
```
**Meaning**: Displaying entered digits as asterisks (2 digits entered in this example).

### Access Granted
```
Welcome A102      
Visit #5          
```
**Meaning**: 
- Access granted to apartment A102
- This is their 5th visit
- Gate will unlock for 5 seconds

### Gate Unlocking
```
Welcome A102      
Gate open: 3s     
```
**Meaning**: 
- Gate is currently unlocked
- 3 seconds remaining before auto-lock

### Access Denied
```
Access Denied!    
Wrong Code        
```
**Meaning**: 
- Entered code is incorrect
- Try again after buzzer stops

### Code Too Short
```
  Gate Access     
Code too short!   
```
**Meaning**: 
- Less than 4 digits entered before pressing #
- Screen clears after 1.5 seconds

### System Locked
```
SYSTEM LOCKED     
Wait: 25s         
```
**Meaning**: 
- Too many failed attempts (3 or more)
- System locked for 30 seconds
- Counter shows remaining time

### Lockout Alert
```
SYSTEM LOCKED!    
Too many tries!   
```
**Meaning**: 
- Initial lockout message
- Multiple buzzer beeps
- Countdown begins after 2 seconds

### Visitor Mode - Entry
```
Visitor Mode      
Apt:              
```
**Meaning**: 
- System waiting for apartment number
- Type apartment number (e.g., A102, B205)

### Visitor Mode - Confirmation
```
Visitor for B205  
Host notified     
```
**Meaning**: 
- Visitor request logged for apartment B205
- Host can see request in UART log
- Green LED indicates request sent

---

## LED Indicators

### Green LED (Success)
**Location**: Connected to RC2 (Pin 17)

**Lights Up When**:
- ✅ Correct code entered
- ✅ Access granted
- ✅ Visitor request sent
- ✅ Gate unlocking

**Duration**: 
- Stays on during gate unlock (5 seconds)
- Or until next action

### Red LED (Failure)
**Location**: Connected to RC3 (Pin 18)

**Lights Up When**:
- ❌ Wrong code entered
- ❌ Access denied

**Duration**: 
- Stays on during buzzer alert (1 second)
- Then turns off

### Both LEDs Off
**Meaning**: 
- System idle, waiting for input
- Normal standby state

---

## Buzzer Alerts

### Single Beep (1 second)
**When**: Wrong code entered
**Meaning**: Access denied, try again
**Action**: Red LED also lights up

### Triple Beep (3 short beeps)
**When**: System lockout triggered
**Pattern**: 
- Beep (500ms)
- Pause (200ms)
- Beep (500ms)
- Pause (200ms)
- Beep (500ms)

**Meaning**: Too many failed attempts, system locked for 30 seconds

### No Sound
**Meaning**: 
- Correct code entered
- Normal operation
- Visitor mode

---

## Access Modes

### 1. Resident Access Mode (Normal)

**How to Use**:
1. Enter your 4-digit access code
2. Press # to submit
3. If correct:
   - See welcome message with apartment number
   - Gate unlocks for 5 seconds
   - Green LED lights up
   - Visit counter increments
4. Walk through gate while it's open

**Default Resident Codes**:
| Code | Apartment | Initial Visits |
|------|-----------|----------------|
| 1234 | A102 | 0 |
| 5678 | B205 | 0 |
| 9012 | C301 | 0 |
| 3456 | D408 | 0 |
| 7890 | E512 | 0 |

**Note**: Visit counter increases each time you use your code.

### 2. Visitor Mode

**How to Activate**:
1. Enter code: **0000**
2. Press # to submit

**What Happens**:
```
Visitor Mode      
Apt:              
```

3. Enter apartment number you're visiting (e.g., A102)
   - Can use numbers and letters (A, B, C, D)
   - Example: A102, B205, C301
4. Press # when done

**Confirmation**:
```
Visitor for A102  
Host notified     
```

5. Message logged via UART for resident to see
6. Green LED lights for 3 seconds
7. System returns to main screen

**Note**: Visitor mode does not unlock the gate. It sends a notification to the host, who can then grant access remotely or come to the gate.

---

## Security Features

### Failed Attempt Counter

**How It Works**:
- System counts each wrong code attempt
- Counter resets after successful access
- Counter resets after visitor mode
- Counter persists across power cycles (in software version)

### Lockout Mechanism

**Trigger**: 3 consecutive wrong codes

**What Happens**:
1. Triple buzzer beep (alarm)
2. LCD shows "SYSTEM LOCKED!"
3. 30-second countdown begins
4. All code entry disabled
5. UART logs alert message

**During Lockout**:
```
SYSTEM LOCKED     
Wait: 15s         ← Countdown
```

**After Lockout**:
- Counter resets to 0
- Normal operation resumes
- "Enter Code:" screen returns
- UART logs "Lockout ended"

**Important**: 
- No codes accepted during lockout (including correct codes)
- Visitor mode also disabled during lockout
- System administrator can see lockout events in UART log

---

## UART Logging

All system events are logged to a PC via UART serial connection for monitoring and audit purposes.

### Connection Settings
- **Baud Rate**: 9600
- **Data Bits**: 8
- **Parity**: None
- **Stop Bits**: 1
- **Flow Control**: None

### Log Message Format

#### System Startup
```
SYSTEM: Gate Logger Started
```

#### Successful Access
```
ACCESS: A102 entry #3
```
Format: `ACCESS: [Apartment] entry #[Visit Number]`

#### Failed Access
```
DENIED: Wrong code attempt 1/3
DENIED: Wrong code attempt 2/3
```
Format: `DENIED: Wrong code attempt [Current]/3`

#### Security Alert
```
ALERT: Too many failures! System locked for 30s
```

#### Lockout End
```
SYSTEM: Lockout ended
```

#### Visitor Request
```
VISITOR: requesting access to B205
```
Format: `VISITOR: requesting access to [Apartment]`

### Viewing Logs

**In Proteus Simulation**:
1. Double-click COMPIM (Virtual Terminal)
2. View log messages in real-time

**On Real Hardware**:
1. Connect USB-to-UART adapter to RC6 (TX) and RC7 (RX)
2. Open serial terminal (PuTTY, Arduino Serial Monitor, etc.)
3. Configure: 9600 baud, 8N1
4. View logs in real-time

---

## Troubleshooting

### LCD Shows Nothing
**Problem**: Blank LCD screen

**Solutions**:
1. Check power connections (5V and GND)
2. Adjust LCD contrast (VEE pin, LCD pin 3)
3. Verify LCD is properly connected (check pin connections)
4. Wait 5 seconds after power on for initialization

### Keypad Not Responding
**Problem**: Key presses not registering

**Solutions**:
1. Check keypad connections (RB0-RB7)
2. Verify internal pull-ups enabled in code
3. Try pressing keys harder (contact issue)
4. Check for loose connections

### Wrong Characters on LCD
**Problem**: Gibberish or incorrect characters

**Solutions**:
1. Verify 4-bit mode connections (D4-D7, not D0-D3)
2. Check LCD data pins (RD2-RD5)
3. Adjust LCD contrast
4. Reset system (power cycle)

### Gate Not Unlocking
**Problem**: Correct code, but relay doesn't activate

**Solutions**:
1. Check relay connections
2. Verify transistor driver circuit
3. Test relay separately (apply 5V to coil)
4. Check flyback diode orientation
5. Listen for relay click (may be audible)

### Buzzer Not Working
**Problem**: No sound on wrong code

**Solutions**:
1. Check buzzer polarity (if polarized)
2. Verify buzzer connection to RC1
3. Test buzzer separately (apply 5V)
4. Check if active or passive buzzer (need active)

### LEDs Not Lighting
**Problem**: No LED indicators

**Solutions**:
1. Check LED polarity (anode to resistor, cathode to GND)
2. Verify current-limiting resistors (330Ω)
3. Test LEDs separately with 5V and resistor
4. Check connections to RC2 and RC3

### UART Not Logging
**Problem**: No messages in terminal

**Solutions**:
1. Verify baud rate (9600)
2. Check TX/RX connections (may be swapped)
3. Confirm terminal settings (8N1)
4. Test with loopback (connect TX to RX)
5. Check USB-UART adapter drivers

### System Frozen
**Problem**: System not responding

**Solutions**:
1. Power cycle the system
2. Check for short circuits
3. Verify clock oscillator (20MHz crystal)
4. Check MCLR pin (should be high, ~5V)
5. Reload HEX file

### Incorrect Visit Count
**Problem**: Visit counter shows wrong number

**Solutions**:
1. Counter resets on power loss (no EEPROM storage in basic version)
2. Normal behavior - not a fault
3. To add persistence, implement EEPROM storage in code

### Lockout Won't End
**Problem**: Stuck in lockout mode

**Solutions**:
1. Wait full 30 seconds
2. Check for code error in lockout timer
3. Power cycle to reset (emergency only)

---

## Tips for Best Operation

1. **Enter Codes Carefully**: Take time to type correctly to avoid lockouts

2. **Clear Before Retrying**: Press * (CLEAR) if you make a mistake mid-entry

3. **Wait for Confirmation**: Give system 1 second to process after pressing #

4. **Monitor UART Logs**: Check logs regularly for security and visit tracking

5. **Note Visit Counts**: Keep track of typical visit counts to detect anomalies

6. **Use Visitor Mode**: Encourage visitors to use code 0000 for proper logging

7. **Report Issues**: If system locks out frequently, investigate for:
   - Keypad issues
   - People guessing codes
   - Hardware problems

---

## Quick Reference Card

### Normal Entry
1. Type 4-digit code
2. Press #
3. Walk through when green LED lights

### Made a Mistake
1. Press *
2. Start over

### Visitor
1. Type 0000
2. Press #
3. Type apartment number
4. Press #
5. Wait for host

### Locked Out
1. Wait 30 seconds
2. Try again

---

## Safety and Security Notes

⚠️ **Do Not Share Your Code** - Each resident has a unique code for accountability

⚠️ **Report Lost/Stolen Codes** - Contact administrator immediately

⚠️ **Don't Disable Lockout** - Security feature protects against brute force

⚠️ **Check UART Logs** - Monitor for unauthorized access attempts

⚠️ **Keep Gate Clear** - Ensure nothing blocks gate during operation

⚠️ **Emergency Override** - Know location of manual gate release

---

## Contact Information

For technical support, code changes, or issues:
- Check documentation: README.md
- Review testing guide: TESTING_GUIDE.md
- Examine circuit: CIRCUIT_DESIGN.md
- Pin reference: PIN_CONFIGURATION.md

---

**System Version**: 1.0.0  
**Last Updated**: 2025  
**Microcontroller**: PIC16F877A  
**Compiler**: MikroC Pro for PIC
