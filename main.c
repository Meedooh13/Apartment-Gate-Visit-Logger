/*
 * File: main.c
 * Project: Apartment Gate & Visit Logger
 * Description: Main program for apartment gate access control system
 * Microcontroller: PIC16F877A
 * Compiler: MikroC Pro for PIC
 * Date: 2025
 * 
 * Features:
 * - 5 resident codes with apartment numbers
 * - Visitor mode (code "0000")
 * - Security lockout after 3 failed attempts (30 seconds)
 * - Visit counter for each resident
 * - UART logging for all events
 * - Gate unlock relay control (5 seconds)
 * - Buzzer for wrong codes
 * - LED indicators (green for success, red for failure)
 */

#include "config.h"
#include "lcd.h"
#include "keypad.h"

// ===========================
// RESIDENT DATABASE STRUCTURE
// ===========================
typedef struct {
    char code[5];           // 4-digit code + null terminator
    char apartment[10];     // Apartment number
    unsigned int visit_count; // Number of visits
} Resident;

// Initialize resident database
Resident residents[MAX_RESIDENTS] = {
    {"1234", "A102", 0},
    {"5678", "B205", 0},
    {"9012", "C301", 0},
    {"3456", "D408", 0},
    {"7890", "E512", 0}
};

// ===========================
// GLOBAL VARIABLES
// ===========================
unsigned char failed_attempts = 0;
unsigned char system_locked = 0;
char entered_code[5] = "";
unsigned char code_index = 0;
unsigned int lock_timer = 0;

// ===========================
// FUNCTION PROTOTYPES
// ===========================
void System_Init(void);
void Display_Welcome(void);
void Handle_Key_Press(char key);
void Validate_Code(void);
void Grant_Access(int resident_index);
void Deny_Access(void);
void Unlock_Gate(void);
void Lock_System_Timer(void);
void Visitor_Mode(void);
void Send_UART_Log(const char *message);
void Clear_Entered_Code(void);
void Display_Code_Entry(void);
void Sound_Buzzer(unsigned int duration_ms);
void Check_Lock_Timer(void);

// ===========================
// MAIN PROGRAM
// ===========================
void main(void) {
    char key;
    
    // Initialize system
    System_Init();
    
    // Display welcome message
    Display_Welcome();
    Delay_ms(2000);
    
    // Main loop
    while (1) {
        // Check if system is locked
        Check_Lock_Timer();
        
        if (system_locked) {
            // System is locked, display countdown
            LCD_Clear();
            LCD_Set_Cursor(1, 1);
            LCD_String("SYSTEM LOCKED");
            LCD_Set_Cursor(2, 1);
            LCD_String("Wait: ");
            LCD_Int(lock_timer);
            LCD_String("s");
            Delay_ms(1000);
            lock_timer--;
            
            if (lock_timer == 0) {
                system_locked = 0;
                failed_attempts = 0;
                Send_UART_Log("SYSTEM: Lockout ended");
                Display_Welcome();
            }
        } else {
            // Normal operation - check for key press
            key = Keypad_Get_Key();
            
            if (key != NO_KEY) {
                Handle_Key_Press(key);
            }
        }
        
        Delay_ms(10);  // Small delay to reduce CPU usage
    }
}

// ===========================
// SYSTEM INITIALIZATION
// ===========================
void System_Init(void) {
    // Configure analog pins as digital
    ADCON1 = 0x06;  // All pins digital
    
    // Initialize LCD
    LCD_Init();
    
    // Initialize keypad
    Keypad_Init();
    
    // Configure output pins
    RELAY_DIR = 0;      // Output
    BUZZER_DIR = 0;     // Output
    GREEN_LED_DIR = 0;  // Output
    RED_LED_DIR = 0;    // Output
    
    // Initialize outputs to off
    RELAY_PIN = 0;
    BUZZER_PIN = 0;
    GREEN_LED_PIN = 0;
    RED_LED_PIN = 0;
    
    // Initialize UART
    UART1_Init(UART_BAUD_RATE);
    Delay_ms(100);
    
    // Send startup message
    Send_UART_Log("SYSTEM: Gate Logger Started");
    
    // Initialize variables
    failed_attempts = 0;
    system_locked = 0;
    code_index = 0;
    entered_code[0] = '\0';
}

// ===========================
// DISPLAY WELCOME MESSAGE
// ===========================
void Display_Welcome(void) {
    LCD_Clear();
    LCD_Set_Cursor(1, 1);
    LCD_String("  Gate Access");
    LCD_Set_Cursor(2, 1);
    LCD_String("Enter Code:");
    code_index = 0;
    entered_code[0] = '\0';
}

// ===========================
// HANDLE KEY PRESS
// ===========================
void Handle_Key_Press(char key) {
    if (key == KEY_ENTER) {
        // Submit code for validation
        if (code_index == MAX_CODE_LENGTH) {
            entered_code[code_index] = '\0';
            Validate_Code();
        } else {
            // Code too short
            LCD_Set_Cursor(2, 1);
            LCD_String("Code too short! ");
            Delay_ms(1500);
            Display_Welcome();
        }
    } else if (key == KEY_CLEAR) {
        // Clear entered code
        Clear_Entered_Code();
        Display_Welcome();
    } else if (key >= '0' && key <= '9') {
        // Numeric key pressed
        if (code_index < MAX_CODE_LENGTH) {
            entered_code[code_index] = key;
            code_index++;
            Display_Code_Entry();
        }
    }
}

// ===========================
// DISPLAY CODE ENTRY (with asterisks)
// ===========================
void Display_Code_Entry(void) {
    unsigned char i;
    LCD_Set_Cursor(2, 1);
    LCD_String("Code: ");
    
    for (i = 0; i < code_index; i++) {
        LCD_Char('*');
    }
    
    // Clear remaining characters
    for (i = code_index; i < MAX_CODE_LENGTH; i++) {
        LCD_Char(' ');
    }
}

// ===========================
// VALIDATE ENTERED CODE
// ===========================
void Validate_Code(void) {
    int i;
    
    // Check for visitor mode
    if (strcmp(entered_code, "0000") == 0) {
        Visitor_Mode();
        return;
    }
    
    // Check against resident database
    for (i = 0; i < MAX_RESIDENTS; i++) {
        if (strcmp(entered_code, residents[i].code) == 0) {
            Grant_Access(i);
            return;
        }
    }
    
    // Code not found
    Deny_Access();
}

// ===========================
// GRANT ACCESS
// ===========================
void Grant_Access(int resident_index) {
    char log_msg[50];
    
    // Increment visit counter
    residents[resident_index].visit_count++;
    
    // Display welcome message
    LCD_Clear();
    LCD_Set_Cursor(1, 1);
    LCD_String("Welcome ");
    LCD_String(residents[resident_index].apartment);
    LCD_Set_Cursor(2, 1);
    LCD_String("Visit #");
    LCD_Int(residents[resident_index].visit_count);
    
    // Turn on green LED
    GREEN_LED_PIN = 1;
    RED_LED_PIN = 0;
    
    // Log to UART
    sprintf(log_msg, "ACCESS: %s entry #%u", 
            residents[resident_index].apartment, 
            residents[resident_index].visit_count);
    Send_UART_Log(log_msg);
    
    // Unlock gate
    Unlock_Gate();
    
    // Turn off green LED
    GREEN_LED_PIN = 0;
    
    // Reset failed attempts
    failed_attempts = 0;
    
    // Display welcome screen again
    Delay_ms(1000);
    Display_Welcome();
}

// ===========================
// DENY ACCESS
// ===========================
void Deny_Access(void) {
    char log_msg[50];
    
    // Increment failed attempts
    failed_attempts++;
    
    // Display access denied
    LCD_Clear();
    LCD_Set_Cursor(1, 1);
    LCD_String("Access Denied!");
    LCD_Set_Cursor(2, 1);
    LCD_String("Wrong Code");
    
    // Turn on red LED and buzzer
    RED_LED_PIN = 1;
    GREEN_LED_PIN = 0;
    Sound_Buzzer(BUZZER_TIME_MS);
    RED_LED_PIN = 0;
    
    // Log to UART
    sprintf(log_msg, "DENIED: Wrong code attempt %u/3", failed_attempts);
    Send_UART_Log(log_msg);
    
    // Check if lockout threshold reached
    if (failed_attempts >= MAX_FAILED_ATTEMPTS) {
        Lock_System_Timer();
    } else {
        Delay_ms(1500);
        Display_Welcome();
    }
}

// ===========================
// UNLOCK GATE
// ===========================
void Unlock_Gate(void) {
    unsigned char i;
    
    // Activate relay
    RELAY_PIN = 1;
    
    // Show countdown on LCD
    for (i = UNLOCK_TIME_SEC; i > 0; i--) {
        LCD_Set_Cursor(2, 1);
        LCD_String("Gate open: ");
        LCD_Int(i);
        LCD_String("s ");
        Delay_ms(1000);
    }
    
    // Deactivate relay
    RELAY_PIN = 0;
}

// ===========================
// LOCK SYSTEM (SECURITY LOCKOUT)
// ===========================
void Lock_System_Timer(void) {
    system_locked = 1;
    lock_timer = LOCK_DURATION_SEC;
    
    LCD_Clear();
    LCD_Set_Cursor(1, 1);
    LCD_String("SYSTEM LOCKED!");
    LCD_Set_Cursor(2, 1);
    LCD_String("Too many tries!");
    
    // Sound alarm
    Sound_Buzzer(500);
    Delay_ms(200);
    Sound_Buzzer(500);
    Delay_ms(200);
    Sound_Buzzer(500);
    
    Send_UART_Log("ALERT: Too many failures! System locked for 30s");
    
    Delay_ms(2000);
}

// ===========================
// VISITOR MODE
// ===========================
void Visitor_Mode(void) {
    char apt_num[10] = "";
    unsigned char apt_index = 0;
    char key;
    char log_msg[50];
    
    LCD_Clear();
    LCD_Set_Cursor(1, 1);
    LCD_String("Visitor Mode");
    LCD_Set_Cursor(2, 1);
    LCD_String("Apt: ");
    
    // Get apartment number from visitor
    while (1) {
        key = Keypad_Get_Key();
        
        if (key != NO_KEY) {
            if (key == KEY_ENTER) {
                if (apt_index > 0) {
                    apt_num[apt_index] = '\0';
                    break;
                }
            } else if (key == KEY_CLEAR) {
                apt_index = 0;
                apt_num[0] = '\0';
                LCD_Set_Cursor(2, 1);
                LCD_String("Apt:         ");
                LCD_Set_Cursor(2, 6);
            } else if ((key >= '0' && key <= '9') || 
                       (key >= 'A' && key <= 'D')) {
                if (apt_index < 9) {
                    apt_num[apt_index] = key;
                    apt_index++;
                    LCD_Char(key);
                }
            }
        }
        
        Delay_ms(10);
    }
    
    // Display visitor message
    LCD_Clear();
    LCD_Set_Cursor(1, 1);
    LCD_String("Visitor for ");
    LCD_String(apt_num);
    LCD_Set_Cursor(2, 1);
    LCD_String("Host notified");
    
    // Log visitor request
    sprintf(log_msg, "VISITOR: requesting access to %s", apt_num);
    Send_UART_Log(log_msg);
    
    // Green LED to indicate request sent
    GREEN_LED_PIN = 1;
    Delay_ms(3000);
    GREEN_LED_PIN = 0;
    
    // Reset failed attempts for visitor
    failed_attempts = 0;
    
    Display_Welcome();
}

// ===========================
// SEND UART LOG MESSAGE
// ===========================
void Send_UART_Log(const char *message) {
    UART1_Write_Text((char*)message);
    UART1_Write(13);  // Carriage return
    UART1_Write(10);  // Line feed
}

// ===========================
// CLEAR ENTERED CODE
// ===========================
void Clear_Entered_Code(void) {
    code_index = 0;
    entered_code[0] = '\0';
}

// ===========================
// SOUND BUZZER
// ===========================
void Sound_Buzzer(unsigned int duration_ms) {
    BUZZER_PIN = 1;
    Delay_ms(duration_ms);
    BUZZER_PIN = 0;
}

// ===========================
// CHECK LOCK TIMER (stub for non-blocking countdown)
// ===========================
void Check_Lock_Timer(void) {
    // Timer countdown is handled in main loop
    // This function can be expanded for interrupt-based timing
}
