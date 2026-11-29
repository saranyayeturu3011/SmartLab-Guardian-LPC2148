//Device_Status.c
#include <LPC21xx.h>            // Header file for LPC21xx microcontroller registers (HOUR, IOSET0, IOCLR0)
#include "lcd.h"                // LCD driver function prototypes
#include "rtc.h "               // RTC function declarations and macros
#include "delay.h"              // Delay function declarations
#include "types.h"              // Custom data type definitions (e.g., u32, u8)
#include "lcd_defines.h"        // LCD command macros (CLEAR_LCD, GOTO_LINE1_POS0, GOTO_LINE2_POS0)
#include "Device_defines.h"     // Pin bitmask definitions for connected devices (DEVICE1, DEVICE2)
//#include "led_symbol.h"
// External start and end time boundary variables defined in another module
extern u32 st_hr,st_min,st_sec;
extern u32 end_hr,end_min,end_sec;

u32 back_rtc;                   // Flag used to signal returning to the main RTC display screen

/*
 * Function: time_bound_check
 * Description: Checks whether the current RTC hour falls within the configured
 *              allowed operating time window (st_hr to end_hr, inclusive).
 * Returns: 1 if current HOUR is within bounds, 0 otherwise.
 */
u32 time_bound_check(void)
{
	//int result=0;
	if ((HOUR>=st_hr)&&(HOUR<=end_hr))
	{
		return 1;               // Current time is inside the allowed boundary
	}
	else
	{
		return 0;               // Current time is outside the allowed boundary
	}
}

/*
 * Function: Device4
 * Description: Turns OFF Device 2 by clearing its GPIO pin and updates the LCD
 *              to show both devices as OFF.
 */
void Device4()
{
	IOCLR0 = DEVICE2;               // Set Device 2 GPIO pin LOW (OFF)
	CmdLCD(GOTO_LINE1_POS0);        // Move cursor to start of Line 1
	StrLCD("DEVICE 1 : OFF");       // Display Device 1 status
	CmdLCD(GOTO_LINE2_POS0);        // Move cursor to start of Line 2
	StrLCD("DEVICE 2 : OFF");       // Display Device 2 status
}

/*
 * Function: Device3
 * Description: Turns ON Device 2 by setting its GPIO pin HIGH and updates the LCD
 *              to show Device 1 OFF and Device 2 ON.
 */
void Device3()
{
	IOSET0 = DEVICE2;               // Set Device 2 GPIO pin HIGH (ON)
	CmdLCD(GOTO_LINE1_POS0);        // Move cursor to start of Line 1
	StrLCD("DEVICE 1 : OFF");       // Display Device 1 status
	CmdLCD(GOTO_LINE2_POS0);        // Move cursor to start of Line 2
	StrLCD("DEVICE 2 : ON");        // Display Device 2 status
}

/*
 * Function: Device2
 * Description: Turns OFF Device 1 by clearing its GPIO pin and updates the LCD
 *              to show both devices as OFF.
 */
void Device2()
{
	IOCLR0 = DEVICE1;               // Set Device 1 GPIO pin LOW (OFF)
	CmdLCD(GOTO_LINE1_POS0);        // Move cursor to start of Line 1
	StrLCD("DEVICE 1 : OFF");       // Display Device 1 status
	CmdLCD(GOTO_LINE2_POS0);        // Move cursor to start of Line 2
	StrLCD("DEVICE 2 : OFF");       // Display Device 2 status
}

/*
 * Function: Device1
 * Description: Turns ON Device 1 by setting its GPIO pin HIGH and updates the LCD
 *              to show Device 1 ON and Device 2 OFF.
 */
void Device1()
{
	IOSET0 = DEVICE1;               // Set Device 1 GPIO pin HIGH (ON)
	CmdLCD(GOTO_LINE1_POS0);        // Move cursor to start of Line 1
	StrLCD("DEVICE 1 : ON");        // Display Device 1 status
	CmdLCD(GOTO_LINE2_POS0);        // Move cursor to start of Line 2
	StrLCD("DEVICE 2 : OFF");       // Display Device 2 status
}

/*
 * Function: DeviceControl
 * Description: Decodes the received command ID (e.g., from IR remote) and triggers
 *              the corresponding device switching function or displays an error.
 * Parameters:
 *   command - Control command number (1: Dev1 ON, 2: Dev1 OFF, 3: Dev2 ON, 4: Dev2 OFF)
 */
void DeviceControl(u32 command)
{
    switch(command)
    {
        case 1:  // Remote button 1: Turn ON Device 1
			CmdLCD(CLEAR_LCD);
            Device1();
            break;

        case 2:  // Remote button 2: Turn OFF Device 1
			CmdLCD(CLEAR_LCD);			
            Device2();
			break;

        case 3:  // Remote button 3: Turn ON Device 2
			CmdLCD(CLEAR_LCD);
			Device3();
            break;

        case 4:  // Remote button 4: Turn OFF Device 2
			CmdLCD(CLEAR_LCD); 
            Device4();
			break;
	
		case 5:  // Command 5 treated as invalid; flag to return to RTC screen
			CmdLCD(CLEAR_LCD);
			CmdLCD(GOTO_LINE1_POS0);
			StrLCD("INVALID COMMAND");
			back_rtc=1;	            // Set flag to return back to RTC display
			delay_s(1);
			CmdLCD(CLEAR_LCD);	
			break;

		default : // Any other unrecognized command; display error and return to RTC screen
			CmdLCD(CLEAR_LCD);
			CmdLCD(GOTO_LINE1_POS0);
			StrLCD("INVALID COMMAND");
			back_rtc=1;             // Set flag to return back to RTC display
			delay_s(1);
			CmdLCD(CLEAR_LCD);
			break;
    }
}
