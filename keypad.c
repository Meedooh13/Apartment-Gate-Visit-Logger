/*
 * File: keypad.c
 * Project: Apartment Gate & Visit Logger
 * Description: 4x4 Matrix keypad library implementation
 * Microcontroller: PIC16F877A
 * Compiler: MikroC Pro for PIC
 * Date: 2025
 */

#include "config.h"
#include "keypad.h"

// ===========================
// KEYPAD LAYOUT MAPPING
// ===========================
static const char keypad_layout[KEY_ROWS][KEY_COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

// ===========================
// PUBLIC FUNCTIONS
// ===========================

/**
 * Initialize keypad pins
 */
void Keypad_Init(void) {
    // Configure rows as outputs (RB0-RB3)
    KEYPAD_ROW1_DIR = 0;
    KEYPAD_ROW2_DIR = 0;
    KEYPAD_ROW3_DIR = 0;
    KEYPAD_ROW4_DIR = 0;
    
    // Configure columns as inputs (RB4-RB7)
    KEYPAD_COL1_DIR = 1;
    KEYPAD_COL2_DIR = 1;
    KEYPAD_COL3_DIR = 1;
    KEYPAD_COL4_DIR = 1;
    
    // Enable internal pull-ups on PORTB
    OPTION_REG.RBPU = 0;  // Enable PORTB pull-ups
    
    // Set all rows to high initially
    KEYPAD_ROW1 = 1;
    KEYPAD_ROW2 = 1;
    KEYPAD_ROW3 = 1;
    KEYPAD_ROW4 = 1;
}

/**
 * Read keypad matrix
 */
char Keypad_Read(void) {
    unsigned char row, col;
    
    // Scan each row
    for (row = 0; row < KEY_ROWS; row++) {
        // Set all rows high
        KEYPAD_ROW1 = 1;
        KEYPAD_ROW2 = 1;
        KEYPAD_ROW3 = 1;
        KEYPAD_ROW4 = 1;
        
        // Set current row low
        switch (row) {
            case 0: KEYPAD_ROW1 = 0; break;
            case 1: KEYPAD_ROW2 = 0; break;
            case 2: KEYPAD_ROW3 = 0; break;
            case 3: KEYPAD_ROW4 = 0; break;
        }
        
        // Small delay for stabilization
        Delay_us(10);
        
        // Check each column
        if (KEYPAD_COL1 == 0) {
            col = 0;
            return keypad_layout[row][col];
        }
        if (KEYPAD_COL2 == 0) {
            col = 1;
            return keypad_layout[row][col];
        }
        if (KEYPAD_COL3 == 0) {
            col = 2;
            return keypad_layout[row][col];
        }
        if (KEYPAD_COL4 == 0) {
            col = 3;
            return keypad_layout[row][col];
        }
    }
    
    // No key pressed
    return NO_KEY;
}

/**
 * Check if any key is currently pressed
 */
unsigned char Keypad_Key_Pressed(void) {
    // Set all rows low
    KEYPAD_ROW1 = 0;
    KEYPAD_ROW2 = 0;
    KEYPAD_ROW3 = 0;
    KEYPAD_ROW4 = 0;
    
    Delay_us(10);
    
    // If any column is low, a key is pressed
    if (KEYPAD_COL1 == 0 || KEYPAD_COL2 == 0 || 
        KEYPAD_COL3 == 0 || KEYPAD_COL4 == 0) {
        return 1;
    }
    
    return 0;
}

/**
 * Scan keypad and return pressed key with debouncing
 */
char Keypad_Get_Key(void) {
    char key;
    
    // Check if any key is pressed
    if (!Keypad_Key_Pressed()) {
        return NO_KEY;
    }
    
    // Debounce delay
    Delay_ms(DEBOUNCE_DELAY_MS);
    
    // Check again after debounce
    if (!Keypad_Key_Pressed()) {
        return NO_KEY;
    }
    
    // Read the key
    key = Keypad_Read();
    
    // Wait for key release to avoid multiple reads
    while (Keypad_Key_Pressed()) {
        Delay_ms(10);
    }
    
    // Debounce key release
    Delay_ms(DEBOUNCE_DELAY_MS);
    
    return key;
}

/**
 * Wait until a key is pressed and return it
 */
char Keypad_Wait_For_Key(void) {
    char key;
    
    // Wait for key press
    while (1) {
        key = Keypad_Get_Key();
        if (key != NO_KEY) {
            return key;
        }
        Delay_ms(10);  // Small delay to reduce CPU usage
    }
}
