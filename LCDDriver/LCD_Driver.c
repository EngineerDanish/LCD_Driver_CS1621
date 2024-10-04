/**
 * @file LCD_Driver.c
 * @brief LCD Driver implementation.
 *
 * This file contains the implementation of the LCD driver.
 *
 * @date Created on: Sep 3, 2024
 * @author Danish
 */

#include "LCDDriver/LCD_Driver.h"
#include "VendorsFiles/B00236A.h"
#include "CustomConfig/Config.h"
#include "stdbool.h"
#include "stdint.h"
#include "inc/tm4c123gh6pm.h"
#include "SubMenuDisplay/MenuDisp.h"
#include "GPIO.h"
#include "Menu/Menu.h"

/**
 * @brief Enables parallel operations for S1, S2, and S3.
 */
bool isParallelOpsEnabled = Enable;       ///< S1, S2, S3

/**
 * @brief Enables solar only mode for S4.
 */
bool isOnlySolarEnabled = Enable;         ///< S4

/**
 * @brief Enables main to battery transfer for S5.
 */
bool isMainToBattEnabled = Enable;        ///< S5

/**
 * @brief Enables character primary utility mode for S6.
 */
bool isCharPriUtilityEnabled = Enable;    ///< S6

/**
 * @brief Enables character primary solar mode for S7.
 */
bool isCharPriSolarEnabled = Enable;      ///< S7

/**
 * @brief Enables battery icon display for S8.
 */
bool isBatteryIconEnabled = Enable;       ///< S8

/**
 * @brief Enables AGM battery type for S9.
 */
bool isBattTypeAGMEnabled = Enable;       ///< S9

/**
 * @brief Enables flooded battery type for S10.
 */
bool isBattTypeFLDEnabled = Enable;       ///< S10

/**
 * @brief Enables user-defined battery type for S11.
 */
bool isBattTypeUSEREnabled = Enable;      ///< S11

/**
 * @brief Enables lithium-ion battery type for S12.
 */
bool isBattTypeLIONEnabled = Enable;      ///< S12

/**
 * @brief Enables constant current mode for S13.
 */
bool isConsCurrModeEnabled = Enable;      ///< S13

/**
 * @brief Enables constant voltage mode for S14.
 */
bool isConsVolModeEnabled = Enable;       ///< S14

/**
 * @brief Enables float mode for S15.
 */
bool isFloatModeEnabled = Enable;         ///< S15

/**
 * @brief Enables threshold voltage constant current mode for S17.
 */
bool isThVolConsCurrModeEnabled = Enable; ///< S17

/**
 * @brief Enables threshold voltage float mode for S18.
 */
bool isThVolFloatModeEnabled = Enable;    ///< S18

/**
 * @brief Enables threshold voltage end mode for S19.
 */
bool isThVolEndModeEnabled = Enable;      ///< S19

/**
 * @brief Enables maximum current draw mode for S20.
 */
bool isCurrDrawMaxEnabled = Enable;       ///< S20

/**
 * @brief Enables alternating current draw mode for S21.
 */
bool isCurrDrawACEnabled = Enable;        ///< S21

/**
 * @brief Enables discharging mode for S22.
 */
bool isDischargingEnabled = Enable;       ///< S22

/**
 * @brief Enables charging mode for S23.
 */
bool isChargingEnabled = Enable;          ///< S23

/**
 * @brief Enables direct current output mode for S24.
 */
bool isDCAEnabled = Enable;               ///< S24

/**
 * @brief Enables mute mode for S26.
 */
bool isMuteEnabled = Enable;              ///< S26

/**
 * @brief Enables Bluetooth connectivity for S27.
 */
bool isBluetoothEnabled = Enable;         ///< S27

/**
 * @brief Enables Wi-Fi connectivity for S28.
 */
bool isWifiEnabled = Enable;              ///< S28

/**
 * @brief Enables USB connectivity for S29.
 */
bool isUSBEnabled = Enable;               ///< S29

/**
 * @brief Enables solar to battery transfer mode for S30.
 */
bool isSolarToBatteryEnabled = Enable;    ///< S30

/**
 * @brief Enables overload icon display for S31.
 */
bool isOverLoadIconEnabled = Enable;      ///< S31

/**
 * @brief Enables load outline display for S32.
 */
bool isLoadOutlineEnabled = Enable;       ///< S32

/**
 * @brief Enables direct current to alternating current output for S33, S34, S35.
 */
bool isDCtoACOEnabled = Enable;           ///< S33, S34, S35

/**
 * @brief Enables battery outline display for S36.
 */
bool isBattOutlineEnabled = Enable;       ///< S36

/**
 * @brief Enables solar border line display for S45.
 */
bool isSolarBorderLineEnabled = Enable;   ///< S45

/**
 * @brief Enables solar to alternating current output display for S51, S52.
 */
bool SolartoACO_Disp = Enable;            ///< S51, S52

/**
 * @brief Enables load display for 25% for S41.
 */
bool Load25 = Enable;                     ///< S41

/**
 * @brief Enables load display for 50% for S42.
 */
bool Load50 = Enable;                     ///< S42

/**
 * @brief Enables load display for 75% for S43.
 */
bool Load75 = Enable;                     ///< S43

/**
 * @brief Enables load display for 100% for S44.
 */
bool Load100 = Enable;                    ///< S44

/**
 * @brief Enables alternating current output for L3 for S59.
 */
bool ACOutputL3 = Enable;                 ///< S59

/**
 * @brief Enables alternating current output for L2 for S58.
 */
bool ACOutputL2 = Enable;                 ///< S58

/**
 * @brief Enables alternating current output for L1 for S57.
 */
bool ACOutputL1 = Enable;                 ///< S57

/**
 * @brief Enables outline display for alternating current output for S53.
 */
bool ACOutputOutline = Enable;            ///< S53

/**
 * @brief Enables arrow display from utility to output for S60, S61.
 */
bool UtilitytoOutputArrow = Enable;       ///< S60, S61

/**
 * @brief Enables arrow display from solar to utility for S62, S63.
 */
bool SolartoUtilityArrow = Enable;        ///< S62, S63

/**
 * @brief Enables battery display for 100% for S37.
 */
bool Battery100 = Enable;                 ///< S37

/**
 * @brief Enables battery display for 75% for S38.
 */
bool Battery75 = Enable;                  ///< S38

/**
 * @brief Enables battery display for 50% for S39.
 */
bool Battery50 = Enable;                  ///< S39

/**
 * @brief Enables battery display for 25% for S40.
 */
bool Battery25 = Enable;                  ///< S40

/**
 * @brief Enables utility input display for L1 for S66.
 */
bool UtilityInputL1 = Enable;             ///< S66

/**
 * @brief Enables utility input display for L2 for S67.
 */
bool UtilityInputL2 = Enable;             ///< S67

/**
 * @brief Enables utility input display for L3 for S68.
 */
bool UtilityInputL3 = Enable;             ///< S68

/**
 * @brief Enables utility connection display for S65.
 */
bool UtilityConected = Enable;            ///< S65

/**
 * @brief Enables dot display for P10.
 */
bool Dot1 = Enable;                       ///< P10

/**
 * @brief Enables dash display for P19.
 */
bool Dash1 = Enable;                      ///< P19

/**
 * @brief Enables column display for COL1.
 */
bool Col1 = Enable;                       ///< COL1

/**
 * @brief Enables dot display for P11.
 */
bool Dot2 = Enable;                       ///< P11

/**
 * @brief Enables dash display for P18.
 */
bool Dash2 = Enable;                      ///< P18

/**
 * @brief Enables column display for COL2.
 */
bool Col2 = Enable;                       ///< COL2

/**
 * @brief Enables dot display for P12.
 */
bool Dot3 = Enable;                       ///< P12

/**
 * @brief Enables dash display for P17.
 */
bool Dash3 = Enable;                      ///< P17

/**
 * @brief Enables column display for COL3.
 */
bool Col3 = Enable;                       ///< COL3

/**
 * @brief Enables dot display for P13.
 */
bool Dot4 = Enable;                       ///< P13

/**
 * @brief Enables dash display for P16.
 */
bool Dash4 = Enable;                      ///< P16

/**
 * @brief Enables column display for COL4.
 */
bool Col4 = Enable;                       ///< COL4

/**
 * @brief Enables dot display for P14.
 */
bool Dot5 = Enable;                       ///< P14

/**
 * @brief Enables dash display for P15.
 */
bool Dash5 = Enable;                      ///< P15

/**
 * @brief Enables column display for COL5.
 */
bool Col5 = Enable;                       ///< COL5

/**
 * @brief Enables setting sign display for S72.
 */
bool SettingSign = Enable;                ///< S72

/**
 * @brief Enables setting display for S73.
 */
bool Setting = Enable;                    ///< S73

/**
 * @brief Enables month display for S75.
 */
bool Month = Enable;                      ///< S75

/**
 * @brief Enables solar to alternating current output 1 display for S51.
 */
bool SolartoACOutput1 = Enable;           ///< S51

/**
 * @brief Enables solar to alternating current output 2 display for S52.
 */
bool SolartoACOutput2 = Enable;           ///< S52

/**
 * @brief Enables alternating current output grid 1 display for S62.
 */
bool ACOutputGrid1 = Enable;              ///< S62

/**
 * @brief Enables alternating current output grid 2 display for S63.
 */
bool ACOutputGrid2 = Enable;              ///< S63

/**
 * @brief Enables arrow display from grid to alternating current output 1 for S61.
 */
bool GridtoACOutput1 = Enable;            ///< S61

/**
 * @brief Enables arrow display from grid to alternating current output 2 for S60.
 */
bool GridtoACOutput2 = Enable;            ///< S60
/**
 * @brief Enables display for DC Voltage Meter Data Point 1.
 */
bool DCVMdp1_Disp = Enable;             ///< P2

/**
 * @brief Enables display for DC Voltage Meter Data Point 2.
 */
bool DCVMdp2_Disp = Enable;             ///< P1

/**
 * @brief Enables display for DC Voltage Data Point 1.
 */
bool DCVdp1_Disp = Enable;              ///< P3

/**
 * @brief Enables display for DC Adapter Data Point 1.
 */
bool DCAdp1_Disp = Enable;              ///< P4

/**
 * @brief Enables display for DC Meter Voltage.
 */
bool DCMV_Disp = Enable;                ///< S16

/**
 * @brief Enables display for DC Voltage.
 */
bool DCV_Disp = Enable;                 ///< S25

/**
 * @brief Enables display for Solar Voltage.
 */
bool SolarV_Disp = Enable;              ///< S48

/**
 * @brief Enables display for Solar Power Data Point 1.
 */
bool SolarP1_Disp = Enable;             ///< S46

/**
 * @brief Enables display for Solar Power Data Point 2.
 */
bool SolarP2_Disp = Enable;             ///< S47

/**
 * @brief Enables display for Solar Adapter Data Point 1.
 */
bool SolarAdp1_Disp = Enable;           ///< P9

/**
 * @brief Enables display for Solar AC Icon.
 */
bool SolarAIcon_Disp = Enable;          ///< S49

/**
 * @brief Enables display for Solar Power in Watts.
 */
bool SolarPowerW_Disp = Enable;         ///< S50

/**
 * @brief Disables display for AC Output Voltage Data Point 1.
 */
bool ACOVdp1_Disp = Disable;            ///< P5

/**
 * @brief Disables display for AC Output Voltage Data Point 2.
 */
bool ACOVdp2_Disp = Disable;            ///< P6

/**
 * @brief Enables display for AC Output Frequency Data Point 1.
 */
bool ACOfdp1_Disp = Enable;             ///< P8

/**
 * @brief Enables display for AC Output Frequency.
 */
bool ACOfHz_Disp = Enable;              ///< S70

/**
 * @brief Enables display for Utility Voltage.
 */
bool UtilityV_Disp = Enable;            ///< S65

/**
 * @brief Enables display for AC Power Loss Data.
 */
bool APL_Disp = Enable;                 ///< S83

/**
 * @brief Enables display for Uninterruptible Power Supply (UPS).
 */
bool UPS_Disp = Enable;                 ///< S82

/**
 * @brief Enables display for Utility Frequency Data Point 1.
 */
bool Utilityfdp1_Disp = Enable;         ///< P7

/**
 * @brief Enables display for Utility Frequency.
 */
bool UtilityfHz_Disp = Enable;          ///< S69

/**
 * @brief Enables display for Fault indication.
 */
bool Fault_Disp = Enable;               ///< S77

/**
 * @brief Enables display for Fault Border indication.
 */
bool FaultBorder_Disp = Enable;         ///< S71

/**
 * @brief Enables display for Day indication.
 */
bool Day_Disp = Enable;                 ///< S74

/**
 * @brief Enables display for Year indication.
 */
bool Year_Disp = Enable;                ///< S76

/**
 * @enum MenuMode
 * @brief Defines the various configuration menu modes.
 *
 * This enum contains a list of all possible modes that can be selected in the configuration menu system.
 * Each mode is associated with a different setting, such as voltage range, charge current, or timer settings.
 */

enum MenuMode {
    /*0*/    ExitSettingMode = 0,
    /*1*/    OutputPriority,
    /*2*/    MaxChargeCurrent,
    /*3*/    ACVoltageRange,
    /*4*/    BatteryType,
    /*5*/    AutoRestartOverload,
    /*6*/    AutoRestartOverTemp,
    /*7*/    OutputFreq,
    /*8*/    OutputVoltage,
    /*9*/    MaxUtilityChargeCurrent,
    /*10*/   UtilityVoltageOrSOC,
    /*11*/   BatteryVoltageOrSOC,
    /*12*/   ChargeSourcePriority,
    /*13*/   AlarmControl,
    /*14*/   AutoReturnDefault,
    /*15*/   BacklightControl,
    /*16*/   BeepPrimarySource,
    /*17*/   OverloadBypass,
    /*18*/   RecordFaultCode,
    /*19*/   BulkChargeVoltage,
    /*20*/   FloatChargeVoltage,
    /*21*/   LowDCCutoffOrSOC,
    /*22*/   BatteryEqualization,
    /*23*/   EqualizationVoltage,
    /*24*/   EqualizationTime,
    /*25*/   EqualizationTimeout,
    /*26*/   EqualizationInterval,
    /*27*/   ImmediateEqualization,
    /*28*/   ResetPVPowerEnergy,
    /*29*/   SolarFeedGrid,
    /*30*/   LowDCCutoffOrSOCL2,
    /*31*/   DischargeTimeL2,
    /*32*/   TurnOnIntervalL2,
    /*33*/   RestartVoltageOrSOCL2,
    /*34*/   TurnOnWaitTimeL2,
    /*35*/   EraseDataLog,
    /*36*/   DataLogInterval,
    /*37*/   TimeSettingMinute,
    /*38*/   TimeSettingHour,
    /*39*/   TimeSettingDay,
    /*40*/   TimeSettingMonth,
    /*41*/   TimeSettingYear,
    /*42*/   RGBLEDControl,
    /*43*/   RGBLEDBrightness,
    /*44*/   RGBLEDSpeed,
    /*45*/   RGBLEDEffect,
    /*46*/   DataColorPresentation,
    /*47*/   BackgroundColorLED1,
    /*48*/   DataColorRGB,
    /*49*/   BackgroundColorLED2,
    /*50*/   TimerOutputPriority,
    /*51*/   TimerChargePriority
};



/**
 * @brief Write 0 at the specific segment
 * @param[in] SegNo: there are 37 segments that can show decimal number (0-9)
 * @return Null
 */

void Write0(uint8_t SegNo){

    switch(SegNo){
        case 1:
            Write_Byte3(4,0xF);
            Write_Byte3(5,(DCVMdp2_Disp)|0xA);               //  1
        break;
        case 2:
            Write_Byte3(6,0xF);
            Write_Byte3(7,(DCVMdp1_Disp)|0xA);               //  2
        break;
        case 3:
            Write_Byte3(8,0xF);
            Write_Byte3(9,(DCMV_Disp)|0xA);                  //  3
        break;
        case 4:
            Write_Byte3(18,0xF);
            Write_Byte3(19,(isDCtoACOEnabled)|0xA);          //  4
        break;
        case 5:
            Write_Byte3(20,0xF);
            Write_Byte3(21,(DCVdp1_Disp)|0xA);               //  5
        break;
        case 6:
            Write_Byte3(22,0xF);
            Write_Byte3(23,(DCV_Disp)|0xA);                  //  6
        break;
        case 7:
            Write_Byte3(11,0xF);
            Write_Byte3(12,(isDCtoACOEnabled)|0xA);          //  7
        break;
        case 8:
            Write_Byte3(13,0xF);
            Write_Byte3(14,(DCAdp1_Disp)|0xA);               //  8
        break;
        case 9:
            Write_Byte3(15,0xF);
            Write_Byte3(16,(isDCtoACOEnabled)|0xA);          //  9
        break;
        case 10:
            Write_Byte3(27,0xF);
            Write_Byte3(26,(0x5)|(SolarV_Disp<<3));          //  10
        break;
        case 11:
            Write_Byte3(29,0xF);
            Write_Byte3(28,(SolarP1_Disp)|0xA);              //  11
        break;
        case 12:
            Write_Byte3(31,0xF);
            Write_Byte3(30,(SolarP2_Disp)|0xA);              //  12
        break;
        case 13:
            Write_Byte2(10,0xF);
            Write_Byte2(9,0xD);                              //  13
        break;
        case 14:
            Write_Byte2(12,0xF);
            Write_Byte2(11,(ACOVdp1_Disp)|0xA);              //  14
        break;
        case 15:
            Write_Byte2(14,0xF);
            Write_Byte2(13,(ACOVdp2_Disp)|0xA);              //  15
        break;
        case 16:
            Write_Byte2(25,0xF);
            Write_Byte2(24,(UtilityV_Disp)|0xA);             //  16
        break;
        case 17:
            Write_Byte2(27,0xF);
            Write_Byte2(26,0x5|(APL_Disp<<3));               //  17
        break;
        case 18:
            Write_Byte2(29,0xF);
            Write_Byte2(28,0x5|(UPS_Disp<<3));               //  18
        break;
        case 19:
            Write_Byte2(23,0xF);
            Write_Byte2(22,0xD);                             //  19
        break;
        case 20:
            Write_Byte2(21,0xF);
            Write_Byte2(20,(Utilityfdp1_Disp)|0xA);          //  20
        break;
        case 21:
            Write_Byte2(19,0xF);
            Write_Byte2(18,(UtilityfHz_Disp)|0xA);           //  21
        break;
        case 22:
            Write_Byte2(7,0xF);
            Write_Byte2(6,0xD);                              //  22
        break;
        case 23:
            Write_Byte2(5,0xF);
            Write_Byte2(4,(ACOfdp1_Disp)|0xA);               //  23
        break;
        case 24:
            Write_Byte2(3,0xF);
            Write_Byte2(2,(ACOfHz_Disp)|0xA);                //  24
        break;
        case 25:
            Write_Byte(0,0xF);
            Write_Byte(1,0xB);                               //  25
        break;
        case 26:
            Write_Byte(2,0xF);
            Write_Byte(3,(SolarAdp1_Disp)|0xA);              //  26
        break;
        case 27:
            Write_Byte(4,0xF);
            Write_Byte(5,(SolarAIcon_Disp)|0xA);             //  27
        break;
        case 28:
            Write_Byte(7,0xF);
            Write_Byte(6,(SolarPowerW_Disp<<3)|0x5);         //  28
        break;
        case 29:
            Write_Byte(9,0xF);
            Write_Byte(8,0xB);                               //  29
        break;
        case 30:
            Write_Byte(11,0xF);
            Write_Byte(10,0xB);                              //  30
        break;
        case 31:
            Write_Byte(13,0xF);
            Write_Byte(12,0xB);                              //  31
        break;
        case 32:
            Write_Byte(16,0xF);
            Write_Byte(15,(0xA)|Fault_Disp);                 //  32
        break;
        case 33:
            Write_Byte(19,0xF);
            Write_Byte(18,0xB);                              //  33
        break;
        case 34:
            Write_Byte(22,0xF);
            Write_Byte(21,0xB);                              //  34
        break;
        case 35:
            Write_Byte(25,0xF);
            Write_Byte(24,(0xA)|FaultBorder_Disp);           //  35
        break;
        case 36:
            Write_Byte(28,0xF);
            Write_Byte(27,(0xA)|Day_Disp);                   //  36
        break;
        case 37:
            Write_Byte(31,0xF);
            Write_Byte(30,(0xA)|Year_Disp);                  //  37
        break;
    }
}
/**
 * @brief Write 1 at the specific segment
 * @param[in] SegNo: there are 37 segments that can show decimal number (0-9)
 * @return Null
 */
void Write1(uint8_t SegNo){
    switch(SegNo){
        case 1:
            Write_Byte3(4,0x0);
            Write_Byte3(5,(DCVMdp2_Disp)|0xA);               //  1
        break;
        case 2:
            Write_Byte3(6,0x0);
            Write_Byte3(7,(DCVMdp1_Disp)|0xA);               //  2
        break;
        case 3:
            Write_Byte3(8,0x0);
            Write_Byte3(9,(DCMV_Disp)|0xA);                  //  3
        break;
        case 4:
            Write_Byte3(18,0x0);
            Write_Byte3(19,(isDCtoACOEnabled)|0xA);          //  4
        break;
        case 5:
            Write_Byte3(20,0x0);
            Write_Byte3(21,(DCVdp1_Disp)|0xA);               //  5
        break;
        case 6:
            Write_Byte3(22,0x0);
            Write_Byte3(23,(DCV_Disp)|0xA);                  //  6
        break;
        case 7:
            Write_Byte3(11,0x0);
            Write_Byte3(12,(isDCtoACOEnabled)|0xA);          //  7

        break;
        case 8:
            Write_Byte3(13,0x0);
            Write_Byte3(14,(DCAdp1_Disp)|0xA);               //  8
        break;
        case 9:
            Write_Byte3(15,0x0);
            Write_Byte3(16,(isDCtoACOEnabled)|0xA);          //  9
        break;
        case 10:
            Write_Byte3(27,0x0);
            Write_Byte3(26,(0x5)|(SolarV_Disp<<3));          //  10
        break;
        case 11:
            Write_Byte3(29,0x0);
            Write_Byte3(28,(SolarP1_Disp)|0xA);              //  11
        break;
        case 12:
            Write_Byte3(31,0x0);
            Write_Byte3(30,(SolarP2_Disp)|0xA);              //  12
        break;
        case 13:
            Write_Byte2(10,0x0);
            Write_Byte2(9,0xD);                              //  13
        break;
        case 14:
            Write_Byte2(12,0x0);
            Write_Byte2(11,(ACOVdp1_Disp)|0xA);              //  14
        break;
        case 15:
            Write_Byte2(14,0x0);
            Write_Byte2(13,(ACOVdp2_Disp)|0xA);              //  15
        break;
        case 16:
            Write_Byte2(25,0x0);
            Write_Byte2(24,(UtilityV_Disp)|0xA);             //  16
        break;
        case 17:
            Write_Byte2(27,0x0);
            Write_Byte2(26,0x5|(APL_Disp<<3));               //  17
        break;
        case 18:
            Write_Byte2(29,0x0);
            Write_Byte2(28,0x5|(UPS_Disp<<3));               //  18
        break;
        case 19:
            Write_Byte2(23,0x0);
            Write_Byte2(22,0xD);                             //  19
        break;
        case 20:
            Write_Byte2(21,0x0);
            Write_Byte2(20,(Utilityfdp1_Disp)|0xA);          //  20

        break;
        case 21:
            Write_Byte2(19,0x0);
            Write_Byte2(18,(UtilityfHz_Disp)|0xA);           //  21
        break;
        case 22:
            Write_Byte2(7,0x0);
            Write_Byte2(6,0xD);                              //  22
        break;
        case 23:
            Write_Byte2(5,0x0);
            Write_Byte2(4,(ACOfdp1_Disp)|0xA);               //  23
        break;
        case 24:
            Write_Byte2(3,0x0);
            Write_Byte2(2,(ACOfHz_Disp)|0xA);                //  24
        break;
        case 25:
            Write_Byte(0,0x0);
            Write_Byte(1,0xB);                               //  25
        break;
        case 26:
            Write_Byte(2,0x0);
            Write_Byte(3,(SolarAdp1_Disp)|0xA);              //  26
        break;
        case 27:
            Write_Byte(4,0x0);
            Write_Byte(5,(SolarAIcon_Disp)|0xA);             //  27
        break;
        case 28:
            Write_Byte(7,0x0);
            Write_Byte(6,(SolarPowerW_Disp<<3)|0x5);         //  28
        break;
        case 29:
            Write_Byte(9,0x0);
            Write_Byte(8,0xB);                               //  29
        break;
        case 30:
            Write_Byte(11,0x0);
            Write_Byte(10,0xB);                              //  30
        break;
        case 31:
            Write_Byte(13,0x0);
            Write_Byte(12,0xB);                              //  31
        break;
        case 32:
            Write_Byte(16,0x0);
            Write_Byte(15,(0xA)|Fault_Disp);                 //  32
        break;
        case 33:
            Write_Byte(19,0x0);
            Write_Byte(18,0xB);                              //  33
        break;
        case 34:
            Write_Byte(22,0x0);
            Write_Byte(21,0xB);                              //  34
        break;
        case 35:
            Write_Byte(25,0x0);
            Write_Byte(24,(0xA)|FaultBorder_Disp);           //  35
        break;
        case 36:
            Write_Byte(28,0x0);
            Write_Byte(27,(0xA)|Day_Disp);                   //  36
        break;
        case 37:
            Write_Byte(31,0x0);
            Write_Byte(30,(0xA)|Year_Disp);                  //  37
        break;
    }
}
/**
 * @brief Write 2 at the specific segment
 * @param[in] SegNo: there are 37 segments that can show decimal number (0-9)
 * @return Null
 */
void Write2(uint8_t SegNo){
    switch(SegNo){
        case 1:
            Write_Byte3(4,0xB);
            Write_Byte3(5,(DCVMdp2_Disp)|0xC);              //  1
        break;
        case 2:
            Write_Byte3(6,0xB);
            Write_Byte3(7,(DCVMdp1_Disp)|0xC);              //  2
        break;
        case 3:
            Write_Byte3(8,0xB);
            Write_Byte3(9,(DCMV_Disp)|0xC);                 //  3
        break;
        case 4:
            Write_Byte3(18,0xB);
            Write_Byte3(19,(isDCtoACOEnabled)|0xC);         //  4
        break;
        case 5:
            Write_Byte3(20,0xB);
            Write_Byte3(21,(DCVdp1_Disp)|0xC);              //  5
        break;
        case 6:
            Write_Byte3(22,0xB);
            Write_Byte3(23,(DCV_Disp)|0xC);                 //  6
        break;
        case 7:
            Write_Byte3(11,0xB);
            Write_Byte3(12,(isDCtoACOEnabled)|0xC);         //  7
        break;
        case 8:
            Write_Byte3(13,0xB);
            Write_Byte3(14,(DCAdp1_Disp)|0xC);              //  8
        break;
        case 9:
            Write_Byte3(15,0xB);
            Write_Byte3(16,(isDCtoACOEnabled)|0xC);         //  9
        break;
        case 10:
            Write_Byte3(27,0xD);
            Write_Byte3(26,(0x3)|(SolarV_Disp<<3));         //  10
        break;
        case 11:
            Write_Byte3(29,0xD);
            Write_Byte3(28,(SolarP1_Disp)|0x6);             //  11
        break;
        case 12:
            Write_Byte3(31,0xD);
            Write_Byte3(30,(SolarP2_Disp)|0x6);             //  12
        break;
        case 13:
            Write_Byte2(10,0xB);
            Write_Byte2(9,0xE);                             //  13
        break;
        case 14:
            Write_Byte2(12,0xB);
            Write_Byte2(11,(ACOVdp1_Disp)|0xC);             //  14
        break;
        case 15:
            Write_Byte2(14,0xB);
            Write_Byte2(13,(ACOVdp2_Disp)|0xC);             //  15
        break;
        case 16:
            Write_Byte2(25,0xB);
            Write_Byte2(24,(UtilityV_Disp)|0xC);            //  16
        break;
        case 17:
            Write_Byte2(27,0xB);
            Write_Byte2(26,0x6|(APL_Disp<<3));              //  17
        break;
        case 18:
            Write_Byte2(29,0xB);
            Write_Byte2(28,0x6|(UPS_Disp<<3));              //  18
        break;
        case 19:
            Write_Byte2(23,0xB);
            Write_Byte2(22,0xE);                            //  19
        break;
        case 20:
            Write_Byte2(21,0xB);
            Write_Byte2(20,(Utilityfdp1_Disp)|0xC);         //  20
        break;
        case 21:
            Write_Byte2(19,0xB);
            Write_Byte2(18,(UtilityfHz_Disp)|0xC);          //  21
        break;
        case 22:
            Write_Byte2(7,0xB);
            Write_Byte2(6,0xE);                             //  22
        break;
        case 23:
            Write_Byte2(5,0xB);
            Write_Byte2(4,(ACOfdp1_Disp)|0xC);              //  23
        break;
        case 24:
            Write_Byte2(3,0xB);
            Write_Byte2(2,(ACOfHz_Disp)|0xC);               //  24
        break;
        case 25:
            Write_Byte(0,0xB);
            Write_Byte(1,0xD);                              //  25
        break;
        case 26:
            Write_Byte(2,0xB);
            Write_Byte(3,(SolarAdp1_Disp)|0xC);             //  26
        break;
        case 27:
            Write_Byte(4,0xB);
            Write_Byte(5,(SolarAIcon_Disp)|0xC);            //  27
        break;
        case 28:
            Write_Byte(7,0xD);
            Write_Byte(6,(SolarPowerW_Disp<<3)|0x3);        //  28
        break;
        case 29:
            Write_Byte(9,0xD);
            Write_Byte(8,0x7);                              //  29
        break;
        case 30:
            Write_Byte(11,0xD);
            Write_Byte(10,0x7);                             //  30
        break;
        case 31:
            Write_Byte(13,0xD);
            Write_Byte(12,0x7);                             //  31
        break;
        case 32:
            Write_Byte(16,0xD);
            Write_Byte(15,(0x6)|Fault_Disp);                //  32
        break;
        case 33:
            Write_Byte(19,0xD);
            Write_Byte(18,0x7);                             //  33
        break;
        case 34:
            Write_Byte(22,0xD);
            Write_Byte(21,0x7);                             //  34
        break;
        case 35:
            Write_Byte(25,0xD);
            Write_Byte(24,(0x6)|FaultBorder_Disp);          //  35
        break;
        case 36:
            Write_Byte(28,0xD);
            Write_Byte(27,(0x6)|Day_Disp);                  //  36
        break;
        case 37:
            Write_Byte(31,0xD);
            Write_Byte(30,(0x6)|Year_Disp);                 //  37
        break;
    }
}
/**
 * @brief Write 3 at the specific segment
 * @param[in] SegNo: there are 37 segments that can show decimal number (0-9)
 * @return Null
 */
void Write3(uint8_t SegNo){
    switch(SegNo){
        case 1:
            Write_Byte3(4,0x9);
            Write_Byte3(5,(DCVMdp2_Disp)|0xE);               //  1
        break;
        case 2:
            Write_Byte3(6,0x9);
            Write_Byte3(7,(DCVMdp1_Disp)|0xE);               //  2
        break;
        case 3:
            Write_Byte3(8,0x9);
            Write_Byte3(9,(DCMV_Disp)|0xE);                  //  3
        break;
        case 4:
            Write_Byte3(18,0x9);
            Write_Byte3(19,(isDCtoACOEnabled)|0xE);          //  4
        break;
        case 5:
            Write_Byte3(20,0x9);
            Write_Byte3(21,(DCVdp1_Disp)|0xE);               //  5
        break;
        case 6:
            Write_Byte3(22,0x9);
            Write_Byte3(23,(DCV_Disp)|0xE);                  //  6
        break;
        case 7:
            Write_Byte3(11,0x9);
            Write_Byte3(12,(isDCtoACOEnabled)|0xE);          //  7
        break;
        case 8:
            Write_Byte3(13,0x9);
            Write_Byte3(14,(DCAdp1_Disp)|0xE);               //  8
        break;
        case 9:
            Write_Byte3(15,0x9);
            Write_Byte3(16,(isDCtoACOEnabled)|0xE);          //  9
        break;
        case 10:
            Write_Byte3(27,0x9);
            Write_Byte3(26,(0x7)|(SolarV_Disp<<3));          //  10
        break;
        case 11:
            Write_Byte3(29,0x9);
            Write_Byte3(28,(SolarP1_Disp)|0xE);              //  11
        break;
        case 12:
            Write_Byte3(31,0x9);
            Write_Byte3(30,(SolarP2_Disp)|0xE);              //  12
        break;
        case 13:
            Write_Byte2(10,0x9);
            Write_Byte2(9,0xF);                              //  13
        break;
        case 14:
            Write_Byte2(12,0x9);
            Write_Byte2(11,(ACOVdp1_Disp)|0xE);              //  14
        break;
        case 15:
            Write_Byte2(14,0x9);
            Write_Byte2(13,(ACOVdp2_Disp)|0xE);              //  15
        break;
        case 16:
            Write_Byte2(25,0x9);
            Write_Byte2(24,(UtilityV_Disp)|0xE);             //  16
        break;
        case 17:
            Write_Byte2(27,0x9);
            Write_Byte2(26,0x7|(APL_Disp<<3));               //  17
        break;
        case 18:
            Write_Byte2(29,0x9);
            Write_Byte2(28,0x7|(UPS_Disp<<3));               //  18
        break;
        case 19:
            Write_Byte2(23,0x9);
            Write_Byte2(22,0xF);                             //  19
        break;
        case 20:
            Write_Byte2(21,0x9);
            Write_Byte2(20,(Utilityfdp1_Disp)|0xE);          //  20
        break;
        case 21:
            Write_Byte2(19,0x9);
            Write_Byte2(18,(UtilityfHz_Disp)|0xE);           //  21
        break;
        case 22:
            Write_Byte2(7,0x9);
            Write_Byte2(6,0xF);                              //  22
        break;
        case 23:
            Write_Byte2(5,0x9);
            Write_Byte2(4,(ACOfdp1_Disp)|0xE);               //  23
        break;
        case 24:
            Write_Byte2(3,0x9);
            Write_Byte2(2,(ACOfHz_Disp)|0xE);                //  24
        break;
        case 25:
            Write_Byte(0,0x9);
            Write_Byte(1,0xF);                               //  25
        break;
        case 26:
            Write_Byte(2,0x9);
            Write_Byte(3,(SolarAdp1_Disp)|0xE);              //  26
        break;
        case 27:
            Write_Byte(4,0x9);
            Write_Byte(5,(SolarAIcon_Disp)|0xE);             //  27
        break;
        case 28:
            Write_Byte(7,0x9);
            Write_Byte(6,(SolarPowerW_Disp<<3)|0x7);         //  28
        break;
        case 29:
            Write_Byte(9,0x9);
            Write_Byte(8,0xF);                               //  29
        break;
        case 30:
            Write_Byte(11,0x9);
            Write_Byte(10,0xF);                              //  30
        break;
        case 31:
            Write_Byte(13,0x9);
            Write_Byte(12,0xF);                              //  31
        break;
        case 32:
            Write_Byte(16,0x9);
            Write_Byte(15,(0xE)|Fault_Disp);                 //  32
        break;
        case 33:
            Write_Byte(19,0x9);
            Write_Byte(18,0xF);                              //  33
        break;
        case 34:
            Write_Byte(22,0x9);
            Write_Byte(21,0xF);                              //  34
        break;
        case 35:
            Write_Byte(25,0x9);
            Write_Byte(24,(0xE)|FaultBorder_Disp);           //  35
        break;
        case 36:
            Write_Byte(28,0x9);
            Write_Byte(27,(0xE)|Day_Disp);                   //  36
        break;
        case 37:
            Write_Byte(31,0x9);
            Write_Byte(30,(0xE)|Year_Disp);                  //  37
        break;
    }
}
/**
 * @brief Write 4 at the specific segment
 * @param[in] SegNo: there are 37 segments that can show decimal number (0-9)
 * @return Null
 */
void Write4(uint8_t SegNo){
    switch(SegNo){
        case 1:
             Write_Byte3(4,0x4);
             Write_Byte3(5,(DCVMdp2_Disp)|0xE);               //  1
         break;
         case 2:
             Write_Byte3(6,0x4);
             Write_Byte3(7,(DCVMdp1_Disp)|0xE);               //  2
         break;
         case 3:
             Write_Byte3(8,0x4);
             Write_Byte3(9,(DCMV_Disp)|0xE);                  //  3
         break;
         case 4:
             Write_Byte3(18,0x4);
             Write_Byte3(19,(isDCtoACOEnabled)|0xE);          //  4
         break;
         case 5:
             Write_Byte3(20,0x4);
             Write_Byte3(21,(DCVdp1_Disp)|0xE);               //  5
         break;
         case 6:
             Write_Byte3(22,0x4);
             Write_Byte3(23,(DCV_Disp)|0xE);                  //  6
         break;
         case 7:
             Write_Byte3(11,0x4);
             Write_Byte3(12,(isDCtoACOEnabled)|0xE);          //  7
         break;
         case 8:
             Write_Byte3(13,0x4);
             Write_Byte3(14,(DCAdp1_Disp)|0xE);               //  8
         break;
         case 9:
             Write_Byte3(15,0x4);
             Write_Byte3(16,(isDCtoACOEnabled)|0xE);          //  9
         break;
         case 10:
             Write_Byte3(27,0x2);
             Write_Byte3(26,(0x7)|(SolarV_Disp<<3));          //  10
         break;
         case 11:
             Write_Byte3(29,0x2);
             Write_Byte3(28,(SolarP1_Disp)|0xE);              //  11
         break;
         case 12:
             Write_Byte3(31,0x2);
             Write_Byte3(30,(SolarP2_Disp)|0xE);              //  12
         break;
         case 13:
             Write_Byte2(10,0x4);
             Write_Byte2(9,0xF);                              //  13
         break;
         case 14:
             Write_Byte2(12,0x4);
             Write_Byte2(11,(ACOVdp1_Disp)|0xE);              //  14
         break;
         case 15:
             Write_Byte2(14,0x4);
             Write_Byte2(13,(ACOVdp2_Disp)|0xE);              //  15
         break;
         case 16:
             Write_Byte2(25,0x4);
             Write_Byte2(24,(UtilityV_Disp)|0xE);             //  16
         break;
         case 17:
             Write_Byte2(27,0x4);
             Write_Byte2(26,0x7|(APL_Disp<<3));               //  17
         break;
         case 18:
             Write_Byte2(29,0x4);
             Write_Byte2(28,0x7|(UPS_Disp<<3));               //  18
         break;
         case 19:
             Write_Byte2(23,0x4);
             Write_Byte2(22,0xF);                             //  19
         break;
         case 20:
             Write_Byte2(21,0x4);
             Write_Byte2(20,(Utilityfdp1_Disp)|0xE);          //  20
         break;
         case 21:
             Write_Byte2(19,0x4);
             Write_Byte2(18,(UtilityfHz_Disp)|0xE);           //  21
         break;
         case 22:
             Write_Byte2(7,0x4);
             Write_Byte2(6,0xF);                              //  22
         break;
         case 23:
             Write_Byte2(5,0x4);
             Write_Byte2(4,(ACOfdp1_Disp)|0xE);               //  23
         break;
         case 24:
             Write_Byte2(3,0x4);
             Write_Byte2(2,(ACOfHz_Disp)|0xE);                //  24
         break;
         case 25:
             Write_Byte(0,0x4);
             Write_Byte(1,0xF);                               //  25
         break;
         case 26:
             Write_Byte(2,0x4);
             Write_Byte(3,(SolarAdp1_Disp)|0xE);              //  26
         break;
         case 27:
             Write_Byte(4,0x4);
             Write_Byte(5,(SolarAIcon_Disp)|0xE);             //  27
         break;
         case 28:
             Write_Byte(7,0x2);
             Write_Byte(6,(SolarPowerW_Disp<<3)|0x7);         //  28
         break;
         case 29:
             Write_Byte(9,0x2);
             Write_Byte(8,0xF);                               //  29
         break;
         case 30:
             Write_Byte(11,0x2);
             Write_Byte(10,0xF);                              //  30
         break;
         case 31:
             Write_Byte(13,0x2);
             Write_Byte(12,0xF);                              //  31
         break;
         case 32:
             Write_Byte(16,0x2);
             Write_Byte(15,(0xE)|Fault_Disp);                 //  32
         break;
         case 33:
             Write_Byte(19,0x2);
             Write_Byte(18,0xF);                              //  33
         break;
         case 34:
             Write_Byte(22,0x2);
             Write_Byte(21,0xF);                              //  34
         break;
         case 35:
             Write_Byte(25,0x2);
             Write_Byte(24,(0xE)|FaultBorder_Disp);           //  35
         break;
         case 36:
             Write_Byte(28,0x2);
             Write_Byte(27,(0xE)|Day_Disp);                   //  36
         break;
         case 37:
             Write_Byte(31,0x2);
             Write_Byte(30,(0xE)|Year_Disp);                  //  37
         break;
    }
}
/**
 * @brief Write 5 at the specific segment
 * @param[in] SegNo: there are 37 segments that can show decimal number (0-9)
 * @return Null
 */
void Write5(uint8_t SegNo){
    switch(SegNo){
        case 1:
            Write_Byte3(4,0xD);
            Write_Byte3(5,(DCVMdp2_Disp)|0x6);                //  1
        break;
        case 2:
            Write_Byte3(6,0xD);
            Write_Byte3(7,(DCVMdp1_Disp)|0x6);                //  2
        break;
        case 3:
            Write_Byte3(8,0xD);
            Write_Byte3(9,(DCMV_Disp)|0x6);                   //  3
        break;
        case 4:
            Write_Byte3(18,0xD);
            Write_Byte3(19,(isDCtoACOEnabled)|0x6);           //  4
        break;
        case 5:
            Write_Byte3(20,0xD);
            Write_Byte3(21,(DCVdp1_Disp)|0x6);                //  5
        break;
        case 6:
            Write_Byte3(22,0xD);
            Write_Byte3(23,(DCV_Disp)|0x6);                   //  6
        break;
        case 7:
            Write_Byte3(11,0xD);
            Write_Byte3(12,(isDCtoACOEnabled)|0x6);           //  7
        break;
        case 8:
            Write_Byte3(13,0xD);
            Write_Byte3(14,(DCAdp1_Disp)|0x6);                //  8
        break;
        case 9:
            Write_Byte3(15,0xD);
            Write_Byte3(16,(isDCtoACOEnabled)|0x6);           //  9
        break;
        case 10:
            Write_Byte3(27,0xB);
            Write_Byte3(26,(0x6)|(SolarV_Disp<<3));           //  10
        break;
        case 11:
            Write_Byte3(29,0xB);
            Write_Byte3(28,(SolarP1_Disp)|0xC);               //  11
        break;
        case 12:
            Write_Byte3(31,0xB);
            Write_Byte3(30,(SolarP2_Disp)|0xC);               //  12
        break;
        case 13:
            Write_Byte2(10,0xD);
            Write_Byte2(9,0xB);                               //  13
        break;
        case 14:
            Write_Byte2(12,0xD);
            Write_Byte2(11,(ACOVdp1_Disp)|0x6);               //  14
        break;
        case 15:
            Write_Byte2(14,0xD);
            Write_Byte2(13,(ACOVdp2_Disp)|0x6);               //  15
        break;
        case 16:
            Write_Byte2(25,0xD);
            Write_Byte2(24,(UtilityV_Disp)|0x6);              //  16
        break;
        case 17:
            Write_Byte2(27,0xD);
            Write_Byte2(26,0x3|(APL_Disp<<3));                //  17
        break;
        case 18:
            Write_Byte2(29,0xD);
            Write_Byte2(28,0x3|(UPS_Disp<<3));                //  18
        break;
        case 19:
            Write_Byte2(23,0xD);
            Write_Byte2(22,0xB);                              //  19
        break;
        case 20:
            Write_Byte2(21,0xD);
            Write_Byte2(20,(Utilityfdp1_Disp)|0x6);           //  20
        break;
        case 21:
            Write_Byte2(19,0xD);
            Write_Byte2(18,(UtilityfHz_Disp)|0x6);            //  21
        break;
        case 22:
            Write_Byte2(7,0xD);
            Write_Byte2(6,0xB);                               //  22
        break;
        case 23:
            Write_Byte2(5,0xD);
            Write_Byte2(4,(ACOfdp1_Disp)|0x6);                //  23
        break;
        case 24:
            Write_Byte2(3,0xD);
            Write_Byte2(2,(ACOfHz_Disp)|0x6);                 //  24
        break;
        case 25:
            Write_Byte(0,0xD);
            Write_Byte(1,0x7);                                //  25
        break;
        case 26:
            Write_Byte(2,0xD);
            Write_Byte(3,(SolarAdp1_Disp)|0x6);               //  26
        break;
        case 27:
            Write_Byte(4,0xD);
            Write_Byte(5,(SolarAIcon_Disp)|0x6);              //  27
        break;
        case 28:
            Write_Byte(7,0xB);
            Write_Byte(6,(SolarPowerW_Disp<<3)|0x6);          //  28
        break;
        case 29:
            Write_Byte(9,0xB);
            Write_Byte(8,0xD);                                //  29
        break;
        case 30:
            Write_Byte(11,0xB);
            Write_Byte(10,0xD);                               //  30
        break;
        case 31:
            Write_Byte(13,0xB);
            Write_Byte(12,0xD);                               //  31
        break;
        case 32:
            Write_Byte(16,0xB);
            Write_Byte(15,(0xC)|Fault_Disp);                  //  32
        break;
        case 33:
            Write_Byte(19,0xB);
            Write_Byte(18,0xD);                               //  33
        break;
        case 34:
            Write_Byte(22,0xB);
            Write_Byte(21,0xD);                               //  34
        break;
        case 35:
            Write_Byte(25,0xB);
            Write_Byte(24,(0xC)|FaultBorder_Disp);            //  35
        break;
        case 36:
            Write_Byte(28,0xB);
            Write_Byte(27,(0xC)|Day_Disp);                    //  36
        break;
        case 37:
            Write_Byte(31,0xB);
            Write_Byte(30,(0xC)|Year_Disp);                   //  37
        break;
    }
}
/**
 * @brief Write 6 at the specific segment
 * @param[in] SegNo: there are 37 segments that can show decimal number (0-9)
 * @return Null
 */
void Write6(uint8_t SegNo){

    switch(SegNo){
        case 1:
            Write_Byte3(4,0xF);
            Write_Byte3(5,(DCVMdp2_Disp)|0x6);                //  1
            break;
        case 2:
            Write_Byte3(6,0xF);
            Write_Byte3(7,(DCVMdp1_Disp)|0x6);                //  2
            break;
        case 3:
            Write_Byte3(8,0xF);
            Write_Byte3(9,(DCMV_Disp)|0x6);                   //  3
            break;
        case 4:
            Write_Byte3(18,0xF);
            Write_Byte3(19,(isDCtoACOEnabled)|0x6);           //  4
            break;
        case 5:
            Write_Byte3(20,0xF);
            Write_Byte3(21,(DCVdp1_Disp)|0x6);                //  5
            break;
        case 6:
            Write_Byte3(22,0xF);
            Write_Byte3(23,(DCV_Disp)|0x6);                   //  6
            break;
        case 7:
            Write_Byte3(11,0xF);
            Write_Byte3(12,(isDCtoACOEnabled)|0x6);           //  7
        break;
        case 8:
            Write_Byte3(13,0xF);
            Write_Byte3(14,(DCAdp1_Disp)|0x6);                //  8
        break;
        case 9:
            Write_Byte3(15,0xF);
            Write_Byte3(16,(isDCtoACOEnabled)|0x6);           //  9
        break;
        case 10:
            Write_Byte3(27,0xF);
            Write_Byte3(26,(0x6)|(SolarV_Disp<<3));           //  10
        break;
        case 11:
            Write_Byte3(29,0xF);
            Write_Byte3(28,(SolarP1_Disp)|0xC);               //  11
        break;
        case 12:
            Write_Byte3(31,0xF);
            Write_Byte3(30,(SolarP2_Disp)|0xC);               //  12
        break;
        case 13:
            Write_Byte2(10,0xF);
            Write_Byte2(9,0xB);                               //  13
        break;
        case 14:
            Write_Byte2(12,0xF);
            Write_Byte2(11,(ACOVdp1_Disp)|0x6);               //  14
        break;
        case 15 :
            Write_Byte2(14,0xF);
            Write_Byte2(13,(ACOVdp2_Disp)|0x6);               //  15
        break;
        case 16:
            Write_Byte2(25,0xF);
            Write_Byte2(24,(UtilityV_Disp)|0x6);              //  16
        break;
        case 17:
            Write_Byte2(27,0xF);
            Write_Byte2(26,0x3|(APL_Disp<<3));                //  17
        break;
        case 18:
            Write_Byte2(29,0xF);
            Write_Byte2(28,0x3|(UPS_Disp<<3));                //  18
        break;
        case 19:
            Write_Byte2(23,0xF);
            Write_Byte2(22,0xB);                              //  19
        break;
        case 20:
            Write_Byte2(21,0xF);
            Write_Byte2(20,(Utilityfdp1_Disp)|0x6);           //  20
        break;
        case 21:
            Write_Byte2(19,0xF);
            Write_Byte2(18,(UtilityfHz_Disp)|0x6);            //  21
        break;
        case 22:
            Write_Byte2(7,0xF);
            Write_Byte2(6,0xB);                               //  22
        break;
        case 23:
            Write_Byte2(5,0xF);
            Write_Byte2(4,(ACOfdp1_Disp)|0x6);                //  23
        break;
        case 24:
            Write_Byte2(3,0xF);
            Write_Byte2(2,(ACOfHz_Disp)|0x6);                 //  24
        break;
        case 25:
            Write_Byte(0,0xF);
            Write_Byte(1,0x7);                                //  25
        break;
        case 26:
            Write_Byte(2,0xF);
            Write_Byte(3,(SolarAdp1_Disp)|0x6);               //  26
        break;
        case 27:
            Write_Byte(4,0xF);
            Write_Byte(5,(SolarAIcon_Disp)|0x6);              //  27
        break;
        case 28:
            Write_Byte(7,0xF);
            Write_Byte(6,(SolarPowerW_Disp<<3)|0x6);          //  28
        break;
        case 29:
            Write_Byte(9,0xF);
            Write_Byte(8,0xD);                                //  29
        break;
        case 30:
            Write_Byte(11,0xF);
            Write_Byte(10,0xD);                               //  30
        break;
        case 31:
            Write_Byte(13,0xF);
            Write_Byte(12,0xD);                               //  31
        break;
        case 32:
            Write_Byte(16,0xF);
            Write_Byte(15,(0xC)|Fault_Disp);                  //  32
        break;
        case 33:
            Write_Byte(19,0xF);
            Write_Byte(18,0xD);                               //  33
        break;
        case 34:
            Write_Byte(22,0xF);
            Write_Byte(21,0xD);                               //  34
        break;
        case 35:
            Write_Byte(25,0xF);
            Write_Byte(24,(0xC)|FaultBorder_Disp);            //  35
        break;
        case 36:
            Write_Byte(28,0xF);
            Write_Byte(27,(0xC)|Day_Disp);                    //  36
        break;
        case 37:
            Write_Byte(31,0xF);
            Write_Byte(30,(0xC)|Year_Disp);                   //  37
        break;
    }
}
/**
 * @brief Write 7 at the specific segment
 * @param[in] SegNo: there are 37 segments that can show decimal number (0-9)
 * @return Null
 */
void Write7(uint8_t SegNo){
    switch(SegNo){
        case 1:
            Write_Byte3(4,0x8);
            Write_Byte3(5,(DCVMdp2_Disp)|0xA);                //  1
        break;
        case 2:
            Write_Byte3(6,0x8);
            Write_Byte3(7,(DCVMdp1_Disp)|0xA);                //  2
        break;
        case 3:
            Write_Byte3(8,0x8);
            Write_Byte3(9,(DCMV_Disp)|0xA);                   //  3
        break;
        case 4:
            Write_Byte3(18,0x8);
            Write_Byte3(19,(isDCtoACOEnabled)|0xA);           //  4
        break;
        case 5:
            Write_Byte3(20,0x8);
            Write_Byte3(21,(DCVdp1_Disp)|0xA);                //  5
        break;
        case 6:
            Write_Byte3(22,0x8);
            Write_Byte3(23,(DCV_Disp)|0xA);                   //  6
        break;
        case 7:
            Write_Byte3(11,0x8);
            Write_Byte3(12,(isDCtoACOEnabled)|0xA);           //  7
        break;
        case 8:
            Write_Byte3(13,0x8);
            Write_Byte3(14,(DCAdp1_Disp)|0xA);                //  8
        break;
        case 9:
            Write_Byte3(15,0x8);
            Write_Byte3(16,(isDCtoACOEnabled)|0xA);           //  9
        break;
        case 10:
            Write_Byte3(27,0x1);
            Write_Byte3(26,(0x5)|(SolarV_Disp<<3));           //  10
        break;
        case 11:
            Write_Byte3(29,0x1);
            Write_Byte3(28,(SolarP1_Disp)|0xA);               //  11
        break;
        case 12:
            Write_Byte3(31,0x1);
            Write_Byte3(30,(SolarP2_Disp)|0xA);               //  12
        break;
        case 13:
            Write_Byte2(10,0x8);
            Write_Byte2(9,0xD);                               //  13
        break;
        case 14:
            Write_Byte2(12,0x8);
            Write_Byte2(11,(ACOVdp1_Disp)|0xA);               //  14
        break;
        case 15:
            Write_Byte2(14,0x8);
            Write_Byte2(13,(ACOVdp2_Disp)|0xA);               //  15
        break;
        case 16:
            Write_Byte2(25,0x8);
            Write_Byte2(24,(UtilityV_Disp)|0xA);              //  16
        break;
        case 17:
            Write_Byte2(27,0x8);
            Write_Byte2(26,0x5|(APL_Disp<<3));                //  17
        break;
        case 18:
            Write_Byte2(29,0x8);
            Write_Byte2(28,0x5|(UPS_Disp<<3));                //  18
        break;
        case 19:
            Write_Byte2(23,0x8);
            Write_Byte2(22,0xD);                              //  19
        break;
        case 20:
            Write_Byte2(21,0x8);
            Write_Byte2(20,(Utilityfdp1_Disp)|0xA);           //  20
        break;
        case 21:
            Write_Byte2(19,0x8);
            Write_Byte2(18,(UtilityfHz_Disp)|0xA);            //  21
        break;
        case 22:
            Write_Byte2(7,0x8);
            Write_Byte2(6,0xD);                               //  22
        break;
        case 23:
            Write_Byte2(5,0x8);
            Write_Byte2(4,(ACOfdp1_Disp)|0xA);                //  23
        break;
        case 24:
            Write_Byte2(3,0x8);
            Write_Byte2(2,(ACOfHz_Disp)|0xA);                 //  24
        break;
        case 25:
            Write_Byte(0,0x8);
            Write_Byte(1,0xB);                                //  25
        break;
        case 26:
            Write_Byte(2,0x8);
            Write_Byte(3,(SolarAdp1_Disp)|0xA);               //  26
        break;
        case 27:
            Write_Byte(4,0x8);
            Write_Byte(5,(SolarAIcon_Disp)|0xA);              //  27
        break;
        case 28:
            Write_Byte(7,0x1);
            Write_Byte(6,(SolarPowerW_Disp<<3)|0x5);          //  28
        break;
        case 29:
            Write_Byte(9,0x1);
            Write_Byte(8,0xB);                                //  29
        break;
        case 30:
            Write_Byte(11,0x1);
            Write_Byte(10,0xB);                               //  30
        break;
        case 31:
            Write_Byte(13,0x1);
            Write_Byte(12,0xB);                               //  31
        break;
        case 32:
            Write_Byte(16,0x1);
            Write_Byte(15,(0xA)|Fault_Disp);                  //  32
        break;
        case 33:
            Write_Byte(19,0x1);
            Write_Byte(18,0xB);                               //  33
        break;
        case 34:
            Write_Byte(22,0x1);
            Write_Byte(21,0xB);                               //  34
        break;
        case 35:
            Write_Byte(25,0x1);
            Write_Byte(24,(0xA)|FaultBorder_Disp);            //  35
        break;
        case 36:
            Write_Byte(28,0x1);
            Write_Byte(27,(0xA)|Day_Disp);                    //  36
        break;
        case 37:
            Write_Byte(31,0x1);
            Write_Byte(30,(0xA)|Year_Disp);                   //  37
        break;
    }
}
/**
 * @brief Write 8 at the specific segment
 * @param[in] SegNo: there are 37 segments that can show decimal number (0-9)
 * @return Null
 */
void Write8(uint8_t SegNo){
    switch(SegNo){
        case 1:
            Write_Byte3(4,0xF);
            Write_Byte3(5,(DCVMdp2_Disp)|0xE);                //  1
        break;
        case 2:
            Write_Byte3(6,0xF);
            Write_Byte3(7,(DCVMdp1_Disp)|0xE);                //  2
        break;
        case 3:
            Write_Byte3(8,0xF);
            Write_Byte3(9,(DCMV_Disp)|0xE);                   //  3
        break;
        case 4:
            Write_Byte3(18,0xF);
            Write_Byte3(19,(isDCtoACOEnabled)|0xE);           //  4
        break;
        case 5:
            Write_Byte3(20,0xF);
            Write_Byte3(21,(DCVdp1_Disp)|0xE);                //  5
        break;
        case 6:
            Write_Byte3(22,0xF);
            Write_Byte3(23,(DCV_Disp)|0xE);                   //  6
        break;
        case 7:
            Write_Byte3(11,0xF);
            Write_Byte3(12,(isDCtoACOEnabled)|0xE);           //  7
        break;
        case 8:
            Write_Byte3(13,0xF);
            Write_Byte3(14,(DCAdp1_Disp)|0xE);                //  8
        break;
        case 9:
            Write_Byte3(15,0xF);
            Write_Byte3(16,(isDCtoACOEnabled)|0xE);           //  9
        break;
        case 10:
            Write_Byte3(27,0xF);
            Write_Byte3(26,(0x7)|(SolarV_Disp<<3));           //  10
        break;
        case 11:
            Write_Byte3(29,0xF);
            Write_Byte3(28,(SolarP1_Disp)|0xE);               //  11
        break;
        case 12:
            Write_Byte3(31,0xF);
            Write_Byte3(30,(SolarP2_Disp)|0xE);               //  12
        break;
        case 13:
            Write_Byte2(10,0xF);
            Write_Byte2(9,0xF);                               //  13
        break;
        case 14:
            Write_Byte2(12,0xF);
            Write_Byte2(11,(ACOVdp1_Disp)|0xE);               //  14
        break;
        case 15:
            Write_Byte2(14,0xF);
            Write_Byte2(13,(ACOVdp2_Disp)|0xE);               //  15
        break;
        case 16:
            Write_Byte2(25,0xF);
            Write_Byte2(24,(UtilityV_Disp)|0xE);              //  16
        break;
        case 17:
            Write_Byte2(27,0xF);
            Write_Byte2(26,0x7|(APL_Disp<<3));                //  17
        break;
        case 18:
            Write_Byte2(29,0xF);
            Write_Byte2(28,0x7|(UPS_Disp<<3));                //  18
        break;
        case 19:
            Write_Byte2(23,0xF);
            Write_Byte2(22,0xF);                              //  19
        break;
        case 20:
            Write_Byte2(21,0xF);
            Write_Byte2(20,(Utilityfdp1_Disp)|0xE);           //  20
        break;
        case 21:
            Write_Byte2(19,0xF);
            Write_Byte2(18,(UtilityfHz_Disp)|0xE);            //  21
        break;
        case 22:
            Write_Byte2(7,0xF);
            Write_Byte2(6,0xF);                               //  22
        break;
        case 23:
            Write_Byte2(5,0xF);
            Write_Byte2(4,(ACOfdp1_Disp)|0xE);                //  23
        break;
        case 24:
            Write_Byte2(3,0xF);
            Write_Byte2(2,(ACOfHz_Disp)|0xE);                 //  24
        break;
        case 25:
            Write_Byte(0,0xF);
            Write_Byte(1,0xF);                                //  25
        break;
        case 26:
            Write_Byte(2,0xF);
            Write_Byte(3,(SolarAdp1_Disp)|0xE);               //  26
        break;
        case 27:
            Write_Byte(4,0xF);
            Write_Byte(5,(SolarAIcon_Disp)|0xE);              //  27
        break;
        case 28:
            Write_Byte(7,0xF);
            Write_Byte(6,(SolarPowerW_Disp<<3)|0x7);          //  28
        break;
        case 29:
            Write_Byte(9,0xF);
            Write_Byte(8,0xF);                                //  29
        break;
        case 30:
            Write_Byte(11,0xF);
            Write_Byte(10,0xF);                               //  30
        break;
        case 31:
            Write_Byte(13,0xF);
            Write_Byte(12,0xF);                               //  31
        break;
        case 32:
            Write_Byte(16,0xF);
            Write_Byte(15,(0xE)|Fault_Disp);                  //  32
        break;
        case 33:
            Write_Byte(19,0xF);
            Write_Byte(18,0xF);                               //  33
        break;
        case 34:
            Write_Byte(22,0xF);
            Write_Byte(21,0xF);                               //  34
        break;
        case 35:
            Write_Byte(25,0xF);
            Write_Byte(24,(0xE)|FaultBorder_Disp);            //  35
        break;
        case 36:
            Write_Byte(28,0xF);
            Write_Byte(27,(0xE)|Day_Disp);                    //  36
        break;
        case 37:
            Write_Byte(31,0xF);
            Write_Byte(30,(0xE)|Year_Disp);                   //  37
        break;
    }
}
/**
 * @brief Write 9 at the specific segment
 * @param[in] SegNo: there are 37 segments that can show decimal number (0-9)
 * @return Null
 */

void Write9(uint8_t SegNo){
    switch(SegNo){
        case 1:
            Write_Byte3(4,0xD);
            Write_Byte3(5,(DCVMdp2_Disp)|0xE);               //  1
        break;
        case 2:
            Write_Byte3(6,0xD);
            Write_Byte3(7,(DCVMdp1_Disp)|0xE);               //  2
        break;
        case 3:
            Write_Byte3(8,0xD);
            Write_Byte3(9,(DCMV_Disp)|0xE);                  //  3
        break;
        case 4:
            Write_Byte3(18,0xD);
            Write_Byte3(19,(isDCtoACOEnabled)|0xE);          //  4
        break;
        case 5:
            Write_Byte3(20,0xD);
            Write_Byte3(21,(DCVdp1_Disp)|0xE);               //  5
        break;
        case 6:
            Write_Byte3(22,0xD);
            Write_Byte3(23,(DCV_Disp)|0xE);                  //  6
        break;
        case 7:
            Write_Byte3(11,0xD);
            Write_Byte3(12,(isDCtoACOEnabled)|0xE);          //  7
        break;
        case 8:
            Write_Byte3(13,0xD);
            Write_Byte3(14,(DCAdp1_Disp)|0xE);               //  8
        break;
        case 9:
            Write_Byte3(15,0xD);
            Write_Byte3(16,(isDCtoACOEnabled)|0xE);          //  9
        break;
        case 10:
            Write_Byte3(27,0xB);
            Write_Byte3(26,(0x7)|(SolarV_Disp<<3));          //  10
        break;
        case 11:
            Write_Byte3(29,0xB);
            Write_Byte3(28,(SolarP1_Disp)|0xE);              //  11
        break;
        case 12:
            Write_Byte3(31,0xB);
            Write_Byte3(30,(SolarP2_Disp)|0xE);              //  12
        break;
        case 13:
            Write_Byte2(10,0xD);
            Write_Byte2(9,0xF);                              //  13
        break;
        case 14:
            Write_Byte2(12,0xD);
            Write_Byte2(11,(ACOVdp1_Disp)|0xE);              //  14
        break;
        case 15:
            Write_Byte2(14,0xD);
            Write_Byte2(13,(ACOVdp2_Disp)|0xE);              //  15
        break;
        case 16:
            Write_Byte2(25,0xD);
            Write_Byte2(24,(UtilityV_Disp)|0xE);             //  16
        break;
        case 17:
            Write_Byte2(27,0xD);
            Write_Byte2(26,0x7|(APL_Disp<<3));               //  17
        break;
        case 18:
            Write_Byte2(29,0xD);
            Write_Byte2(28,0x7|(UPS_Disp<<3));               //  18
        break;
        case 19:
            Write_Byte2(23,0xD);
            Write_Byte2(22,0xF);                             //  19
        break;
        case 20:
            Write_Byte2(21,0xD);
            Write_Byte2(20,(Utilityfdp1_Disp)|0xE);          //  20
        break;
        case 21:
            Write_Byte2(19,0xD);
            Write_Byte2(18,(UtilityfHz_Disp)|0xE);           //  21
        break;
        case 22:
            Write_Byte2(7,0xD);
            Write_Byte2(6,0xF);                              //  22
        break;
        case 23:
            Write_Byte2(5,0xD);
            Write_Byte2(4,(ACOfdp1_Disp)|0xE);               //  23
        break;
        case 24:
            Write_Byte2(3,0xD);
            Write_Byte2(2,(ACOfHz_Disp)|0xE);                //  24
        break;
        case 25:
            Write_Byte(0,0xD);
            Write_Byte(1,0xF);                               //  25
        break;
        case 26:
            Write_Byte(2,0xD);
            Write_Byte(3,(SolarAdp1_Disp)|0xE);              //  26
        break;
        case 27:
            Write_Byte(4,0xD);
            Write_Byte(5,(SolarAIcon_Disp)|0xE);             //  27
        break;
        case 28:
            Write_Byte(7,0xB);
            Write_Byte(6,(SolarPowerW_Disp<<3)|0x7);         //  28
        break;
        case 29:
            Write_Byte(9,0xB);
            Write_Byte(8,0xF);                               //  29
        break;
        case 30:
            Write_Byte(11,0xB);
            Write_Byte(10,0xF);                              //  30
        break;
        case 31:
            Write_Byte(13,0xB);
            Write_Byte(12,0xF);                              //  31
        break;
        case 32:
            Write_Byte(16,0xB);
            Write_Byte(15,(0xE)|Fault_Disp);                 //  32
        break;
        case 33:
            Write_Byte(19,0xB);
            Write_Byte(18,0xF);                              //  33
        break;
        case 34:
            Write_Byte(22,0xB);
            Write_Byte(21,0xF);                              //  34
        break;
        case 35:
            Write_Byte(25,0xB);
            Write_Byte(24,(0xE)|FaultBorder_Disp);           //  35
        break;
        case 36:
            Write_Byte(28,0xB);
            Write_Byte(27,(0xE)|Day_Disp);                   //  36
        break;
        case 37:
            Write_Byte(31,0xB);
            Write_Byte(30,(0xE)|Year_Disp);                  //  37
        break;
    }
}


/**
 * @brief Write A at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_A(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0x7);
        Write_Byte(15,(0xE)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0x7);
        Write_Byte(18,0xE);
        break;
    case 34:
        Write_Byte(22,0x7);
        Write_Byte(21,0xE);
        break;
    case 35:
        Write_Byte(25,0x7);
        Write_Byte(24,(0xE)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0x7);
        Write_Byte(27,(0xE)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0x7);
        Write_Byte(30,(0xE)|Year_Disp);
        break;
    }
}
/**
 * @brief Write b at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_b(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0xE);
        Write_Byte(15,(0xC)|Fault_Disp);
    break;
    case 33:
        Write_Byte(19,0xE);
        Write_Byte(18,0xC);
        break;
    case 34:
        Write_Byte(22,0xE);
        Write_Byte(21,0xC);
        break;
    case 35:
        Write_Byte(25,0xE);
        Write_Byte(24,(0xC)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0xE);
        Write_Byte(27,(0xC)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0xE);
        Write_Byte(30,(0xC)|Year_Disp);
        break;
    }
}
/**
 * @brief Write C at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_C(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0xF);
        Write_Byte(15,(0x0)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0xF);
        Write_Byte(18,0x0);
        break;
    case 34:
        Write_Byte(22,0xF);
        Write_Byte(21,0x0);
        break;
    case 35:
        Write_Byte(25,0xF);
        Write_Byte(24,(0x0)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0xF);
        Write_Byte(27,(0x0)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0xF);
        Write_Byte(30,(0x0)|Year_Disp);
        break;
    }
}
/**
 * @brief Write c at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_c(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0xC);
        Write_Byte(15,(0x4)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0xC);
        Write_Byte(18,0x4);
        break;
    case 34:
        Write_Byte(22,0xC);
        Write_Byte(21,0x4);
        break;
    case 35:
        Write_Byte(25,0xC);
        Write_Byte(24,(0x4)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0xC);
        Write_Byte(27,(0x4)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0xC);
        Write_Byte(30,(0x4)|Year_Disp);
        break;
    }
}
/**
 * @brief Write d at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_d(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0xC);
        Write_Byte(15,(0xE)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0xC);
        Write_Byte(18,0xE);
        break;
    case 34:
        Write_Byte(22,0xC);
        Write_Byte(21,0xE);
        break;
    case 35:
        Write_Byte(25,0xC);
        Write_Byte(24,(0xE)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0xC);
        Write_Byte(27,(0xE)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0xC);
        Write_Byte(30,(0xE)|Year_Disp);
        break;
    }
}
/**
 * @brief Write E at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_E(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0xF);
        Write_Byte(15,(0x4)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0xF);
        Write_Byte(18,0x4);
        break;
    case 34:
        Write_Byte(22,0xF);
        Write_Byte(21,0x4);
        break;
    case 35:
        Write_Byte(25,0xF);
        Write_Byte(24,(0x4)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0xF);
        Write_Byte(27,(0x4)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0xF);
        Write_Byte(30,(0x4)|Year_Disp);
        break;
    }
}
/**
 * @brief Write F at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_F(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0x7);
        Write_Byte(15,(0x4)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0x7);
        Write_Byte(18,0x4);
        break;
    case 34:
        Write_Byte(22,0x7);
        Write_Byte(21,0x4);
        break;
    case 35:
        Write_Byte(25,0x7);
        Write_Byte(24,(0x4)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0x7);
        Write_Byte(27,(0x4)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0x7);
        Write_Byte(30,(0x4)|Year_Disp);
        break;
    }
}
/**
 * @brief Write g at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_g(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0xB);
        Write_Byte(15,(0xE)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0xB);
        Write_Byte(18,0xE);
        break;
    case 34:
        Write_Byte(22,0xB);
        Write_Byte(21,0xE);
        break;
    case 35:
        Write_Byte(25,0xB);
        Write_Byte(24,(0xE)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0xB);
        Write_Byte(27,(0xE)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0xB);
        Write_Byte(30,(0xE)|Year_Disp);
        break;
    }
}
/**
 * @brief Write G at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_G(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0xF);
        Write_Byte(15,(0x8)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0xF);
        Write_Byte(18,0x8);
        break;
    case 34:
        Write_Byte(22,0xF);
        Write_Byte(21,0x8);
        break;
    case 35:
        Write_Byte(25,0xF);
        Write_Byte(24,(0x8)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0xF);
        Write_Byte(27,(0x8)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0xF);
        Write_Byte(30,(0x8)|Year_Disp);
        break;
    }
}
/**
 * @brief Write H at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_H(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0x6);
        Write_Byte(15,(0xE)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0x6);
        Write_Byte(18,0xE);
        break;
    case 34:
        Write_Byte(22,0x6);
        Write_Byte(21,0xE);
        break;
    case 35:
        Write_Byte(25,0x6);
        Write_Byte(24,(0xE)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0x6);
        Write_Byte(27,(0xE)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0x6);
        Write_Byte(30,(0xE)|Year_Disp);
        break;
    }
}
/**
 * @brief Write h at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_h(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0x6);
        Write_Byte(15,(0xC)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0x6);
        Write_Byte(18,0xC);
        break;
    case 34:
        Write_Byte(22,0x6);
        Write_Byte(21,0xC);
        break;
    case 35:
        Write_Byte(25,0x6);
        Write_Byte(24,(0xC)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0x6);
        Write_Byte(27,(0xC)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0x6);
        Write_Byte(30,(0xC)|Year_Disp);
        break;
    }
}
/**
 * @brief Write i at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_i(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0x1);
        Write_Byte(15,(0x8)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0x1);
        Write_Byte(18,0x8);
        break;
    case 34:
        Write_Byte(22,0x1);
        Write_Byte(21,0x8);
        break;
    case 35:
        Write_Byte(25,0x1);
        Write_Byte(24,(0x8)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0x1);
        Write_Byte(27,(0x8)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0x1);
        Write_Byte(30,(0x8)|Year_Disp);
        break;
    }
}
/**
 * @brief Write I at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_I(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0x0);
        Write_Byte(15,(0xA)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0x0);
        Write_Byte(18,0xA);
        break;
    case 34:
        Write_Byte(22,0x0);
        Write_Byte(21,0xA);
        break;
    case 35:
        Write_Byte(25,0x0);
        Write_Byte(24,(0xA)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0x0);
        Write_Byte(27,(0xA)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0x0);
        Write_Byte(30,(0xA)|Year_Disp);
        break;
    }
}
/**
 * @brief Write j at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_j(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0x9);
        Write_Byte(15,(0x8)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0x9);
        Write_Byte(18,0x8);
        break;
    case 34:
        Write_Byte(22,0x9);
        Write_Byte(21,0x8);
        break;
    case 35:
        Write_Byte(25,0x9);
        Write_Byte(24,(0x8)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0x9);
        Write_Byte(27,(0x8)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0x9);
        Write_Byte(30,(0x8)|Year_Disp);
        break;
    }
}
/**
 * @brief Write k at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_k(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0x7);
        Write_Byte(15,(0xC)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0x7);
        Write_Byte(18,0xC);
        break;
    case 34:
        Write_Byte(22,0x7);
        Write_Byte(21,0xC);
        break;
    case 35:
        Write_Byte(25,0x7);
        Write_Byte(24,(0xC)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0x7);
        Write_Byte(27,(0xC)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0x7);
        Write_Byte(30,(0xC)|Year_Disp);
        break;
    }
}
/**
 * @brief Write L at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_L(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0xE);
        Write_Byte(15,(0x0)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0xE);
        Write_Byte(18,0x0);
        break;
    case 34:
        Write_Byte(22,0xE);
        Write_Byte(21,0x0);
        break;
    case 35:
        Write_Byte(25,0xE);
        Write_Byte(24,(0x0)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0xE);
        Write_Byte(27,(0x0)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0xE);
        Write_Byte(30,(0x0)|Year_Disp);
        break;
    }
}
/**
 * @brief Write l at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_l(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0x6);
        Write_Byte(15,(0x0)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0x6);
        Write_Byte(18,0x0);
        break;
    case 34:
        Write_Byte(22,0x6);
        Write_Byte(21,0x0);
        break;
    case 35:
        Write_Byte(25,0x6);
        Write_Byte(24,(0x0)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0x6);
        Write_Byte(27,(0x0)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0x6);
        Write_Byte(30,(0x0)|Year_Disp);
        break;
    }
}
/**
 * @brief Write n at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_n(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0x4);
        Write_Byte(15,(0xC)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0x4);
        Write_Byte(18,0xC);
        break;
    case 34:
        Write_Byte(22,0x4);
        Write_Byte(21,0xC);
        break;
    case 35:
        Write_Byte(25,0x4);
        Write_Byte(24,(0xC)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0x4);
        Write_Byte(27,(0xC)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0x4);
        Write_Byte(30,(0xC)|Year_Disp);
        break;
    }
}
/**
 * @brief Write N at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_N(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0x7);
        Write_Byte(15,(0xA)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0x7);
        Write_Byte(18,0xA);
        break;
    case 34:
        Write_Byte(22,0x7);
        Write_Byte(21,0xA);
        break;
    case 35:
        Write_Byte(25,0x7);
        Write_Byte(24,(0xA)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0x7);
        Write_Byte(27,(0xA)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0x7);
        Write_Byte(30,(0xA)|Year_Disp);
        break;
    }
}
/**
 * @brief Write O at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_O(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0xF);
        Write_Byte(15,(0xA)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0xF);
        Write_Byte(18,0xA);
        break;
    case 34:
        Write_Byte(22,0xF);
        Write_Byte(21,0xA);
        break;
    case 35:
        Write_Byte(25,0xF);
        Write_Byte(24,(0xA)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0xF);
        Write_Byte(27,(0xA)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0xF);
        Write_Byte(30,(0xA)|Year_Disp);
        break;
    }
}
/**
 * @brief Write o at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_o(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0xC);
        Write_Byte(15,(0xC)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0xC);
        Write_Byte(18,0xC);
        break;
    case 34:
        Write_Byte(22,0xC);
        Write_Byte(21,0xC);
        break;
    case 35:
        Write_Byte(25,0xC);
        Write_Byte(24,(0xC)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0xC);
        Write_Byte(27,(0xC)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0xC);
        Write_Byte(30,(0xC)|Year_Disp);
        break;
    }
}
/**
 * @brief Write P at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_P(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0x7);
        Write_Byte(15,(0x6)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0x7);
        Write_Byte(18,0x6);
        break;
    case 34:
        Write_Byte(22,0x7);
        Write_Byte(21,0x6);
        break;
    case 35:
        Write_Byte(25,0x7);
        Write_Byte(24,(0x6)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0x7);
        Write_Byte(27,(0x6)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0x7);
        Write_Byte(30,(0x6)|Year_Disp);
        break;
    }
}
/**
 * @brief Write q at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_q(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0x3);
        Write_Byte(15,(0xE)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0x3);
        Write_Byte(18,0xE);
        break;
    case 34:
        Write_Byte(22,0x3);
        Write_Byte(21,0xE);
        break;
    case 35:
        Write_Byte(25,0x3);
        Write_Byte(24,(0xE)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0x3);
        Write_Byte(27,(0xE)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0x3);
        Write_Byte(30,(0xE)|Year_Disp);
        break;
    }
}
/**
 * @brief Write r at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_r(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0x6);
        Write_Byte(15,(0x4)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0x6);
        Write_Byte(18,0x4);
        break;
    case 34:
        Write_Byte(22,0x6);
        Write_Byte(21,0x4);
        break;
    case 35:
        Write_Byte(25,0x6);
        Write_Byte(24,(0x4)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0x6);
        Write_Byte(27,(0x4)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0x6);
        Write_Byte(30,(0x4)|Year_Disp);
        break;
    }
}
/**
 * @brief Write S at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_S(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0xB);
        Write_Byte(15,(0xC)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0xB);
        Write_Byte(18,0xC);
        break;
    case 34:
        Write_Byte(22,0xB);
        Write_Byte(21,0xC);
        break;
    case 35:
        Write_Byte(25,0xB);
        Write_Byte(24,(0xC)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0xB);
        Write_Byte(27,(0xC)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0xB);
        Write_Byte(30,(0xC)|Year_Disp);
        break;
    }
}
/**
 * @brief Write t at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_t(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0xE);
        Write_Byte(15,(0x4)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0xE);
        Write_Byte(18,0x4);
        break;
    case 34:
        Write_Byte(22,0xE);
        Write_Byte(21,0x4);
        break;
    case 35:
        Write_Byte(25,0xE);
        Write_Byte(24,(0x4)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0xE);
        Write_Byte(27,(0x4)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0xE);
        Write_Byte(30,(0x4)|Year_Disp);
        break;
    }
}
/**
 * @brief Write U at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_U(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0xE);
        Write_Byte(15,(0xA)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0xE);
        Write_Byte(18,0xA);
        break;
    case 34:
        Write_Byte(22,0xE);
        Write_Byte(21,0xA);
        break;
    case 35:
        Write_Byte(25,0xE);
        Write_Byte(24,(0xA)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0xE);
        Write_Byte(27,(0xA)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0xE);
        Write_Byte(30,(0xA)|Year_Disp);
        break;
    }
}
/**
 * @brief Write u at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_u(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0xC);
        Write_Byte(15,(0x8)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0xC);
        Write_Byte(18,0x8);
        break;
    case 34:
        Write_Byte(22,0xC);
        Write_Byte(21,0x8);
        break;
    case 35:
        Write_Byte(25,0xC);
        Write_Byte(24,(0x8)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0xC);
        Write_Byte(27,(0x8)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0xC);
        Write_Byte(30,(0x8)|Year_Disp);
        break;
    }
}
/**
 * @brief Write v at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_v(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0x2);
        Write_Byte(15,(0x6)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0x2);
        Write_Byte(18,0x6);
        break;
    case 34:
        Write_Byte(22,0x2);
        Write_Byte(21,0x6);
        break;
    case 35:
        Write_Byte(25,0x2);
        Write_Byte(24,(0x6)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0x2);
        Write_Byte(27,(0x6)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0x2);
        Write_Byte(30,(0x6)|Year_Disp);
        break;
    }
}
/**
 * @brief Write y at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_y(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0x2);
        Write_Byte(15,(0xE)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0x2);
        Write_Byte(18,0xE);
        break;
    case 34:
        Write_Byte(22,0x2);
        Write_Byte(21,0xE);
        break;
    case 35:
        Write_Byte(25,0x2);
        Write_Byte(24,(0xE)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0x2);
        Write_Byte(27,(0xE)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0x2);
        Write_Byte(30,(0xE)|Year_Disp);
        break;
    }
}
/**
 * @brief Write z at the specific segment
 * @param[in] SegNo: there are 6 segments 32 - 37 that can show Alphabets (A-Z), (a-z)
 * @return Null
 */
void Write_z(uint8_t SegNo){
    switch(SegNo){
    case 32:
        Write_Byte(16,0xD);
        Write_Byte(15,(0x2)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0xD);
        Write_Byte(18,0x2);
        break;
    case 34:
        Write_Byte(22,0xD);
        Write_Byte(21,0x2);
        break;
    case 35:
        Write_Byte(25,0xD);
        Write_Byte(24,(0x2)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0xD);
        Write_Byte(27,(0x2)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0xD);
        Write_Byte(30,(0x2)|Year_Disp);
        break;
    }
}
/**
 * @brief In last line there are 5 set of dot, dash, and colon which can be used for multiple purposes to display
 * @param[in] pos:      at which place/position of point should enable
 * @param[in] point:    tells which one to enable
 *                          fPoint: floating point
 *                          hypen : dash
 *                          colon : double dot colon
 * @return Null
 */

void DispfloatingPoint(uint8_t pos, uint8_t point){
    switch(pos){
    case 1:
        if(point == fPoint){
            Write_Byte(17, 0x8);
        }else if(point == hypen){
            Write_Byte(17, 0x4);
        }else if(point == colon){
            Write_Byte(17, 0x2);
        }
        break;
    case 2:
        if(point == fPoint){
            Write_Byte(20, 0x8);
        }else if(point == hypen){
            Write_Byte(20, 0x4);
        }else if(point == colon){
            Write_Byte(20, 0x2);
        }
        break;
    case 3:
        if(point == fPoint){
            Write_Byte(23, 0x8|SettingSign);
        }else if(point == hypen)        {
            Write_Byte(23, 0x4|SettingSign);
        }else if(point == colon){
            Write_Byte(23, 0x2|SettingSign);
        }
        break;
    case 4:
        if(point == fPoint)
        {
            Write_Byte(26, 0x8|Setting);
        }else if(point == hypen)
        {
            Write_Byte(26, 0x4|Setting);
        }else if(point == colon)
        {
            Write_Byte(26, 0x2|Setting);
        }
        break;
    case 5:
        if(point == fPoint)
        {
            Write_Byte(29, 0x8|Month);
        }else if(point == hypen)
        {
            Write_Byte(29, 0x4|Month);
        }else if(point == colon)
        {
            Write_Byte(29, 0x2|Month);
        }
        break;
    }
}
/**
 * @brief Displays a number on the specified segment.
 *
 * This function takes a digit (0-9) and displays it on a specific segment of the display.
 * The digit is written to the segment using the corresponding Write function for each number.
 *
 * @param cnt   The digit (0-9) to display.
 * @param SegNo The segment number where the digit will be displayed.
 */

void DispCount(uint8_t cnt, uint8_t SegNo){
    switch(cnt){
    case 0:
        Write0(SegNo);
        Delayms(10);
        break;
    case 1:
        Write1(SegNo);
        Delayms(10);
        break;
    case 2:
        Write2(SegNo);
        Delayms(10);
        break;
    case 3:
        Write3(SegNo);
        Delayms(10);
        break;
    case 4:
        Write4(SegNo);
        Delayms(10);
        break;
    case 5:
        Write5(SegNo);
        Delayms(10);
        break;
    case 6:
        Write6(SegNo);
        Delayms(10);
        break;
    case 7:
        Write7(SegNo);
        Delayms(10);
        break;
    case 8:
        Write8(SegNo);
        Delayms(10);
        break;
    case 9:
        Write9(SegNo);
        Delayms(10);
        break;
    }
}


/**
 * @brief ClearSeg clear the last 6 segments of string display
 * @param[in] SegNo: clear the specific segment ranges between (32-37)
 * @return Null
 */

void ClearSeg(uint8_t SegNo){
    Write_Byte(17, 0x0);
    Write_Byte(20, 0x0);
    Write_Byte(23, 0x0|SettingSign);
    Write_Byte(26, 0x0|Setting);
    Write_Byte(29, 0x0|Month);
    switch(SegNo){
    case 32:
        Write_Byte(16,0x0);
        Write_Byte(15,(0x0)|Fault_Disp);
        break;
    case 33:
        Write_Byte(19,0x0);
        Write_Byte(18,0x0);
        break;
    case 34:
        Write_Byte(22,0x0);
        Write_Byte(21,0x0);
        break;
    case 35:
        Write_Byte(25,0x0);
        Write_Byte(24,(0x0)|FaultBorder_Disp);
        break;
    case 36:
        Write_Byte(28,0x0);
        Write_Byte(27,(0x0)|Day_Disp);
        break;
    case 37:
        Write_Byte(31,0x0);
        Write_Byte(30,(0x0)|Year_Disp);
        break;
    }
}
/**
 * @brief DisplayAlphabet display specific character at specific position
 * @param[in] SegNo: there are 6 segments that can show Alphabet (32-37)
 * @return Null
 */
void DispAlphabet(char c, uint8_t SegNo){

    switch(c){
    case 'A':
        Write_A(SegNo);
        Delayms(10);
        break;
    case 'a':
        Write_A(SegNo);
        Delayms(10);
        break;
    case 'b':
        Write_b(SegNo);
        Delayms(10);
        break;
    case 'B':
        Write_b(SegNo);
        Delayms(10);
        break;
    case 'C':
        Write_C(SegNo);
        Delayms(10);
        break;
    case 'c':
        Write_c(SegNo);
        Delayms(10);
        break;
    case 'D':
        Write_d(SegNo);
        Delayms(10);
        break;
    case 'd':
        Write_d(SegNo);
        Delayms(10);
        break;
    case 'e':
        Write_E(SegNo);
        Delayms(10);
        break;
    case 'E':
        Write_E(SegNo);
        Delayms(10);
        break;
    case 'F':
        Write_F(SegNo);
        Delayms(10);
        break;
    case 'f':
        Write_F(SegNo);
        Delayms(10);
        break;
    case 'g':
        Write_g(SegNo);
        Delayms(10);
        break;
    case 'G':
        Write_G(SegNo);
        Delayms(10);
        break;
    case 'H':
        Write_H(SegNo);
        Delayms(10);
        break;
    case 'h':
        Write_h(SegNo);
        Delayms(10);
        break;
    case 'i':
        Write_i(SegNo);
        Delayms(10);
        break;
    case 'I':
        Write_I(SegNo);
        Delayms(10);
        break;
    case 'j':
        Write_j(SegNo);
        Delayms(10);
        break;
    case 'J':
        Write_j(SegNo);
        Delayms(10);
        break;
    case 'k':
        Write_k(SegNo);
        Delayms(10);
        break;
    case 'K':
        Write_k(SegNo);
        Delayms(10);
        break;
    case 'L':
        Write_L(SegNo);
        Delayms(10);
        break;
    case 'l':
        Write_l(SegNo);
        Delayms(10);
        break;

    case 'n':
        Write_n(SegNo);
        Delayms(10);
        break;

    case 'N':
        Write_N(SegNo);
        Delayms(10);
        break;

    case 'O':
        Write_O(SegNo);
        Delayms(10);
        break;

    case 'o':
        Write_o(SegNo);
        Delayms(10);
        break;

    case 'P':
        Write_P(SegNo);
        Delayms(10);
        break;

    case 'p':
        Write_P(SegNo);
        Delayms(10);
        break;

    case 'q':
        Write_q(SegNo);
        Delayms(10);
        break;

    case 'Q':
        Write_q(SegNo);
        Delayms(10);
        break;

    case 'R':
        Write_r(SegNo);
        Delayms(10);
        break;

    case 'r':
        Write_r(SegNo);
        Delayms(10);
        break;

    case 'S':
        Write_S(SegNo);
        Delayms(10);
        break;

    case 's':
        Write_S(SegNo);
        Delayms(10);
        break;

    case 't':
        Write_t(SegNo);
        Delayms(10);
        break;

    case 'T':
        Write_t(SegNo);
        Delayms(10);
        break;

    case 'U':
        Write_U(SegNo);
        Delayms(10);
        break;

    case 'u':
        Write_u(SegNo);
        Delayms(10);
        break;

    case 'y':
        Write_y(SegNo);
        Delayms(10);
        break;

    case 'Y':
        Write_y(SegNo);
        Delayms(10);
        break;
    case 'm':
        Write_n(SegNo);
        Delayms(10);
        break;

    case 'M':
        Write_n(SegNo);
        Delayms(10);
        break;

    case 'v':
        Write_v(SegNo);
        Delayms(10);
        break;

    case 'V':
        Write_v(SegNo);
        Delayms(10);
        break;

    case 'w':
        Write_u(SegNo);
        Delayms(10);
        break;

    case 'W':
        Write_u(SegNo);
        Delayms(10);
        break;

    case 'x':
        Write_u(SegNo);
        Delayms(10);
        break;

    case 'X':
        Write_u(SegNo);
        Delayms(10);
        break;

    case 'z':
        Write_z(SegNo);
        Delayms(10);
        break;

    case 'Z':
        Write_z(SegNo);
        Delayms(10);
        break;
    case '0':
        Write0(SegNo);
        Delayms(10);
        break;
    case '1':
        Write1(SegNo);
        Delayms(10);
        break;
    case '2':
        Write2(SegNo);
        Delayms(10);
        break;
    case '3':
        Write3(SegNo);
        Delayms(10);
        break;
    case '4':
        Write4(SegNo);
        Delayms(10);
        break;
    case '5':
        Write5(SegNo);
        Delayms(10);
        break;
    case '6':
        Write6(SegNo);
        Delayms(10);
        break;
    case '7':
        Write7(SegNo);
        Delayms(10);
        break;
    case '8':
        Write8(SegNo);
        Delayms(10);
        break;
    case '9':
        Write9(SegNo);
        Delayms(10);
        break;
    }
}
/**
 * @brief DCMainVoltageDisp shows DC Voltage at SEG (1-3)
 * @param[in] Val: float value to display
 * @return Null
 */
void DCMainVoltageDisp(float Val){
    uint8_t x=0,y=0,z=0;
    uint8_t decimal_part = 0;

    if(Val>999){
        while(1){

        }
    }
    DCMV_Disp = Enable;
    if(Val>=100){
        DCVMdp1_Disp = Disable;
        DCVMdp2_Disp = Disable;
        x = Val/100;
        y = (Val-(x*100))/10;
        z = (Val-((x*100)+(y*10)));
    }
    else if(Val<100&&Val>=10){
        DCVMdp1_Disp = Enable;
        DCVMdp2_Disp = Disable;
        x = (Val)/10;
        y = (Val-(x*10));
        decimal_part = (uint8_t)((Val - (int)Val) * 10);
        z = decimal_part;
    }else if(Val<10&&Val>0){
        DCVMdp1_Disp = Disable;
        DCVMdp2_Disp = Enable;
        x = Val;
        decimal_part = (uint8_t)((Val - (int)Val) * 100);
        y = decimal_part/10;
        z = decimal_part-(y*10);
    }

    DispCount(x, 1);
    DispCount(y, 2);
    DispCount(z, 3);
}
/**
 * @brief DCVoltageDisp shows DC Voltage at SEG (4-6)
 * @param[in] Val: float value to display
 * @return Null
 */
void DCVoltageDisp(float Val){
    uint8_t x=0,y=0,z=0;
    uint8_t decimal_part = 0;

    if(Val>999){
        while(1){

        }
    }
    DCV_Disp = Enable;
    if(Val>=100){
        DCVdp1_Disp = Disable;
        x = Val/100;
        y = (Val-(x*100))/10;
        z = (Val-((x*100)+(y*10)));
    }
    else if(Val<100&&Val>=10){
        DCVdp1_Disp = Enable;
        x = (Val)/10;
        y = (Val-(x*10));
        decimal_part = (uint8_t)((Val - (int)Val) * 10);
        z = decimal_part;
    }else if(Val<10&&Val>0){
        DCVdp1_Disp = Enable;
        x = 0;
        y = Val;
        decimal_part = (uint8_t)((Val - (int)Val) * 10);
        z = decimal_part;
    }

    DispCount(x, 4);
    DispCount(y, 5);
    DispCount(z, 6);
}
/**
 * @brief DCAmpereDisp shows DC Ampere at SEG (7-9)
 * @param[in] Val: float value to display
 * @return Null
 */
void DCAmpereDisp(float Val){
    uint8_t x=0,y=0,z=0;
    uint8_t decimal_part = 0;

    if(Val>999){
        while(1){

        }
    }
    isDCAEnabled = Enable;
    Write_Byte3(17,isDCAEnabled);
    if(Val>=100){
        DCAdp1_Disp = Disable;
        x = Val/100;
        y = (Val-(x*100))/10;
        z = (Val-((x*100)+(y*10)));
    }
    else if(Val<100&&Val>=10){
        DCAdp1_Disp = Enable;
        x = (Val)/10;
        y = (Val-(x*10));
        decimal_part = (uint8_t)((Val - (int)Val) * 10);
        z = decimal_part;
    }else if(Val<10&&Val>0){
        DCAdp1_Disp = Enable;
        x = 0;
        y = Val;
        decimal_part = (uint8_t)((Val - (int)Val) * 10);
        z = decimal_part;
    }

    DispCount(x, 7);
    DispCount(y, 8);
    DispCount(z, 9);
}
/**
 * @brief SolarVoltageDisp shows Solar Input Voltage at SEG (12-10)
 * @param[in] Val: float value to display
 * @return Null
 */
void SolarVoltageDisp(float Val){
    uint8_t x=0,y=0,z=0;


    if(Val>999){
        while(1){

        }
    }
    SolarV_Disp = Enable;
    if(Val>=100){
        x = Val/100;
        y = (Val-(x*100))/10;
        z = (Val-((x*100)+(y*10)));
    }
    else if(Val<100&&Val>=10){
        x = 0;
        y = (Val)/10;
        z = (Val-(y*10));
    }else if(Val<10&&Val>0){
        x = 0;
        y = 0;
        z = Val;
    }

    DispCount(x, 12);
    DispCount(y, 11);
    DispCount(z, 10);
}
/**
 * @brief ACOVoltageDisp shows main AC Voltage at SEG (15-13)
 * @param[in] Val: float value to display
 * @param[in] DType: to show unit of (V), (A), (W) or Nothing to show
 * @return Null
 */
void ACOVoltageDisp(float Val, uint8_t DType){
    uint8_t x=0,y=0,z=0;
    uint8_t decimal_part = 0;

    switch(DType){

        case Nothing:
            Write_Byte2(8, 0x0);
        break;
        case Voltage:
            Write_Byte2(8, 0x8);
            break;
        case Ampere:
            Write_Byte2(8,0x4);
            break;
        case Watt:
            Write_Byte2(8,0x2);
            break;
        case KWatt:
            Write_Byte2(8,0x3);
            break;
    }

    if(Val>999){
        while(1){

        }
    }

    if(Val>=100){
        ACOVdp1_Disp = Disable;
        ACOVdp2_Disp = Disable;
        x = Val/100;
        y = (Val-(x*100))/10;
        z = (Val-((x*100)+(y*10)));
    }
    else if(Val<100&&Val>=10){
        ACOVdp1_Disp = Enable;
        ACOVdp2_Disp = Disable;
        x = (Val)/10;
        y = (Val-(x*10));
        decimal_part = (uint8_t)((Val - (int)Val) * 10);
        z = decimal_part;
    }else if(Val<10&&Val>0){
        ACOVdp1_Disp = Disable;
        ACOVdp2_Disp = Enable;
        x = Val;
        decimal_part = (uint8_t)((Val - (int)Val) * 100);
        y = decimal_part/10;
        z = decimal_part-(y*10);
    }
    DispCount(x, 15);
    DispCount(y, 14);
    DispCount(z, 13);
}
/**
 * @brief ACIVoltageDisp shows AC Voltage of incoming supply from UPS or Grid at SEG (18-16)
 * @param[in] Val: float value to display
 * @return Null
 */
void ACIVoltageDisp(float Val){
    uint8_t x=0,y=0,z=0;

    if(Val>999){
        while(1){

        }
    }
    UtilityV_Disp = Enable;
    if(Val>=100){
        x = Val/100;
        y = (Val-(x*100))/10;
        z = (Val-((x*100)+(y*10)));
    }
    else if(Val<100&&Val>=10){
        x = 0;
        y = (Val)/10;
        z = (Val-(y*10));
    }else if(Val<10&&Val>0){
        x = 0;
        y = 0;
        z = Val;
    }
    DispCount(x, 18);
    DispCount(y, 17);
    DispCount(z, 16);
}
/**
 * @brief ACIFreqDisp shows Frequency of AC of incoming supply from UPS or Grid at SEG (19-21)
 * @param[in] Val: float value to display
 * @return Null
 */
void ACIFreqDisp(float Val){
    uint8_t x=0,y=0,z=0;
    uint8_t decimal_part = 0;

    if(Val>999){
        while(1){

        }
    }
    UtilityfHz_Disp = Enable;
    if(Val>=100){
        Utilityfdp1_Disp = Disable;
        x = Val/100;
        y = (Val-(x*100))/10;
        z = (Val-((x*100)+(y*10)));
    }
    else if(Val<100&&Val>=10){
        Utilityfdp1_Disp = Enable;
        x = (Val)/10;
        y = (Val-(x*10));
        decimal_part = (uint8_t)((Val - (int)Val) * 10);
        z = decimal_part;
    }else if(Val<10&&Val>0){
        Utilityfdp1_Disp = Enable;
        x = 0;
        y = Val;
        decimal_part = (uint8_t)((Val - (int)Val) * 10);
        z = decimal_part;
    }
    DispCount(x, 19);
    DispCount(y, 20);
    DispCount(z, 21);
}
/**
 * @brief ACOFreqDisp shows Frequency of AC of Output at SEG (22-24)
 * @param[in] Val: float value to display
 * @return Null
 */
void ACOFreqDisp(float Val){
    uint8_t x=0,y=0,z=0;
    uint8_t decimal_part = 0;

    if(Val>999){
        while(1){

        }
    }
    ACOfHz_Disp = Enable;
    if(Val>=100){
        ACOfdp1_Disp = Disable;
        x = Val/100;
        y = (Val-(x*100))/10;
        z = (Val-((x*100)+(y*10)));
    }
    else if(Val<100&&Val>=10){
        ACOfdp1_Disp = Enable;
        x = (Val)/10;
        y = (Val-(x*10));
        decimal_part = (uint8_t)((Val - (int)Val) * 10);
        z = decimal_part;
    }else if(Val<10&&Val>0){
        ACOfdp1_Disp = Enable;
        x = 0;
        y = Val;
        decimal_part = (uint8_t)((Val - (int)Val) * 10);
        z = decimal_part;
    }
    DispCount(x, 22);
    DispCount(y, 23);
    DispCount(z, 24);
}
/**
 * @brief SolarAmpereDisp shows DC Current Value coming from Solar at SEG (19-21)
 * @param[in] Val: float value to display
 * @return Null
 */
void SolarAmpereDisp(float Val){
    uint8_t x=0,y=0,z=0;
    uint8_t decimal_part = 0;

    if(Val>999){
        while(1){

        }
    }
    SolarAIcon_Disp = Enable;
    if(Val>=100){
        SolarAdp1_Disp = Disable;
        x = Val/100;
        y = (Val-(x*100))/10;
        z = (Val-((x*100)+(y*10)));
    }
    else if(Val<100&&Val>=10){
        SolarAdp1_Disp = Enable;
        x = (Val)/10;
        y = (Val-(x*10));
        decimal_part = (uint8_t)((Val - (int)Val) * 10);
        z = decimal_part;
    }else if(Val<10&&Val>0){
        SolarAdp1_Disp = Enable;
        x = 0;
        y = Val;
        decimal_part = (uint8_t)((Val - (int)Val) * 10);
        z = decimal_part;
    }
    DispCount(x, 25);
    DispCount(y, 26);
    DispCount(z, 27);
}
/**
 * @brief SolarPowerDisp shows DC Power Value coming from Solar at SEG (19-21)
 * @param[in] Val: float value to display
 * @return Null
 */
void SolarPowerDisp(float Val){
    uint8_t x=0,y=0,z=0, z1=0;


    if(Val>9999){
        while(1){

        }
    }
    SolarPowerW_Disp = Enable;
    if(Val>=1000){
        x = Val/1000;
        y = (Val-(x*1000))/100;
        z = (Val-((x*1000)+(y*100)))/10;
        z1 = (Val-((x*1000)+(y*100)+(z*10)));
    }
    else if(Val<1000&&Val>=100){
        x = 0;
        y = (Val)/100;
        z = (Val-(y*100))/10;
        z1 = (Val-(y*100)-(z*10));
    }else if(Val<100&&Val>=10){
        x = 0;
        y = 0;
        z = Val/10;
        z1 = (Val-(z*10));
    }else if(Val<10){
        x = 0;
        y = 0;
        z = 0;
        z1 = Val;
    }

    DispCount(x, 31);
    DispCount(y, 30);
    DispCount(z, 29);
    DispCount(z1, 28);
}
/**
 * @brief LED_ON is just a utility function used to turn on LED
 * @return Null
 */
void Led_ON(void){
        GPIO_PORTB_DATA_R |= (1 << 1);
}
/**
 * @brief LED_OFF is just a utility function used to turn off LED
 * @return Null
 */

void Led_OFF(void){
        GPIO_PORTB_DATA_R &= ~(1 << 1);
}
/**
 * @brief   initLCD is the general function that is a combination of
 *          enabling GPIOs initializing LCD clear display and switching
 *          on and off LCD
 * @return Null
 */

void initLCD(void){
    EnableDigitalGPIO(0, CS1_PIN,   Output);
    EnableDigitalGPIO(0, CS2_PIN,   Output);
    EnableDigitalGPIO(0, CS3_PIN,   Output);
    EnableDigitalGPIO(5, WR_PIN,    Output);
    EnableDigitalGPIO(2, DATA_PIN,  Output);
    EnableDigitalGPIO(1, BLC_PIN,   Output);

    HT1621initial();
    clearScreen();

    BLC_Set();
    Delayms(300);
    BLC_Reset();
    Delayms(300);
    BLC_Set();
    Delayms(300);
    BLC_Reset();
    Delayms(300);
    BLC_Set();
}
/**
 * @brief   initTouchPad is a function that is a combination
 *          of enabling GPIOs and enabling respective interrupts
 * @return Null
 */
void initTouchPad(void){
    EnableDigitalGPIO(Port_B, GPIO_PIN_4, Output);
    EnableDigitalGPIO(Port_B, GPIO_PIN_1, Output);
    EnableDigitalGPIO(Port_E, GPIO_PIN_4, Output);
    EnableDigitalGPIO(Port_E, GPIO_PIN_5, Output);
    EnableDigitalGPIO(Port_D, GPIO_PIN_1, Input);
    EnableDigitalGPIO(Port_D, GPIO_PIN_2, Input);
    EnableDigitalGPIO(Port_D, GPIO_PIN_3, Input);
    EnableDigitalGPIO(Port_E, GPIO_PIN_1, Input);
    EnableInterrupt();
}
/**
 * @brief   DispIcons is a function that used to show all the icons on the screen
 * @return Null
 */
void DispIcons(void){

    Write_Byte3(0, isBattOutlineEnabled|(isCharPriUtilityEnabled<<1)|(isParallelOpsEnabled<<2)|(isParallelOpsEnabled<<3));      //  S36, S6,  S2,  S1
    Write_Byte3(1, isCharPriSolarEnabled|(isMainToBattEnabled<<1)|(isParallelOpsEnabled<<2)|(isOnlySolarEnabled<<3));           //  S7,  S5,  S3,  S4
    Write_Byte3(2, isBatteryIconEnabled|(isBattTypeUSEREnabled<<1)|(isBattTypeFLDEnabled<<2)|(isBattTypeAGMEnabled<<3));        //  S8,  S11, S10, S9
    Write_Byte3(3, isBattTypeLIONEnabled|(isConsCurrModeEnabled<<1)|(isConsVolModeEnabled<<2)|(isFloatModeEnabled<<3));         //  S12, S13, S14, S15
    Write_Byte3(10, isCurrDrawACEnabled|(isCurrDrawMaxEnabled<<1)|(isDischargingEnabled<<2)|(isChargingEnabled<<3));            //  S21, S20, S22, S23
    Write_Byte3(17, isDCAEnabled|(isThVolEndModeEnabled<<1)|(isThVolFloatModeEnabled<<2)|(isThVolConsCurrModeEnabled<<3));      //  S24, S19, S18, S17
    Write_Byte3(24, isLoadOutlineEnabled|(isSolarToBatteryEnabled<<1)|(isBluetoothEnabled<<2)|(isMuteEnabled<<3));              //  S32, S30, S27, S26
    Write_Byte3(25, isSolarBorderLineEnabled|(isOverLoadIconEnabled<<1)|(isUSBEnabled<<2)|(isWifiEnabled<<3));                  //  S45, S31, S29, S28


    Write_Byte2(0, SolartoACO_Disp|(Load75<<2)|(Load100<<3));
    Write_Byte2(1, SolartoACO_Disp|(Load50<<2)|(Load25<<3));
    Write_Byte2(15, ACOutputL3|(ACOutputL2<<1)|(ACOutputL1<<2)|(ACOutputOutline<<3));                                           //  S36, S6,  S2,  S1
    Write_Byte2(16, UtilitytoOutputArrow|(UtilitytoOutputArrow<<1)|(Battery50<<2)|(Battery25<<3));                              //  S61, S60, S38, S37
    Write_Byte2(17, SolartoUtilityArrow|(SolartoUtilityArrow<<1)|(Battery75<<2)|(Battery100<<3));                               //  S62, S63, S39, S40
    Write_Byte2(30, UtilityInputL3|(UtilityInputL2<<1)|(UtilityInputL3<<2)|(UtilityConected<<3));

    Write_Byte(29, (Month)|(Col1<<1)|(Dash1<<2)|(Dot1<<3));
    Write_Byte(26, (Setting)|(Col2<<1)|(Dash2<<2)|(Dot2<<3));
    Write_Byte(23, (SettingSign)|(Col3<<1)|(Dash3<<2)|(Dot3<<3));
    Write_Byte(20, (Col4<<1)|(Dash4<<2)|(Dot4<<3));
    Write_Byte(17, (Col5<<1)|(Dash5<<2)|(Dot5<<3));
//    Write_Byte(14, 0xf);

}
/**
 * @brief   mainDisplay() is a function that is used make a general
 *          display which shows random numbers on Screen with all
 *          the icons displayed on the Screen
 * @return Null
 */
void mainDisplay(void){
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


               if(DispState == MenuDisp){
                   clearScreen();
                  break;
               }
           }
               displayString(" DASH ");
}
