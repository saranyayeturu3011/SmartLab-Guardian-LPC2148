//tsop1738.h
void tsop1738_(void);
//static void WaitIdle(void);
unsigned char RC5_Receive(unsigned int *,   // Output: 5-bit address
                          unsigned int *,   // Output: 6-bit command
                          unsigned int *);    // Output: toggle bit
void DeviceControl(u32 command);
int readrc5(u32 *,u32 *,u32 *);
