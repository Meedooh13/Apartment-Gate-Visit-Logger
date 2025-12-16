# Changelog

All notable changes to the Apartment Gate & Visit Logger project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.0.0] - 2025-12-16

### 🎉 Initial Release

Complete production-ready access control system for apartment gate management.

### ✨ Added

#### Core Functionality
- **Multi-Resident Access System**
  - 5 pre-programmed resident access codes
  - Individual apartment identification (A102, B205, C301, D408, E512)
  - 4-digit numeric code entry via keypad
  - Asterisk masking for entered digits

- **Visitor Mode**
  - Special code (0000) triggers visitor mode
  - Allows visitors to input apartment number
  - Logs visitor requests without unlocking gate
  - Host notification via UART

- **Visit Tracking**
  - Individual visit counter per resident
  - Increments automatically on each access
  - Displayed on LCD during access grant
  - Logged via UART with entry number

- **Security Features**
  - Failed attempt counter (max 3 attempts)
  - 30-second system lockout after 3 failures
  - Countdown timer displayed during lockout
  - Triple buzzer alert on lockout trigger
  - UART alert logging
  - Automatic reset after lockout period

- **Hardware Interfaces**
  - 16x2 LCD display (4-bit mode) for user feedback
  - 4x4 matrix keypad for code entry
  - Relay control for gate unlock (5-second duration)
  - Green LED for access granted indication
  - Red LED for access denied indication
  - Buzzer for audio feedback on errors
  - UART serial communication (9600 baud) for logging

#### Source Code Files
- `main.c` - Main program with complete logic
- `lcd.c` / `lcd.h` - LCD 16x2 driver library (4-bit mode)
- `keypad.c` / `keypad.h` - 4x4 matrix keypad library with debouncing
- `config.h` - System configuration and pin definitions

#### Features in main.c
- System initialization routine
- Main event loop
- Keypad input handling
- Code validation against resident database
- Access grant with relay control
- Access denial with visual/audio feedback
- Visitor mode implementation
- Security lockout timer
- UART logging for all events
- Visit counter management

#### LCD Library Features (lcd.c/h)
- 4-bit mode operation
- Initialization sequence
- Command and data transmission
- String and character display
- Cursor positioning
- Clear screen function
- Custom character support
- Integer display function

#### Keypad Library Features (keypad.c/h)
- 4x4 matrix scanning
- Software debouncing (50ms)
- Key press detection
- Key release wait
- Row/column scanning algorithm
- Internal pull-up configuration

#### Hardware Configuration
- **Pin Assignments**:
  - PORTB: Keypad interface (RB0-RB7)
  - PORTC: Control outputs and UART (RC0-RC3, RC6-RC7)
  - PORTD: LCD interface (RD0-RD5)
- **Oscillator**: 20MHz crystal with load capacitors
- **Power**: 5V DC regulated supply
- **Relay Driver**: NPN transistor (2N2222/BC547) with flyback diode

#### Documentation
- **README.md**: Complete project overview
  - Features and specifications
  - Hardware/software requirements
  - Installation instructions
  - Compilation guide
  - Usage instructions
  - Default access codes
  - File structure
  - Troubleshooting guide

- **CIRCUIT_DESIGN.md**: Proteus schematic guide
  - Complete component list with part numbers
  - Step-by-step circuit creation
  - Detailed pin connection tables
  - Component values (resistors, capacitors)
  - Power supply connections
  - Virtual terminal setup
  - Simulation configuration

- **PROTEUS_COMPONENTS.txt**: Component reference
  - Exact Proteus component names
  - Alternative component names by version
  - Library file references
  - Component substitutions
  - Search tips

- **PIN_CONFIGURATION.md**: Detailed pin mapping
  - Complete PIC16F877A pinout
  - Port-by-port assignments
  - Input/output designations
  - Component connections
  - Special register configuration
  - Expansion possibilities

- **USER_GUIDE.md**: Operation manual
  - System overview
  - Getting started guide
  - How to enter codes
  - LCD message reference
  - LED indicator meanings
  - Buzzer alert patterns
  - Access modes (resident & visitor)
  - Security features explanation
  - UART logging format
  - Troubleshooting tips

- **TESTING_GUIDE.md**: Testing procedures
  - Pre-test setup instructions
  - 12 comprehensive test scenarios
  - Expected results for each test
  - Validation checklist
  - Test report template
  - Regression testing guidelines

#### Project Files
- **.gitignore**: Ignore rules for MikroC build files, Proteus backups, and system files
- **LICENSE**: MIT License with safety disclaimer
- **CHANGELOG.md**: This file - version history

### 🔧 Technical Specifications

- **Microcontroller**: PIC16F877A (40-pin DIP)
- **Clock Frequency**: 20MHz (external crystal)
- **Compiler**: MikroC Pro for PIC
- **Simulator**: Proteus Design Suite 8.x+
- **UART Baud Rate**: 9600, 8N1
- **LCD Interface**: 4-bit mode (6 pins)
- **Keypad Interface**: Matrix scanning (8 pins)
- **Relay Activation Time**: 5 seconds
- **Lockout Duration**: 30 seconds
- **Max Failed Attempts**: 3
- **Number of Residents**: 5 (configurable)
- **Code Length**: 4 digits

### 📊 Default Configuration

**Resident Codes**:
- 1234 → Apartment A102
- 5678 → Apartment B205
- 9012 → Apartment C301
- 3456 → Apartment D408
- 7890 → Apartment E512
- 0000 → Visitor Mode

**Pin Assignments**:
- LCD: RD0-RD5
- Keypad Rows: RB0-RB3
- Keypad Cols: RB4-RB7
- Relay: RC0
- Buzzer: RC1
- Green LED: RC2
- Red LED: RC3
- UART TX: RC6
- UART RX: RC7

### 🎯 Tested Features

✅ All resident codes validate correctly  
✅ Wrong codes trigger denial with buzzer/LED  
✅ Security lockout after 3 failures  
✅ 30-second countdown timer accurate  
✅ Visit counters increment per resident  
✅ Visitor mode logs requests without unlocking  
✅ UART logging all events correctly  
✅ LCD displays all messages properly  
✅ Keypad debouncing works reliably  
✅ Relay controls gate for 5 seconds  
✅ Clear function (*) works at any time  
✅ Short codes rejected without penalty  

### 📝 Known Limitations

- Visit counters reset on power cycle (no EEPROM persistence)
- No real-time clock (timestamps not included in logs)
- No remote access or network connectivity
- Maximum 5 residents (can be increased by modifying array)
- No code change mechanism (requires recompilation)
- No backup authentication method

### 🚀 Future Enhancement Ideas

- [ ] EEPROM storage for persistent visit counters
- [ ] Real-time clock (DS1307/DS3231) for timestamps
- [ ] Dynamic code management via keypad
- [ ] RFID/fingerprint authentication
- [ ] Bluetooth/WiFi connectivity
- [ ] SD card logging
- [ ] Web interface for monitoring
- [ ] Mobile app integration
- [ ] Multiple gate support
- [ ] Emergency override codes
- [ ] Scheduled access control
- [ ] Audit trail with timestamps

### 🔄 Migration Notes

This is the initial release. No migration needed.

### 🐛 Bug Fixes

None (initial release)

### 🔒 Security Updates

None (initial release)

### ⚠️ Breaking Changes

None (initial release)

### 📚 Documentation Updates

- Complete documentation suite added
- All features fully documented
- Testing procedures established
- User guide for operation
- Circuit design guide for hardware

---

## Version History Summary

| Version | Date | Description |
|---------|------|-------------|
| 1.0.0 | 2025-12-16 | Initial production release |

---

## Contributing

See [README.md](README.md#contributing) for contribution guidelines.

## License

This project is licensed under the MIT License - see [LICENSE](LICENSE) file.

---

**Note**: All dates in this changelog follow ISO 8601 format (YYYY-MM-DD).

**Maintained by**: Project Contributors  
**Repository**: https://github.com/Meedooh13/Apartment-Gate-Visit-Logger
