/*
 * File: lcd.h
 * Project: Apartment Gate & Visit Logger
 * Description: LCD 16x2 display library header (4-bit mode)
 * Microcontroller: PIC16F877A
 * Compiler: MikroC Pro for PIC
 * Date: 2025
 */

#ifndef LCD_H
#define LCD_H

// ===========================
// LCD COMMANDS
// ===========================
#define LCD_CLEAR           0x01    // Clear display
#define LCD_HOME            0x02    // Return home
#define LCD_ENTRY_MODE      0x06    // Entry mode: increment cursor, no shift
#define LCD_DISPLAY_OFF     0x08    // Display off
#define LCD_DISPLAY_ON      0x0C    // Display on, cursor off, blink off
#define LCD_CURSOR_ON       0x0E    // Display on, cursor on, blink off
#define LCD_CURSOR_BLINK    0x0F    // Display on, cursor on, blink on
#define LCD_SHIFT_LEFT      0x18    // Shift display left
#define LCD_SHIFT_RIGHT     0x1C    // Shift display right
#define LCD_FUNCTION_SET    0x28    // 4-bit mode, 2 lines, 5x8 font
#define LCD_SET_CGRAM       0x40    // Set CGRAM address
#define LCD_SET_DDRAM       0x80    // Set DDRAM address

// ===========================
// LCD ROW ADDRESSES
// ===========================
#define LCD_ROW1_ADDR       0x80    // First row start address
#define LCD_ROW2_ADDR       0xC0    // Second row start address

// ===========================
// FUNCTION PROTOTYPES
// ===========================

/**
 * Initialize LCD in 4-bit mode
 * Must be called before any other LCD function
 */
void LCD_Init(void);

/**
 * Send command to LCD
 * @param cmd: Command byte to send
 */
void LCD_Cmd(unsigned char cmd);

/**
 * Send data (character) to LCD
 * @param data: Character to display
 */
void LCD_Char(unsigned char data);

/**
 * Display string on LCD
 * @param str: Pointer to null-terminated string
 */
void LCD_String(const char *str);

/**
 * Clear LCD display
 */
void LCD_Clear(void);

/**
 * Set cursor position
 * @param row: Row number (1 or 2)
 * @param col: Column number (1 to 16)
 */
void LCD_Set_Cursor(unsigned char row, unsigned char col);

/**
 * Create custom character in CGRAM
 * @param location: CGRAM location (0-7)
 * @param pattern: Pointer to 8-byte pattern array
 */
void LCD_Create_Custom_Char(unsigned char location, unsigned char *pattern);

/**
 * Display custom character
 * @param location: CGRAM location (0-7)
 */
void LCD_Display_Custom_Char(unsigned char location);

/**
 * Display integer on LCD
 * @param num: Integer value to display
 */
void LCD_Int(int num);

/**
 * Shift display left
 */
void LCD_Shift_Left(void);

/**
 * Shift display right
 */
void LCD_Shift_Right(void);

#endif // LCD_H
