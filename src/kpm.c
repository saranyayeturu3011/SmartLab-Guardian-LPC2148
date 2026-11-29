//kpm.c
#include <LPC21xx.h>            // Header file for LPC21xx microcontroller registers (IODIR1, IOPIN1)
#include "types.h"              // Custom data type definitions (u8, u32)
#include "defines.h"            // Bit/nibble manipulation helper macros (WRITENIBBLE, READNIBBLE, READBIT)
#include "kpm_defines.h"        // Keypad Matrix pin start definitions (ROW0, COL0)
#include "lcd.h"                // LCD driver function prototypes (CmdLCD, CharLCD, U32LCD)
#include "lcd_defines.h"        // LCD command macros (GOTO_LINE2_POS0, CLEAR_LCD)
#include "delay.h"              // Millisecond delay function declarations

/*
u8 kpmLUT[4][4]=
{
	{0,1,2,3},
	{4,5,6,7},
	{8,9,10,11},
	{12,13,14,15}
};
*/

// 4x4 Keypad Matrix Lookup Table mapping physical (row, column) coordinates to ASCII characters
u8 kpmLUT[4][4]=
{
	{'7','8','9','A'},
	{'4','5','6','B'},
	{'1','2','3','C'},
	{'*','0','#','D'}
};

/*
 * Function: InitKPM
 * Description: Initializes the 4x4 matrix keypad GPIO pins on Port 1.
 *              Configures the 4 row pins as outputs driven LOW (grounded),
 *              while the 4 column pins remain default inputs pulled HIGH.
 */
void InitKPM(void)
{
  //ground all row lines (configure ROW0..ROW3 as output pins; IOPIN1 defaults to 0)
  WRITENIBBLE(IODIR1,ROW0,15);	
	//all col lines are input high
	//default any input & high
}	

/*
 * Function: ColScan
 * Description: Reads the 4 column pins to check if any key is currently pressed.
 * Returns: 0 if at least one column line is pulled LOW (key pressed),
 *          1 if all 4 column lines are HIGH (15 in binary 1111, no key pressed).
 */
u8 ColScan(void)
{
	u8 t;
	t=(READNIBBLE(IOPIN1,COL0)<15)?0:1;     // If column nibble < 0x0F, a key has connected a column to a grounded row
	return t; 
}

/*
 * Function: RowCheck
 * Description: Identifies which row contains the pressed key by grounding one row
 *              at a time while keeping the other three rows HIGH, then checking the columns.
 * Returns: Row index (0 to 3) where the active key press was detected.
 */
u8 RowCheck(void)
{
	u8 r;
	for(r=0;r<4;r++)
	{
		//ground iteratively one row
		//at a time,keeping other rows high
		WRITENIBBLE(IOPIN1,ROW0,~(1<<r));
		//check if key was pressed in that row
		if(!ColScan())
			break;                          // Found the active row; exit loop
	}
  //re-initialize all rows as ground so future ColScan() calls detect any key press
  WRITENIBBLE(IOPIN1,ROW0,0);
  return r; 	
}

/*
 * Function: ColCheck
 * Description: Scans each of the 4 column pins individually to find which column
 *              is pulled LOW (0) by the pressed key.
 * Returns: Column index (0 to 3) of the pressed key.
 */
u8 ColCheck(void)
{
	u8 c;
	for(c=0;c<4;c++)
	{
		if(READBIT(IOPIN1,COL0+c)==0)       // Check if column 'c' is pulled LOW
			break;                          // Found the active column; exit loop
	}
	return c;
}

/*
 * Function: KeyScan
 * Description: Blocking function that waits for a key press on the 4x4 keypad,
 *              determines its row and column, waits for key release (debouncing),
 *              and returns the corresponding character from kpmLUT.
 * Returns: ASCII character of the pressed key.
 */
u8 KeyScan(void)
{
	 u8 r,c,keyV;	 
   //wait for any key press
   while(ColScan());
   //if any key pressed,
   //identify row in which key was pressed
   r=RowCheck();
   //identify col in which key was pressed
   c=ColCheck();
   //extract key value from LUT
   delay_ms(100);	                        // Debounce delay
   while(!ColScan());                       // Wait until the user releases the key
   keyV=kpmLUT[r][c];                       // Look up the ASCII character for (r, c)
	
   return keyV;	
}

/*
 * Function: ReadNum
 * Description: Reads a multi-digit unsigned integer from the keypad and displays it
 *              on Line 2 of the LCD. Supports 'C' as backspace and '#' as Enter/Confirm.
 * Returns: Accumulated unsigned 32-bit integer entered by the user.
 */
u32 ReadNum(void)
{
	u32 keyV,sum=0;
	while(1)
	{
		keyV=KeyScan();                     // Wait for and read a key press
		delay_ms(100);                      // Additional debounce delay
		while(ColScan()==0);                // Ensure key is fully released
		if((keyV>='0') && (keyV<='9'))
		{
			sum=(sum*10)+(keyV-'0');        // Append numeric digit to total
			CmdLCD(GOTO_LINE2_POS0);        // Move cursor to Line 2, Column 0
			U32LCD(sum);                    // Display updated number on LCD
		}
		else if(keyV=='C')                  // Backspace key ('C'): erase last digit
		{
				CmdLCD(0x10);               // Shift LCD cursor left by one position
				CharLCD(' ');               // Overwrite last digit with a blank space
				CmdLCD(0x10);               // Shift cursor back left into the cleared space
				sum/=10;                    // Remove the last digit from the integer value
		}
		else if(keyV=='#')                  // Enter key ('#'): finish input
			break;
		}
	return sum;
}

 /*
void ReadNum2(u32 *num,u8 *lastKey)
{
	while(1)
	{
		*lastKey=KeyScan();
		if((*lastKey>='0') && (*lastKey<='9'))
		{
			*num=(*num * 10)+(*lastKey-'0');
			CmdLCD(GOTO_LINE2_POS0);
			U32LCD(*num);
			//delay_s(1);
			while(ColScan()==0);
		}
		else
		{
			if(*lastKey=='C')
			{
				CmdLCD(CLEAR_LCD);
			}
			while(ColScan()==0);
			break;
		}
	}
}
*/

/*
 * Function: ReadNum2
 * Description: Reads a password string of digits from the keypad into 'pass'.
 *              Briefly shows each typed digit on Line 2 of the LCD for 200 ms before
 *              masking it with '*'. Supports 'C' as backspace and any other non-digit key
 *              (such as '#') to terminate and null-terminate the string.
 * Parameters:
 *   pass - Pointer to the character array buffer where the entered password is stored
 */
void ReadNum2(u8 *pass)
{
	u8 key,i=0;
	while(1)
	{
		key=KeyScan();                      // Wait for and read a key press
		while(ColScan()==0);                // Ensure key is released
		if((key>='0')&&(key<='9'))
		{
			pass[i]=key;                    // Store digit character in password buffer
			CmdLCD(GOTO_LINE2_POS0+i);      // Position cursor at current character slot on Line 2
			CharLCD(key);                   // Temporarily show the actual digit typed
			delay_ms(200);                  // Hold digit visible for 200 ms
			CmdLCD(GOTO_LINE2_POS0+i);      // Re-position cursor back to the same slot
			CharLCD('*');                   // Mask the digit with '*' for security
			i++;                            // Advance buffer index
		}
		else if(key=='C')                   // Backspace key ('C'): delete previous character
		{
			CmdLCD(0x10);                   // Shift LCD cursor left by one position
			CharLCD(' ');                   // Clear the '*' on the LCD with a space
		 	CmdLCD(0x10);                   // Move cursor back left
			i--;                            // Decrement buffer index
		}
		else                                // Any other key (e.g., '#' or 'D') finishes entry
		{
			pass[i]='\0';                   // Null-terminate the password string
			break;
		}
	}
}
