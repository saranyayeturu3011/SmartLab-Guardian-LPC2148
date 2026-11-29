#include "types.h"              // Custom data type definitions (e.g., u32)

/*
 * Function: delay_us
 * Description: Generates an approximate blocking delay in microseconds using a software
 *              decrement loop calibrated for a 60 MHz CPU clock (CCLK) on the LPC21xx
 *              (12 loop iterations ˜ 1 microsecond).
 * Parameters:
 *   dly_Us - Number of microseconds to delay
 */
void delay_us(u32 dly_Us)
{
	// Multiply microseconds by 12 and count down to zero
	for (dly_Us*=12;dly_Us>0;dly_Us--);
}

/*
 * Function: delay_ms
 * Description: Generates an approximate blocking delay in milliseconds using a software
 *              decrement loop calibrated for a 60 MHz CPU clock (CCLK) on the LPC21xx
 *              (12,000 loop iterations ˜ 1 millisecond).
 * Parameters:
 *   dly_Ms - Number of milliseconds to delay
 */
void delay_ms(u32 dly_Ms)
{
	// Multiply milliseconds by 12,000 and count down to zero
	for (dly_Ms*=12000;dly_Ms>0;dly_Ms--);
}

/*
 * Function: delay_s
 * Description: Generates an approximate blocking delay in seconds using a software
 *              decrement loop calibrated for a 60 MHz CPU clock (CCLK) on the LPC21xx
 *              (12,000,000 loop iterations ˜ 1 second).
 * Parameters:
 *   dly_S - Number of seconds to delay
 */
void delay_s(u32 dly_S)
{
	// Multiply seconds by 12,000,000 and count down to zero
	for (dly_S*=12000000;dly_S>0;dly_S--);
}
