/********************************************************
*		CPU=W78E54B			Clock=20Mhz
*		Controller:   		HT1621
*		Driving Scheme:		1/4duty,1/3bias         
*		Final date:			2020.10
*		Designed by:		WHY         
********************************************************/


//#include <reg52.h>
//#include "intrins.h"
#include "VendorsFiles/B00236A.h"
#include "inc/tm4c123gh6pm.h"
#include "stdint.h"
#include "VendorsFiles/B00236A.h"

#define DATA_PIN   7
#define DATA_PORT  GPIO_PORTC_DATA_R
#define WR_PIN     4
#define WR_PORT    GPIO_PORTF_DATA_R
#define BLC_PIN    6
#define BLC_PORT   GPIO_PORTB_DATA_R
#define CS1_PIN    2
#define CS1_PORT   GPIO_PORTA_DATA_R
#define CS2_PIN    3
#define CS2_PORT   GPIO_PORTA_DATA_R
#define CS3_PIN    4
#define CS3_PORT   GPIO_PORTA_DATA_R



// Macros to set GPIO pins high
void DATA_Set()   {(DATA_PORT |= (1 << DATA_PIN));}
void DATA_Reset() {(DATA_PORT &= ~(1 << DATA_PIN));}

void WR_Set(){
    WR_PORT |= (1 << WR_PIN);
}
void WR_Reset(){
    WR_PORT &= ~(1 << WR_PIN);
}

void BLC_Set(){
    BLC_PORT |= (1 << BLC_PIN);
}

void BLC_Reset()  {
    BLC_PORT &= ~(1 << BLC_PIN);
}

void CS1_Set(){
    CS1_PORT |= (1 << CS1_PIN);
}
void CS1_Reset(){
    CS1_PORT &= ~(1 << CS1_PIN);
}

void CS2_Set(){
    CS2_PORT |= (1 << CS2_PIN);
}
void CS2_Reset(){
    CS2_PORT &= ~(1 << CS2_PIN);
}
void CS3_Set(){
    CS3_PORT |= (1 << CS3_PIN);
}
void CS3_Reset(){
    CS3_PORT &= ~(1 << CS3_PIN);
}




/*sbit CS_	=P3^4;
sbit CS2	=P3^0;
sbit CS3	=P3^1;
sbit WR_	=P3^6;
sbit DATA	=P3^7;
sbit BLC	=P3^5;*/

/*
#define CS_  (*((volatile unsigned long *)((unsigned long)&GPIO_PORTA_DATA_R + (1<<2))))
#define CS2  (*((volatile unsigned long *)((unsigned long)&GPIO_PORTA_DATA_R + (1<<3))))
#define CS3  (*((volatile unsigned long *)((unsigned long)&GPIO_PORTA_DATA_R + (1<<4))))
#define WR_  (*((volatile unsigned long *)((unsigned long)&GPIO_PORTF_DATA_R + (1<<4))))
#define DATA  (*((volatile unsigned long *)((unsigned long)&GPIO_PORTC_DATA_R + (1<<7))))
#define BLC  (*((volatile unsigned long *)((unsigned long)&GPIO_PORTB_DATA_R + (1<<6))))
*/






#define _nop_() __asm(" NOP")




/*sbit STAR	=P3^2;
sbit SOTP	=P3^3;*/

/***************高4位为0，低4位，D3,D2,D1,D0************/
void Delay(void);
void Delayms(unsigned int ms);
void Write_Command(unsigned char command);
void Write_Byte(unsigned char address,unsigned char data1);
void Write_Byte2(unsigned char address,unsigned char data1);
void Write_Cont_Byte(unsigned char address,unsigned char *p);
void Write_Cont_Byte2(unsigned char address,unsigned char *p);
void Write_Icon(void);
void Write_Icon2(void);
void Write_Common(void);
void HT1621initial(void);

/********************************************************/
/*void INT0_ROUTING() interrupt 0
{
    EA	= 0;			//关掉所有中断 防止出错

    while(SOTP == 1);
    Delayms(100);
    while(SOTP == 1);

    EA	= 1;			//打开所有中断
}*/

/********************************************************/
void Delay(void)
{
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
}

/********************************************************/
void Delayms(unsigned int ms)
{
	unsigned char us,usn;
	while(ms!=0)
	{
		usn = 4;	//for 24M
		while(usn!=0)
		{
			us=0xf6;
			while (us!=0){us--;};
			usn--;
		}
		ms--;
	}
}

/********************************************************/
void Write_Command(unsigned char command)
{
	unsigned char i;
	CS1_Reset();
	CS2_Reset();
	CS3_Reset();

	for(i=0;i<3;i++)
	{
	    unsigned long bitValue = (0x04 >> (2 - i)) & 0x01;

	    // Set or reset the pin based on the extracted bit value
	    if (bitValue) {
	        DATA_Set();    // Set the pin high
	    } else {
	        DATA_Reset();  // Set the pin low
	    }
		WR_Reset();
		Delay();
		WR_Set();
		Delay();
	}
	for(i=0;i<8;i++)
	{
	    unsigned long bitValue = (command >> (7 - i)) & 0x01;

	    // Set or reset the pin based on the extracted bit value
	    if (bitValue) {
	        DATA_Set();    // Set the pin high
	    } else {
	        DATA_Reset();  // Set the pin low
	    }
		WR_Reset();
		Delay();
		WR_Set();
		Delay();
	}
	DATA_Reset();
	WR_Reset();
	Delay();
	WR_Set();
	Delay();
	CS1_Set();
	CS2_Set();
	CS3_Set();
}

/********************************************************/
void Write_Byte(unsigned char address,unsigned char data1)
{
	unsigned char i;
    CS1_Reset();
    for(i=0;i<3;i++)
    {
        unsigned long bitValue = (0x05 >> (2 - i)) & 0x01;
        if (bitValue) {
            DATA_Set();    // Set the pin high
        } else {
            DATA_Reset();  // Set the pin low
        }
        WR_Reset();
        Delay();
        WR_Set();
        Delay();
    }
    for(i=0;i<6;i++)
    {
        unsigned long bitValue = (address >> (5 - i)) & 0x01;

        // Set or reset the pin based on the extracted bit value
        if (bitValue) {
            DATA_Set();    // Set the pin high
        } else {
            DATA_Reset();  // Set the pin low
        }
        WR_Reset();
        Delay();
        WR_Set();
        Delay();
    }
    for(i=0;i<4;i++)
    {
        unsigned long bitValue = data1 >> i & 0x01;
        // Set or reset the pin based on the extracted bit value
        if (bitValue) {
            DATA_Set();    // Set the pin high
        } else {
            DATA_Reset();  // Set the pin low
        }
        WR_Reset();
        Delay();
        WR_Set();
        Delay();
    }
    //CS_   =1;
	CS1_Set();
	//CS2=1;
//    Delayms(150);//200
}
/********************************************************/
void Write_Byte2(unsigned char address,unsigned char data1)
{
	unsigned char i;
//	CS_	=0;
	CS2_Reset();
	for(i=0;i<3;i++)
	{
	    unsigned long bitValue = (0x05 >> (2 - i)) & 0x01;
	    if (bitValue) {
	        DATA_Set();    // Set the pin high
	    } else {
	        DATA_Reset();  // Set the pin low
	    }
	    WR_Reset();
		Delay();
		WR_Set();
		Delay();
	}
	for(i=0;i<6;i++)
	{
	    unsigned long bitValue = (address >> (5 - i)) & 0x01;

	    // Set or reset the pin based on the extracted bit value
	    if (bitValue) {
	        DATA_Set();    // Set the pin high
	    } else {
	        DATA_Reset();  // Set the pin low
	    }
	    WR_Reset();
		Delay();
		WR_Set();
		Delay();
	}
	for(i=0;i<4;i++)
	{
	    unsigned long bitValue = data1 >> i & 0x01;
        // Set or reset the pin based on the extracted bit value
        if (bitValue) {
            DATA_Set();    // Set the pin high
        } else {
            DATA_Reset();  // Set the pin low
        }
	    WR_Reset();
		Delay();
		WR_Set();
		Delay();
	}
	//CS_	=1;
    CS2_Set();
//    Delayms(150); //200
}
void Write_Byte3_MSB(unsigned char address,unsigned char data1)
{
    unsigned char i;
    CS3_Reset(); //
    for(i=0;i<3;i++)
    {
        unsigned long bitValue = (0xA0 << (2 - i)) & 0x80;

         // Set or reset the pin based on the extracted bit value
         if (bitValue) {
             DATA_Set();    // Set the pin high
         } else {
             DATA_Reset();  // Set the pin low
         }
        WR_Reset();
        Delay();
        WR_Set();
        Delay();
    }
    for(i=0;i<6;i++)
    {
        // Extract the bit from 'address'
        unsigned long bitValue = (address << (5 - i)) & 0x80;

        // Set or reset the pin based on the extracted bit value
        if (bitValue) {
            DATA_Set();    // Set the pin high
        } else {
            DATA_Reset();  // Set the pin low
        }
        WR_Reset();
        Delay();
        WR_Set();
        Delay();
    }
    for(i=0;i<4;i++)
    {
        // Extract the bit from 'data1'
        unsigned long bitValue = (data1 << i) & 0x080;

        // Set or reset the pin based on the extracted bit value
        if (bitValue) {
            DATA_Set();    // Set the pin high
        } else {
            DATA_Reset();  // Set the pin low
        }
        WR_Reset();
        Delay();
        WR_Set();
        Delay();
    }
    CS3_Set();//
    Delayms(150);//200
}
void Write_Byte3(unsigned char address,unsigned char data1)
{
	unsigned char i;
	CS3_Reset(); //
	for(i=0;i<3;i++)
	{
	    unsigned long bitValue = (0x05 >> (2 - i)) & 0x01;

	     // Set or reset the pin based on the extracted bit value
	     if (bitValue) {
	         DATA_Set();    // Set the pin high
	     } else {
	         DATA_Reset();  // Set the pin low
	     }
	    WR_Reset();
		Delay();
		WR_Set();
		Delay();
	}
	for(i=0;i<6;i++)
	{
	    // Extract the bit from 'address'
	    unsigned long bitValue = (address >> (5 - i)) & 0x01;

	    // Set or reset the pin based on the extracted bit value
	    if (bitValue) {
	        DATA_Set();    // Set the pin high
	    } else {
	        DATA_Reset();  // Set the pin low
	    }
	    WR_Reset();
		Delay();
		WR_Set();
		Delay();
	}
	for(i=0;i<4;i++)
	{
	    // Extract the bit from 'data1'
	    unsigned long bitValue = (data1 >> i) & 0x01;

	    // Set or reset the pin based on the extracted bit value
	    if (bitValue) {
	        DATA_Set();    // Set the pin high
	    } else {
	        DATA_Reset();  // Set the pin low
	    }
	    WR_Reset();
		Delay();
		WR_Set();
		Delay();
	}
    CS3_Set();//
//    Delayms(150);//200
}
/********************************************************/
void Write_Cont_Byte(unsigned char address,unsigned char *p)
{
	unsigned char temp_data,i,j;
	CS1_Reset();
	for(i=0;i<3;i++)
	{
	    // Extract the bit from 0x05
	    unsigned long bitValue = (0x05 >> (2 - i)) & 0x01;

	    // Set or reset the pin based on the extracted bit value
	    if (bitValue) {
	        DATA_Set();    // Set the pin high
	    } else {
	        DATA_Reset();  // Set the pin low
	    }
	    WR_Reset();
		Delay();
		WR_Set();
		Delay();
	}
	for(i=0;i<6;i++)
	{
	    // Extract the bit from 'address'
	    unsigned long bitValue = (address >> (5 - i)) & 0x01;

	    // Set or reset the pin based on the extracted bit value
	    if (bitValue) {
	        DATA_Set();    // Set the pin high
	    } else {
	        DATA_Reset();  // Set the pin low
	    }
	    WR_Reset();
		Delay();
		WR_Set();
		Delay();
	}
	for(i=0;i<32;i++)
	{
		temp_data =p[i];
		for(j=0;j<4;j++)
		{
		    unsigned long bitValue = (temp_data >> j) & 0x01;

		    // Set or reset the pin based on the extracted bit value
		    if (bitValue) {
		        DATA_Set();    // Set the pin high
		    } else {
		        DATA_Reset();  // Set the pin low
		    }
		    WR_Reset();
			Delay();
			WR_Set();
			Delay();
		}
	}
	CS1_Set();
}

/********************************************************/
void Write_Cont_Byte2(unsigned char address,unsigned char *p)
{
	unsigned char temp_data,i,j;
	CS2_Reset();
	for(i=0;i<3;i++)
	{
	    unsigned long bitValue = (0x05 >> (2 - i)) & 0x01;

	    // Set or reset the pin based on the extracted bit value
	    if (bitValue) {
	        DATA_Set();    // Set the pin high
	    } else {
	        DATA_Reset();  // Set the pin low
	    }
	    WR_Reset();
		Delay();
		WR_Set();
		Delay();
	}
	for(i=0;i<6;i++)
	{
	    unsigned long bitValue = (address >> (5 - i)) & 0x01;

	    // Set or reset the pin based on the extracted bit value
	    if (bitValue) {
	        DATA_Set();    // Set the pin high
	    } else {
	        DATA_Reset();  // Set the pin low
	    }
	    WR_Reset();
		Delay();
		WR_Set();
		Delay();
	}
	for(i=0;i<32;i++)
	{
		temp_data =p[i];
		for(j=0;j<4;j++)
		{
		    unsigned long bitValue = (temp_data >> j) & 0x01;

		    // Set or reset the pin based on the extracted bit value
		    if (bitValue) {
		        DATA_Set();    // Set the pin high
		    } else {
		        DATA_Reset();  // Set the pin low
		    }
		    WR_Reset();
			Delay();
			WR_Set();
			Delay();
		}
	}
	CS2_Set();
}

 void Write_Cont_Byte3(unsigned char address,unsigned char *p)
{
	unsigned char temp_data,i,j;
	CS3_Reset();
	for(i=0;i<3;i++)
	{
	    unsigned long bitValue = (0x05 >> (2 - i)) & 0x01;

	    // Set or reset the pin based on the extracted bit value
	    if (bitValue) {
	        DATA_Set();    // Set the pin high
	    } else {
	        DATA_Reset();  // Set the pin low
	    }
	    WR_Reset();
		Delay();
		WR_Set();
		Delay();
	}
	for(i=0;i<6;i++)
	{
	    unsigned long bitValue = (address >> (5 - i)) & 0x01;

	    // Set or reset the pin based on the extracted bit value
	    if (bitValue) {
	        DATA_Set();    // Set the pin high
	    } else {
	        DATA_Reset();  // Set the pin low
	    }
	    WR_Reset();
		Delay();
		WR_Set();
		Delay();
	}
	for(i=0;i<32;i++)
	{
		temp_data =p[i];
		for(j=0;j<4;j++)
		{
		    unsigned long bitValue = (temp_data >> j) & 0x01;

		    // Set or reset the pin based on the extracted bit value
		    if (bitValue) {
		        DATA_Set();    // Set the pin high
		    } else {
		        DATA_Reset();  // Set the pin low
		    }
		    WR_Reset();
			Delay();
			WR_Set();
			Delay();
		}
	}
	CS3_Set();
}
/********************************************************/
void Write_Icon(void)
{
	Write_Byte(24,0x0F);  //S71
	Write_Byte(23,0x01);  //S72
	Write_Byte(26,0x01);  //S73
	Write_Byte(27,0x01);  //S74
	Write_Byte(29,0x01);  //S75
	Write_Byte(30,0x01);  //S76
	Write_Byte(29,0x03);  //COL1
	Write_Byte(26,0x03);  //COL2
	Write_Byte(23,0x03);  //COL3
	Write_Byte(20,0x02);  //COL4
	Write_Byte(17,0x02);  //COL5
	Write_Byte(29,0x07);  //P19
	Write_Byte(26,0x07);  //P18
	Write_Byte(23,0x07);  //P17
	Write_Byte(20,0x07);  //P16
	Write_Byte(17,0x07);  //P15
	Write_Byte(29,0x0F);  //P10
	Write_Byte(26,0x0F);  //P11
	Write_Byte(23,0x0F);  //P12
	Write_Byte(20,0x0F);  //P13
	Write_Byte(17,0x0F);  //P14
	Write_Byte(15,0x01);  //S77
	Write_Byte(14,0x01);  //S78
	Write_Byte(14,0x03);  //S79
	Write_Byte(14,0x07);  //S80
	Write_Byte(14,0x0F);  //S81
	Write_Byte(3,0x01);  //P9
	Write_Byte(5,0x01);  //S49
	Write_Byte(6,0x08);  //S50
}
void Write_Icon2(void)
{
    Write_Byte2(17,0x08);  //S37
	Write_Byte2(17,0x0C);  //S38
	Write_Byte2(16,0x04);  //S39
	Write_Byte2(16,0x0C);  //S40
	Write_Byte2(1,0x08);  //S41
	Write_Byte2(1,0x0C);  //S42
	Write_Byte2(0,0x04);  //S43
	Write_Byte2(0,0x0C);  //S44
	Write_Byte2(30,0x08);  //S65
	Write_Byte2(28,0x08);  //S82
	Write_Byte2(26,0x08);  //S83
	Write_Byte2(30,0x0C);  //S66
	Write_Byte2(30,0x0E);  //S67
	Write_Byte2(30,0x0F);  //S68
	Write_Byte2(20,0x01);  //P7
	Write_Byte2(24,0x01);  //S64
	Write_Byte2(18,0x01);  //S69
	Write_Byte2(17,0x0E);  //S63
	Write_Byte2(17,0x0F);  //S62
	Write_Byte2(16,0x0D);  //S61
	Write_Byte2(16,0x0F);  //S60
	Write_Byte2(15,0x08);  //S53
	Write_Byte2(15,0x0C);  //S57
	Write_Byte2(15,0x0E);  //S58
	Write_Byte2(15,0x0F);  //S59
	Write_Byte2(13,0x01);  //P6
	Write_Byte2(11,0x01);  //P5
	Write_Byte2(4,0x01);  //P8
	Write_Byte2(8,0x08);  //S54
	Write_Byte2(8,0x0C);  //S55
	Write_Byte2(8,0x0D);  //S84
	Write_Byte2(8,0x0F);  //S56
	Write_Byte2(2,0x01);  //S70
	Write_Byte2(1,0x0F);  //S52
	Write_Byte2(0,0x0F);  //S51
}

void Write_Icon3(void)
{
	Write_Byte3(0,0x08);  //S1 
	Write_Byte3(0,0x0C);  //S2
	Write_Byte3(1,0x04);  //S3
	Write_Byte3(1,0x0C);  //S4
	Write_Byte3(1,0x0E);  //S5
	Write_Byte3(0,0x0E);  //S6
	Write_Byte3(1,0x0F);  //S7
	Write_Byte3(0,0x0F);  //S36
	Write_Byte3(2,0x01);  //S8
	Write_Byte3(2,0x09);  //S9
	Write_Byte3(2,0x0D);  //S10
	Write_Byte3(2,0x0F);  //S11 
	Write_Byte3(3,0x01);  //S12
	Write_Byte3(3,0x03);  //S13
	Write_Byte3(5,0x01);  //P1
	Write_Byte3(3,0x07);  //S14
	Write_Byte3(7,0x01);  //P2
	Write_Byte3(12,0x01);  //S33
	Write_Byte3(16,0x01);  //S34
	Write_Byte3(19,0x01);  //S35
	Write_Byte3(3,0x0F);  //S15
	Write_Byte3(9,0x01);  //S16 
	Write_Byte3(17,0x08);  //S17
	Write_Byte3(17,0x0C);  //S18
	Write_Byte3(17,0x0E);  //S19
	Write_Byte3(21,0x01);  //P3	   、、、
	Write_Byte3(23,0x01);  //S25	、、、
	Write_Byte3(10,0x04);  //S22
	Write_Byte3(10,0x0C);  //S23
	Write_Byte3(10,0x0E);  //S20
	Write_Byte3(10,0x0F);  //S21
	Write_Byte3(14,0x01);  //P4
	Write_Byte3(17,0x0F);  //S24 
	Write_Byte3(24,0x01);  //S32
	Write_Byte3(24,0x09);  //S26
	Write_Byte3(24,0x0D);  //S27
	Write_Byte3(25,0x08);  //S28
	Write_Byte3(25,0x0C);  //S29
	Write_Byte3(24,0x0F);  //S30
	Write_Byte3(25,0x0E);  //S31
	Write_Byte3(25,0x0F);  //S45
	Write_Byte3(28,0x01);  //S46
	Write_Byte3(30,0x01);  //S47
	Write_Byte3(26,0x08);  //S48 
}
/********************************************************/
void Write_Common(void)
{
	unsigned char temp_data,i,j;
	CS1_Reset();
	CS2_Reset();
	CS3_Reset();
	for(i=0;i<3;i++)
	{
	    unsigned long bitValue = (0x05 >> (2 - i)) & 0x01;

	    // Set or reset the pin based on the extracted bit value
	    if (bitValue) {
	        DATA_Set();    // Set the pin high
	    } else {
	        DATA_Reset();  // Set the pin low
	    }
		WR_Reset();
		Delay();
		WR_Set();
		Delay();
	}
	for(i=0;i<6;i++)
	{
	    unsigned long bitValue = (0x00 >> (5 - i)) & 0x01;

	    // Set or reset the pin based on the extracted bit value
	    if (bitValue) {
	        DATA_Set();    // Set the pin high
	    } else {
	        DATA_Reset();  // Set the pin low
	    }
		WR_Reset();
		Delay();
		WR_Set();
		Delay();
	}
	temp_data =0x08;					//common1=0x01
	for(i=0;i<32;i++)
	{
		for(j=0;j<4;j++)
		{
		    unsigned long bitValue = (temp_data >> j) & 0x01;

		    // Set or reset the pin based on the extracted bit value
		    if (bitValue) {
		        DATA_Set();    // Set the pin high
		    } else {
		        DATA_Reset();  // Set the pin low
		    }
			WR_Reset();
			Delay();
			WR_Set();
			Delay();
		}
	}
	Delayms(1000);

	temp_data =0x04;					//common2=0x02
	for(i=0;i<32;i++)
	{
		for(j=0;j<4;j++)
		{
		    unsigned long bitValue = (temp_data >> j) & 0x01;

		    // Set or reset the pin based on the extracted bit value
		    if (bitValue) {
		        DATA_Set();    // Set the pin high
		    } else {
		        DATA_Reset();  // Set the pin low
		    }
			WR_Reset();
			Delay();
			WR_Set();
			Delay();
		}
	}
	Delayms(1000);

	temp_data =0x02;					//common3=0x04
	for(i=0;i<32;i++)
	{
		for(j=0;j<4;j++)
		{
		    unsigned long bitValue = (temp_data >> j) & 0x01;

		    // Set or reset the pin based on the extracted bit value
		    if (bitValue) {
		        DATA_Set();    // Set the pin high
		    } else {
		        DATA_Reset();  // Set the pin low
		    }
			WR_Reset();
			Delay();
			WR_Set();
			Delay();
		}
	}
	Delayms(1000);

	temp_data =0x01;					//common4=0x01
	for(i=0;i<32;i++)
	{
		for(j=0;j<4;j++)
		{
		    unsigned long bitValue = (temp_data >> j) & 0x01;

		    // Set or reset the pin based on the extracted bit value
		    if (bitValue) {
		        DATA_Set();    // Set the pin high
		    } else {
		        DATA_Reset();  // Set the pin low
		    }
			WR_Reset();
			Delay();
			WR_Set();
			Delay();
		}
	}
	Delayms(1000);

	CS1_Set();
	CS2_Set();
	CS3_Set();
}

/********************************************************/
void HT1621initial(void)
{
     Write_Command(0x01);		//SYS EN
     Write_Command(0x18);   	//RC 256k
     Write_Command(0x03);   	//LCD ON
     Write_Command(0x29);   	//BIAS
}

//*******************************************************//
void logic_test(void)
{
    unsigned char add;
	for(add=0;add<28;add++)
	    {
		   Write_Byte(add,0x0f);
		   Delayms(700);
		   Write_Byte(add,0x00);
		   Delayms(100);
		}
}

/********************************************************/
void check(void)
{  

}
