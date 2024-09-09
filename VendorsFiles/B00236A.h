#ifndef __B00229A_H__
#define __B00229A_H__

/***************高4位为0，低4位，D3,D2,D1,D0************/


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
void DATA_Set();


void DATA_Reset();
void WR_Set();
void WR_Reset();
void BLC_Set();
void BLC_Reset();
void CS1_Set();
void CS1_Reset();

void CS2_Set();
void CS2_Reset();
void CS3_Set();
void CS3_Reset();


void Delayms(unsigned int ms);
void HT1621initial(void);
void Write_Cont_Byte(unsigned char address,unsigned char *p);
void Write_Cont_Byte2(unsigned char address,unsigned char *p);
void Write_Cont_Byte3(unsigned char address,unsigned char *p);
void Write_Icon(void);
void Write_Icon2(void);
void Write_Icon3(void);

void Write_Byte(unsigned char address,unsigned char data1);
void Write_Byte2(unsigned char address,unsigned char data1);
void Write_Byte3(unsigned char address,unsigned char data1);
#endif

