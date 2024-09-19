/*
 * Config.c
 *
 *  Created on: Aug 30, 2024
 *      Author: Danish
 */


#include "GPIO.h"
#include "Config.h"
#include "inc/tm4c123gh6pm.h"


#define CS123_H     (GPIO_PORTA_DATA_R |=   0x1C)
#define CS123_L     GPIO_PORTA_DATA_R  &= ~(0x1C)



#define CS1_Port    Port_A
#define CS1_Pin     GPIO_PIN_2
#define CS1_H       (GPIO_PORTA_DATA_R |= (1<<CS1_Pin))
#define CS1_L       GPIO_PORTA_DATA_R &= ~(1<<CS1_Pin)

#define CS2_Port    Port_A
#define CS2_Pin     GPIO_PIN_3
#define CS2_H       (GPIO_PORTA_DATA_R |= (1<<CS2_Pin))
#define CS2_L       GPIO_PORTA_DATA_R &= ~(1<<CS2_Pin)

#define CS3_Port    Port_A
#define CS3_Pin     GPIO_PIN_4
#define CS3_H       (GPIO_PORTA_DATA_R |= (1<<CS3_Pin))
#define CS3_L       GPIO_PORTA_DATA_R &= ~(1<<CS3_Pin)

#define WR_Port     Port_F
#define WR_Pin      GPIO_PIN_4
#define WR_H        (GPIO_PORTF_DATA_R |= (1<<WR_Pin))
#define WR_L        GPIO_PORTF_DATA_R &= ~(1<<WR_Pin)

#define Data_Port   Port_C
#define Data_Pin    GPIO_PIN_7
#define Data_H      GPIO_PORTC_DATA_R |= (1<<Data_Pin)
#define Data_L      GPIO_PORTC_DATA_R &= ~(1<<Data_Pin)


#define LCD_BACKLIGHT_PORT  Port_B
#define LCD_BACKLIGHT_Pin   GPIO_PIN_6
#define LCD_BACKLIGHT_H     GPIO_PORTB_DATA_R |= (1<<LCD_BACKLIGHT_Pin)
#define LCD_BACKLIGHT_L     GPIO_PORTB_DATA_R &= ~(1<<LCD_BACKLIGHT_Pin)



void delay(int n)
{
    int i, j;
    for (i = 0; i < n; i++)
        for (j = 0; j < 14; j++)
            ;  // Delay function
}

void Delayms(unsigned int ms)
{
    unsigned char us,usn;
    while(ms!=0)
    {
        usn = 4;    //for 24M
        while(usn!=0)
        {
            us=0xf6;
            while (us!=0){us--;};
            usn--;
        }
        ms--;
    }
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
        GPIO_Write(WR_Port, WR_Pin, Low);

            if (nbit & 0x80){
                GPIO_Write(Data_Port, Data_Pin, High);
            } else{
                GPIO_Write(Data_Port, Data_Pin, Low);
            }

        GPIO_Write(WR_Port, WR_Pin, High);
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
/*void Write_Command(unsigned char cmdcode) {

    GPIO_Write(CS1_Port, CS1_Pin, Low);

        SendBitToHT1621(0x80, 3);
        SendBitToHT1621(cmdcode, 8);

    GPIO_Write(CS1_Port, CS1_Pin, High);

    GPIO_Write(CS2_Port, CS2_Pin, Low);

        SendBitToHT1621(0x80, 3);
        SendBitToHT1621(cmdcode, 8);

    GPIO_Write(CS2_Port, CS2_Pin, High);

    GPIO_Write(CS3_Port, CS3_Pin, Low);

        SendBitToHT1621(0x80, 3);
        SendBitToHT1621(cmdcode, 8);

    GPIO_Write(CS3_Port, CS3_Pin, High);
}*/




/*============================================================================*/
/*
 *  Function        : void init_lcd()
 *  Parameters      : None
 *  Return Value    : None
 *  Purpose         : This function Initialize the LCD whenever the system
 *                    start-up. Initialization is necessary in order to display
 *                    characters on LCD Screen.
 *                  [+] SYSTEN  -> send 1000-00000010
 *                  [+] RC256   -> send 1000-00110000
 *                  [+] BIAS    -> send 1000-01010010
 *                  [+] LCDON   -> send 1000-00000110
 */
void LCD_Initialize(void) {

/*
    Write_Command(RC256);           // The System Clock is an ON-CHIP Oscillator.
    Write_Command(BIAS_33);         // LCD 1/3 Bias State.
    Write_Command(SYSTEN);          // Turn ON System Oscillator
    Write_Command(LCDON);           // TURN ON LCD Bias generator.
*/

}

/*============================================================================*/
/*
 *  Function    : void seg_display(unsigned char data, unsigned char address)
 *  Parameters  : data, address
 *  Return Value: None
 *  Purpose     : This function gets the Address and Data, set the CS to LOW,
 *                  First send Write ID (0xA0)
 *                  Then send Address, Address has 6-bits, send (address,6)
 *                  Then send Data, Data has 4-bits, send (data,4)
 *                  After this set CS signal to HIGH
 */
void Update_LCD(unsigned char data, unsigned char address) {

    address <<= 2;
    GPIO_Write(CS1_Port, CS1_Pin, Low);
//    GPIO_Write(CS2_Port, CS2_Pin, Low);
//    GPIO_Write(CS3_Port, CS3_Pin, Low);

    delay(2);

    SendBitToHT1621(0xA0, 3);       // Write ID
    SendBitToHT1621(address, 6);    // Address
    SendBitToHT1621(data, 4);       // Data

//    CS_STATE = HIGH;
    GPIO_Write(CS1_Port, CS1_Pin, High);
//    GPIO_Write(CS2_Port, CS2_Pin, High);
//    GPIO_Write(CS3_Port, CS3_Pin, High);
    delay(2);
}


/*============================================================================*/
/*
 *  Function    : void seg_display(unsigned char data, unsigned char address)
 *  Parameters  : data, address
 *  Return Value: None
 *  Purpose     : This function gets the Address and Data, set the CS to LOW,
 *                  First send Write ID (0xA0)
 *                  Then send Address, Address has 6-bits, send (address,6)
 *                  Then send Data, Data has 4-bits, send (data,4)
 *                  After this set CS signal to HIGH
 */
void LCDSendData(unsigned char data) {


    GPIO_Write(CS1_Port, CS1_Pin, Low);
    GPIO_Write(CS2_Port, CS2_Pin, Low);
    GPIO_Write(CS3_Port, CS3_Pin, Low);

    delay(2);

    SendBitToHT1621(data, 8);       // Data


    GPIO_Write(CS1_Port, CS1_Pin, High);
    GPIO_Write(CS2_Port, CS2_Pin, High);
    GPIO_Write(CS3_Port, CS3_Pin, High);
    delay(2);
}

uint8_t DataArray1[] = {0xF,0x7,0xF,0xF,0xF,0xF,0xF,0xF,0x7,0xF,0x7,0xF,0x7,0xF,0xF,0xF,0xF,0x7,0x7,0xF,0x7,0x7,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0x1,0x2,0x4,0x8,0xB,0xB,0xF,0xF,0xF,0xF,0xE,0xF,0xF,0xE,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xE,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0x0,0x8,0x4,0x2,0x1,0x8,0x4,0x2,0x1,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF};
uint8_t LCD_Data[] = {0xF7,0xFF,0xFF,0xFF,0xFF,0xFF,0xEF,0xFF,0xFF,0xFF,
                      0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
                      0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
                      0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
                      0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
                      0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
                      0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
                      0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
                      0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
                      0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
                      0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
                      0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
                      0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
                      0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
                      0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
                      0xFF,0xFF,0xFE,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
                      0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFD,
                      0xFF,0xFF,0xFF,0x7F,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
                      0xFF,0xFF,0xFB,0xFF,0xFF,0xFF,0xDF,0xFF,0x7F,0xFF,
                      0xFF,0xFD,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
                      0xF7,0xFB,0xFF,0xFD,0xFF,0xF3,0xFF,0xFE,0xFF,0xFF,
                      0xFF,0xFF,0xEF,0xFF,0xFF,0xFF,0xF7,0xFF,0xFF,0xFF,
                      0xFF,0xFF,0xDF,0x7F,0xF7,0xFF,0xFF,0xBF,0xFF,0xEF,
                      0xBF,0xFF,0xFD,0xFF,0xFF,0xFE,0xF7,0x7F,0xFF,0xEF,
                      0xFF,0xFB,0xFE,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
                      0x6F,0xBF,0xDF,0xFF,0xFF,0xBF};
/*
uint8_t DataArray2[] = {0xB,0xB,0xF,0xF,0xF,0xF,0xE,0xF,0xF,0xE,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xE,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0x0,0x8,0x4,0x2,0x1};
uint8_t DataArray3[] = {0x8,0x4,0x2,0x1,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF};
*/
void Write_1621(uint8_t addr, uint8_t sdata) {
    addr <<= 2;
    GPIO_Write(CS1_Port, CS1_Pin, Low);
    GPIO_Write(CS2_Port, CS2_Pin, Low);
    GPIO_Write(CS3_Port, CS3_Pin, Low);
    SendBitToHT1621(0xa0, 3);
    SendBitToHT1621(addr, 6);
    SendBitToHT1621(sdata, 4);
    GPIO_Write(CS1_Port, CS1_Pin, High);
    GPIO_Write(CS2_Port, CS2_Pin, High);
    GPIO_Write(CS3_Port, CS3_Pin, High);
}

void HT1621_all_off(uint8_t num) {
    uint8_t i;
    uint8_t addr = 0;
    for (i = 0; i < num; i++) {
        Write_1621(addr, 0x00);
        addr += 2;
    }
}

void HT1621_all_on(uint8_t num) {
    uint8_t i;
    uint8_t addr = 0;
    for (i = 0; i < num; i++) {
        Write_1621(addr, 0xff);
        addr += 2;
    }
}

uint16_t Data1[] = {0x0852,0x0830,0x080A,0x08FF,0x08FF,0x08FF};
uint8_t Data2[] = {0x2,0x8,0x1,
                    0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,
                    0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,
                    0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,
                    0xF,0xF};

uint8_t Data3[] = {0x5,0xf,
                    0x7,0xF,0xF,0xF,0xF,0xF,0xF,0x7,0xF,0x7,
                    0xF,0x7,0xF,0xF,0xF,0xF,0x7,0x7,0xF,0x7,
                    0x7,0xF,0xF,0xF,0xF,0xF,0xf,0xf,0xf,0xf,
                    0xf,0x1,0x2,0x4,0x8};
uint8_t Data4[] = {0x5,0xB,
                    0xB,0xF,0xF,0xF,0xF,0xE,0xF,0xF,0xE,0xF,
                    0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,
                    0xF,0xE,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,
                    0x0,0x8,0x4,0x2,0x1};
uint8_t Data5[] = {0x5,0x8,
                    0x4,0x2,0x1,0xF,0xF,0xF,0xF,0xF,0xF,0xF,
                    0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,
                    0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,0xF,
                    0xf,0xF,0xF,0xF,0xF};
void CheckingPattern(uint16_t Pinstate){
    Pinstate<<=4;
    int i=0;
        CS123_L;
            for(i=0;i<12;i++){
                WR_L;
                if(Pinstate&0x8000){
                    Data_H;
                }else{
                    Data_L;
                }
                WR_H;
                Pinstate<<=1;
            }
        CS123_H;
}
void twobit_Transmit_CS1(uint8_t Pinstate){
    Pinstate<<=5;
    int i=0;
            for(i=0;i<3;i++){
                WR_L;
                if(Pinstate&0x80){
                    Data_H;
                }else{
                    Data_L;
                }
                WR_H;
                Pinstate<<=1;
            }
}
void twobit_Transmit_CS2(uint8_t Pinstate){
    Pinstate<<=6;
    int i=0;
            for(i=0;i<2;i++){
                WR_L;
                if(Pinstate&0x80){
                    Data_H;
                }else{
                    Data_L;
                }
                WR_H;
                Pinstate<<=1;
            }
}
void twobit_Transmit_CS3(uint8_t Pinstate){
    Pinstate<<=6;
    int i=0;
            for(i=0;i<2;i++){
                WR_L;
                if(Pinstate&0x80){
                    Data_H;
                }else{
                    Data_L;
                }
                WR_H;
                Pinstate<<=1;
            }
}
void CS1_DataPattern_4bit(uint8_t Pinstate){
    Pinstate<<=4;
    int i=0;
            for(i=0;i<4;i++){
                WR_L;
                if(Pinstate&0x80){
                    Data_H;
                }else{
                    Data_L;
                }
                WR_H;
                Pinstate<<=1;
            }
}

void CS2_DataPattern_4bit(uint8_t Pinstate){
    Pinstate<<=4;
    int i=0;
            for(i=0;i<4;i++){
                WR_L;
                if(Pinstate&0x80){
                    Data_H;
                }else{
                    Data_L;
                }
                WR_H;
                Pinstate<<=1;
            }
}

void CS3_DataPattern_4bit(uint8_t Pinstate){
    Pinstate<<=4;
    int i=0;
            for(i=0;i<4;i++){
                WR_L;
                if(Pinstate&0x80){
                    Data_H;
                }else{
                    Data_L;
                }
                WR_H;
                Pinstate<<=1;
            }
}

void Dummy(){
        EnableDigitalGPIO(CS1_Port, CS1_Pin, Output);
        EnableDigitalGPIO(CS2_Port, CS2_Pin, Output);
        EnableDigitalGPIO(CS3_Port, CS3_Pin, Output);
        EnableDigitalGPIO(WR_Port, WR_Pin, Output);
        EnableDigitalGPIO(Data_Port, Data_Pin, Output);
        EnableDigitalGPIO(LCD_BACKLIGHT_PORT, LCD_BACKLIGHT_Pin, Output);

        CS123_H;
        WR_H;
        Data_L;
        LCD_BACKLIGHT_L;
        LCD_BACKLIGHT_H;

        /*GPIO_Write(LCD_BACKLIGHT_PORT, LCD_BACKLIGHT_Pin, High);
        LCD_Initialize();


        HT1621_all_on(54);*/

        int j=0;
        int i=0;


    /*    for(i=0;i<1000;i++){
            CS1_L;
            CS2_L;
            CS3_L;
            WR_L;
            Data_L;

            delay(1);

            CS1_H;
            CS2_H;
            CS3_H;
            WR_H;
            Data_H;
        }*/

        delay(10000);

    //    for(j=0;j<1000;j++){
    //            for(i=0;i<3;i++){
    //                CheckingPattern(Data1[i]);
    //            }
    //    }

        while(1){
            for(i=0;i<6;i++){
                CheckingPattern(Data1[i]);
            }
            CS1_L;
                twobit_Transmit_CS2(Data2[0]);
            for(i=1;i<35;i++){
                CS1_DataPattern_4bit(Data2[i]);
            }
            CS1_H;
            CS2_L;
                twobit_Transmit_CS2(Data2[0]);
            for(i=1;i<35;i++){
                CS2_DataPattern_4bit(Data2[i]);
            }
            CS2_H;
            CS3_L;
                twobit_Transmit_CS3(Data2[0]);
            for(i=1;i<40;i++){
                CS3_DataPattern_4bit(Data2[i]);
            }
            CS3_H;


            for(i=0;i<6;i++){
                CheckingPattern(Data1[i]);
            }
            CS1_L;
                twobit_Transmit_CS1(Data3[0]);
            for(i=1;i<37;i++){
                CS1_DataPattern_4bit(Data3[i]);
            }
            CS1_H;
            CS2_L;
                twobit_Transmit_CS1(Data3[0]);
            for(i=1;i<37;i++){
                CS1_DataPattern_4bit(Data3[i]);
            }
            CS2_H;
            CS3_L;
                twobit_Transmit_CS1(Data3[0]);
            for(i=1;i<37;i++){
                CS1_DataPattern_4bit(Data3[i]);
            }
            CS3_H;


            delay(100);
        }


}
