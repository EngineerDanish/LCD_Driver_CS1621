/*
 * Mem.h
 *
 *  Created on: Sep 23, 2024
 *      Author: lenovo
 */

#ifndef EEPROM_MEM_H_
#define EEPROM_MEM_H_


void initEEPROM(void);
uint32_t readWordEEPROM(uint8_t indx);
void writeWordEEPROM(uint32_t Data,uint8_t indx);

void ModifyData(uint8_t MemoryIndx);
void FactoryReset(void);

void BitPackDataWrite(uint8_t indx);
void ReadSavedMemory(void);

#endif /* EEPROM_MEM_H_ */
