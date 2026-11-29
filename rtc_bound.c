//rtc_bound.c
#include <LPC21xx.h>            // Header file for LPC21xx microcontroller registers (HOUR, IOCLR0)
#include "lcd.h"                // LCD driver function prototypes
#include "delay.h"              // Delay function declarations
#include "lcd_defines.h"        // LCD command macros (CLEAR_LCD, GOTO_LINE1_POS0, GOTO_LINE2_POS0)
#include "kpm.h"                // Keypad Matrix (KPM) function prototypes (ReadNum, ColScan)
#include "types.h"              // Custom data type definitions (e.g., u32, u8)
#include "Device_defines.h"     // Pin bitmask definitions for connected devices (DEVICE1, DEVICE2)
#include "led_symbol.h"
// Global variables defining the allowed operating time window (default: 00:00:00 to 23:00:00)
u32 st_hr=0,st_min=0,st_sec=0;
u32 end_hr=23,end_min=0,end_sec=0;



/*
 * Function: Initial_Status
 * Description: Displays the initial status labels ("D1 :" and "D2 :") along with
 *              custom CGRAM bulb icons on the right side of the 16x2 LCD.
 */
void Initial_Status()
{
	CmdLCD(GOTO_LINE1_POS0+11);     // Move cursor to Line 1, Column 11
	StrLCD("D1 :");                 // Display Device 1 label
	CmdLCD(GOTO_LINE1_POS0+15);     // Move cursor to Line 1, Column 15
	//CmdLCD(CLEAR_LCD);
	BuildCGRAM((u8 *)pon,8);        // Load bulb ON custom glyph into CGRAM location 0
	CmdLCD(GOTO_LINE1_POS0+15);     // Re-position cursor to Line 1, Column 15
	CharLCD(0);                     // Print custom character from CGRAM location 0
	CmdLCD(GOTO_LINE2_POS0+11);     // Move cursor to Line 2, Column 11
	StrLCD("D2 :");                 // Display Device 2 label
	CmdLCD(GOTO_LINE1_POS0+15);
	//CmdLCD(CLEAR_LCD);
	BuildCGRAM((u8 *)poff,8);       // Load bulb OFF custom glyph into CGRAM location 0
	CmdLCD(GOTO_LINE2_POS0+15);     // Move cursor to Line 2, Column 15
	CharLCD(0);                     // Print custom character from CGRAM location 0
}



/*
 * Function: Bound_Check_Device_Status
 * Description: Checks if the current RTC hour is outside the permitted time boundary.
 *              If out of bounds, it turns OFF both devices, displays "LAB TIME OVER"
 *              along with OFF bulb icons on the LCD, and returns 0.
 * Returns: 1 if within allowed time bounds, 0 if outside bounds.
 */
int Bound_Check_Device_Status()
{
	// Check if current RTC hour is earlier than start hour or later than end hour
	if ((HOUR<st_hr) || (HOUR>end_hr))
	{
		IOCLR0 = DEVICE1;               // Force Device 1 OFF (set GPIO pin LOW)
		IOCLR0 = DEVICE2;               // Force Device 2 OFF (set GPIO pin LOW)
		CmdLCD(CLEAR_LCD);              // Clear previous LCD display
		CmdLCD(GOTO_LINE1_POS0);        // Move cursor to Line 1, Column 0
		StrLCD("LAB TIME OVER");        // Display out-of-hours warning message
		CmdLCD(GOTO_LINE2_POS0);        // Move cursor to Line 2, Column 0
		StrLCD("D1 :");                 // Display Device 1 label
		CmdLCD(GOTO_LINE2_POS0+5);      // Position cursor for Device 1 icon
		//CmdLCD(CLEAR_LCD);
		BuildCGRAM((u8 *)poff,8);       // Load bulb OFF custom glyph into CGRAM location 0
		CmdLCD(GOTO_LINE2_POS0+5);      // Re-position cursor to Line 2, Column 5
		CharLCD(0);                     // Print bulb OFF custom character
		CmdLCD(GOTO_LINE2_POS0+7);      // Move cursor to Line 2, Column 7
		StrLCD("D2 :");                 // Display Device 2 label
		CmdLCD(GOTO_LINE2_POS0+13);     // Position cursor for Device 2 icon
		//CmdLCD(CLEAR_LCD);
		BuildCGRAM((u8 *)poff,8);       // Load bulb OFF custom glyph into CGRAM location 0
		CmdLCD(GOTO_LINE2_POS0+13);     // Re-position cursor to Line 2, Column 13
		CharLCD(0);                     // Print bulb OFF custom character
		delay_s(2);                     // Hold message on screen for 2 seconds
		return 0;                       // Return 0 indicating time boundary exceeded
	}
	else
		return 1;                       // Return 1 indicating current time is within bounds
}

/*
 * Function: Display_start_end_time
 * Description: Formats and displays the configured start time (Line 1) and
 *              end time (Line 2) in HH:MM:SS format on the 16x2 LCD.
 * Parameters:
 *   st_hr, st_min, st_sec    - Start time hours, minutes, and seconds
 *   end_hr, end_min, end_sec - End time hours, minutes, and seconds
 */
void Display_start_end_time(u32 st_hr,u32 st_min,u32 st_sec,u32 end_hr,u32 end_min,u32 end_sec)
{	
		//Update_Start_Time(&st_hr,&st_min,&st_sec);
		//Update_End_Time(&end_hr,&end_min,&end_sec);
	  	CmdLCD(CLEAR_LCD);              // Clear LCD screen
		CmdLCD(GOTO_LINE1_POS0+10);     // Move cursor to Line 1, Column 10
		StrLCD(":START");               // Display ":START" label on the right
		CmdLCD(GOTO_LINE1_POS0);        // Move cursor to Line 1, Column 0
		CharLCD((st_hr/10)+48);         // Display tens digit of start hour as ASCII
		CharLCD((st_hr%10)+48);         // Display units digit of start hour as ASCII
		CharLCD(':');                   // Display colon separator
		CharLCD((st_min/10)+0x30);      // Display tens digit of start minute as ASCII
		CharLCD((st_min%10)+0x30);      // Display units digit of start minute as ASCII
		CharLCD(':');                   // Display colon separator
		CharLCD((st_sec/10)+'0');       // Display tens digit of start second as ASCII
		CharLCD((st_sec%10)+'0');       // Display units digit of start second as ASCII
		CmdLCD(GOTO_LINE2_POS0+12);     // Move cursor to Line 2, Column 12
		StrLCD(":END");                 // Display ":END" label on the right
		CmdLCD(GOTO_LINE2_POS0);        // Move cursor to Line 2, Column 0
		CharLCD((end_hr/10)+48);        // Display tens digit of end hour as ASCII
		CharLCD((end_hr%10)+48);        // Display units digit of end hour as ASCII
		CharLCD(':');                   // Display colon separator
		CharLCD((end_min/10)+0x30);     // Display tens digit of end minute as ASCII
		CharLCD((end_min%10)+0x30);     // Display units digit of end minute as ASCII
		CharLCD(':');                   // Display colon separator
		CharLCD((end_sec/10)+'0');      // Display tens digit of end second as ASCII
		CharLCD((end_sec%10)+'0');      // Display units digit of end second as ASCII
		delay_s(1);                     // Hold displayed times on screen for 1 second
}

/*
 * Function: Update_Start_Time
 * Description: Prompts the user via LCD to input the start hour, minute, and second
 *              from the keypad and updates the values via pointers.
 * Parameters:
 *   hr_start, min_start, sec_start - Pointers to store the updated start time values
 */
void Update_Start_Time(u32 *hr_start,u32 *min_start,u32 *sec_start)
{
	CmdLCD(CLEAR_LCD);
	CmdLCD(GOTO_LINE1_POS0);
	StrLCD("Entr Start Hr");        // Prompt for start hour
	*hr_start=ReadNum();            // Read start hour from keypad
	// HARDWARE FIX: Wait for key release to prevent accidental double-entry
  while(ColScan() == 0); 
  delay_ms(50);                     // Debounce delay after key release
  delay_s(1);
	CmdLCD(CLEAR_LCD);
	CmdLCD(GOTO_LINE1_POS0);
	StrLCD("Entr Start Min");       // Prompt for start minute
	*min_start=ReadNum();           // Read start minute from keypad
	// HARDWARE FIX: Wait for key release to prevent accidental double-entry
  while(ColScan() == 0); 
  delay_ms(50);                     // Debounce delay after key release
  delay_s(1);
	CmdLCD(CLEAR_LCD);
	CmdLCD(GOTO_LINE1_POS0);
	StrLCD("Entr Start Sec");       // Prompt for start second
	*sec_start=ReadNum();           // Read start second from keypad
	// HARDWARE FIX: Wait for key release to prevent accidental double-entry
  while(ColScan() == 0); 
  delay_ms(50);                     // Debounce delay after key release
  delay_s(1);
}

/*
 * Function: Update_End_Time
 * Description: Prompts the user via LCD to input the end hour, minute, and second
 *              from the keypad and updates the values via pointers.
 * Parameters:
 *   hr_end, min_end, sec_end - Pointers to store the updated end time values
 */
void Update_End_Time(u32 *hr_end,u32 *min_end,u32 *sec_end)
{
	CmdLCD(CLEAR_LCD);
	CmdLCD(GOTO_LINE1_POS0);
	StrLCD("Entr End Hr");          // Prompt for end hour
	*hr_end=ReadNum();              // Read end hour from keypad
	// HARDWARE FIX: Wait for key release to prevent accidental double-entry
  while(ColScan() == 0); 
  delay_ms(50);                     // Debounce delay after key release
  delay_s(1);
	CmdLCD(CLEAR_LCD);
	CmdLCD(GOTO_LINE1_POS0);
	StrLCD("Entr End Min");         // Prompt for end minute
	*min_end=ReadNum();             // Read end minute from keypad
	// HARDWARE FIX: Wait for key release to prevent accidental double-entry
  while(ColScan() == 0); 
  delay_ms(50);                     // Debounce delay after key release
  delay_s(1);
	CmdLCD(CLEAR_LCD);
	CmdLCD(GOTO_LINE1_POS0);
	StrLCD("Entr End Sec");         // Prompt for end second
	*sec_end=ReadNum();             // Read end second from keypad
	// HARDWARE FIX: Wait for key release to prevent accidental double-entry
  while(ColScan() == 0); 
  delay_ms(50);                     // Debounce delay after key release
  delay_s(1);
}

/*
 * Function: RTC_Time_Bound_Edit
 * Description: Processes the user's boundary menu selection to edit the start time,
 *              edit the end time, view the current boundaries, or exit.
 * Parameters:
 *   time_st_end - Menu choice (1: Edit Start Time, 2: Edit End Time, 3: View Bounds, 4: Exit)
 */
void RTC_Time_Bound_Edit(u32 time_st_end)
{
	switch(time_st_end)
	{
		case 1:
			// Prompt user to update start hour, minute, and second
			Update_Start_Time(&st_hr,&st_min,&st_sec);
			break;
		case 2:
			// Prompt user to update end hour, minute, and second
			Update_End_Time(&end_hr,&end_min,&end_sec);
			break;
		case 3:
			// Display currently configured start and end times on LCD
			Display_start_end_time(st_hr,st_min,st_sec,end_hr,end_min,end_sec);
			break;
		case 4:
			// Display exit confirmation on LCD
			CmdLCD(CLEAR_LCD);
			CmdLCD(GOTO_LINE1_POS0);
			StrLCD("EXIT");
			delay_s(1);
			break;
		default:
			// Handle unrecognized menu option
			CmdLCD(CLEAR_LCD);
			CmdLCD(GOTO_LINE1_POS0);
			StrLCD("INVALID OPTION");
			delay_s(1);
			break;
	}
}
