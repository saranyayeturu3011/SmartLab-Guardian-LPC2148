//EINT0_1_.c
#include "LPC21xx.h"            // Header file for LPC21xx microcontroller registers (PINSEL0, VIC, EXTINT, IOPIN1)
#include "types.h"              // Custom data type definitions
#include "EINT0_1_.h"           // External interrupt function prototypes (eint0_enable, eint1_enable, ISRs)
#include "EINT0_1_defines.h"    // Pin function masks, VIC channel numbers, and buzzer pin macros
#include "delay.h"              // Delay function declarations

volatile int flag=0;            // Shared interrupt flag updated by ISRs (1 for EINT0, 2 for EINT1)

/*
 * Function: eint0_enable
 * Description: Configures pin P0.1 as External Interrupt 0 (EINT0), sets it up as a
 *              falling-edge triggered vectored IRQ in VIC slot 0, and enables the interrupt.
 */
void eint0_enable(void)
{
	// Configure P0.1 pin as EINT0 pin (bits 3:2 in PINSEL0)
	PINSEL0 &= ~(3 << (1*2));               // Clear bits 2 and 3 to reset P0.1 function
	PINSEL0 |=  EINT0_PIN_FUNC;             // Set P0.1 alternate function to EINT0
	
	// Configure Vectored Interrupt Controller (VIC) for EINT0
	// EINT0 uses VIC slot 0; bit 5 enables the vectored IRQ slot
	VICVectCntl0 = (1 << 5) | EINT0_VIC_CHNO;
	VICVectAddr0 = (unsigned)eint0_isr;     // Load address of EINT0 ISR into slot 0

	// Configure External Interrupt mode and polarity
	EXTMODE = (1 << 0);                     // Set EINT0 as edge-sensitive
	//EXTPOLAR &= ~(1<< 0) ;                // Default polarity is 0 (falling-edge triggered)
	EXTINT =(1<<0);                         // Clear any pending EINT0 interrupt flag
	VICIntEnable = (1 << EINT0_VIC_CHNO);   // Enable EINT0 interrupt source in VIC
	//IODIR1 |= 1<<EINT0_STATUS_LED; 
}

/*
 * Function: eint0_isr
 * Description: Interrupt Service Routine for EINT0. Sets the global flag to 1,
 *              clears the EINT0 flag, toggles the status buzzer, and acknowledges the VIC.
 */
void eint0_isr(void) __irq {
    flag = 1;                               // Signal main loop that EINT0 was triggered
    EXTINT = 1 << 0;                        // Clear EINT0 peripheral interrupt flag
    IOPIN1 ^= (1<<EINT1_STATUS_BUZZ);       // Toggle the buzzer pin on Port 1
	delay_s(1);                             // 1-second delay for buzzer alert/debouncing
	VICVectAddr = 0;                        // Dummy write to VICVectAddr to acknowledge end of ISR
}

/*
 * Function: eint1_enable
 * Description: Configures pin P0.3 as External Interrupt 1 (EINT1), sets it up as a
 *              falling-edge triggered vectored IRQ in VIC slot 1, and configures the buzzer pin.
 */
void eint1_enable(void)
{
	// Configure P0.3 as EINT1 (bits 7:6 in PINSEL0)
	PINSEL0 &= ~(3 << 6);                   // Clear bits 6 and 7 to reset P0.3 function
	PINSEL0 |=  EINT1_PIN_FUNC;             // Set P0.3 alternate function to EINT1
	
	// Configure Vectored Interrupt Controller (VIC) for EINT1
	// EINT1 uses VIC slot 1; bit 5 enables the vectored IRQ slot
	VICVectCntl1 = (1 << 5) | EINT1_VIC_CHNO;
	VICVectAddr1 = (unsigned)eint1_isr;     // Load address of EINT1 ISR into slot 1
	
	// Configure External Interrupt mode and polarity
	EXTMODE = (1 << 1);                     // Set EINT1 as edge-sensitive
	//EXTPOLAR &= ~(1<<1);                  // Default polarity is 0 (falling-edge triggered)
	EXTINT =(1<<1);                         // Clear any pending EINT1 interrupt flag
	VICIntEnable = (1 << EINT1_VIC_CHNO);   // Enable EINT1 interrupt source in VIC
	IODIR1 |= 1<<EINT1_STATUS_BUZZ;         // Configure status buzzer pin on Port 1 as output
}

/*
 * Function: eint1_isr
 * Description: Interrupt Service Routine for EINT1. Sets the global flag to 2,
 *              clears the EINT1 peripheral flag, and acknowledges the VIC.
 */
void eint1_isr(void) __irq
{
	flag=2;                                 // Signal main loop that EINT1 was triggered
    // Clear EINT1 interrupt flag
    EXTINT = (1 << 1);

    // Acknowledge VIC (signals hardware that ISR execution is complete)
    VICVectAddr = 0;
}
