# Testing Guide - Apartment Gate & Visit Logger

## Table of Contents
1. [Testing Overview](#testing-overview)
2. [Pre-Test Setup](#pre-test-setup)
3. [Test Scenarios](#test-scenarios)
4. [Expected Results](#expected-results)
5. [Validation Checklist](#validation-checklist)
6. [Common Issues](#common-issues)

---

## Testing Overview

This guide provides comprehensive test procedures for the Apartment Gate & Visit Logger system. All tests should be performed in both Proteus simulation and on real hardware (if applicable).

### Test Environment
- **Simulator**: Proteus Design Suite 8.x or later
- **Microcontroller**: PIC16F877A running at 20MHz
- **Compiler**: MikroC Pro for PIC

### Testing Goals
- ✅ Verify correct code acceptance and gate unlock
- ✅ Validate wrong code rejection and security lockout
- ✅ Test visitor mode functionality
- ✅ Confirm visit counter increments
- ✅ Validate UART logging
- ✅ Verify LED and buzzer operation
- ✅ Test system recovery after lockout

---

## Pre-Test Setup

### 1. Proteus Simulation Setup

**Step 1**: Load Circuit
1. Open `Apartment_Gate_Logger.pdsprj` in Proteus
2. Verify all components present and connected
3. Check power and ground connections

**Step 2**: Load Firmware
1. Double-click PIC16F877A
2. Click folder icon next to "Program File"
3. Browse to compiled `main.hex` file
4. Click OK

**Step 3**: Configure Virtual Terminal
1. Double-click COMPIM (Virtual Terminal)
2. Set Baud Rate: 9600
3. Click OK

**Step 4**: Start Simulation
1. Press F12 or click Run button
2. Wait for LCD to initialize (2-3 seconds)
3. Verify welcome screen appears

### 2. Hardware Setup (If Using Real Device)

**Step 1**: Power Supply
1. Connect regulated 5V power supply
2. Verify voltage with multimeter: 4.75V - 5.25V
3. Check current draw: ~150mA typical

**Step 2**: Load Firmware
1. Connect PICkit programmer
2. Load `main.hex` using MikroC or MPLAB
3. Verify successful programming

**Step 3**: Serial Terminal
1. Connect USB-to-UART adapter
2. Open terminal (PuTTY, Arduino Monitor, etc.)
3. Configure: 9600 baud, 8N1
4. Verify connection

**Step 4**: Power On
1. Apply power to system
2. Wait for initialization
3. Check LCD display

### 3. Default Test Credentials

| Apartment | Access Code | Expected Behavior |
|-----------|-------------|-------------------|
| A102 | 1234 | Valid - Grant Access |
| B205 | 5678 | Valid - Grant Access |
| C301 | 9012 | Valid - Grant Access |
| D408 | 3456 | Valid - Grant Access |
| E512 | 7890 | Valid - Grant Access |
| Visitor | 0000 | Visitor Mode |
| Invalid | 1111 | Deny Access |
| Invalid | 9999 | Deny Access |

---

## Test Scenarios

### Test Scenario 1: Correct Code Entry (Happy Path)

**Objective**: Verify system grants access for valid resident code

**Test Steps**:
1. System displays "Enter Code:"
2. Press keys: **1**, **2**, **3**, **4**
3. Observe LCD shows "Code: ****"
4. Press **#** (ENTER)

**Expected Results**:
- ✅ LCD displays "Welcome A102"
- ✅ LCD displays "Visit #1" (or current count)
- ✅ Green LED turns ON
- ✅ Relay activates (audible click in Proteus)
- ✅ LCD shows countdown: "Gate open: 5s" → "Gate open: 4s" → ... → "Gate open: 1s"
- ✅ After 5 seconds, relay deactivates
- ✅ Green LED turns OFF
- ✅ LCD returns to "Enter Code:"
- ✅ UART logs: `ACCESS: A102 entry #1`

**Pass Criteria**: All expected results observed

**Notes**:
- Visit counter should increment each time
- System should accept next code immediately
- No delay between unlock completion and next code entry

---

### Test Scenario 2: Wrong Code Entry

**Objective**: Verify system denies access for invalid code

**Test Steps**:
1. System displays "Enter Code:"
2. Press keys: **1**, **1**, **1**, **1**
3. Press **#** (ENTER)

**Expected Results**:
- ✅ LCD displays "Access Denied!"
- ✅ LCD displays "Wrong Code"
- ✅ Red LED turns ON
- ✅ Buzzer sounds for 1 second
- ✅ Red LED turns OFF after buzzer
- ✅ Relay does NOT activate
- ✅ After 1.5 seconds, LCD returns to "Enter Code:"
- ✅ UART logs: `DENIED: Wrong code attempt 1/3`

**Pass Criteria**: All expected results observed

**Notes**:
- Failed attempt counter increments
- System ready for next attempt
- No gate unlock

---

### Test Scenario 3: Security Lockout (3 Failed Attempts)

**Objective**: Verify security lockout after 3 consecutive wrong codes

**Test Steps**:
1. **First Wrong Code**: Type **9**, **9**, **9**, **9**, press **#**
2. Wait for "Access Denied" message to clear
3. **Second Wrong Code**: Type **8**, **8**, **8**, **8**, press **#**
4. Wait for "Access Denied" message to clear
5. **Third Wrong Code**: Type **7**, **7**, **7**, **7**, press **#**

**Expected Results After Third Failure**:
- ✅ LCD displays "SYSTEM LOCKED!"
- ✅ LCD displays "Too many tries!"
- ✅ Buzzer sounds 3 times (beep-pause-beep-pause-beep)
- ✅ After 2 seconds, LCD shows "SYSTEM LOCKED"
- ✅ LCD shows countdown: "Wait: 30s" → "Wait: 29s" → ... → "Wait: 1s"
- ✅ UART logs: `DENIED: Wrong code attempt 1/3`
- ✅ UART logs: `DENIED: Wrong code attempt 2/3`
- ✅ UART logs: `DENIED: Wrong code attempt 3/3`
- ✅ UART logs: `ALERT: Too many failures! System locked for 30s`

**During Lockout**:
- ✅ Keypad input ignored (test by pressing keys)
- ✅ Even correct codes do not work
- ✅ Countdown continues: 30 → 29 → ... → 1 → 0

**After Lockout Ends**:
- ✅ LCD displays "Enter Code:"
- ✅ UART logs: `SYSTEM: Lockout ended`
- ✅ System accepts codes again
- ✅ Failed attempt counter reset to 0

**Pass Criteria**: 
- Lockout triggers after exactly 3 failures
- 30-second countdown completes
- System resumes normal operation

**Notes**:
- Time the lockout to verify it's approximately 30 seconds
- In Proteus, adjust animation speed if needed
- Test that correct code works after lockout

---

### Test Scenario 4: Visitor Mode

**Objective**: Verify visitor can request access without code

**Test Steps**:
1. System displays "Enter Code:"
2. Type **0**, **0**, **0**, **0**
3. Press **#** (ENTER)
4. LCD should show "Visitor Mode" and "Apt:"
5. Type apartment number: **B**, **2**, **0**, **5**
   - Use keypad: B=6 + shift, or use A,B,C,D keys
6. Press **#** (ENTER)

**Expected Results**:
- ✅ LCD displays "Visitor Mode"
- ✅ LCD displays "Apt:" with cursor
- ✅ As you type, apartment number appears: "Apt: B205"
- ✅ After pressing #, LCD displays "Visitor for B205"
- ✅ LCD displays "Host notified"
- ✅ Green LED turns ON for 3 seconds
- ✅ UART logs: `VISITOR: requesting access to B205`
- ✅ After 3 seconds, green LED turns OFF
- ✅ LCD returns to "Enter Code:"
- ✅ Relay does NOT activate (gate stays locked)

**Pass Criteria**: 
- Visitor mode activates with code 0000
- Apartment number input works
- Log message sent
- Gate does not unlock

**Notes**:
- Visitor mode does not unlock gate
- Failed attempt counter should reset (not counted as failure)
- Test with different apartment numbers

**Alternative Test**: Use only numbers for apartment
1. Type **0**, **0**, **0**, **0**, press **#**
2. Type **1**, **0**, **2**, press **#**
3. Verify: `VISITOR: requesting access to 102`

---

### Test Scenario 5: Multiple Residents

**Objective**: Verify visit counter is independent per resident

**Test Steps**:
1. **Resident A102**: Type **1234**, press **#**
   - Note visit count (e.g., Visit #1)
2. Wait for gate cycle to complete
3. **Resident B205**: Type **5678**, press **#**
   - Note visit count (e.g., Visit #1)
4. Wait for gate cycle to complete
5. **Resident A102 again**: Type **1234**, press **#**
   - Note visit count (should be Visit #2)
6. **Resident C301**: Type **9012**, press **#**
   - Note visit count (e.g., Visit #1)
7. **Resident A102 again**: Type **1234**, press **#**
   - Note visit count (should be Visit #3)

**Expected Results**:
- ✅ Each resident has independent visit counter
- ✅ A102: Visit #1, then #2, then #3
- ✅ B205: Visit #1
- ✅ C301: Visit #1
- ✅ UART logs show correct entry numbers
- ✅ All codes work without interference

**Pass Criteria**:
- Visit counters increment correctly per resident
- No cross-contamination between residents

**Notes**:
- Visit counters reset on power cycle (no EEPROM in basic version)
- Simulate multiple residents accessing gate

---

### Test Scenario 6: UART Communication

**Objective**: Verify all events are logged correctly via UART

**Test Steps**:
1. **Power On**: Check for startup message
2. **Correct Code**: Type **1234**, press **#**
3. **Wrong Code**: Type **1111**, press **#**
4. **Visitor**: Type **0000**, press **#**, then **A102**, press **#**
5. **Lockout**: Enter 3 wrong codes

**Expected UART Output**:
```
SYSTEM: Gate Logger Started
ACCESS: A102 entry #1
DENIED: Wrong code attempt 1/3
VISITOR: requesting access to A102
DENIED: Wrong code attempt 1/3
DENIED: Wrong code attempt 2/3
DENIED: Wrong code attempt 3/3
ALERT: Too many failures! System locked for 30s
SYSTEM: Lockout ended
```

**Pass Criteria**:
- ✅ All events logged
- ✅ Messages formatted correctly
- ✅ Visit numbers accurate
- ✅ Timestamps implied by order

**Notes**:
- Each line ends with CR+LF (\\r\\n)
- Messages appear in real-time
- In Proteus, check COMPIM window

---

### Test Scenario 7: Visit Counter Increment

**Objective**: Verify visit counter increments with each access

**Test Steps**:
1. **First Access**: Type **1234**, press **#**
   - Note: "Visit #1"
2. Wait for cycle to complete
3. **Second Access**: Type **1234**, press **#**
   - Note: "Visit #2"
4. **Third Access**: Type **1234**, press **#**
   - Note: "Visit #3"

**Expected Results**:
- ✅ Visit #1 on first access
- ✅ Visit #2 on second access
- ✅ Visit #3 on third access
- ✅ Counter persists during runtime
- ✅ UART logs show incrementing numbers

**Pass Criteria**:
- Counter increments by exactly 1 each time
- No skipped numbers
- No duplicate numbers

**Notes**:
- Test up to Visit #10 or higher
- Counter resets on power cycle (unless EEPROM added)
- Check for integer overflow at high counts (unlikely in testing)

---

### Test Scenario 8: Clear Function

**Objective**: Verify * (CLEAR) key works correctly

**Test Steps**:
1. Type **1**, **2**
2. LCD shows "Code: **"
3. Press **\*** (CLEAR)
4. LCD should clear and show "Enter Code:"
5. Type **5**, **6**, **7**, **8**
6. Press **#**

**Expected Results**:
- ✅ Pressing * clears entered code
- ✅ LCD returns to "Enter Code:"
- ✅ New code entry works correctly
- ✅ Code 5678 accepted (Apartment B205)

**Pass Criteria**:
- Clear function works at any point during entry
- System ready for new code immediately

**Notes**:
- Test clearing after 1, 2, 3, and 4 digits
- Verify no residual data from previous entry

---

### Test Scenario 9: Short Code Rejection

**Objective**: Verify system rejects codes with less than 4 digits

**Test Steps**:
1. Type **1**, **2**, **3** (only 3 digits)
2. Press **#** (ENTER)

**Expected Results**:
- ✅ LCD displays "Code too short!"
- ✅ Message shown for 1.5 seconds
- ✅ LCD returns to "Enter Code:"
- ✅ No buzzer or LED activation
- ✅ No UART log entry
- ✅ Failed attempt counter does NOT increment

**Pass Criteria**:
- Short codes rejected without penalty
- System ready for new code

**Notes**:
- Test with 1, 2, and 3 digits
- Verify no security implications

---

### Test Scenario 10: LED Indicators

**Objective**: Verify LED operation for all scenarios

**Test Cases**:

**A. Green LED - Correct Code**
1. Type **1234**, press **#**
2. ✅ Green LED ON during "Welcome" message
3. ✅ Green LED ON during gate unlock (5 seconds)
4. ✅ Green LED OFF after gate closes

**B. Red LED - Wrong Code**
1. Type **1111**, press **#**
2. ✅ Red LED ON during "Access Denied" (1 second)
3. ✅ Red LED OFF after buzzer stops

**C. Green LED - Visitor Mode**
1. Type **0000**, press **#**, then **A102**, press **#**
2. ✅ Green LED ON for 3 seconds during "Host notified"
3. ✅ Green LED OFF after message

**D. Both LEDs OFF**
1. During "Enter Code:" screen
2. ✅ Both LEDs OFF (idle state)

**Pass Criteria**:
- LEDs light at correct times
- Correct colors for situations
- No flickering or stuck LEDs

---

### Test Scenario 11: Buzzer Operation

**Objective**: Verify buzzer sounds for error conditions

**Test Cases**:

**A. Single Beep - Wrong Code**
1. Type **1111**, press **#**
2. ✅ Buzzer sounds for 1 second
3. ✅ Buzzer stops after 1 second

**B. Triple Beep - Lockout**
1. Enter 3 wrong codes
2. ✅ Buzzer sounds 3 times
3. ✅ Pattern: beep (500ms) - pause (200ms) - beep - pause - beep

**C. No Sound - Correct Code**
1. Type **1234**, press **#**
2. ✅ No buzzer sound

**D. No Sound - Visitor Mode**
1. Type **0000**, press **#**
2. ✅ No buzzer sound

**Pass Criteria**:
- Buzzer sounds only for errors
- Correct duration and pattern

---

### Test Scenario 12: Relay Operation

**Objective**: Verify relay controls gate correctly

**Test Steps**:
1. Type correct code **1234**, press **#**
2. Observe relay in Proteus or listen for click on hardware

**Expected Results**:
- ✅ Relay activates (COM to NO closes)
- ✅ Relay stays ON for 5 seconds
- ✅ LCD countdown matches relay state
- ✅ Relay deactivates after 5 seconds
- ✅ Relay does NOT activate for wrong codes
- ✅ Relay does NOT activate in visitor mode

**Pass Criteria**:
- Relay timing accurate (5 seconds ± 0.5s)
- Relay control signals correct

**Notes**:
- In Proteus, relay shows state visually
- On hardware, listen for relay click
- Verify flyback diode prevents voltage spikes

---

## Expected Results Summary

### Correct Code (1234 → A102)
| Component | Expected Behavior |
|-----------|-------------------|
| LCD Line 1 | "Welcome A102" |
| LCD Line 2 | "Visit #X" then "Gate open: Xs" |
| Green LED | ON for 5+ seconds |
| Red LED | OFF |
| Buzzer | Silent |
| Relay | ON for 5 seconds |
| UART | "ACCESS: A102 entry #X" |

### Wrong Code (1111)
| Component | Expected Behavior |
|-----------|-------------------|
| LCD Line 1 | "Access Denied!" |
| LCD Line 2 | "Wrong Code" |
| Green LED | OFF |
| Red LED | ON for 1 second |
| Buzzer | Beep for 1 second |
| Relay | OFF |
| UART | "DENIED: Wrong code attempt X/3" |

### Visitor Mode (0000 → A102)
| Component | Expected Behavior |
|-----------|-------------------|
| LCD Line 1 | "Visitor for A102" |
| LCD Line 2 | "Host notified" |
| Green LED | ON for 3 seconds |
| Red LED | OFF |
| Buzzer | Silent |
| Relay | OFF |
| UART | "VISITOR: requesting access to A102" |

### System Locked
| Component | Expected Behavior |
|-----------|-------------------|
| LCD Line 1 | "SYSTEM LOCKED" |
| LCD Line 2 | "Wait: Xs" (countdown) |
| Green LED | OFF |
| Red LED | OFF |
| Buzzer | Triple beep initially |
| Relay | OFF |
| UART | "ALERT: Too many failures! System locked for 30s" |
| Keypad | Ignored (no response) |

---

## Validation Checklist

### Functional Tests
- [ ] All 5 resident codes work correctly
- [ ] Wrong codes are rejected
- [ ] Visit counters increment independently
- [ ] Visitor mode (0000) works
- [ ] System locks after 3 failed attempts
- [ ] Lockout timer counts down (30 seconds)
- [ ] System resumes after lockout
- [ ] Clear button (*) works
- [ ] Short codes rejected without penalty

### Hardware Tests
- [ ] LCD displays all messages clearly
- [ ] Keypad responds to all keys
- [ ] Green LED lights for success
- [ ] Red LED lights for failure
- [ ] Buzzer sounds for errors
- [ ] Relay activates for 5 seconds
- [ ] UART logs all events

### Security Tests
- [ ] Cannot bypass lockout with correct code
- [ ] Failed attempt counter accurate
- [ ] Visitor mode doesn't unlock gate
- [ ] System recovers properly after lockout

### Performance Tests
- [ ] Response time < 1 second for validation
- [ ] No lag in keypad input
- [ ] LCD updates smoothly
- [ ] Countdown timing accurate

---

## Common Issues and Solutions

### Issue: Visit counter always shows 1
**Cause**: Counter resets on power cycle  
**Solution**: Normal behavior (no EEPROM). To fix, add EEPROM storage in code

### Issue: System locks immediately
**Cause**: Failed attempt counter not resetting  
**Solution**: Check reset logic in `Grant_Access()` and `Visitor_Mode()`

### Issue: Relay doesn't deactivate
**Cause**: Unlock timer not working  
**Solution**: Check `Unlock_Gate()` function and delay loop

### Issue: UART shows garbage
**Cause**: Baud rate mismatch  
**Solution**: Verify both code (9600) and terminal (9600) match

### Issue: LCD contrast too high/low
**Cause**: VEE pin not adjusted  
**Solution**: Connect 10KΩ pot to VEE for contrast adjustment

### Issue: Keypad double-presses
**Cause**: Insufficient debouncing  
**Solution**: Increase `DEBOUNCE_DELAY_MS` in config.h

---

## Test Report Template

```
Test Date: ______________
Tester: ______________
Version: 1.0.0
Environment: [ ] Proteus  [ ] Hardware

Test Scenario Results:
[ ] Test 1: Correct Code Entry - PASS / FAIL
[ ] Test 2: Wrong Code Entry - PASS / FAIL
[ ] Test 3: Security Lockout - PASS / FAIL
[ ] Test 4: Visitor Mode - PASS / FAIL
[ ] Test 5: Multiple Residents - PASS / FAIL
[ ] Test 6: UART Communication - PASS / FAIL
[ ] Test 7: Visit Counter - PASS / FAIL
[ ] Test 8: Clear Function - PASS / FAIL
[ ] Test 9: Short Code Rejection - PASS / FAIL
[ ] Test 10: LED Indicators - PASS / FAIL
[ ] Test 11: Buzzer Operation - PASS / FAIL
[ ] Test 12: Relay Operation - PASS / FAIL

Overall Status: PASS / FAIL

Notes:
_______________________________________
_______________________________________
```

---

## Regression Testing

After any code changes, rerun all test scenarios to ensure no regressions.

**Priority 1 (Critical)**:
- Test 1: Correct Code Entry
- Test 2: Wrong Code Entry
- Test 3: Security Lockout

**Priority 2 (High)**:
- Test 4: Visitor Mode
- Test 5: Multiple Residents
- Test 6: UART Communication

**Priority 3 (Medium)**:
- Test 7-12: All other scenarios

---

**End of Testing Guide**
