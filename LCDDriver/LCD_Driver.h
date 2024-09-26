/*
 * LCD_Driver.h
 *
 *  Created on: Sep 3, 2024
 *      Author: lenovo
 */

#ifndef LCDDRIVER_LCD_DRIVER_H_
#define LCDDRIVER_LCD_DRIVER_H_
#include "stdbool.h"
#include "stdint.h"

enum state{
    Disable = 0,
    Enable
};

enum UnitType{
 Nothing =0,
 Voltage,
 Ampere,
 Watt,
 KWatt
};
enum pointType{
    fPoint = 0,
    hypen,
    colon
};

extern bool LoadOutline;
extern bool SolartoBattery;
extern bool Bluetooth;
extern bool Wifi;
extern bool USB;
extern bool Mute;
extern bool SolarBorderLine;
extern bool LoadIcon;

extern bool Battery100;
extern bool Battery75;
extern bool Battery50;
extern bool Battery25;

extern bool Load25;
extern bool Load50;
extern bool Load75;
extern bool Load100;

extern bool SolartoACOutput1;
extern bool SolartoACOutput2;

extern bool ACOutputGrid1;
extern bool ACOutputGrid2;

extern bool GridtoACOutput1;
extern bool GridtoACOutput2;









extern bool DCA_Disp;
extern bool DCtoACO_Disp;
extern bool DCVMdp1_Disp;
extern bool DCVMdp2_Disp;
extern bool DCVdp1_Disp;
extern bool DCAdp1_Disp;
extern bool DCMV_Disp;
extern bool DCV_Disp;


extern bool SolarV_Disp;
extern bool SolarP1_Disp;
extern bool SolarP2_Disp;
extern bool SolarAdp1_Disp;
extern bool SolarAIcon_Disp;
extern bool SolarPowerW_Disp;


extern bool ACOVdp1_Disp;
extern bool ACOVdp2_Disp;
extern bool ACOfdp1_Disp;
extern bool ACOfHz_Disp;


extern bool UtilityV_Disp;
extern bool APL_Disp;
extern bool UPS_Disp;
extern bool Utilityfdp1_Disp;
extern bool UtilityfHz_Disp;


extern bool Fault_Disp;
extern bool FaultBorder_Disp;
extern bool Day_Disp;
extern bool Year_Disp;

extern bool SettingSign;
extern bool Setting;
extern bool Month;

void initLCD(void);
void initTouchPad(void);


void Write0(uint8_t SegNo);
void Write1(uint8_t SegNo);
void Write2(uint8_t SegNo);
void Write3(uint8_t SegNo);
void Write4(uint8_t SegNo);
void Write5(uint8_t SegNo);
void Write6(uint8_t SegNo);
void Write7(uint8_t SegNo);
void Write8(uint8_t SegNo);
void Write9(uint8_t SegNo);
void DispfloatingPoint(uint8_t pos, uint8_t point);
void DispCount(uint8_t cnt, uint8_t SegNo);
void DispAlphabet(char c, uint8_t SegNo);

void ClearSeg(uint8_t SegNo);
void DispIcons(void);
void DCMainVoltageDisp(float Val);
void DCVoltageDisp(float Val);
void DCAmpereDisp(float Val);
void SolarVoltageDisp(float Val);
void ACOVoltageDisp(float Val, uint8_t DType);
void ACIVoltageDisp(float Val);
void ACIFreqDisp(float Val);
void ACOFreqDisp(float Val);
void SolarAmpereDisp(float Val);
void SolarPowerDisp(float Val);


void Led_ON(void);
void Led_OFF(void);

#endif /* LCDDRIVER_LCD_DRIVER_H_ */
