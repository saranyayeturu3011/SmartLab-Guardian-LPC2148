//rtc_date.c
#include <LPC21xx.h>        // Header file for LPC21xx microcontroller registers (DOM, MONTH, YEAR)
#include "rtc.h"            // RTC function declarations and macros
#include "types.h"          // Custom data type definitions (e.g., u32)
#include "delay.h"          // Delay function declarations
#include "kpm.h"            // Keypad Matrix (KPM) function prototypes
#include "lcd.h"            // LCD driver function prototypes
#include "lcd_defines.h"    // LCD command macros (CLEAR_LCD, GOTO_LINE1_POS0, GOTO_LINE2_POS0)

/*
 * Function: Update_Date
 * Description: Prompts the user via LCD to enter a new day of the month (1-31) using the keypad.
 *              Validates the input and re-prompts if the value exceeds 31.
 * Returns: Validated date value (0 to 31) as an unsigned 32-bit integer.
 */
u32 Update_Date(void)
{
   u32 user_date;
	//InitKPM();            // Keypad already initialized globally; kept commented out

DATE_EDIT :  
	CmdLCD(CLEAR_LCD);              // Clear previous content on the LCD
	CmdLCD(GOTO_LINE1_POS0);        // Move cursor to the start of the first line
	StrLCD("Enter Date");           // Prompt user to enter the date
	user_date = ReadNum();          // Read multi-digit number from keypad
	
	// Validate maximum day of the month (up to 31)
	if (user_date > 31)
	{
		CmdLCD(CLEAR_LCD);
		CmdLCD(GOTO_LINE1_POS0);
		StrLCD("Invalid Date");     // Display error message for out-of-range input
		delay_s(1);                 // Pause for 1 second so user can read the message
		CmdLCD(CLEAR_LCD);
		goto DATE_EDIT;             // Retry date input
	}
	delay_s(1);                     // Brief pause before returning
	return user_date;               // Return valid date
}

/*
 * Function: Update_Month
 * Description: Prompts the user via LCD to enter a new month value (1-12) using the keypad.
 *              Validates the input and re-prompts if the value exceeds 12.
 * Returns: Validated month value (0 to 12) as an unsigned 32-bit integer.
 */
u32 Update_Month(void)
{
   u32 user_mon;
	//InitKPM();            // Keypad already initialized globally; kept commented out

MON_EDIT :  
	CmdLCD(CLEAR_LCD);              // Clear previous content on the LCD
	CmdLCD(GOTO_LINE1_POS0);        // Move cursor to the start of the first line
	StrLCD("Enter Month");          // Prompt user to enter the month
	user_mon = ReadNum();           // Read multi-digit number from keypad
	
	// Validate month range (up to 12)
	if (user_mon > 12)
	{
		CmdLCD(CLEAR_LCD);
		CmdLCD(GOTO_LINE1_POS0);
		StrLCD("Invalid Month");    // Display error message for out-of-range input
		delay_s(1);                 // Pause for 1 second so user can read the message
		CmdLCD(CLEAR_LCD);
		goto MON_EDIT;              // Retry month input
	}
	delay_s(1);                     // Brief pause before returning
	return user_mon;                // Return valid month
}

/*
 * Function: Update_Year
 * Description: Prompts the user via LCD to enter a new year value (0-4095) using the keypad.
 *              Validates against the 12-bit hardware limit of the LPC21xx YEAR register (4095).
 * Returns: Validated year value (0 to 4095) as an unsigned 32-bit integer.
 */
u32 Update_Year(void)
{
   u32 user_year;
	//InitKPM();            // Keypad already initialized globally; kept commented out

YEAR_EDIT :  
	CmdLCD(CLEAR_LCD);              // Clear previous content on the LCD
	CmdLCD(GOTO_LINE1_POS0);        // Move cursor to the start of the first line
	StrLCD("Enter Year");           // Prompt user to enter the year
	user_year = ReadNum();          // Read multi-digit number from keypad
	
	// Validate against LPC21xx 12-bit YEAR register maximum value (0 to 4095)
	if (user_year > 4095)
	{
		CmdLCD(CLEAR_LCD);
		CmdLCD(GOTO_LINE1_POS0);
		StrLCD("Invalid year");     // Display error message for out-of-range input
		delay_s(1);                 // Pause for 1 second so user can read the message
		CmdLCD(CLEAR_LCD);
		goto YEAR_EDIT;             // Retry year input
	}
	delay_s(1);                     // Brief pause before returning
	return user_year;               // Return valid year
}

/*
 * Function: Update_Date_Mon_Year
 * Description: Routes the user's sub-menu selection to update specific RTC calendar
 *              registers (DOM, MONTH, YEAR) or exit the menu.
 * Parameters:
 *   date_option - Menu option selected by the user (1: Date, 2: Month, 3: Year, 4: Exit)
 */
void Update_Date_Mon_Year(u32 date_option)
{
	switch(date_option)
	{
		case 1:
			// Prompt for new date and update the LPC21xx RTC Day of Month (DOM) register
			DOM = Update_Date();
			break;
		case 2:
			// Prompt for new month and update the LPC21xx RTC MONTH register
			MONTH = Update_Month();
			break;
		case 3:
			// Prompt for new year and update the LPC21xx RTC YEAR register
			YEAR = Update_Year();
			break;
		case 4:
			// Display exit confirmation on LCD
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

/*
 * Function: Menu_Date_Mon_Year
 * Description: Displays the Date/Month/Year configuration menu on the 16x2 LCD
 *              and continuously processes user selections until option 4 (or higher) is chosen.
 */
void Menu_Date_Mon_Year(void)
{
	u32 date_option = 0;            // Stores the user's menu selection
	
	// Loop until the user selects option 4 (EXIT) or an out-of-range option (>= 4)
	while(date_option < 4)
	{
		CmdLCD(CLEAR_LCD);                  // Clear LCD before drawing the menu
		CmdLCD(GOTO_LINE1_POS0);            // Move cursor to Line 1, Position 0
		StrLCD("1.DATE 2.MONTH");           // Display first row of options
		CmdLCD(GOTO_LINE2_POS0);            // Move cursor to Line 2, Position 0
		StrLCD("3.YEAR 4.EXIT ");           // Display second row of options
		date_option = ReadNum();            // Wait for user keypad selection
		Update_Date_Mon_Year(date_option);  // Execute the corresponding edit action
		delay_ms(100);                      // Short debounce/settling delay before redrawing
	}
	return;
}
