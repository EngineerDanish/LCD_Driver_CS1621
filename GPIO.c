/*
 * GPIO.c
 *
 *  Created on: Aug 20, 2024
 *      Author: Danish
 */

#ifndef GPIO_C_
#define GPIO_C_

#include "GPIO.h"
#include "inc/tm4c123gh6pm.h"
#include "stdint.h"




void EXTI_GPIO(uint8_t GPIO_Port, uint8_t GPIO_Pin){
    switch(GPIO_Port){
        case Port_A:
            SYSCTL_RCGCGPIO_R |= 0x01;
                GPIO_PORTF_DIR_R |= (1<<GPIO_Pin);
                GPIO_PORTF_DEN_R |= (1<<GPIO_Pin);
            break;
        case Port_B:
            SYSCTL_RCGCGPIO_R |= 0x02;
                GPIO_PORTF_DIR_R |= (1<<GPIO_Pin);
                GPIO_PORTF_DEN_R |= (1<<GPIO_Pin);
            break;
        case Port_C:
            SYSCTL_RCGCGPIO_R |= 0x04;
                GPIO_PORTF_DIR_R |= (1<<GPIO_Pin);
                GPIO_PORTF_DEN_R |= (1<<GPIO_Pin);
            break;
        case Port_D:
            SYSCTL_RCGCGPIO_R |= 0x08;
                GPIO_PORTF_DIR_R |= (1<<GPIO_Pin);
                GPIO_PORTF_DEN_R |= (1<<GPIO_Pin);
            break;
        case Port_E:
            SYSCTL_RCGCGPIO_R |= 0x10;
                GPIO_PORTF_DIR_R |= (1<<GPIO_Pin);
                GPIO_PORTF_DEN_R |= (1<<GPIO_Pin);
            break;
        case Port_F:
            SYSCTL_RCGCGPIO_R |= 0x20;
                GPIO_PORTF_DIR_R |= (1<<GPIO_Pin);
                GPIO_PORTF_DEN_R |= (1<<GPIO_Pin);
            break;
        default:
            break;
    }
}

void EnableDigitalGPIO(uint8_t GPIO_Port, uint8_t GPIO_Pin, uint8_t Direction){

    switch(GPIO_Port){
        case Port_A:
            SYSCTL_RCGCGPIO_R |= 0x01;
                if(Direction == Output){
                    GPIO_PORTA_DIR_R |= (1<<GPIO_Pin);
                    GPIO_PORTA_DEN_R |= (1<<GPIO_Pin);
                }else if(Direction == Input){
                    GPIO_PORTA_DIR_R &= ~(1<<GPIO_Pin);
                    GPIO_PORTA_DEN_R &= ~(1<<GPIO_Pin);
                }else{

                }
            break;
        case Port_B:
            SYSCTL_RCGCGPIO_R |= 0x02;
                if(Direction == Output){
                    GPIO_PORTB_DIR_R |= (1<<GPIO_Pin);
                    GPIO_PORTB_DEN_R |= (1<<GPIO_Pin);
                }else if(Direction == Input){
                    GPIO_PORTB_DIR_R &= ~(1<<GPIO_Pin);
                    GPIO_PORTB_DEN_R &= ~(1<<GPIO_Pin);
                }else{

                }
            break;
        case Port_C:
            SYSCTL_RCGCGPIO_R |= 0x04;
                if(Direction == Output){
                    GPIO_PORTC_DIR_R |= (1<<GPIO_Pin);
                    GPIO_PORTC_DEN_R |= (1<<GPIO_Pin);
                }else if(Direction == Input){
                    GPIO_PORTC_DIR_R &= ~(1<<GPIO_Pin);
                    GPIO_PORTC_DEN_R &= ~(1<<GPIO_Pin);
                }else{

                }
            break;
        case Port_D:
            SYSCTL_RCGCGPIO_R |= 0x08;
                if(Direction == Output){
                    GPIO_PORTD_DIR_R |= (1<<GPIO_Pin);
                    GPIO_PORTD_DEN_R |= (1<<GPIO_Pin);
                }else if(Direction == Input){
                    GPIO_PORTD_DIR_R &= ~(1<<GPIO_Pin);
                    GPIO_PORTD_DEN_R &= ~(1<<GPIO_Pin);
                }else{

                }
            break;
        case Port_E:
            SYSCTL_RCGCGPIO_R |= 0x10;
                if(Direction == Output){
                    GPIO_PORTE_DIR_R |= (1<<GPIO_Pin);
                    GPIO_PORTE_DEN_R |= (1<<GPIO_Pin);
                }else if(Direction == Input){
                    GPIO_PORTE_DIR_R &= ~(1<<GPIO_Pin);
                    GPIO_PORTE_DEN_R &= ~(1<<GPIO_Pin);
                }else{

                }
            break;
        case Port_F:
            SYSCTL_RCGCGPIO_R |= 0x20;
                if(Direction == Output){
                    GPIO_PORTF_DIR_R |= (1<<GPIO_Pin);
                    GPIO_PORTF_DEN_R |= (1<<GPIO_Pin);
                }else if(Direction == Input){
                    GPIO_PORTF_DIR_R &= ~(1<<GPIO_Pin);
                    GPIO_PORTF_DEN_R &= ~(1<<GPIO_Pin);
                }else{

                }
            break;
        default:
            break;
    }
}

void GPIO_Write(uint8_t GPIO_PORT, uint8_t GPIO_Pin, uint8_t State){



    // Inverting Logic as Level shifter is inverted
    if(State == High){
        State = Low;
    }else if(State == Low){
        State = High;
    }else{

    }


    switch(GPIO_PORT){
    case Port_A:
        if(State == High){
            GPIO_PORTA_DATA_R |= (1<<GPIO_Pin);
        }else if(State == Low){
            GPIO_PORTA_DATA_R &= ~(1<<GPIO_Pin);
        }else{

        }
        break;
    case Port_B:
        if(State == High){
            GPIO_PORTB_DATA_R |= (1<<GPIO_Pin);
        }else if(State == Low){
            GPIO_PORTB_DATA_R &= ~(1<<GPIO_Pin);
        }else{

        }
        break;
    case Port_C:
        if(State == High){
            GPIO_PORTC_DATA_R |= (1<<GPIO_Pin);
        }else if(State == Low){
            GPIO_PORTC_DATA_R &= ~(1<<GPIO_Pin);
        }else{

        }
        break;
    case Port_D:
        if(State == High){
            GPIO_PORTD_DATA_R |= (1<<GPIO_Pin);
        }else if(State == Low){
            GPIO_PORTD_DATA_R &= ~(1<<GPIO_Pin);
        }else{

        }
        break;
    case Port_E:
        if(State == High){
            GPIO_PORTE_DATA_R |= (1<<GPIO_Pin);
        }else if(State == Low){
            GPIO_PORTE_DATA_R &= ~(1<<GPIO_Pin);
        }else{

        }
        break;
    case Port_F:
        if(State == High){
            GPIO_PORTF_DATA_R |= (1<<GPIO_Pin);
        }else if(State == Low){
            GPIO_PORTF_DATA_R &= ~(1<<GPIO_Pin);
        }else{

        }
        break;
    }
}


#endif /* GPIO_C_ */
