//menu.c
#include <LPC21xx.h>            // Header file for LPC21xx microcontroller registers
#include "lcd_defines.h"        // LCD command macros (CLEAR_LCD, GOTO_LINE1_POS0, GOTO_LINE2_POS0)
#include "lcd.h"                // LCD driver function prototypes
#include "kpm.h"                // Keypad Matrix (KPM) function prototypes (KeyScan, ReadNum, ReadNum2)
#include "delay.h"              // Delay function declarations
#include "rtc_time.h"           // RTC time editing function declarations
#include "pwd.h"                // Password verification and storage declarations

// External password buffer and interrupt flag defined in other modules
extern u8 PWD[10];
extern volatile int flag;

u32 Pwd_flag;                   // Flag set to 1 when the password has been updated and requires re-verification

// Function prototypes for menu navigation and edit handlers
void RTC_Time_Bound_Edit(u32);
void RTC_Time_Edit_Input(u32);
void Input_RTC_Menu(u32 );
void Menu_RTC(void);
void Pass_Edit(void);
//void Input_RTC_Menu(u32 option);

// Custom 5x8 CGRAM bitmap for a right-pointing arrow ("next page" indicator)
u8 next[8]=
{
	0x00,0x04,0x02,0x1f,
	0x1f,0x02,0x04,0x00
};

// Custom 5x8 CGRAM bitmap for a left-pointing arrow ("previous page" indicator)
u8 back[8]=
{
	0x00,0x04,0x08,0x1f,
	0x1f,0x08,0x04,0x00
};

/*
 * Function: Menu_Display
 * Description: Displays a two-page main configuration menu on the 16x2 LCD.
 *              Uses keypad navigation keys ('A' for next page, 'B' for previous page,
 *              'C' to confirm and enter an option number) until option 4 (EXIT) is
 *              chosen or an emergency interrupt (flag == 2) occurs.
 */
void Menu_Display(void) 
{
	u8 ch;                          // Stores single key press for page/action navigation
	u32 op=0;                       // Stores numeric menu option selected by the user
	//u8 lastkey;

	// Continue displaying menu until user selects option 4 (Exit) or emergency interrupt triggers
	while((op<4)&&(flag!=2))
	{
		//CmdLCD(CLEAR_LCD);
FIRST :	
		CmdLCD(GOTO_LINE1_POS0);            // Move cursor to Line 1, Column 0
		StrLCD("1.RTCTIME EDIT");           // Display Page 1, Option 1
		CmdLCD(GOTO_LINE2_POS0);            // Move cursor to Line 2, Column 0
		StrLCD("2.BOUNDARY EDIT");          // Display Page 1, Option 2
		
		CmdLCD(GOTO_LINE1_POS0+14);         // Position cursor near right end of Line 1
		BuildCGRAM((u8 *)next,8);           // Load right-arrow custom glyph into CGRAM slot 0
		CmdLCD(GOTO_LINE1_POS0+14);         // Re-position cursor to Line 1, Column 14
		CharLCD(0);                         // Display right-arrow icon indicating Page 2 is available
		
		// Wait dynamically until a navigation key is pressed on the keypad
		ch = KeyScan();

		// If 'C' is pressed, prompt user for a numeric menu choice and execute it
		if (ch == 'C')
		{
			//CmdLCD(CLEAR_LCD);
			op=ReadNum();                   // Read multi-digit option number
			Input_RTC_Menu(op);             // Route to selected submenu/action
			//break; // Break the while loop to return to RTC
		}
		
		// If 'A' is pressed, switch to Page 2 of the menu
		if (ch == 'A')
		{
			CmdLCD(CLEAR_LCD);              // Clear Page 1 text
			CmdLCD(GOTO_LINE1_POS0);        // Move cursor to Line 1, Column 0
			StrLCD("3.PWD EDIT");           // Display Page 2, Option 3
			CmdLCD(GOTO_LINE2_POS0);        // Move cursor to Line 2, Column 0
			StrLCD("4.EXIT");               // Display Page 2, Option 4
			CmdLCD(GOTO_LINE1_POS0+14);     // Position cursor near right end of Line 1
			BuildCGRAM((u8 *)back,8);       // Load left-arrow custom glyph into CGRAM slot 0
			CmdLCD(GOTO_LINE1_POS0+14);     // Re-position cursor to Line 1, Column 14
			CharLCD(0);                     // Display left-arrow icon indicating Page 1 is available
			
			ch = KeyScan();                 // Wait for user navigation key on Page 2
			if (ch == 'B')
			{
				goto FIRST;                 // Return back to Page 1
			}
			else if(ch == 'C')
			{
				//CmdLCD(CLEAR_LCD);
				op=ReadNum();               // Read numeric menu choice
				Input_RTC_Menu(op);         // Route to selected submenu/action
				//break;	
			}
		}
	}
}

/*
 * Function: Menu_Bound
 * Description: Displays the Time Boundary configuration options across two timed screens
 *              on the 16x2 LCD and reads the user's choice until option 4 (EXIT) is selected.
 */
void Menu_Bound(void)
{
	u32 time_bound;                 // Stores user selection for boundary editing

	// Loop until user chooses option 4 (EXIT) or higher
	while(time_bound<4)
	{
		CmdLCD(CLEAR_LCD);                  // Clear LCD screen
		CmdLCD(GOTO_LINE1_POS0);            // Move cursor to Line 1, Column 0
		StrLCD("1.STARTTIME EDIT");         // Show Option 1
		CmdLCD(GOTO_LINE2_POS0);            // Move cursor to Line 2, Column 0
		StrLCD("2.ENDTIME EDIT");           // Show Option 2
		delay_s(2);                         // Pause 2 seconds so user can read options 1 & 2
		CmdLCD(CLEAR_LCD);                  // Clear LCD screen for next two options
		CmdLCD(GOTO_LINE1_POS0);            // Move cursor to Line 1, Column 0
		StrLCD("3.DISPLAY BOUND");          // Show Option 3
		CmdLCD(GOTO_LINE2_POS0);            // Move cursor to Line 2, Column 0
		StrLCD("4.EXIT");                   // Show Option 4
		//CmdLCD(GOTO_LINE1_POS0);
		//StrLCD("enter option");
		time_bound=ReadNum();               // Read numeric choice from keypad
		RTC_Time_Bound_Edit(time_bound);    // Execute the chosen boundary operation
		delay_ms(100);                      // Short settling delay
	}
}

/*
 * Function: Input_RTC_Menu
 * Description: Routes the user's main menu option to RTC time editing, time boundary
 *              editing, password modification (with immediate re-verification), or exit.
 * Parameters:
 *   option - Selected menu option (1: RTC Edit, 2: Boundary Edit, 3: Password Edit, 4: Exit)
 */
void Input_RTC_Menu(u32 option)
{
	switch(option)
	{
		case 1:
			// Open RTC Time & Date configuration submenu
			Menu_RTC();
			delay_ms(30);
			break;
		case 2:
			// Open Time Boundary configuration submenu
			Menu_Bound();
			delay_ms(30);
			break;
		case 3:
			// Prompt for a new password and verify it immediately
			Pass_Edit();
			if (Pwd_flag==1)
				{
					if(pass_check()==1)
					{
						Pwd_flag=0;         // Reset flag once new password is verified
						//StrLCD("SUCCESS");
						//continue;
					}
				}
			break;
		case 4:
			// Exit main menu
			break;
		default :
			// Handle invalid menu selections
			CmdLCD(CLEAR_LCD);
			CmdLCD(GOTO_LINE1_POS0);
			StrLCD("INVALID OPTION");
			delay_ms(30);
			break;
	}
}

/*
 * Function: Menu_RTC
 * Description: Displays the RTC Time & Date edit submenu (Hours, Minutes, Seconds, Date, Exit)
 *              and processes selections until option 5 (EXIT) is chosen.
 */
void Menu_RTC(void)
{
	u32 time_option;                // Stores user's RTC field selection

	// Loop until user chooses option 5 (EXIT) or higher
	while(time_option<5)
	{
		CmdLCD(CLEAR_LCD);                  // Clear LCD screen
		CmdLCD(GOTO_LINE1_POS0);            // Move cursor to Line 1, Column 0
		StrLCD("1.HH 2.MM 4.DATE");         // Display Hour, Minute, and Date options
		CmdLCD(GOTO_LINE2_POS0);            // Move cursor to Line 2, Column 0
		StrLCD("3.SS 5.EXIT ");             // Display Second and Exit options
		time_option=ReadNum();              // Read numeric choice from keypad
		RTC_Time_Edit_Input(time_option);   // Call handler to edit the chosen RTC register
		delay_ms(100);                      // Short settling delay
	}
	return;
} 

/*
 * Function: Pass_Edit
 * Description: Prompts the user to enter a new password via the keypad, stores it
 *              in the global PWD buffer, and sets Pwd_flag to trigger verification.
 */
void Pass_Edit()
{
	CmdLCD(CLEAR_LCD);              // Clear LCD screen
	CmdLCD(GOTO_LINE1_POS0);        // Move cursor to Line 1, Column 0
	StrLCD("Enter New PWD");        // Prompt user for new password
	ReadNum2(PWD);                  // Read new password string/digits from keypad into PWD
	Pwd_flag=1;                     // Set flag indicating password was updated
}
