# PIN Configuration for Apartment Gate & Visit Logger

## PIC16F877A Pin Mapping

Complete pin configuration for PIC16F877A microcontroller in the Apartment Gate & Visit Logger system.

## Detailed Pin Assignments

### PORT A - Analog/Digital I/O (Configured as Digital)

| Pin # | Port Pin | Function | Direction | Connection | Description |
|-------|----------|----------|-----------|------------|-------------|
| 2 | RA0 | - | - | Not Used | Available for expansion |
| 3 | RA1 | - | - | Not Used | Available for expansion |
| 4 | RA2 | - | - | Not Used | Available for expansion |
| 5 | RA3 | - | - | Not Used | Available for expansion |
| 6 | RA4 | - | - | Not Used | Available for expansion |
| 7 | RA5 | - | - | Not Used | Available for expansion |
| 13 | OSC1/RA6 | Oscillator In | Input | 20MHz Crystal | Clock source input |
| 14 | OSC2/RA7 | Oscillator Out | Output | 20MHz Crystal | Clock source output |

**Notes:**
- PORTA configured as digital I/O (ADCON1 = 0x06)
- RA0-RA5 available for future expansion (sensors, buttons, etc.)
- OSC1/OSC2 used for external 20MHz crystal oscillator

---

### PORT B - Digital I/O (Keypad Interface)

| Pin # | Port Pin | Function | Direction | Connection | Description |
|-------|----------|----------|-----------|------------|-------------|
| 33 | RB0 | Keypad Row 1 | Output | Keypad R1 | Row 1 scanning |
| 34 | RB1 | Keypad Row 2 | Output | Keypad R2 | Row 2 scanning |
| 35 | RB2 | Keypad Row 3 | Output | Keypad R3 | Row 3 scanning |
| 36 | RB3 | Keypad Row 4 | Output | Keypad R4 | Row 4 scanning |
| 37 | RB4 | Keypad Col 1 | Input | Keypad C1 | Column 1 reading (pull-up) |
| 38 | RB5 | Keypad Col 2 | Input | Keypad C2 | Column 2 reading (pull-up) |
| 39 | RB6 | Keypad Col 3 | Input | Keypad C3 | Column 3 reading (pull-up) |
| 40 | RB7 | Keypad Col 4 | Input | Keypad C4 | Column 4 reading (pull-up) |

**Keypad Layout:**
```
    C1   C2   C3   C4
R1  [1]  [2]  [3]  [A]
R2  [4]  [5]  [6]  [B]
R3  [7]  [8]  [9]  [C]
R4  [*]  [0]  [#]  [D]
```

**Notes:**
- Rows (RB0-RB3): Driven low sequentially to scan
- Columns (RB4-RB7): Read with internal pull-ups enabled
- Internal pull-ups enabled: OPTION_REG.RBPU = 0
- Debouncing implemented in software (50ms delay)
- Key press detected when column reads low while row is driven low

---

### PORT C - Digital I/O (Control Outputs & UART)

| Pin # | Port Pin | Function | Direction | Connection | Description |
|-------|----------|----------|-----------|------------|-------------|
| 15 | RC0 | Relay Control | Output | Transistor Base (via 1KΩ) | Gate unlock relay |
| 16 | RC1 | Buzzer Control | Output | Buzzer | Audio alert for errors |
| 17 | RC2 | Green LED | Output | LED (via 330Ω) | Access granted indicator |
| 18 | RC3 | Red LED | Output | LED (via 330Ω) | Access denied indicator |
| 23 | RC4 | - | - | Not Used | Available for expansion |
| 24 | RC5 | - | - | Not Used | Available for expansion |
| 25 | RC6 | UART TX | Output | COMPIM RXD | Serial transmit |
| 26 | RC7 | UART RX | Input | COMPIM TXD | Serial receive |

**Relay Circuit:**
```
RC0 → 1KΩ → 2N2222 Base
         Emitter → GND
         Collector → Relay Coil → +5V
         1N4007 across coil (protection)
```

**Notes:**
- RC0: Controls relay through NPN transistor driver
- RC1: Direct drive for active buzzer (5V compatible)
- RC2, RC3: LEDs with 330Ω current-limiting resistors
- RC6/RC7: UART configured at 9600 baud, 8N1
- UART used for PC monitoring and logging

---

### PORT D - Digital I/O (LCD Interface)

| Pin # | Port Pin | Function | Direction | Connection | Description |
|-------|----------|----------|-----------|------------|-------------|
| 19 | RD0 | LCD RS | Output | LCD Pin 4 | Register Select (0=Command, 1=Data) |
| 20 | RD1 | LCD EN | Output | LCD Pin 6 | Enable pulse |
| 21 | RD2 | LCD D4 | Output | LCD Pin 11 | Data bit 4 |
| 22 | RD3 | LCD D5 | Output | LCD Pin 12 | Data bit 5 |
| 27 | RD4 | LCD D6 | Output | LCD Pin 13 | Data bit 6 |
| 28 | RD5 | LCD D7 | Output | LCD Pin 14 | Data bit 7 |
| 29 | RD6 | - | - | Not Used | Available for expansion |
| 30 | RD7 | - | - | Not Used | Available for expansion |

**LCD Connection (16x2, 4-bit mode):**
```
LCD Pin 1 (VSS) → GND
LCD Pin 2 (VDD) → +5V
LCD Pin 3 (VEE) → GND or contrast pot
LCD Pin 4 (RS)  → RD0
LCD Pin 5 (RW)  → GND (write only)
LCD Pin 6 (EN)  → RD1
LCD Pin 11 (D4) → RD2
LCD Pin 12 (D5) → RD3
LCD Pin 13 (D6) → RD4
LCD Pin 14 (D7) → RD5
LCD Pin 15 (A)  → +5V (backlight)
LCD Pin 16 (K)  → GND (backlight)
```

**Notes:**
- 4-bit mode saves 4 I/O pins
- RW tied to GND (write-only operation)
- RD6, RD7 available for expansion

---

### PORT E - Digital I/O (Not Used)

| Pin # | Port Pin | Function | Direction | Connection | Description |
|-------|----------|----------|-----------|------------|-------------|
| 8 | RE0 | - | - | Not Used | Available for expansion |
| 9 | RE1 | - | - | Not Used | Available for expansion |
| 10 | RE2 | - | - | Not Used | Available for expansion |

**Notes:**
- All PORT E pins available for future expansion
- Can be used for additional sensors, inputs, or outputs

---

## Power and Control Pins

| Pin # | Function | Connection | Description |
|-------|----------|------------|-------------|
| 1 | MCLR | +5V via 10KΩ | Master Clear (Reset), active low |
| 11 | VDD | +5V | Positive power supply |
| 12 | VSS | GND | Ground |
| 31 | VSS | GND | Ground |
| 32 | VDD | +5V | Positive power supply |

**Notes:**
- MCLR pulled high through 10KΩ resistor for normal operation
- Pressing MCLR to GND resets the microcontroller
- 100nF decoupling capacitor between VDD and VSS near chip
- Both VDD pins must be connected to +5V
- Both VSS pins must be connected to GND

---

## Pin Configuration Summary by Function

### Inputs (7 pins)
- **RB4-RB7**: Keypad columns (4 pins) - with internal pull-ups
- **RC7**: UART RX (1 pin)
- **OSC1**: Crystal input (1 pin)
- **MCLR**: Reset input (1 pin, normally high)

### Outputs (13 pins)
- **RB0-RB3**: Keypad rows (4 pins)
- **RC0**: Relay control (1 pin)
- **RC1**: Buzzer (1 pin)
- **RC2**: Green LED (1 pin)
- **RC3**: Red LED (1 pin)
- **RC6**: UART TX (1 pin)
- **RD0-RD5**: LCD interface (6 pins)
- **OSC2**: Crystal output (1 pin)

### Unused (13 pins)
- **RA0-RA5**: 6 pins available
- **RC4-RC5**: 2 pins available
- **RD6-RD7**: 2 pins available
- **RE0-RE2**: 3 pins available

---

## Special Register Configuration

### ADCON1 (A/D Control Register 1)
```c
ADCON1 = 0x06;  // Configure all pins as digital I/O
```

### OPTION_REG (Option Register)
```c
OPTION_REG.RBPU = 0;  // Enable PORTB internal pull-ups
```

### TRISB (PORTB Direction Register)
```c
TRISB = 0xF0;  // RB0-RB3 outputs, RB4-RB7 inputs
```

### TRISC (PORTC Direction Register)
```c
TRISC = 0x80;  // RC0-RC6 outputs, RC7 input (RX)
```

### TRISD (PORTD Direction Register)
```c
TRISD = 0x00;  // All outputs for LCD
```

---

## External Component Connections

### Crystal Oscillator (20MHz)
- **OSC1 (Pin 13)** → Crystal → **OSC2 (Pin 14)**
- **22pF** capacitor from OSC1 to GND
- **22pF** capacitor from OSC2 to GND

### Relay Driver Circuit
- **RC0 (Pin 15)** → 1KΩ resistor → 2N2222 base
- 2N2222 emitter → GND
- 2N2222 collector → Relay coil → +5V
- 1N4007 diode across relay coil (cathode to +5V)

### LED Circuits
- **RC2 (Pin 17)** → 330Ω → Green LED anode → cathode → GND
- **RC3 (Pin 18)** → 330Ω → Red LED anode → cathode → GND

### Buzzer
- **RC1 (Pin 16)** → Buzzer (+) → Buzzer (-) → GND

---

## Pin Testing and Verification

### LCD Test
1. Power up system
2. LCD should show "Gate Access" on row 1
3. Verify all characters display correctly
4. Adjust contrast if needed (LCD pin 3)

### Keypad Test
1. Press keys 0-9, verify LCD updates
2. Press *, verify code clears
3. Press #, verify code submits
4. Check all 16 keys respond

### Output Test
1. Enter correct code → Green LED lights, relay clicks
2. Enter wrong code → Red LED lights, buzzer sounds
3. Check UART terminal for log messages

### UART Test
1. Open serial terminal at 9600 baud
2. Power up system
3. Should see "SYSTEM: Gate Logger Started"
4. Test access codes and verify logging

---

## Expansion Possibilities

Available pins for future features:
- **RA0-RA5** (6 pins): Additional sensors (temperature, motion, etc.)
- **RC4-RC5** (2 pins): Extra outputs (door sensor, alarm)
- **RD6-RD7** (2 pins): Additional LCD control or I2C
- **RE0-RE2** (3 pins): General purpose I/O

Possible expansions:
- Door position sensor (magnetic reed switch)
- Motion detector for security
- Temperature monitoring
- Real-time clock (I2C)
- SD card logging
- Fingerprint sensor
- RFID reader

---

## Quick Reference

**LCD**: PORTD (RD0-RD5)  
**Keypad**: PORTB (RB0-RB7)  
**Outputs**: PORTC (RC0-RC3)  
**UART**: PORTC (RC6-RC7)  
**Clock**: 20MHz on OSC1/OSC2  
**Power**: +5V on VDD (pins 11, 32)  
**Ground**: GND on VSS (pins 12, 31)  

---

## Notes
- All I/O pins can sink/source max 25mA
- Total current for all ports should not exceed 200mA
- Use transistors for loads > 20mA (relay, motor, etc.)
- Always use current-limiting resistors for LEDs
- Flyback diodes required for inductive loads (relays, motors)
