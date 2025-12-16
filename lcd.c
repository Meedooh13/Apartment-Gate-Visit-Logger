/*
 * File: lcd.c
 * Project: Apartment Gate & Visit Logger
 * Description: LCD 16x2 display library implementation (4-bit mode)
 * Microcontroller: PIC16F877A
 * Compiler: MikroC Pro for PIC
 * Date: 2025
 */

#include "config.h"
#include "lcd.h"

// ===========================
// PRIVATE FUNCTIONS
// ===========================

/**
 * Generate enable pulse for LCD
 */
static void LCD_Enable_Pulse(void) {
    LCD_EN = 1;
    Delay_us(1);
    LCD_EN = 0;
    Delay_us(100);
}

/**
 * Send 4 bits to LCD
 * @param nibble: 4-bit data to send
 */
static void LCD_Send_Nibble(unsigned char nibble) {
    LCD_D4 = (nibble >> 0) & 0x01;
    LCD_D5 = (nibble >> 1) & 0x01;
    LCD_D6 = (nibble >> 2) & 0x01;
    LCD_D7 = (nibble >> 3) & 0x01;
    LCD_Enable_Pulse();
}

// ===========================
// PUBLIC FUNCTIONS
// ===========================

/**
 * Initialize LCD in 4-bit mode
 */
void LCD_Init(void) {
    // Configure LCD pins as outputs
    LCD_RS_DIR = 0;
    LCD_EN_DIR = 0;
    LCD_D4_DIR = 0;
    LCD_D5_DIR = 0;
    LCD_D6_DIR = 0;
    LCD_D7_DIR = 0;
    
    // Initialize pins to low
    LCD_RS = 0;
    LCD_EN = 0;
    LCD_D4 = 0;
    LCD_D5 = 0;
    LCD_D6 = 0;
    LCD_D7 = 0;
    
    // Wait for LCD power-up (>15ms after VCC reaches 4.5V)
    Delay_ms(20);
    
    // Initialize LCD in 4-bit mode (special sequence)
    // Send 0x03 three times
    LCD_RS = 0;  // Command mode
    LCD_Send_Nibble(0x03);
    Delay_ms(5);
    
    LCD_Send_Nibble(0x03);
    Delay_us(150);
    
    LCD_Send_Nibble(0x03);
    Delay_us(150);
    
    // Switch to 4-bit mode
    LCD_Send_Nibble(0x02);
    Delay_us(150);
    
    // Configure LCD: 4-bit mode, 2 lines, 5x8 font
    LCD_Cmd(LCD_FUNCTION_SET);
    
    // Display off
    LCD_Cmd(LCD_DISPLAY_OFF);
    
    // Clear display
    LCD_Cmd(LCD_CLEAR);
    Delay_ms(2);
    
    // Entry mode: increment cursor, no display shift
    LCD_Cmd(LCD_ENTRY_MODE);
    
    // Display on, cursor off, blink off
    LCD_Cmd(LCD_DISPLAY_ON);
}

/**
 * Send command to LCD
 */
void LCD_Cmd(unsigned char cmd) {
    LCD_RS = 0;  // Command mode
    
    // Send upper nibble
    LCD_Send_Nibble(cmd >> 4);
    
    // Send lower nibble
    LCD_Send_Nibble(cmd & 0x0F);
    
    // Wait for command execution
    if (cmd == LCD_CLEAR || cmd == LCD_HOME) {
        Delay_ms(2);  // Clear and Home commands need longer delay
    } else {
        Delay_us(40);
    }
}

/**
 * Send data (character) to LCD
 */
void LCD_Char(unsigned char data) {
    LCD_RS = 1;  // Data mode
    
    // Send upper nibble
    LCD_Send_Nibble(data >> 4);
    
    // Send lower nibble
    LCD_Send_Nibble(data & 0x0F);
    
    // Wait for data execution
    Delay_us(40);
}

/**
 * Display string on LCD
 */
void LCD_String(const char *str) {
    while (*str) {
        LCD_Char(*str++);
    }
}

/**
 * Clear LCD display
 */
void LCD_Clear(void) {
    LCD_Cmd(LCD_CLEAR);
}

/**
 * Set cursor position
 */
void LCD_Set_Cursor(unsigned char row, unsigned char col) {
    unsigned char address;
    
    if (row == 1) {
        address = LCD_ROW1_ADDR + (col - 1);
    } else if (row == 2) {
        address = LCD_ROW2_ADDR + (col - 1);
    } else {
        return;  // Invalid row
    }
    
    LCD_Cmd(address);
}

/**
 * Create custom character in CGRAM
 */
void LCD_Create_Custom_Char(unsigned char location, unsigned char *pattern) {
    unsigned char i;
    
    if (location > 7) return;  // Only 8 custom character locations (0-7)
    
    // Set CGRAM address
    LCD_Cmd(LCD_SET_CGRAM | (location << 3));
    
    // Write pattern (8 bytes per character)
    for (i = 0; i < 8; i++) {
        LCD_Char(pattern[i]);
    }
    
    // Return to DDRAM
    LCD_Cmd(LCD_SET_DDRAM);
}

/**
 * Display custom character
 */
void LCD_Display_Custom_Char(unsigned char location) {
    if (location > 7) return;
    LCD_Char(location);
}

/**
 * Display integer on LCD
 */
void LCD_Int(int num) {
    char buffer[7];  // Max int is 6 digits + null terminator
    IntToStr(num, buffer);
    LCD_String(Ltrim(buffer));  // Remove leading spaces
}

/**
 * Shift display left
 */
void LCD_Shift_Left(void) {
    LCD_Cmd(LCD_SHIFT_LEFT);
}

/**
 * Shift display right
 */
void LCD_Shift_Right(void) {
    LCD_Cmd(LCD_SHIFT_RIGHT);
}
