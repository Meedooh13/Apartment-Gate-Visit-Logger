# Apartment Gate & Visit Logger

**Production-ready access control system for apartment buildings**

A complete embedded system for managing apartment gate access with visitor logging, built using PIC16F877A microcontroller. Features include multi-resident access codes, visit tracking, security lockout, LCD display, keypad entry, and PC monitoring via UART.

![Version](https://img.shields.io/badge/version-1.0.0-blue.svg)
![License](https://img.shields.io/badge/license-MIT-green.svg)
![Microcontroller](https://img.shields.io/badge/MCU-PIC16F877A-orange.svg)

## 🌟 Features

- **Multi-Resident Access**: 5 pre-programmed 4-digit codes for different apartments
- **Visitor Mode**: Special code (0000) for visitors to request access
- **Visit Tracking**: Automatic counter for each resident's entries
- **Security Lockout**: 30-second system lock after 3 failed attempts
- **Visual Feedback**: 16x2 LCD display with real-time messages
- **LED Indicators**: Green (success) and Red (failure) LEDs
- **Audio Alerts**: Buzzer for wrong codes and security alerts
- **Gate Control**: Relay-controlled automatic gate unlock (5 seconds)
- **UART Logging**: All events logged to PC via serial communication (9600 baud)
- **Robust Design**: Debounced keypad, error handling, watchdog protection

## 📋 Table of Contents

- [Hardware Requirements](#hardware-requirements)
- [Software Requirements](#software-requirements)
- [Pin Configuration](#pin-configuration)
- [Installation](#installation)
- [Compilation](#compilation)
- [Usage](#usage)
- [Default Access Codes](#default-access-codes)
- [File Structure](#file-structure)
- [Documentation](#documentation)
- [Testing](#testing)
- [Troubleshooting](#troubleshooting)
- [Contributing](#contributing)
- [License](#license)

## 🔧 Hardware Requirements

### Main Components
| Component | Specification | Quantity |
|-----------|---------------|----------|
| Microcontroller | PIC16F877A (40-pin DIP) | 1 |
| LCD Display | 16x2 Character (HD44780) | 1 |
| Keypad | 4x4 Matrix | 1 |
| Crystal Oscillator | 20MHz | 1 |
| Relay | 5V SPDT | 1 |
| Transistor | 2N2222 or BC547 (NPN) | 1 |
| Buzzer | 5V Active | 1 |
| LED | Green and Red | 1 each |
| Diode | 1N4007 | 1 |

### Passive Components
- Resistors: 10KΩ (1×), 1KΩ (1×), 330Ω (2×)
- Capacitors: 22pF (2×), 100nF (1×)
- Power Supply: 5V DC regulated

### Optional for Real Hardware
- 7805 Voltage Regulator (if using higher voltage input)
- USB-to-UART adapter (for PC logging)
- Enclosure and mounting hardware
- Terminal blocks for connections

## 💻 Software Requirements

### Development Tools
- **Compiler**: MikroC Pro for PIC (v7.0 or later)
  - Download: [mikroElektronika](https://www.mikroe.com/mikroc-pic)
- **Simulator**: Proteus Design Suite (v8.0 or later)
  - Download: [Labcenter Electronics](https://www.labcenter.com/)
- **Programmer**: PICkit 3/4 or compatible (for hardware deployment)

### Optional Tools
- Serial Terminal: PuTTY, Arduino IDE Serial Monitor, or similar
- Hex Editor: For firmware inspection
- Version Control: Git (for tracking changes)

## 📌 Pin Configuration

### Quick Reference

| Port | Pins Used | Function | Direction |
|------|-----------|----------|-----------|
| **PORTA** | OSC1, OSC2 | 20MHz Crystal | I/O |
| **PORTB** | RB0-RB7 | 4x4 Keypad (Rows + Columns) | Output + Input |
| **PORTC** | RC0-RC3, RC6-RC7 | Outputs + UART | Output + I/O |
| **PORTD** | RD0-RD5 | LCD (4-bit mode) | Output |
| **PORTE** | - | Unused | - |

### Detailed Pinout

#### LCD (16x2, 4-bit mode) - PORTD
```
RD0 → LCD RS (Pin 4)
RD1 → LCD EN (Pin 6)
RD2 → LCD D4 (Pin 11)
RD3 → LCD D5 (Pin 12)
RD4 → LCD D6 (Pin 13)
RD5 → LCD D7 (Pin 14)
```

#### Keypad (4x4 Matrix) - PORTB
```
RB0 → Row 1
RB1 → Row 2
RB2 → Row 3
RB3 → Row 4
RB4 → Column 1 (with pull-up)
RB5 → Column 2 (with pull-up)
RB6 → Column 3 (with pull-up)
RB7 → Column 4 (with pull-up)
```

#### Control Outputs - PORTC
```
RC0 → Relay (via transistor)
RC1 → Buzzer
RC2 → Green LED (via 330Ω)
RC3 → Red LED (via 330Ω)
RC6 → UART TX
RC7 → UART RX
```

**📖 Complete pin details**: See [PIN_CONFIGURATION.md](PIN_CONFIGURATION.md)

## 🚀 Installation

### 1. Clone Repository
```bash
git clone https://github.com/Meedooh13/Apartment-Gate-Visit-Logger.git
cd Apartment-Gate-Visit-Logger
```

### 2. Proteus Simulation Setup

**Option A: Create New Schematic**
1. Follow the detailed guide in [CIRCUIT_DESIGN.md](CIRCUIT_DESIGN.md)
2. Use component list from [PROTEUS_COMPONENTS.txt](PROTEUS_COMPONENTS.txt)
3. Connect all components as specified

**Option B: Use Pre-built Design** (if available)
1. Open `Apartment_Gate_Logger.pdsprj` in Proteus
2. Verify all connections

### 3. Load Firmware
1. Compile the project (see [Compilation](#compilation))
2. Double-click PIC16F877A in Proteus
3. Load the generated `main.hex` file
4. Set clock frequency: 20MHz

### 4. Configure Virtual Terminal
1. Double-click COMPIM component
2. Set Baud Rate: 9600
3. Data Bits: 8, Parity: None, Stop Bits: 1

### 5. Run Simulation
1. Press **F12** or click **Play** button
2. Wait for LCD initialization (2-3 seconds)
3. Begin testing with keypad

## 🔨 Compilation

### Using MikroC Pro for PIC

1. **Open Project**
   ```
   File → Open Project → Select main.c
   ```

2. **Configure Project**
   - MCU: PIC16F877A
   - Clock: 20MHz
   - Optimization: Level 1 (default)

3. **Build Project**
   ```
   Build → Build (Ctrl+F9)
   ```
   or
   ```
   Build → Build + Program (Shift+F9)
   ```

4. **Output Files**
   - `main.hex` - Firmware for MCU
   - `main.asm` - Assembly listing
   - `main.lst` - Memory usage report

5. **Verify Build**
   - Check Messages window for errors
   - Confirm "Build successful" message
   - Locate `main.hex` in project directory

### Command Line Compilation (Optional)
```bash
# Using MikroC command-line tools
mikroc -o output_folder main.c
```

### Build Settings
- **Oscillator**: XT or HS (20MHz crystal)
- **Watchdog Timer**: OFF (for development)
- **Power-up Timer**: ON
- **Brown-out Reset**: ON (recommended for real hardware)
- **Low Voltage Programming**: OFF
- **Flash Program Write**: OFF
- **Code Protection**: OFF (for development)

## 📖 Usage

### Basic Operation

1. **Power On**
   - System initializes LCD and keypad
   - Displays: "Gate Access" / "Enter Code:"

2. **Enter Access Code**
   - Type 4-digit code (e.g., 1234)
   - Each digit shows as asterisk (*)
   - Press **#** to submit
   - Press **\*** to clear and start over

3. **Access Granted**
   - LCD shows: "Welcome [Apartment]"
   - Green LED turns on
   - Relay unlocks gate for 5 seconds
   - Visit counter increments
   - Event logged via UART

4. **Access Denied**
   - LCD shows: "Access Denied!"
   - Red LED and buzzer activate
   - Failed attempt counter increments
   - Can try again immediately

5. **Visitor Mode**
   - Enter code: **0000**
   - System prompts for apartment number
   - Type apartment (e.g., A102)
   - Press **#** to send request
   - Host notified via UART log
   - Gate remains locked (host must grant access)

6. **Security Lockout**
   - After 3 wrong codes, system locks
   - 30-second countdown displayed
   - All input ignored during lockout
   - System resumes automatically after countdown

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

Special Keys:
* = CLEAR (erase entry)
# = ENTER (submit code)
```

**📖 Detailed instructions**: See [USER_GUIDE.md](USER_GUIDE.md)

## 🔑 Default Access Codes

| Code | Apartment | Initial Visit Count |
|------|-----------|---------------------|
| 1234 | A102 | 0 |
| 5678 | B205 | 0 |
| 9012 | C301 | 0 |
| 3456 | D408 | 0 |
| 7890 | E512 | 0 |
| 0000 | Visitor Mode | N/A |

### Changing Access Codes

Edit the `residents` array in `main.c`:

```c
Resident residents[MAX_RESIDENTS] = {
    {"1234", "A102", 0},  // Change code and apartment here
    {"5678", "B205", 0},
    // ... add more residents
};
```

Recompile after making changes.

## 📁 File Structure

```
Apartment-Gate-Visit-Logger/
│
├── main.c                      # Main program logic
├── lcd.c                       # LCD driver implementation
├── lcd.h                       # LCD driver header
├── keypad.c                    # Keypad driver implementation
├── keypad.h                    # Keypad driver header
├── config.h                    # Configuration and pin definitions
│
├── CIRCUIT_DESIGN.md           # Complete Proteus circuit guide
├── PROTEUS_COMPONENTS.txt      # Exact component names for Proteus
├── PIN_CONFIGURATION.md        # Detailed pin mapping
├── USER_GUIDE.md               # User operation manual
├── TESTING_GUIDE.md            # Testing procedures and scenarios
│
├── README.md                   # This file
├── LICENSE                     # MIT License
├── CHANGELOG.md                # Version history
└── .gitignore                  # Git ignore rules
```

## 📚 Documentation

Comprehensive documentation is provided:

| Document | Description |
|----------|-------------|
| [README.md](README.md) | Project overview and quick start |
| [CIRCUIT_DESIGN.md](CIRCUIT_DESIGN.md) | Step-by-step Proteus schematic creation |
| [PROTEUS_COMPONENTS.txt](PROTEUS_COMPONENTS.txt) | Exact component names for Proteus |
| [PIN_CONFIGURATION.md](PIN_CONFIGURATION.md) | Complete pin mapping and connections |
| [USER_GUIDE.md](USER_GUIDE.md) | How to operate the system |
| [TESTING_GUIDE.md](TESTING_GUIDE.md) | Test procedures and validation |
| [CHANGELOG.md](CHANGELOG.md) | Version history and updates |

## 🧪 Testing

### Quick Test (Proteus)

1. Load firmware and start simulation
2. Test resident code: **1234** → **#**
   - ✅ Should show "Welcome A102"
   - ✅ Green LED on, relay clicks
3. Test wrong code: **1111** → **#**
   - ✅ Should show "Access Denied"
   - ✅ Red LED on, buzzer sounds
4. Test visitor: **0000** → **#** → **A102** → **#**
   - ✅ Should show "Visitor for A102"
   - ✅ Gate stays locked

### Comprehensive Testing

Run all test scenarios from [TESTING_GUIDE.md](TESTING_GUIDE.md):
- ✅ Correct code entry
- ✅ Wrong code entry
- ✅ Security lockout (3 failures)
- ✅ Visitor mode
- ✅ Multiple residents
- ✅ UART communication
- ✅ Visit counter
- ✅ LED and buzzer operation
- ✅ Relay control

### Expected Behavior Summary

| Scenario | LCD | LEDs | Relay | Buzzer | UART |
|----------|-----|------|-------|--------|------|
| Correct Code | Welcome [Apt] | Green | ON 5s | Silent | ACCESS: [Apt] entry #X |
| Wrong Code | Access Denied | Red | OFF | 1s beep | DENIED: attempt X/3 |
| Visitor | Visitor for [Apt] | Green | OFF | Silent | VISITOR: requesting [Apt] |
| Lockout | SYSTEM LOCKED | OFF | OFF | 3 beeps | ALERT: Too many failures |

## 🔍 Troubleshooting

### Common Issues

| Problem | Solution |
|---------|----------|
| LCD blank | Check power, contrast (pin 3), and connections |
| Keypad not responding | Verify RB0-RB7 connections and pull-ups enabled |
| UART garbage | Check baud rate (9600) and TX/RX not swapped |
| Relay not clicking | Verify transistor circuit and flyback diode |
| Visit counter always 1 | Normal (resets on power cycle, no EEPROM) |

### Debug Tips

1. **Check UART logs** for detailed event information
2. **Use Proteus debugger** to inspect variable values
3. **Verify pin connections** match configuration
4. **Test components individually** (LCD, keypad, relay)
5. **Check power supply** (stable 5V ± 0.25V)

**📖 Full troubleshooting guide**: See [USER_GUIDE.md](USER_GUIDE.md#troubleshooting)

## 🤝 Contributing

Contributions are welcome! Please follow these guidelines:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

### Development Guidelines

- Follow existing code style and comments
- Test all changes in Proteus simulation
- Update documentation for new features
- Add test cases for new functionality
- Keep commits focused and atomic

### Feature Ideas

- EEPROM storage for persistent visit counters
- Real-time clock (RTC) for timestamped logs
- RFID/fingerprint authentication
- Remote access via Bluetooth/WiFi module
- SD card logging for standalone operation
- Web interface for monitoring

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

### MIT License Summary

- ✅ Commercial use
- ✅ Modification
- ✅ Distribution
- ✅ Private use
- ⚠️ Liability and warranty disclaimed

## 👥 Authors

- Initial development by contributors to this repository
- See [CHANGELOG.md](CHANGELOG.md) for version history

## 🙏 Acknowledgments

- Microchip for PIC16F877A documentation
- MikroElektronika for MikroC Pro compiler
- Labcenter Electronics for Proteus simulator
- Open source embedded systems community

## 📞 Support

For questions, issues, or suggestions:

- 📫 Open an issue on GitHub
- 📖 Check documentation files
- 💬 Review existing issues and discussions

## 🔗 Related Projects

- [PIC Microcontroller Projects](https://github.com/topics/pic-microcontroller)
- [Access Control Systems](https://github.com/topics/access-control)
- [Embedded Systems](https://github.com/topics/embedded-systems)

## 📊 Project Status

- **Version**: 1.0.0
- **Status**: Production Ready
- **Last Updated**: 2025
- **Tested**: Proteus Simulation ✅

---

**⭐ If you find this project useful, please consider giving it a star!**

Built with ❤️ for the embedded systems community
