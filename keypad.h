/*
 * File: keypad.h
 * Project: Apartment Gate & Visit Logger
 * Description: 4x4 Matrix keypad library header
 * Microcontroller: PIC16F877A
 * Compiler: MikroC Pro for PIC
 * Date: 2025
 */

#ifndef KEYPAD_H
#define KEYPAD_H

// ===========================
// KEYPAD LAYOUT
// ===========================
/*
 * Standard 4x4 keypad layout:
 * 
 *     COL1  COL2  COL3  COL4
 *      |     |     |     |
 * ROW1-1-----2-----3-----A
 *      |     |     |     |
 * ROW2-4-----5-----6-----B
 *      |     |     |     |
 * ROW3-7-----8-----9-----C
 *      |     |     |     |
 * ROW4-*-----0-----#-----D
 * 
 * Keys: 0-9, A-D, * (CLEAR), # (ENTER)
 */

// ===========================
// KEYPAD CONSTANTS
// ===========================
#define NO_KEY          '\0'    // No key pressed
#define KEY_ROWS        4       // Number of rows
#define KEY_COLS        4       // Number of columns

// ===========================
// FUNCTION PROTOTYPES
// ===========================

/**
 * Initialize keypad pins
 * Rows as outputs, Columns as inputs with internal pull-ups
 */
void Keypad_Init(void);

/**
 * Scan keypad and return pressed key
 * Includes debouncing logic
 * @return: Character of pressed key, or '\0' if no key pressed
 */
char Keypad_Get_Key(void);

/**
 * Wait until a key is pressed and return it
 * Blocks until key is pressed
 * @return: Character of pressed key
 */
char Keypad_Wait_For_Key(void);

/**
 * Check if any key is currently pressed
 * @return: 1 if key pressed, 0 otherwise
 */
unsigned char Keypad_Key_Pressed(void);

/**
 * Read keypad matrix (internal function)
 * @return: Character of pressed key, or '\0' if none
 */
char Keypad_Read(void);

#endif // KEYPAD_H
