#include <LPC21xx.h>            // Header file for LPC21xx microcontroller registers
#include "lcd.h"                // LCD driver function prototypes
#include "rtc.h "               // RTC function declarations and macros
#include "delay.h"              // Microsecond/millisecond delay function declarations (delay_us)
#include "types.h"              // Custom data type definitions (e.g., u32)
#include "lcd_defines.h"        // LCD command macros
#include "defines.h"            // General project macros and bit manipulation helpers
#include "tsop1738.h"           // TSOP1738 IR receiver pin and RC5 timing macros (RC5_PIN, RC5_T, RC5_H, RC5_Q, STEP_US)
#include "Device_status.h"      // Device status handling function prototypes
#include "Device_defines.h"     // Device pin bitmask definitions

//void RTC_Display2(void);

/*================ EDGE / IDLE HELPERS ================*/

/*
 * Function: WaitEdge
 * Description: Polls the IR receiver pin until its logic level changes from 'lvl'
 *              or until the timeout 'max_us' expires. Used to synchronize on mid-bit transitions.
 * Parameters:
 *   lvl    - The starting logic level (0 or 1) to watch for a change from
 *   max_us - Maximum time to wait in microseconds before timing out
 * Returns: 1 if an edge transition occurred within max_us, 0 if timed out.
 */
static unsigned char WaitEdge(unsigned int lvl, unsigned int max_us)
{
    unsigned int t = 0;                 // Elapsed time in us, starts at 0

    while(t < max_us)                   // Keep checking until the time limit is reached
    {
        if(RC5_PIN != lvl)              // Has the pin level changed from the starting level?
            return 1;                   // Yes: edge found, report success
        delay_us(STEP_US);              // No: wait one polling step (20 us)
        t += STEP_US;                   // Add the step to the elapsed time
    }
    return 0;                           // Time ran out with no edge: report failure
}

/*
 * Function: WaitIdle
 * Description: Blocks until the IR receiver output stays continuously HIGH (idle)
 *              for 4000 microseconds (4 ms), ensuring the current RC5 frame has ended
 *              before listening for a new one.
 */
static void WaitIdle(void)
{
    unsigned int t = 0;                 // Time the line has been continuously HIGH

    while(t < 4000)                     // Loop until HIGH has lasted 4000 us
    {
        if(RC5_PIN == 0)                // Is the line LOW (IR burst still present)?
            t = 0;                      // Yes: restart the idle timer
        else                            // Line is HIGH
            t += STEP_US;               // Add one step to the idle time
        delay_us(STEP_US);              // Wait one polling step before checking again
    }
}

/*================ DUPLICATE FILTER =================*/

unsigned int last_address = 0;          // Address of the last accepted frame
unsigned int last_command = 0;          // Command of the last accepted frame
unsigned int last_toggle  = 0;          // Toggle bit of the last accepted frame
unsigned char previous_key_valid = 0;   // Flag: 1 once a frame has been stored

/*================ RC5 RECEIVE ================*/

/*
 * Function: RC5_Receive
 * Description: Decodes a 14-bit Philips RC5 Manchester-encoded IR frame starting
 *              immediately after the first falling edge (middle of start bit S1).
 *              Extracts the toggle bit, 5-bit device address, and 6-bit command.
 * Parameters:
 *   address - Pointer to store the decoded 5-bit RC5 address
 *   command - Pointer to store the decoded 6-bit RC5 command
 *   toggle  - Pointer to store the decoded 1-bit toggle flag
 * Returns: 1 if a valid RC5 frame was decoded, 0 if framing/timing error occurred.
 */
unsigned char RC5_Receive(unsigned int *address,   // Output: 5-bit address
                          unsigned int *command,   // Output: 6-bit command
                          unsigned int *toggle)    // Output: toggle bit
{
    unsigned int data = 1;              // Frame data, starts with the start bit S1 = 1
    unsigned int i, lvl;                // i = bit counter, lvl = pin level before an edge

    delay_us(RC5_T - RC5_Q);            // Move from mid S1 to 0.75T, inside the first half of the next bit

    for(i = 0; i < 13; i++)             // Receive the remaining 13 bits (S2, toggle, 5 address, 6 command)
    {
        lvl = RC5_PIN;                  // Remember the current pin level

        if(!WaitEdge(lvl, RC5_T))       // Wait for the mid-bit transition (resync point)
            return 0;                   // No edge within one bit time: bad frame, give up

        delay_us(RC5_Q);                // Wait a quarter bit after the edge, into the stable second half

        if(RC5_PIN == 0)                // Sample the pin: LOW means 1 (TSOP output is inverted)
            data = (data << 1) | 1;     // Shift data left and add a 1
        else                            // Pin is HIGH, so the bit is 0
            data = (data << 1);         // Shift data left and add a 0

        delay_us(RC5_H);                // Wait half a bit to reach 0.75T of the next bit
    }

    if(((data >> 12) & 1) != 1)         // Check the second start bit S2 (bit 12), must be 1
        return 0;                       // Invalid start bit: reject the frame

    *toggle  = (data >> 11) & 1;        // Extract the toggle bit (bit 11)
    *address = (data >> 6)  & 0x1F;     // Extract the 5 address bits (bits 10-6)
    *command =  data        & 0x3F;     // Extract the 6 command bits (bits 5-0)
    return 1;                           // Report that a valid frame was received
}

/*
 * Function: readrc5
 * Description: Non-blocking wrapper that checks if an IR signal has started (RC5_PIN == 0),
 *              decodes the RC5 frame, updates the duplicate-key filter state, and waits
 *              for the bus to go idle before returning.
 * Parameters:
 *   address - Pointer to receive the decoded 5-bit address
 *   command - Pointer to receive the decoded 6-bit command
 *   toggle  - Pointer to receive the decoded toggle bit
 * Returns: 1 if an IR start edge was detected and processed, 0 if the IR line was idle.
 */
int readrc5(u32 *address,u32 *command,u32 *toggle)
{
        if(RC5_PIN==0)                  // Check if the TSOP1738 output pulled LOW (start of IR frame)
        {    
            if(RC5_Receive(address,command,toggle))   // Decode one frame; true if it was valid
            {
                // Check if this frame is a new key press rather than a held-button repeat
                if(!(previous_key_valid &&          // Was there a previous key AND...
                     (*address==last_address)&&     // ...same address AND...
                     (*command == last_command)&&     // ...same command AND...
                     (*toggle  == last_toggle)))       // ...same toggle? If so it is a repeat, so skip it
                {
                    last_address = *address;        // Save this address for the next comparison
                    last_command = *command;        // Save this command for the next comparison
                    last_toggle  = *toggle;         // Save this toggle bit for the next comparison
                    previous_key_valid = 1;         // Mark that a stored key now exists
                }
            }
            WaitIdle();                 // Wait until the line is HIGH for 4 ms so the same frame is not decoded twice
            return 1;                   // Indicate that an IR frame was processed
        }
        return 0;                       // No IR signal detected
}
