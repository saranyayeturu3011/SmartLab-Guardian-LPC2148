//lcd.c
#include<LPC21xx.h>             // Header file for LPC21xx microcontroller registers (IOPIN0, IODIR0, IOSET0, IOCLR0)
#include "lcd_defines.h"        // LCD pin bit positions and HD44780 command macros
#include"defines.h"             // Bit manipulation helper macros (WRITEBYTE)
#include "types.h"              // Custom data type definitions (u8, u32, s8, s32, f32)
#include "delay.h"              // Microsecond and millisecond delay function declarations

/*
 * Function: WriteLCD
 * Description: Sends a single 8-bit byte (either command or data) to the LCD data bus
 *              and generates an Enable (EN) high-to-low pulse to latch it into the LCD controller.
 * Parameters:
 *   byte - 8-bit value to place on the D0-D7 data pins
 */
void WriteLCD(u8 byte)
{
	//select write operation (RW = 0)
	IOCLR0=1<<LCD_RW;
	//place any byte on data pins d0-d7
	WRITEBYTE(IOPIN0,LCD_DATA,byte);
	//provide high to low pulse for latching
	IOSET0=1<<LCD_EN;           // Set EN pin HIGH
	delay_us(1);                // Hold EN HIGH for at least 1 microsecond
	IOCLR0=1<<LCD_EN;           // Clear EN pin LOW to latch the byte on the falling edge
	//delay between bytes to allow LCD controller execution time
	delay_ms(2);
}

/*
 * Function: CmdLCD
 * Description: Sends an instruction/command byte to the LCD command register (RS = 0).
 * Parameters:
 *   cmd - HD44780 command opcode (e.g., CLEAR_LCD, GOTO_LINE1_POS0)
 */
void CmdLCD(u8 cmd)
{	
	IOCLR0=1<<LCD_RS;           //select cmd reg (RS = 0)
	WriteLCD(cmd);              //write cmds via reg
}

/*
 * Function: InitLCD
 * Description: Configures the LPC21xx GPIO pins connected to the LCD as outputs and
 *              executes the standard HD44780 power-on initialization sequence for 8-bit, 2-line mode.
 */
void InitLCD(void)
{
	//config gpio pins connect to lcd (D0-D7, RS, RW, EN) as output
	IODIR0=((0xFF<<LCD_DATA)|(1<<LCD_RS)|(1<<LCD_RW)|(1<<LCD_EN));
	//power on delay (>15ms after VCC rises to 4.5V)
	delay_ms(15);
	CmdLCD(0x30);               // First function set reset command (8-bit interface)
	delay_ms(4);
	delay_us(100);              // Wait >4.1ms before second reset command
	CmdLCD(0x30);               // Second function set reset command
	delay_us(100);              // Wait >100us before third reset command
	CmdLCD(0x30);               // Third function set reset command
	CmdLCD(MODE_8bit_2line);    // Configure LCD for 8-bit data bus, 2 display lines, 5x7 font
	CmdLCD(DSP_ON_CUR_OFF);     // Turn display ON and cursor OFF
	CmdLCD(CLEAR_LCD);          // Clear display screen and return cursor home
	CmdLCD(SHIFT_CUR_RIGHT);    // Set entry mode to auto-increment cursor to the right
}

/*
 * Function: CharLCD
 * Description: Writes a single ASCII character (or CGRAM custom character index 0-7)
 *              to the LCD data register (RS = 1) to display it at the current cursor position.
 * Parameters:
 *   asciival - ASCII code or CGRAM character slot (0-7)
 */
void CharLCD(u8 asciival)
{
	//select data reg (RS = 1)
	IOSET0=1<<LCD_RS;
	//write to ddram/display screen via reg
	WriteLCD(asciival);
}

/*
 * Function: StrLCD
 * Description: Displays a null-terminated ASCII string on the LCD starting at the current cursor position.
 * Parameters:
 *   s - Pointer to the null-terminated character string
 */
void StrLCD(s8 *s)
{
	while(*s)                   // Loop until null terminator ('\0') is reached
		CharLCD(*s++);          // Display current character and advance pointer
}

/*
 * Function: U32LCD
 * Description: Converts an unsigned 32-bit integer into ASCII digits and displays it on the LCD.
 * Parameters:
 *   n - Unsigned 32-bit integer to display
 */
void U32LCD(u32 n)
{
	s32 i=0;
	u8 a[10];                   // Temporary buffer to hold extracted digits in reverse order
	if(n==0)
	{
		CharLCD('0');           // Handle zero directly
	}
	else
	{
		// Extract digits from least significant to most significant
		while(n>0)
		{	
			a[i++]=(n%10)+48;   // Convert digit to ASCII ('0' = 48) and store
			n/=10;
		}
		// Print digits in reverse order (most significant first)
		for(--i;i>=0;i--)
		{	
			CharLCD(a[i]);
		}
	}
}

/*
 * Function: S32LCD
 * Description: Displays a signed 32-bit integer on the LCD, printing a '-' sign if negative.
 * Parameters:
 *   n - Signed 32-bit integer to display
 */
void S32LCD(s32 n)
{
	if (n<0)
	{
		CharLCD('-');           // Print negative sign
		n=-n;                   // Convert number to positive magnitude
	}
	U32LCD(n);                  // Display magnitude using unsigned helper
}

/*
 * Function: F32LCD
 * Description: Displays a floating-point number on the LCD with a specified number of decimal places.
 * Parameters:
 *   fn  - Floating-point number to display
 *   nDp - Number of digits to display after the decimal point
 */
void F32LCD(f32 fn,u8 nDp)
{
	u32 n,i;
	if (fn<0.0)
	{
		CharLCD('-');           // Print negative sign for negative floats
		fn=-fn;                 // Convert to positive value
	}
	n=fn;                       // Extract integer part
	U32LCD(n);                  // Display integer part
	CharLCD('.');               // Display decimal point
	
	// Extract and print each fractional digit one by one
	for(i=0;i<nDp;i++)
	{
		fn=(fn-n)*10;           // Shift next decimal digit into the units place
		n=fn;                   // Extract the integer digit
		CharLCD(n+48);          // Convert digit to ASCII and display
	}
}

/*
 * Function: BuildCGRAM
 * Description: Loads custom character pixel bitmap bytes into the LCD's Character Generator RAM (CGRAM)
 *              and returns the address pointer back to Display Data RAM (DDRAM).
 * Parameters:
 *   p      - Pointer to the array containing custom character row patterns (8 bytes per character)
 *   nBytes - Total number of pattern bytes to write into CGRAM
 */
void BuildCGRAM(u8 *p,u8 nBytes)
{
	u32 i;
	CmdLCD(GOTO_CGRAM_START);   // Set LCD address counter to start of CGRAM (0x40)
	IOCLR0=1<<LCD_RW;           // Select write operation (RW = 0)
	IOSET0=1<<LCD_RS;           // Select data register (RS = 1) to write pattern bytes
	for(i=0;i<nBytes;i++)
	{
		//write to cgram via data reg
		WriteLCD(p[i]);
	}
	//return back ddram so subsequent CharLCD calls write to the visible screen
	CmdLCD(GOTO_LINE1_POS0);
}
