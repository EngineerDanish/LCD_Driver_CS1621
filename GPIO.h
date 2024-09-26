/*
 * GPIO.h
 *
 *  Created on: Aug 20, 2024
 *      Author: Danish
 */

#ifndef GPIO_H_
#define GPIO_H_
#include "stdint.h"



/*LCD Initialization Defines*/
#define BIAS_11    0x50    // LCD 1/3 Bias State.
#define BIAS_12    0x48    // LCD 1/3 Bias State.
#define BIAS_13    0x40    // LCD 1/3 Bias State.


#define BIAS_21    0x52    // LCD 1/3 Bias State.
#define BIAS_22    0x4A    // LCD 1/3 Bias State.
#define BIAS_23    0x42    // LCD 1/3 Bias State.


#define BIAS_33    0x29    // LCD 1/3 Bias State.




#define SYSTEN  0x02    // Turn ON System Oscillator.
#define RC256   0x30    // The System Clock is an ON-CHIP Oscillator.
#define SYSDIS  0x00    // Turn OFF System Oscillator.
#define LCDON   0x06    // TURN ON LCD Bias generator.
#define LCDOFF   0x04    // TURN OFF LCD Bias generator.





enum {
    Port_A =0,
    Port_B,
    Port_C,
    Port_D,
    Port_E,
    Port_F
}Port;

enum {
    Input = 0,
    Output
}Direction;

enum {
    Low = 0,
    High
}State;

enum {
    GPIO_PIN_0 = 0,
    GPIO_PIN_1,
    GPIO_PIN_2,
    GPIO_PIN_3,
    GPIO_PIN_4,
    GPIO_PIN_5,
    GPIO_PIN_6,
    GPIO_PIN_7
}GPIO_PIN;

void EnableDigitalGPIO(uint8_t GPIO_Port, uint8_t GPIO_Pin, uint8_t Direction);
void GPIO_Write(uint8_t GPIO_PORT, uint8_t GPIO_Pin, uint8_t State);
void EnableInterrupt(void);
#endif /* GPIO_H_ */
