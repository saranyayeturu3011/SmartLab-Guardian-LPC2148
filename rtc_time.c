//rtc_time.c
#include <LPC21xx.h>        // Header file for LPC21xx microcontroller registers (HOUR, MIN, SEC)
#include "types.h"          // Custom data type definitions (e.g., u32)
#include "delay.h"          // Delay function declarations
#include "lcd_defines.h"    // LCD command macros (CLEAR_LCD, GOTO_LINE1_POS0)
#include "lcd.h"            // LCD driver function prototypes
#include "kpm.h"            // Keypad Matrix (KPM) function prototypes
#include "rtc_date.h"       // Date, month, and year editing menu declarations

/*
 * Function: Update_Hour
 * Description: Prompts the user via LCD to enter a new hour value (0-23) using the keypad.
 *              Validates the input and re-prompts if the value is out of range.
 * Returns: Validated hour value (0 to 23) as an unsigned 32-bit integer.
 */
u32 Update_Hour(void)
{
	u32 user_hour;
	//InitKPM();            // Keypad already initialized globally; kept commented out

HOUR_EDIT :  
	CmdLCD(CLEAR_LCD);              // Clear previous content on the LCD
	CmdLCD(GOTO_LINE1_POS0);        // Move cursor to the start of the first line
	StrLCD("Enter Hour");           // Prompt user to enter the hour
	user_hour = ReadNum();          // Read multi-digit number from keypad
	
	// Validate 24-hour format range (0 to 23)
	if (user_hour > 23)
	{
		CmdLCD(CLEAR_LCD);
		CmdLCD(GOTO_LINE1_POS0);
		StrLCD("Invalid Hour");     // Display error message for out-of-range input
		delay_s(1);                 // Pause for 1 second so user can read the message
		CmdLCD(CLEAR_LCD);
		goto HOUR_EDIT;             // Retry hour input
	}
	delay_s(1);                     // Brief pause before returning
	return user_hour;               // Return valid hour
}

/*
 * Function: Update_Min
 * Description: Prompts the user via LCD to enter a new minute value (0-59) using the keypad.
 *              Validates the input and re-prompts if the value is out of range.
 * Returns: Validated minute value (0 to 59) as an unsigned 32-bit integer.
 */
u32 Update_Min(void)
{
	u32 user_min;
	//InitKPM();            // Keypad already initialized globally; kept commented out
	
MIN_EDIT :	
	CmdLCD(CLEAR_LCD);              // Clear previous content on the LCD
	CmdLCD(GOTO_LINE1_POS0);        // Move cursor to the start of the first line
	StrLCD("Enter Min");            // Prompt user to enter minutes
	user_min = ReadNum();           // Read multi-digit number from keypad
	
	// Validate minute range (0 to 59)
	if (user_min > 59)
	{
		CmdLCD(CLEAR_LCD);
		CmdLCD(GOTO_LINE1_POS0);
		StrLCD("Invalid Min");      // Display error message for out-of-range input
		delay_s(1);                 // Pause for 1 second so user can read the message
		CmdLCD(CLEAR_LCD);
		goto MIN_EDIT;              // Retry minute input
	}
	delay_s(1);                     // Brief pause before returning
	return user_min;                // Return valid minute
}

/*
 * Function: Update_Sec
 * Description: Prompts the user via LCD to enter a new second value (0-59) using the keypad.
 *              Validates the input and re-prompts if the value is out of range.
 * Returns: Validated second value (0 to 59) as an unsigned 32-bit integer.
 */
u32 Update_Sec(void)
{
	u32 user_sec;
	//InitKPM();            // Keypad already initialized globally; kept commented out

SEC_EDIT :	
	CmdLCD(CLEAR_LCD);              // Clear previous content on the LCD
	CmdLCD(GOTO_LINE1_POS0);        // Move cursor to the start of the first line
	StrLCD("Enter Sec");            // Prompt user to enter seconds
	user_sec = ReadNum();           // Read multi-digit number from keypad
	
	// Validate second range (0 to 59)
	if (user_sec > 59)
	{
		CmdLCD(CLEAR_LCD);
		CmdLCD(GOTO_LINE1_POS0);
		StrLCD("Invalid Sec");      // Display error message for out-of-range input
		delay_s(1);                 // Pause for 1 second so user can read the message
		CmdLCD(CLEAR_LCD);
		goto SEC_EDIT;              // Retry second input
	}
	delay_s(1);                     // Brief pause before returning
	return user_sec;                // Return valid second
}

/*
 * Function: RTC_Time_Edit_Input
 * Description: Routes the user's menu selection to update specific RTC hardware registers
 *              (HOUR, MIN, SEC) or navigate to the date editing menu.
 * Parameters:
 *   time_option - Menu option selected by the user (1: Hour, 2: Min, 3: Sec, 4: Date, 5: Exit)
 */
void RTC_Time_Edit_Input(u32 time_option)
{
	switch(time_option)
	{
		case 1:
			// Prompt for new hour and directly update the LPC21xx RTC HOUR register
			HOUR = Update_Hour();
			break;
		case 2:
			// Prompt for new minute and directly update the LPC21xx RTC MIN register
			MIN = Update_Min();
			break;
		case 3:
			// Prompt for new second and directly update the LPC21xx RTC SEC register
			SEC = Update_Sec();
			break;
		case 4:
			// Open sub-menu to edit date, month, and year registers
			Menu_Date_Mon_Year();
			break;
		case 5:
			// Display exit confirmation on LCD and leave the time edit menu
			CmdLCD(CLEAR_LCD);
			CmdLCD(GOTO_LINE1_POS0);
			StrLCD("EXIT");
			delay_s(1);
			break;
		default:
			// Handle any unrecognized menu input
			CmdLCD(CLEAR_LCD);
			CmdLCD(GOTO_LINE1_POS0);
			StrLCD("INVALID OPTION");
			delay_s(1);
			break;	
	}
}

