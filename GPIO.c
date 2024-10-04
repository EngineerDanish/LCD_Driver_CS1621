/**
 * @file GPIO.c
 * @brief GPIO configuration and control for TM4C123 microcontroller.
 *
 * This file provides functions to manage GPIO operations including enabling
 * external interrupts, configuring digital input/output pins, and handling
 * interrupts for specific GPIO ports. It supports operations for ports A to F.
 *
 * @date Created on: Aug 20, 2024
 * @author Danish
 */

#ifndef GPIO_C_
#define GPIO_C_

#include "GPIO.h"
#include "inc/tm4c123gh6pm.h"
#include "stdint.h"
#include "CustomConfig/Config.h"
#include "Menu/Menu.h"


/*
 * @brief EXTI_GPIO() is used for enabling external interrupt at a specific port and pin
 * @param  GPIO_PORT    : Port Number (A-F)
 * @param  GPIO_Pin     : Pin Number  (0-8)
 * @return Null
*/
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
/*
 * @brief EnableDigitalGPIO() is used for enabling specific pin and port as Digital Input or output depending upon the direction selected
 * @param  GPIO_PORT    : Port Number (A-F)
 * @param  GPIO_Pin     : Pin Number  (0-8)
 * @param  Direction    : status      (0: Input - 1: Output)
 * @return Null
*/
void EnableDigitalGPIO(uint8_t GPIO_Port, uint8_t GPIO_Pin, uint8_t Direction){

    switch(GPIO_Port){
        case Port_A:
            SYSCTL_RCGCGPIO_R |= 0x01;
            Delayms(10);
            GPIO_PORTA_DEN_R |= (1<<GPIO_Pin);
                if(Direction == Output){
                    GPIO_PORTA_DIR_R |= (1<<GPIO_Pin);
                }else if(Direction == Input){
                    GPIO_PORTA_DIR_R &= ~(1<<GPIO_Pin);
                }else{

                }
            break;
        case Port_B:
            SYSCTL_RCGCGPIO_R |= 0x02;
            Delayms(10);
            GPIO_PORTB_DEN_R |= (1<<GPIO_Pin);
                if(Direction == Output){
                    GPIO_PORTB_DIR_R |= (1<<GPIO_Pin);
                }else if(Direction == Input){
                    GPIO_PORTB_DIR_R &= ~(1<<GPIO_Pin);
                }else{

                }
            break;
        case Port_C:
            SYSCTL_RCGCGPIO_R |= 0x04;
            Delayms(10);
            GPIO_PORTC_DEN_R |= (1<<GPIO_Pin);
                if(Direction == Output){
                    GPIO_PORTC_DIR_R |= (1<<GPIO_Pin);
                }else if(Direction == Input){
                    GPIO_PORTC_DIR_R &= ~(1<<GPIO_Pin);
                }else{

                }
            break;
        case Port_D:
            SYSCTL_RCGCGPIO_R |= 0x08;
            Delayms(10);
            GPIO_PORTD_DEN_R |= (1<<GPIO_Pin);
                if(Direction == Output){
                    GPIO_PORTD_DIR_R |= (1<<GPIO_Pin);
                }else if(Direction == Input){
                    GPIO_PORTD_DIR_R &= ~(1<<GPIO_Pin);
                }else{

                }
            break;
        case Port_E:
            SYSCTL_RCGCGPIO_R |= 0x10;
            Delayms(10);
            GPIO_PORTE_DEN_R |= (1<<GPIO_Pin);
                if(Direction == Output){
                    GPIO_PORTE_DIR_R |= (1<<GPIO_Pin);
                }else if(Direction == Input){
                    GPIO_PORTE_DIR_R &= ~(1<<GPIO_Pin);
                }else{

                }
            break;
        case Port_F:
            SYSCTL_RCGCGPIO_R |= 0x20;
            Delayms(10);
            GPIO_PORTF_DEN_R |= (1<<GPIO_Pin);
                if(Direction == Output){
                    GPIO_PORTF_DIR_R |= (1<<GPIO_Pin);
                }else if(Direction == Input){
                    GPIO_PORTF_DIR_R &= ~(1<<GPIO_Pin);
                }else{

                }
            break;
        default:
            break;
    }
}



/*
 * @brief GPIO_Write() is used for combining displayed and selected data of menu and store that in EEPROM at indx offset
 * @param  GPIO_PORT: Port Number (A-F)
 * @param  GPIO_PORT: Pin Number  (0-8)
 * @param  GPIO_PORT: State       (High - Low)
 * @return Null
*/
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

/*
 * @brief EnableInterrupt() is used for enabling interrupt at specific port (D and E) used after GPIOInit()
 * @param  Null
 * @return Null
*/
void EnableInterrupt(void){

    GPIO_PORTD_AFSEL_R  &=  ~(1 << 1);
    GPIO_PORTD_IS_R     &=  ~(1 << 1);
    GPIO_PORTD_IBE_R    &=  ~(1 << 1);
    GPIO_PORTD_IEV_R    |=   (1 << 1);
    GPIO_PORTD_IM_R     |=   (1 << 1);
    GPIO_PORTD_PDR_R    |=   (1 << 1);

    GPIO_PORTD_AFSEL_R  &=  ~(1 << 2);
    GPIO_PORTD_IS_R     &=  ~(1 << 2);
    GPIO_PORTD_IBE_R    &=  ~(1 << 2);
    GPIO_PORTD_IEV_R    |=   (1 << 2);
    GPIO_PORTD_IM_R     |=   (1 << 2);
    GPIO_PORTD_PDR_R    |=   (1 << 2);

    GPIO_PORTD_AFSEL_R  &=  ~(1 << 3);
    GPIO_PORTD_IS_R     &=  ~(1 << 3);
    GPIO_PORTD_IBE_R    &=  ~(1 << 3);
    GPIO_PORTD_IEV_R    |=   (1 << 3);
    GPIO_PORTD_IM_R     |=   (1 << 3);
    GPIO_PORTD_PDR_R    |=   (1 << 3);

    GPIO_PORTE_AFSEL_R  &=  ~(1 << 1);
    GPIO_PORTE_IS_R     &=  ~(1 << 1);
    GPIO_PORTE_IBE_R    &=  ~(1 << 1);
    GPIO_PORTE_IEV_R    |=   (1 << 1);
    GPIO_PORTE_IM_R     |=   (1 << 1);
    GPIO_PORTE_PDR_R    |=   (1 << 1);

    NVIC_EN0_R |= (1 << 3);                // IRQ3 for Port D
    NVIC_EN0_R |= (1 << 4);                // IRQ4 for Port D

}
/*
 * @brief EXTI_GPIOD_Handler() is used for handling interrupt of port D
 * handling three Buttons of Touch panel one is use to handle settingBtn other two are use for increment and decrement handling
 * @return Null
*/
void EXTI_GPIOD_Handler(){
    if(GPIO_PORTD_RIS_R & (1<<1)){
        GPIO_PORTD_ICR_R = (1<<1);
        if(DispState == MenuDisp){
            settingsBtn(MenuState);
        }
    }else if(GPIO_PORTD_RIS_R & (1<<2)){
        GPIO_PORTD_ICR_R = (1<<2);
        if(DispState == MenuDisp){
            if(GPIO_PORTE_DATA_R & (1<<4)){
                GPIO_PORTE_DATA_R &= ~(1 << 4);
            }else{
                GPIO_PORTE_DATA_R |= (1 << 4);
            }
            incrBtn();
        }
    }else if(GPIO_PORTD_RIS_R & (1<<3)){
        GPIO_PORTD_ICR_R = (1<<3);
        if(DispState == MenuDisp){
            if(GPIO_PORTE_DATA_R & (1<<5)){
                GPIO_PORTE_DATA_R &= ~(1 << 5);
            }else{
                GPIO_PORTE_DATA_R |= (1 << 5);
            }
            decrBtn();
        }
    }
}
/*
 * @brief EXTI_GPIOE_Handler() is used for handling interrupt of port E
 * handling one Button of Touch panel which is use to handle Display switch like from main menu to sub menu and vice versa
 * @return Null
*/
void EXTI_GPIOE_Handler(){
    if(GPIO_PORTE_RIS_R & (1<<1)){
        GPIO_PORTE_ICR_R = (1<<1);
        switchDisp();
    }
}
#endif /* GPIO_C_ */
