#include "stdio.h"
#include "stdint.h"
#include "stdbool.h"
#include "inc/tm4c123gh6pm.h"
#include "GPIO.h"
#include "VendorsFiles/B00236A.h"
#include "CustomConfig/Config.h"
#include "LCDDriver/LCD_Driver.h"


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

void main(void)
{
    EnableDigitalGPIO(0, CS1_PIN, Output);
    EnableDigitalGPIO(0, CS2_PIN, Output);
    EnableDigitalGPIO(0, CS3_PIN, Output);
    EnableDigitalGPIO(5, WR_PIN, Output);
    EnableDigitalGPIO(2, DATA_PIN, Output);
    EnableDigitalGPIO(1, BLC_PIN, Output);

    HT1621initial();
    while(1)
    {
        //logic_test();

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
        Write_Cont_Byte(0,tab0);
        Write_Cont_Byte2(0,tab0_2);
        Write_Cont_Byte3(0,tab0_3);
        Delayms(400);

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
}
