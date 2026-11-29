//EINT0_1_.h

void eint0_enable(void);
// Clean and fast ISR
void eint0_isr(void) __irq ;
void eint1_enable(void);
void eint1_isr(void) __irq;
