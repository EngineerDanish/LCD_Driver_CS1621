#include "stdio.h"
#include "stdint.h"
#include "stdbool.h"
#include "inc/tm4c123gh6pm.h"
#include "GPIO.h"
#include "VendorsFiles/B00236A.h"
#include "CustomConfig/Config.h"
#include "LCDDriver/LCD_Driver.h"
#include "SubMenuDisplay/MenuDisp.h"
#include "Menu/Menu.h"

unsigned char tab0[]={
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
};

unsigned char tab0_2[]={
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
};

unsigned char tab0_3[]={
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
};

void clearScreen(){
    Write_Cont_Byte(0,tab0);
    Write_Cont_Byte2(0,tab0_2);
    Write_Cont_Byte3(0,tab0_3);
    Delayms(400);
}

void mainDisplay(){
           BLC_Set();
           Delayms(300);
           BLC_Reset();
           Delayms(300);
           BLC_Set();
           Delayms(300);
           BLC_Reset();
           Delayms(300);
           BLC_Set();
           /////////////////////////////////////////////
           Delayms(400);
           clearScreen();
           int i=0,j=0;
           for(i=0;i<1000;i++){
               DCMainVoltageDisp(i);
               DCVoltageDisp(i);
               DCAmpereDisp(i);
               SolarVoltageDisp(i);
               ACOVoltageDisp(i, Voltage);
               ACIVoltageDisp(i);
               ACIFreqDisp(i);
               ACOFreqDisp(i);
               SolarAmpereDisp(i);
               SolarPowerDisp(i);
               if(i<10){
                   j=i;
               }else if(i<100&&i>9){
                   j = i%10;
               }else if(i<1000&&i>99){
                   j = i%100;
                   j = j%10;
               }
               if(i<250){
                   Battery25  = Enable;
                   Battery50  = Disable;
                   Battery75  = Disable;
                   Battery100 = Disable;
                   Load25     = Enable;
                   Load50     = Disable;
                   Load75     = Disable;
                   Load100    = Disable;
                   DispIcons();
               }else if(i<500 && i>250){
                   Battery25  = Enable;
                   Battery50  = Enable;
                   Battery75  = Disable;
                   Battery100 = Disable;
                   Load25     = Enable;
                   Load50     = Enable;
                   Load75     = Disable;
                   Load100    = Disable;
                   DispIcons();
               }else if(i>500 && i<750){
                   Battery25  = Enable;
                   Battery50  = Enable;
                   Battery75  = Enable;
                   Battery100 = Disable;
                   Load25     = Enable;
                   Load50     = Enable;
                   Load75     = Enable;
                   Load100    = Disable;
                   DispIcons();
               }else if(i>750){
                   Battery25  = Enable;
                   Battery50  = Enable;
                   Battery75  = Enable;
                   Battery100 = Enable;
                   Load25     = Enable;
                   Load50     = Enable;
                   Load75     = Enable;
                   Load100    = Enable;
                   DispIcons();
               }
               DispCount(j, 32);
               DispCount(j, 34);
               DispCount(j, 33);
               DispCount(j, 35);
               DispCount(j, 36);
               DispCount(j, 37);
           }
               displayString(" DASH ");
}

void Led_ON(){
        GPIO_PORTB_DATA_R |= (1 << 1);
}
void Led_OFF(){
        GPIO_PORTB_DATA_R &= ~(1 << 1);
}

void settingsBtn(){
    // switch state

}
void incrBtn(){
    // increment MainMenu/SubMenu option a/c selected state
}
void decrBtn(){
    // decrement MainMenu/SubMenu option a/c selected state
}
void EXTI_GPIOD_Handler(){
    if(GPIO_PORTD_RIS_R & (1<<1)){
        GPIO_PORTD_ICR_R = (1<<1);
        if(GPIO_PORTB_DATA_R & (1<<1)){
            GPIO_PORTB_DATA_R &= ~(1 << 1);
        }else{
            GPIO_PORTB_DATA_R |= (1 << 1);
        }

    }else if(GPIO_PORTD_RIS_R & (1<<2)){
        GPIO_PORTD_ICR_R = (1<<2);
        if(GPIO_PORTE_DATA_R & (1<<4)){
            GPIO_PORTE_DATA_R &= ~(1 << 4);
        }else{
            GPIO_PORTE_DATA_R |= (1 << 4);
        }
    }else if(GPIO_PORTD_RIS_R & (1<<3)){
        GPIO_PORTD_ICR_R = (1<<3);
        if(GPIO_PORTE_DATA_R & (1<<5)){
            GPIO_PORTE_DATA_R &= ~(1 << 5);
        }else{
            GPIO_PORTE_DATA_R |= (1 << 5);
        }
    }
}
void EXTI_GPIOE_Handler(){
    if(GPIO_PORTE_RIS_R & (1<<1)){
        GPIO_PORTE_ICR_R = (1<<1);
        if(GPIO_PORTB_DATA_R & (1<<4)){
            GPIO_PORTB_DATA_R &= ~(1 << 4);
        }else{
            GPIO_PORTB_DATA_R |= (1 << 4);
        }

    }
}
void EnableInterrupt(){
    // Configure interrupt on rising edge for PD1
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
void main(void){
    EnableDigitalGPIO(0, CS1_PIN,   Output);
    EnableDigitalGPIO(0, CS2_PIN,   Output);
    EnableDigitalGPIO(0, CS3_PIN,   Output);
    EnableDigitalGPIO(5, WR_PIN,    Output);
    EnableDigitalGPIO(2, DATA_PIN,  Output);
    EnableDigitalGPIO(1, BLC_PIN,   Output);

    HT1621initial();
    clearScreen();

    EnableDigitalGPIO(Port_B, GPIO_PIN_4, Output);
    EnableDigitalGPIO(Port_B, GPIO_PIN_1, Output);
    EnableDigitalGPIO(Port_E, GPIO_PIN_4, Output);
    EnableDigitalGPIO(Port_E, GPIO_PIN_5, Output);
    EnableDigitalGPIO(Port_D, GPIO_PIN_1, Input);
    EnableDigitalGPIO(Port_D, GPIO_PIN_2, Input);
    EnableDigitalGPIO(Port_D, GPIO_PIN_3, Input);
    EnableDigitalGPIO(Port_E, GPIO_PIN_1, Input);
    EnableInterrupt();

    BLC_Set();
    Delayms(300);
    BLC_Reset();
    Delayms(300);
    BLC_Set();
    Delayms(300);
    BLC_Reset();
    Delayms(300);
    BLC_Set();

    Day_Disp = Disable;
    Year_Disp = Disable;
    Setting = Enable;
    SettingSign = Enable;
    int i=0;
    int j=0;
    while(1)
    {
        for(i=0;i<100;i++)
        {
            for(j=0;j<200;j++)
            {
                if(DisplayMenu(i, j)){
                }else{
                    break;
                }
            }
        }
    }
}
