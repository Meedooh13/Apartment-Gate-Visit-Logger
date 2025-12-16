# Circuit Design Guide for Apartment Gate & Visit Logger

## Overview
This document provides complete instructions for creating the circuit schematic in Proteus Design Suite for the Apartment Gate & Visit Logger system using PIC16F877A microcontroller.

## Component List

### Main Components
| Component | Part Number | Quantity | Description |
|-----------|-------------|----------|-------------|
| Microcontroller | PIC16F877A | 1 | 40-pin 8-bit MCU |
| LCD Display | LM016L | 1 | 16x2 Character LCD |
| Keypad | 4x4 Matrix Keypad | 1 | 16-key membrane keypad |
| Crystal Oscillator | 20MHz | 1 | Clock source |
| Relay | RELAY-SPDT | 1 | Gate control relay |
| Transistor | 2N2222 or BC547 | 1 | Relay driver |
| Buzzer | Active Buzzer | 1 | Audio feedback |
| LED (Green) | LED-GREEN | 1 | Success indicator |
| LED (Red) | LED-RED | 1 | Failure indicator |
| Diode | 1N4007 | 1 | Flyback diode for relay |

### Passive Components
| Component | Value | Quantity | Description |
|-----------|-------|----------|-------------|
| Resistor | 330Ω | 2 | LED current limiting |
| Resistor | 1KΩ | 1 | Transistor base resistor |
| Resistor | 10KΩ | 1 | MCLR pull-up resistor |
| Capacitor | 22pF | 2 | Crystal load capacitors |
| Capacitor | 100nF | 1 | Power supply decoupling |

### Virtual/Simulation Components
| Component | Part Number | Description |
|-----------|-------------|-------------|
| Virtual Terminal | COMPIM | UART communication monitor |
| Power Supply | +5V | System power |
| Ground | GND | Common ground |

## Proteus Schematic Creation Steps

### Step 1: Create New Project
1. Open Proteus Design Suite
2. Click **File** → **New Project**
3. Enter project name: "Apartment_Gate_Logger"
4. Select "Create a schematic from the selected template"
5. Choose "DEFAULT" template
6. Click **Next** and **Finish**

### Step 2: Place Components

#### 2.1 Add PIC16F877A
1. Click **Component Mode** (P key)
2. In the search box, type "PIC16F877A"
3. Select "PIC16F877A" from list
4. Click **OK** and place on schematic
5. Position it centrally on the canvas

#### 2.2 Add LCD Display (LM016L)
1. Search for "LM016L"
2. Select and place to the right of the PIC
3. The LCD will show pin labels: VSS, VDD, RS, RW, E, D0-D7, A, K

#### 2.3 Add 4x4 Keypad
1. Search for "KEYPAD"
2. Select "KEYPAD 4X4" or "KEYPAD_4X4"
3. Place to the left of the PIC
4. The keypad shows 8 pins: R1-R4 (rows) and C1-C4 (columns)

#### 2.4 Add Relay Module
1. Search for "RELAY-SPDT"
2. Place below the PIC
3. The relay has coil pins and switch pins (COM, NO, NC)

#### 2.5 Add Supporting Components
- **Transistor**: Search "2N2222" or "BC547" → place near relay
- **Diode**: Search "1N4007" → place across relay coil
- **Buzzer**: Search "BUZZER" → place below PIC
- **LEDs**: Search "LED-GREEN" and "LED-RED" → place near output area
- **Crystal**: Search "CRYSTAL" → set to 20MHz → place near OSC pins
- **Resistors**: Search "RES" → place as needed
- **Capacitors**: Search "CAP" → place near crystal and power

#### 2.6 Add Virtual Terminal
1. Search for "COMPIM"
2. Place in a corner for monitoring UART
3. Double-click to configure (set baud rate to 9600)

#### 2.7 Add Power and Ground
1. Click **Terminal Mode** (T key)
2. Select **POWER** → place near VDD pins
3. Select **GROUND** → place near VSS pins

### Step 3: Component Connections

#### 3.1 PIC16F877A Power Supply
| PIC Pin | Connection | Description |
|---------|------------|-------------|
| VDD (11, 32) | +5V | Power supply |
| VSS (12, 31) | GND | Ground |
| MCLR (1) | +5V through 10KΩ | Reset (active low) |

**Note**: Add 100nF decoupling capacitor between VDD and GND near the chip.

#### 3.2 Oscillator Circuit
| PIC Pin | Connection | Description |
|---------|------------|-------------|
| OSC1 (13) | Crystal (20MHz) | Oscillator input |
| OSC2 (14) | Crystal (20MHz) | Oscillator output |

**Note**: Connect 22pF capacitor from OSC1 to GND and 22pF from OSC2 to GND.

#### 3.3 LCD Connections (4-bit Mode)
| LCD Pin | Name | PIC Pin | Connection |
|---------|------|---------|------------|
| 1 | VSS | - | GND |
| 2 | VDD | - | +5V |
| 3 | VEE | - | GND (or potentiometer for contrast) |
| 4 | RS | RD0 | Register Select |
| 5 | RW | - | GND (write mode) |
| 6 | E | RD1 | Enable |
| 7-10 | D0-D3 | - | Not connected (4-bit mode) |
| 11 | D4 | RD2 | Data bit 4 |
| 12 | D5 | RD3 | Data bit 5 |
| 13 | D6 | RD4 | Data bit 6 |
| 14 | D7 | RD5 | Data bit 7 |
| 15 | A | - | +5V (backlight anode) |
| 16 | K | - | GND (backlight cathode) |

**Connection Summary**:
```
LCD RS  → PIC RD0 (Pin 19)
LCD EN  → PIC RD1 (Pin 20)
LCD D4  → PIC RD2 (Pin 21)
LCD D5  → PIC RD3 (Pin 22)
LCD D6  → PIC RD4 (Pin 27)
LCD D7  → PIC RD5 (Pin 28)
```

#### 3.4 Keypad Connections (4x4 Matrix)
| Keypad Pin | Name | PIC Pin | Description |
|------------|------|---------|-------------|
| R1 | Row 1 | RB0 (Pin 33) | Output |
| R2 | Row 2 | RB1 (Pin 34) | Output |
| R3 | Row 3 | RB2 (Pin 35) | Output |
| R4 | Row 4 | RB3 (Pin 36) | Output |
| C1 | Column 1 | RB4 (Pin 37) | Input (pull-up) |
| C2 | Column 2 | RB5 (Pin 38) | Input (pull-up) |
| C3 | Column 3 | RB6 (Pin 39) | Input (pull-up) |
| C4 | Column 4 | RB7 (Pin 40) | Input (pull-up) |

**Note**: Internal pull-ups are enabled in software (OPTION_REG.RBPU = 0).

#### 3.5 Relay Circuit
```
PIC RC0 (Pin 15) → 1KΩ Resistor → Transistor Base (2N2222)
Transistor Emitter → GND
Transistor Collector → Relay Coil (one end)
Relay Coil (other end) → +5V
1N4007 Diode across Relay Coil (Cathode to +5V, Anode to Collector)
Relay COM → Gate Lock Power
Relay NO → Gate Lock Control (normally open)
```

**Purpose**: The relay controls the gate lock mechanism. When activated, it closes for 5 seconds to unlock the gate.

#### 3.6 Buzzer Circuit
```
PIC RC1 (Pin 16) → Buzzer (+) → Buzzer (-) → GND
```

**Note**: Use an active buzzer. If using passive buzzer, add a transistor driver similar to relay.

#### 3.7 LED Indicators
```
PIC RC2 (Pin 17) → 330Ω Resistor → Green LED Anode → Green LED Cathode → GND
PIC RC3 (Pin 18) → 330Ω Resistor → Red LED Anode → Red LED Cathode → GND
```

#### 3.8 UART Communication
| PIC Pin | Function | Connection |
|---------|----------|------------|
| RC6 (Pin 25) | TX | COMPIM RXD |
| RC7 (Pin 26) | RX | COMPIM TXD |

**Virtual Terminal Configuration**:
1. Double-click COMPIM
2. Set **Baud Rate**: 9600
3. Set **Data Bits**: 8
4. Set **Parity**: None
5. Set **Stop Bits**: 1
6. Click **OK**

### Step 4: Complete Pin Configuration Table

#### PORT A (Unused - configured as digital)
| Pin | Function | Connection |
|-----|----------|------------|
| RA0 | - | Not used |
| RA1 | - | Not used |
| RA2 | - | Not used |
| RA3 | - | Not used |
| RA4 | - | Not used |
| RA5 | - | Not used |
| RA6 | OSC1 | 20MHz Crystal |
| RA7 | OSC2 | 20MHz Crystal |

#### PORT B (Keypad)
| Pin | Function | Connection |
|-----|----------|------------|
| RB0 | Keypad Row 1 | Output |
| RB1 | Keypad Row 2 | Output |
| RB2 | Keypad Row 3 | Output |
| RB3 | Keypad Row 4 | Output |
| RB4 | Keypad Col 1 | Input (pull-up) |
| RB5 | Keypad Col 2 | Input (pull-up) |
| RB6 | Keypad Col 3 | Input (pull-up) |
| RB7 | Keypad Col 4 | Input (pull-up) |

#### PORT C (Outputs & UART)
| Pin | Function | Connection |
|-----|----------|------------|
| RC0 | Relay | Transistor base (via 1KΩ) |
| RC1 | Buzzer | Buzzer control |
| RC2 | Green LED | Via 330Ω resistor |
| RC3 | Red LED | Via 330Ω resistor |
| RC4 | - | Not used |
| RC5 | - | Not used |
| RC6 | UART TX | COMPIM RXD |
| RC7 | UART RX | COMPIM TXD |

#### PORT D (LCD)
| Pin | Function | Connection |
|-----|----------|------------|
| RD0 | LCD RS | Register Select |
| RD1 | LCD EN | Enable |
| RD2 | LCD D4 | Data bit 4 |
| RD3 | LCD D5 | Data bit 5 |
| RD4 | LCD D6 | Data bit 6 |
| RD5 | LCD D7 | Data bit 7 |
| RD6 | - | Not used |
| RD7 | - | Not used |

#### PORT E (Unused)
| Pin | Function | Connection |
|-----|----------|------------|
| RE0 | - | Not used |
| RE1 | - | Not used |
| RE2 | - | Not used |

### Step 5: Component Values Summary

| Reference | Component | Value | Notes |
|-----------|-----------|-------|-------|
| R1 | Resistor | 10KΩ | MCLR pull-up |
| R2 | Resistor | 1KΩ | Transistor base |
| R3 | Resistor | 330Ω | Green LED |
| R4 | Resistor | 330Ω | Red LED |
| C1 | Capacitor | 22pF | OSC1 load |
| C2 | Capacitor | 22pF | OSC2 load |
| C3 | Capacitor | 100nF | Decoupling |
| X1 | Crystal | 20MHz | Main clock |
| D1 | Diode | 1N4007 | Relay flyback |

### Step 6: Simulation Setup

#### 6.1 Load HEX File
1. Double-click the PIC16F877A
2. Click folder icon next to "Program File"
3. Navigate to compiled .hex file
4. Select and click **Open**
5. Set clock frequency to 20MHz
6. Click **OK**

#### 6.2 Configure Simulation
1. Click **Debug** → **Use Remote Debug Monitor** (uncheck)
2. Set animation speed (slider at bottom) to appropriate level
3. Ensure all components have proper values

#### 6.3 Run Simulation
1. Press **F12** or click **Play** button
2. Click keypad buttons to test
3. Monitor LCD display for messages
4. Watch Virtual Terminal for UART logs
5. Observe LED indicators
6. Check relay activation

### Step 7: Testing Checklist

- [ ] Power supply connected to all VDD pins
- [ ] All grounds connected
- [ ] Crystal oscillator with load capacitors
- [ ] LCD contrast set (pin 3)
- [ ] Keypad internal pull-ups enabled in code
- [ ] Relay flyback diode correctly oriented
- [ ] LEDs with current-limiting resistors
- [ ] UART baud rate matches code (9600)
- [ ] HEX file loaded into PIC

## Troubleshooting

### LCD Shows Nothing
- Check power connections (VSS, VDD)
- Adjust contrast (VEE pin)
- Verify pin connections (RS, EN, D4-D7)
- Check initialization sequence in code

### Keypad Not Responding
- Verify row connections (RB0-RB3)
- Check column connections (RB4-RB7)
- Ensure pull-ups enabled in code
- Test with debugger to see port values

### UART Not Working
- Check TX/RX connections (may be crossed)
- Verify baud rate (9600)
- Ensure COMPIM is configured correctly
- Check if UART is initialized in code

### Relay Not Activating
- Check transistor connections
- Verify base resistor (1KΩ)
- Ensure flyback diode orientation
- Test relay coil voltage

### No Clock Signal
- Check crystal connections
- Verify load capacitors (22pF each)
- Ensure OSC1/OSC2 pins not shorted
- Set correct clock in PIC configuration

## Circuit Diagram Description

Since we cannot include images, here's a text description:

```
                         +5V
                          |
                      [10KΩ]
                          |
    +5V---[100nF]---+-----+-----+
         |          |           |
        GND      MCLR(1)     VDD(11,32)
                    |           |
                 [PIC16F877A]   |
                    |          GND(12,31)
         OSC1(13)---+---[20MHz Crystal]---+---OSC2(14)
                    |                     |
                 [22pF]                [22pF]
                    |                     |
                   GND                   GND

LCD Connections:
  RD0 → LCD RS
  RD1 → LCD EN
  RD2-RD5 → LCD D4-D7

Keypad Matrix:
  RB0-RB3 → Rows (Output)
  RB4-RB7 → Columns (Input with pull-ups)

Outputs:
  RC0 → [1KΩ] → 2N2222 Base → Relay
  RC1 → Buzzer
  RC2 → [330Ω] → Green LED → GND
  RC3 → [330Ω] → Red LED → GND

UART:
  RC6 (TX) → COMPIM RXD
  RC7 (RX) → COMPIM TXD
```

## Additional Notes

1. **Power Supply**: Ensure stable 5V supply. Use voltage regulator if needed (7805).

2. **Proteus Version**: Tested on Proteus 8.x. Component names may vary slightly in different versions.

3. **Real Hardware**: For physical implementation:
   - Add proper power supply with voltage regulator
   - Use appropriate relay for your gate lock (check voltage/current)
   - Consider adding RS232/USB converter for PC connection
   - Add proper enclosure and terminals for keypad/LCD

4. **Safety**: 
   - Never connect relay directly to high voltage AC without proper isolation
   - Use opto-isolators for AC loads
   - Consult electrician for gate lock installation

## References

- PIC16F877A Datasheet: Microchip Technology
- LM016L Datasheet: LCD Module Specifications
- Proteus Design Suite User Manual
- MikroC Pro for PIC Compiler Manual
