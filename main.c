

#include "stdio.h"
#include "stdint.h"
#include "inc/tm4c123gh6pm.h"


void delay(int n)
{
    int i, j;
    for (i = 0; i < n; i++)
        for (j = 0; j < 1000; j++)
            ;  // Delay function
}




/*============================================================================*/
/*
 *  Function    : void SendBitToHT1621(unsigned char nbit, unsigned char n)
 *  Parameters  : nbit,n
 *  Return Value: None
 *  Purpose     : This function OUTPUT the DATA and CLOCK to LCD bit-by-bit.
 *                  [+] nbit -> represents the actual data to be output
 *                  [+] n ->  how many times for loop execute.
 */
void SendBitToHT1621(unsigned char nbit, unsigned char n) {
    uint8_t i=0;
    for (i = 0; i < n; i++) {
        WR_STATE = LOW;

        if (nbit & 0x80) DATA = HIGH;
        else DATA = LOW;

        delay(2);
        WR_STATE = HIGH;
        delay(2);
        nbit <<= 1;
    }
}

/*============================================================================*/
/*
 *  Function        : void write_com(unsigned char cmdcode)
 *  Parameters      : cmdcode
 *  Return Value    : None
 *  Purpose         : This function sends the command code to function
 *                    SendBitToHt1621.
 */
void Write_Command(unsigned char cmdcode) {
    CS_STATE = LOW;
    delay(2);

    SendBitToHT1621(0x80, 4);
    SendBitToHT1621(cmdcode, 8);

    delay(2);
    CS_STATE = HIGH;
   delay(2);
}


void main(void)
{
/*    // Enable the GPIO port F
       SYSCTL_RCGCGPIO_R |= 0x20;  // Enable clock for GPIOF
       GPIO_PORTF_DIR_R |= 0x02;   // Set PF1 (LED) as output
       GPIO_PORTF_DEN_R |= 0x02;   // Enable digital function on PF1

       SYSCTL_RCGCGPIO_R |= 0x30;  // Enable clock for GPIOF
       GPIO_PORTF_DIR_R |= 0x03;   // Set PF1 (LED) as output
       GPIO_PORTF_DEN_R |= 0x03;   // Enable digital function on PF1

       SYSCTL_RCGCGPIO_R |= 0x40;  // Enable clock for GPIOF
       GPIO_PORTF_DIR_R |= 0x04;   // Set PF1 (LED) as output
       GPIO_PORTF_DEN_R |= 0x04;   // Enable digital function on PF1

       while (1)
       {
           GPIO_PORTF_DATA_R |= 0x02;  // Turn on the LED (PF1)
           GPIO_PORTF_DATA_R |= 0x03;  // Turn on the LED (PF2)
           GPIO_PORTF_DATA_R |= 0x04;  // Turn on the LED (PF3)
           delay(50);                  // Delay for a while
           delay(50);                  // Delay for a while
           delay(50);                  // Delay for a while
           GPIO_PORTF_DATA_R &= ~0x03; // Turn off the LED (PF2)
           GPIO_PORTF_DATA_R &= ~0x02; // Turn off the LED (PF1)
           GPIO_PORTF_DATA_R &= ~0x04; // Turn off the LED (PF3)
           delay(50);                  // Delay for a while
           delay(50);                  // Delay for a while
           delay(50);                  // Delay for a while
       }*/
//  return 0;
}



