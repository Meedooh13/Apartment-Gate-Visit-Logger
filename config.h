/*
 * File: config.h
 * Project: Apartment Gate & Visit Logger
 * Description: Configuration settings and pin definitions
 * Microcontroller: PIC16F877A
 * Compiler: MikroC Pro for PIC
 * Date: 2025
 */

#ifndef CONFIG_H
#define CONFIG_H

// ===========================
// OSCILLATOR CONFIGURATION
// ===========================
#define _XTAL_FREQ 20000000L  // 20MHz Crystal Oscillator

// ===========================
// LCD PIN DEFINITIONS (4-bit mode)
// ===========================
#define LCD_RS    PORTD.RD0
#define LCD_EN    PORTD.RD1
#define LCD_D4    PORTD.RD2
#define LCD_D5    PORTD.RD3
#define LCD_D6    PORTD.RD4
#define LCD_D7    PORTD.RD5

#define LCD_RS_DIR    TRISD.RD0
#define LCD_EN_DIR    TRISD.RD1
#define LCD_D4_DIR    TRISD.RD2
#define LCD_D5_DIR    TRISD.RD3
#define LCD_D6_DIR    TRISD.RD4
#define LCD_D7_DIR    TRISD.RD5

// ===========================
// KEYPAD PIN DEFINITIONS (4x4 Matrix)
// ===========================
// Rows (Output)
#define KEYPAD_ROW1   PORTB.RB0
#define KEYPAD_ROW2   PORTB.RB1
#define KEYPAD_ROW3   PORTB.RB2
#define KEYPAD_ROW4   PORTB.RB3

#define KEYPAD_ROW1_DIR   TRISB.RB0
#define KEYPAD_ROW2_DIR   TRISB.RB1
#define KEYPAD_ROW3_DIR   TRISB.RB2
#define KEYPAD_ROW4_DIR   TRISB.RB3

// Columns (Input with pull-ups)
#define KEYPAD_COL1   PORTB.RB4
#define KEYPAD_COL2   PORTB.RB5
#define KEYPAD_COL3   PORTB.RB6
#define KEYPAD_COL4   PORTB.RB7

#define KEYPAD_COL1_DIR   TRISB.RB4
#define KEYPAD_COL2_DIR   TRISB.RB5
#define KEYPAD_COL3_DIR   TRISB.RB6
#define KEYPAD_COL4_DIR   TRISB.RB7

// ===========================
// OUTPUT PIN DEFINITIONS
// ===========================
#define RELAY_PIN       PORTC.RC0
#define RELAY_DIR       TRISC.RC0

#define BUZZER_PIN      PORTC.RC1
#define BUZZER_DIR      TRISC.RC1

#define GREEN_LED_PIN   PORTC.RC2
#define GREEN_LED_DIR   TRISC.RC2

#define RED_LED_PIN     PORTC.RC3
#define RED_LED_DIR     TRISC.RC3

// ===========================
// UART CONFIGURATION
// ===========================
#define UART_BAUD_RATE  9600

// ===========================
// SYSTEM CONSTANTS
// ===========================
#define MAX_CODE_LENGTH     4       // 4-digit access code
#define MAX_RESIDENTS       5       // Number of residents in database
#define MAX_FAILED_ATTEMPTS 3       // Maximum failed attempts before lockout
#define UNLOCK_TIME_SEC     5       // Gate unlock duration (seconds)
#define LOCK_DURATION_SEC   30      // Security lockout duration (seconds)
#define BUZZER_TIME_MS      1000    // Buzzer duration for wrong code (milliseconds)
#define DEBOUNCE_DELAY_MS   50      // Keypad debounce delay (milliseconds)

// ===========================
// KEYPAD KEYS
// ===========================
#define KEY_ENTER   '#'     // Submit code
#define KEY_CLEAR   '*'     // Clear entered code
#define KEY_VISITOR '0'     // Visitor mode trigger (when code is "0000")

// ===========================
// UART LOG MESSAGE PREFIXES
// ===========================
#define LOG_ACCESS_GRANTED  "ACCESS: "
#define LOG_ACCESS_DENIED   "DENIED: "
#define LOG_VISITOR         "VISITOR: "
#define LOG_ALERT           "ALERT: "
#define LOG_SYSTEM          "SYSTEM: "

#endif // CONFIG_H
