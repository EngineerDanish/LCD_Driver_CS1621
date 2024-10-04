/*
 * LCD_Driver.h
 *
 *  Created on: Sep 3, 2024
 *      Author: Danish
 *
 *  @brief Header file for LCD driver functionality.
 *         This file contains the necessary includes,
 *         enumerations, external variable declarations,
 *         and function prototypes for LCD operations.
 */

#ifndef LCDDRIVER_LCD_DRIVER_H_
#define LCDDRIVER_LCD_DRIVER_H_
#include "stdbool.h"
#include "stdint.h"
/**
 * @enum state
 * @brief Enumeration for enabling or disabling features.
 */
enum state{
    Disable = 0,
    Enable
};
/**
 * @enum UnitType
 * @brief Enumeration for different unit types.
 */
enum UnitType{
 Nothing =0,
 Voltage,
 Ampere,
 Watt,
 KWatt
};

/**
 * @enum pointType
 * @brief Enumeration for different point types.
 */
enum pointType{
    fPoint = 0,
    hypen,
    colon
};

// External boolean variables for various indicators and states.
extern bool LoadOutline;          ///< Indicator for load outline.
extern bool SolartoBattery;       ///< Indicator for solar to battery.
extern bool Bluetooth;            ///< Bluetooth status indicator.
extern bool Wifi;                 ///< Wi-Fi status indicator.
extern bool USB;                  ///< USB status indicator.
extern bool Mute;                 ///< Mute status indicator.
extern bool SolarBorderLine;      ///< Indicator for solar border line.
extern bool LoadIcon;             ///< Indicator for load icon.

extern bool Battery100;           ///< Battery status at 100%.
extern bool Battery75;            ///< Battery status at 75%.
extern bool Battery50;            ///< Battery status at 50%.
extern bool Battery25;            ///< Battery status at 25%.

extern bool Load25;               ///< Load status at 25%.
extern bool Load50;               ///< Load status at 50%.
extern bool Load75;               ///< Load status at 75%.
extern bool Load100;              ///< Load status at 100%.

extern bool SolartoACOutput1;     ///< Indicator for solar to AC output 1.
extern bool SolartoACOutput2;     ///< Indicator for solar to AC output 2.

extern bool ACOutputGrid1;        ///< AC output from grid 1.
extern bool ACOutputGrid2;        ///< AC output from grid 2.

extern bool GridtoACOutput1;      ///< Grid to AC output 1.
extern bool GridtoACOutput2;      ///< Grid to AC output 2.

extern bool DCA_Disp;             ///< Display indicator for DC Ampere.
extern bool DCtoACO_Disp;         ///< Display indicator for DC to AC output.
extern bool DCVMdp1_Disp;         ///< Display indicator for DC Voltage Meter Data Point 1.
extern bool DCVMdp2_Disp;         ///< Display indicator for DC Voltage Meter Data Point 2.
extern bool DCVdp1_Disp;          ///< Display indicator for DC Voltage Data Point 1.
extern bool DCAdp1_Disp;          ///< Display indicator for DC Adapter Data Point 1.
extern bool DCMV_Disp;            ///< Display indicator for DC Meter Voltage.
extern bool DCV_Disp;             ///< Display indicator for DC Voltage.

extern bool SolarV_Disp;          ///< Display indicator for Solar Voltage.
extern bool SolarP1_Disp;         ///< Display indicator for Solar Power Data Point 1.
extern bool SolarP2_Disp;         ///< Display indicator for Solar Power Data Point 2.
extern bool SolarAdp1_Disp;       ///< Display indicator for Solar Adapter Data Point 1.
extern bool SolarAIcon_Disp;      ///< Display indicator for Solar AC Icon.
extern bool SolarPowerW_Disp;     ///< Display indicator for Solar Power in Watts.

extern bool ACOVdp1_Disp;         ///< Display indicator for AC Output Voltage Data Point 1.
extern bool ACOVdp2_Disp;         ///< Display indicator for AC Output Voltage Data Point 2.
extern bool ACOfdp1_Disp;         ///< Display indicator for AC Output Frequency Data Point 1.
extern bool ACOfHz_Disp;          ///< Display indicator for AC Output Frequency.

extern bool UtilityV_Disp;        ///< Display indicator for Utility Voltage.
extern bool APL_Disp;             ///< Display indicator for AC Power Loss Data.
extern bool UPS_Disp;             ///< Display indicator for Uninterruptible Power Supply (UPS).
extern bool Utilityfdp1_Disp;     ///< Display indicator for Utility Frequency Data Point 1.
extern bool UtilityfHz_Disp;      ///< Display indicator for Utility Frequency.

extern bool Fault_Disp;           ///< Display indicator for Fault indication.
extern bool FaultBorder_Disp;     ///< Display indicator for Fault Border indication.
extern bool Day_Disp;             ///< Display indicator for Day indication.
extern bool Year_Disp;            ///< Display indicator for Year indication.

extern bool SettingSign;          ///< Display indicator for setting sign.
extern bool Setting;              ///< Display indicator for settings.
extern bool Month;                ///< Display indicator for month.

// Function prototypes for LCD and TouchPad initialization and operations.
void initLCD(void);                    ///< Initializes the LCD.
void initTouchPad(void);               ///< Initializes the TouchPad.

void Write0(uint8_t SegNo);           ///< Writes '0' to specified segment.
void Write1(uint8_t SegNo);           ///< Writes '1' to specified segment.
void Write2(uint8_t SegNo);           ///< Writes '2' to specified segment.
void Write3(uint8_t SegNo);           ///< Writes '3' to specified segment.
void Write4(uint8_t SegNo);           ///< Writes '4' to specified segment.
void Write5(uint8_t SegNo);           ///< Writes '5' to specified segment.
void Write6(uint8_t SegNo);           ///< Writes '6' to specified segment.
void Write7(uint8_t SegNo);           ///< Writes '7' to specified segment.
void Write8(uint8_t SegNo);           ///< Writes '8' to specified segment.
void Write9(uint8_t SegNo);           ///< Writes '9' to specified segment.
void DispfloatingPoint(uint8_t pos, uint8_t point);  ///< Displays floating point at specified position.
void DispCount(uint8_t cnt, uint8_t SegNo);          ///< Displays count on specified segment.
void DispAlphabet(char c, uint8_t SegNo);            ///< Displays a character on specified segment.

void ClearSeg(uint8_t SegNo);         ///< Clears specified segment.
void DispIcons(void);                  ///< Displays icons.
void DCMainVoltageDisp(float Val);    ///< Displays DC Main Voltage.
void DCVoltageDisp(float Val);         ///< Displays DC Voltage.
void DCAmpereDisp(float Val);          ///< Displays DC Current (Ampere).
void SolarVoltageDisp(float Val);      ///< Displays Solar Voltage.
void ACOVoltageDisp(float Val, uint8_t DType);      ///< Displays AC Output Voltage with data type.
void ACIVoltageDisp(float Val);        ///< Displays AC Input Voltage.
void ACIFreqDisp(float Val);           ///< Displays AC Input Frequency.
void ACOFreqDisp(float Val);           ///< Displays AC Output Frequency.
void SolarAmpereDisp(float Val);       ///< Displays Solar Current (Ampere).
void SolarPowerDisp(float Val);        ///< Displays Solar Power (in Watts).

void Led_ON(void);                     ///< Turns on the LED.
void Led_OFF(void);                    ///< Turns off the LED.


#endif /* LCDDRIVER_LCD_DRIVER_H_ */
