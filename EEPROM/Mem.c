/*
 * Mem.c
 *
 *  Created on: Sep 23, 2024
 *      Author: Danish
 *
 *  @brief Contains functions for EEPROM memory management.
 *
 *  This file includes functions for initializing, reading from, writing to,
 *  and modifying data in EEPROM. It handles the default configurations
 *  for menu display and data management.
 */

#include "stdio.h"
#include "stdint.h"
#include "Mem.h"
#include "Menu/Menu.h"
#include "inc/tm4c123gh6pm.h"
#include "CustomConfig/Config.h"

typedef enum initStatus{
    Initialized = 0,
    NotInitialized
}init;

// Store data from EEPROM and passing it to arr for displaying it on screen
uint32_t ReadSavedMemoryData[13];

// Status of EEPROM used to differentiate it while initializing
init EEPROM_Status = NotInitialized;

//  EEPROM_Arr to store concatenated data of arr
uint32_t EEPROM_Arr[13];

// Default Configuration for Menu Display
uint8_t DefaultMenuOps[52] = {0,    0,      5,      0,      0,              //  0   1   2   3   5
                              0,    0,      0,      1,      2,              //  6   7   9   10  11
                              1,    3,      2,      0,      0,              //  12  13  16  18  19
                              0,    0,      0,      0,      32,             //  20  22  23  25  26
                              20,   0,      1,      42,     11,             //  27  29  30  31  33
                              11,   29,     1,      0,      0,              //  34  35  36  37  38
                              0,    0,      0,      3,      3,              //  60  61  62  63  64
                              0,    0,      2,      0,      0,              //  83  84  85  86  87
                              0,    3,      0,      1,      1,              //  88  89  91  92  93
                              3,    1,      5,      6,      5,              //  94  95  96  97  98
                              0,    0};                                     //  99  100
/*
 * @brief initEEPROM is used for initialization of EEPROM
 * @param  Null
 * @return Null
*/
void initEEPROM(void){
    int i = 0;
    while(i<2){
        SYSCTL_RCGCEEPROM_R |= 0x01;
        Delayms(10);
        while(EEPROM_EEDONE_R & 0x01){
            EEPROM_Status = NotInitialized;
        }
        i++;

        while((EEPROM_EESUPP_R & (EEPROM_EESUPP_ERETRY | EEPROM_EESUPP_PRETRY)) != 0) {
            EEPROM_Status = NotInitialized;
        }
    }
    EEPROM_Status = Initialized;
}
/*
 * @brief writeWordEEPROM is used to write data in EEPROM
 * @param  Data:    Data to be write in EEPROM
 * @param  indx:    Offset Index to store data at the specific position of EEPROM
 * @return Null
*/
void writeWordEEPROM(uint32_t Data,uint8_t indx){
    EEPROM_EEBLOCK_R = 0x00;
    EEPROM_EEOFFSET_R = indx;
    EEPROM_EERDWR_R = Data;
    while(EEPROM_EEDONE_R & 0x01);
}
/*
 * @brief readWordEEPROM is used for reading data from EEPROM
 * @param  indx:        Offset Index to read data from a specific position of EEPROM
 * @return readData:    return the read value from EEPROM
*/
uint32_t readWordEEPROM(uint8_t indx){
    uint32_t readData = 0;
    EEPROM_EEBLOCK_R = 0x00;
    EEPROM_EEOFFSET_R = indx;
    readData = EEPROM_EERDWR_R;
    while(EEPROM_EEDONE_R & 0x01);

    return readData;
}

/*
 * @brief ModifyData() is used for modifying the data in EEPROM when a specific subIndx value is changed
 * @param  MemoryIndx:  Index of MemIndx which is specific displayed position in sequence (0-52), this indx is
 *                      further converted into Indx so it can get right offset in EEPROM memory
 * @return Null
*/
void ModifyData(uint8_t MemoryIndx){
    uint8_t Indx = 0;
        Indx = MemoryIndx/4;

    BitPackDataWrite(Indx);
}
/*
 * @brief FactoryReset() is used for reset data at default values given at DefaultMenuOps[] in the EEPROM
 * @param  Null
 * @return Null
*/
void FactoryReset(void){
    int i=0;

    for(i=0;i<52;i++)
    arr[i].SelOption = DefaultMenuOps[i];

    for(i=0;i<13;i++)
        BitPackDataWrite(i);
}
/*
 * @brief BitPackDataWrite() is used for combining displayed and selected data of menu and store that in EEPROM at indx offset
 * @param  indx:        Offset Index to store data at a specific position of EEPROM
 * @return Null
*/
void BitPackDataWrite(uint8_t indx){
    EEPROM_Arr[indx] = (arr[(indx*4)].SelOption<<24)|(arr[(indx*4)+1].SelOption<<16)|(arr[(indx*4)+2].SelOption<<8)|(arr[(indx*4)+3].SelOption);
    writeWordEEPROM(EEPROM_Arr[indx],indx);
}
/*
 * @brief ReadSavedMemory() is used for combining displayed and selected data of menu and store that in EEPROM at indx offset
 * @param  indx:        Offset Index to store data at a specific position of EEPROM
 * @return Null
*/
void ReadSavedMemory(void){
    int i=0;
    for(i=0;i<13;i++){
        ReadSavedMemoryData[i] = readWordEEPROM(i);
        arr[(i*4)].SelOption = ReadSavedMemoryData[i]>>24;
        arr[(i*4)+1].SelOption = ReadSavedMemoryData[i]>>16;
        arr[(i*4)+2].SelOption = ReadSavedMemoryData[i]>>8;
        arr[(i*4)+3].SelOption = ReadSavedMemoryData[i]>>0;
    }
}
