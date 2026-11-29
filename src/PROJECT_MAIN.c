#include <LPC21xx.h>         // LPC21xx microcontroller register definitions
#include "lcd.h"             // LCD display driver functions
#include "tsop1738.h"        // TSOP1738 IR receiver (RC5 protocol) driver
#include "lcd_defines.h"     // LCD command and cursor position macros
#include "kpm.h"             // Keypad matrix scanning functions
#include "delay.h"           // Software delay routines
#include "menu.h"            // Configuration menu interface
#include "pwd.h"             // Password verification logic
#include "rtc.h"             // Real-Time Clock (RTC) functions
#include "rtc_bound.h"       // Time boundary validation functions
#include "EINT0_1_.h"        // External interrupt (EINT0 & EINT1) setup and ISRs
#include "EINT0_1_defines.h" // External interrupt pin/channel definitions
#include "Device_defines.h"  // Controlled lab device pin definitions
#include "Device_Status.h"   // Device status monitoring functions

// External flags and time boundary variables defined in other source files
extern u32 back_rtc;                 // Flag to resume RTC display after IR control
extern u32 st_hr,st_min,st_sec;      // Lab access start time boundary
extern u32 end_hr,end_min,end_sec;   // Lab access end time boundary

// Global variables for current RTC time, date, and day of the week
s32 hour,min,sec,date,month,year,day;
enum days{SUN,MON,TUE,WED,THU,FRI,SAT};

// Flag to pause live RTC updates when IR remote device status is shown
u32 rtc_stop;

// Use volatile for variables modified inside ISRs
extern volatile int flag; 

/*
MAIN FUNCTION : Password Check --> Time Boundary Check --> Main Monitoring Loop
*/
int main()
{
	u32 address, command, toggle; // Variables to store decoded RC5 IR frame fields
	InitLCD();                    // Initialize 16x2 LCD
  	InitKPM();                    // Initialize 4x4 matrix keypad
  	RTC_Init();                   // Initialize Real-Time Clock peripheral
	eint0_enable();               // Enable External Interrupt 0 (Menu button)
	eint1_enable();               // Enable External Interrupt 1 (Emergency button)
	PINSEL1 &= ~(3<<8);           // Configure TSOP1738 pin function as GPIO
	IODIR0 &= ~(1<<TSOP_PIN);     // Set TSOP1738 pin as input
	//SetRTCTimeInfo(9,0,0);
	//SetRTCDateInfo(20,11,2026);
	GetRTCTimeInfo(&hour,&min,&sec);     // Read current time from RTC registers
	GetRTCDateInfo(&date,&month,&year);  // Read current date from RTC registers
	//SetRTCDay(THU);
	//VICIntSelect &= ~((1 << EINT0_VIC_CHNO) |
                 //(1 << EINT1_VIC_CHNO));
	PINSEL1 &= ~((3<<16)|(3<<24)); // Configure device control pins as GPIO
	//PINSEL0 &= ~((3 << 20) | (3 << 22));
  	IODIR0 |= DEVICE1 | DEVICE2;   // Set DEVICE1 and DEVICE2 pins as outputs
	IOCLR0 = DEVICE1 | DEVICE2;    // Ensure both devices are initially OFF

	// Display project title on LCD at startup
	CmdLCD(GOTO_LINE1_POS0);
	StrLCD("   SMART LAB");
	CmdLCD(GOTO_LINE2_POS0);
	StrLCD("    GUARDIAN");
	delay_s(1);
	CmdLCD(CLEAR_LCD);

	// Step 1: Verify user password via keypad
	if (pass_check()==1)
	{
		// Step 2: Check if current RTC time is within allowed lab hours
		if(time_bound_check()==1)
		{
			// Display access granted and welcome messages
			CmdLCD(GOTO_LINE1_POS0);
			StrLCD("   LAB ACCESS ");
			CmdLCD(GOTO_LINE2_POS0);
			StrLCD("     GRANTED");
			delay_s(1);
			CmdLCD(CLEAR_LCD);
			CmdLCD(GOTO_LINE1_POS0);
			StrLCD("WELCOME TO LAB");
			delay_s(1);
			CmdLCD(CLEAR_LCD);
		 	Initial_Status(); // Set and display initial device states
INITIAL :	rtc_stop=0;       // Re-entry label after interrupts; enable live RTC display
			//back_rtc=0;
			Initial_Status(); // Refresh initial device status display
			while(1)
			{
				// Check if current time has crossed outside the allowed lab window
				if(Bound_Check_Device_Status()==0)
				{
					Initial_Status();
					//GetRTCTimeInfo(&hour,&min,&sec);
					DisplayRTCTime(HOUR,MIN,SEC);
					// Get and display the current date info on LCD
					DisplayRTCDate(DOM,MONTH,YEAR);
				}

				// Normal operation loop: runs while neither EINT0 (flag=1) nor EINT1 (flag=2) is active
				while((flag!=1) && (flag!=2))
				{
					// Update live RTC time and date on LCD when not paused by IR control
					if (rtc_stop==0)
					{
							//GetRTCTimeInfo(&hour,&min,&sec);
							DisplayRTCTime(HOUR,MIN,SEC);
							// Get and display the current date info on LCD
							DisplayRTCDate(DOM,MONTH,YEAR);
					}

					// Poll for RC5 infrared signal from TSOP1738 receiver
					if(readrc5(&address, &command, &toggle))
	       			 {
						 	rtc_stop=1;             // Pause RTC LCD refresh to show device control status
			                DeviceControl(command); // Control devices based on received IR command
							if(back_rtc==1)
							{
								back_rtc=0;         // Reset return-to-RTC flag
								//goto INITIAL;
								continue;
							}
	               	 }
				}

				// Handle Emergency Interrupt (EINT1 -> flag == 2)
				if(flag==2)
				{
					flag=0; // Clear emergency flag
					//emergency switch
					CmdLCD(CLEAR_LCD);
					CmdLCD(GOTO_LINE1_POS0);
					StrLCD("EMERGENCY");
					CmdLCD(GOTO_LINE2_POS0);
					StrLCD("DEVICES OFF");
					// Turn OFF LEDs
					IOCLR0 = DEVICE1 | DEVICE2;
					delay_s(1);
					IOPIN1 ^= (1<<EINT1_STATUS_BUZZ); // Toggle emergency buzzer
					delay_s(3);
					//IOSET1 = (1<<EINT1_STATUS_BUZZ);
					CmdLCD(CLEAR_LCD);
					goto INITIAL; // Return to normal monitoring loop
					//IOPIN1 ^= (1<<EINT1_STATUS_BUZZ);
				}
				// Handle Menu Interrupt (EINT0 -> flag == 1)
       	else if (flag==1) 
			 	{
					flag=0;	// Clear menu flag
				  	// Clear LCD and show Menu when button is pressed
		          	CmdLCD(CLEAR_LCD);
					if(flag == 2) // Abort menu if emergency interrupt occurred
							continue;
		          	Menu_Display(); // Display RTC and time-boundary settings menu
		          	//delay_ms(500);
		          	// Check whether emergency occurred during menu
					if(flag == 2)
							continue;
			         //Clear the flag and refresh LCD for RTC display
			         //flag = 0;
			         CmdLCD(CLEAR_LCD);
					 goto INITIAL; // Return to normal monitoring loop
		     } 
			}
		}	
		else
		{
			// Executed when current time is outside the allowed lab schedule
			CmdLCD(CLEAR_LCD);
	
			CmdLCD(GOTO_LINE1_POS0);
			StrLCD("LAB TIME OVER");
			
			CmdLCD(GOTO_LINE2_POS0);
			StrLCD("ACCESS DENIED");
		}		
	}
}
