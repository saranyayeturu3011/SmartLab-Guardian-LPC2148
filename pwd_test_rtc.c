#include <LPC21xx.H>            // Header file for LPC21xx microcontroller registers (CCR, PREINT, PREFRAC)
#include <string.h>             // Standard string library for password comparison (strcmp)
#include "lcd.h"                // LCD driver function prototypes
#include "lcd_defines.h"        // LCD command macros (CLEAR_LCD, GOTO_LINE1_POS0)
#include "kpm.h"                // Keypad Matrix (KPM) function prototypes (ReadNum2)
#include "delay.h"              // Delay function declarations

//#include "rtc.h"

u8 pwd[10];                     // Buffer to store the password entered by the user
u8 PWD[10]="5555";              // Stored reference password (default: "5555")
extern u32 Pwd_flag;            // External flag indicating whether the password was recently changed

/*
 * Function: pass_check
 * Description: Initializes the RTC prescaler, prompts the user on the LCD to enter
 *              a 4-digit password via the keypad, and compares it against the stored
 *              PWD string in a loop until a valid match is entered.
 * Returns: 1 when the entered password matches PWD.
 */
u32 pass_check()
{
	u32 sec_count;              // Variable intended to track elapsed seconds during entry
	u32 flag=0;                 // Retry flag (0 = initial prompt, 1 = failed attempt retry prompt)
	//InitLCD();
	//InitKPM();
	//RTC_Init();
	
	// Configure and start the RTC Clock Tick Counter
	CCR=1<<1;                   // Reset the Clock Tick Counter (CTC)
	PREINT=456;                 // Set integer prescaler value for 32.768 kHz clock generation
	PREFRAC=25024;              // Set fractional prescaler value
	CCR=1<<0;                   // Enable the RTC counters
	
	CmdLCD(CLEAR_LCD);          // Clear previous content on the LCD
	CmdLCD(GOTO_LINE1_POS0);    // Move cursor to Line 1, Column 0
	StrLCD("4Digit PWD:");      // Prompt user to enter the 4-digit password
	//StrLCD("TRY AGAIN:");
	//SetRTCTimeInfo(4,48,4);
	
	// Loop continuously until the correct password is entered
	while(1)
	{
		// If a previous attempt failed, display the retry prompt
		if (flag==1)
		{
			CmdLCD(CLEAR_LCD);
			CmdLCD(GOTO_LINE1_POS0);
			StrLCD("TRY AGAIN:");
		}
		//GetRTCTimeInfo();
		ReadNum2(pwd);          // Read password characters from the keypad into buffer 'pwd'
		
		// Compare entered password string with the stored password string
		if((strcmp((const char *)pwd,(const char *)PWD))==0)
		{
			CmdLCD(CLEAR_LCD);
			if(sec_count<=10)
			{
				StrLCD("PWD SUCCESS");  // Display success confirmation on LCD
				delay_s(1);             // Hold message for 1 second
				CmdLCD(CLEAR_LCD);      // Clear LCD before returning
				return 1;               // Return 1 indicating authentication succeeded
			}
		}
		else
		{					  
			CmdLCD(CLEAR_LCD);
			StrLCD("PWD FAIL");         // Display failure message for incorrect password
			delay_s(1);                 // Hold message for 1 second
			flag=1;                     // Set retry flag so next loop iteration shows "TRY AGAIN:"
		}
	}
}
