/*
 * Mem.h
 *
 *  Created on: Sep 23, 2024
 *      Author: Danish
 */
#ifndef EEPROM_MEM_H_
#define EEPROM_MEM_H_

/**
 * @brief Initializes the EEPROM for read/write operations.
 *
 * This function configures the necessary registers and checks if the EEPROM
 * is ready for operation.
 *
 * @param  None
 * @return None
 */
void initEEPROM(void);
/**
 * @brief Reads a word from the EEPROM.
 *
 * @param indx The index from which to read the data (0-12).
 * @return The 32-bit word read from the EEPROM at the specified index.
 */
uint32_t readWordEEPROM(uint8_t indx);
/**
 * @brief Writes a word to the EEPROM.
 *
 * @param Data The 32-bit data to be written to the EEPROM.
 * @param indx The index at which to store the data (0-12).
 * @return None
 */
void writeWordEEPROM(uint32_t Data,uint8_t indx);
/**
 * @brief Modifies data in the EEPROM based on the specified memory index.
 *
 * This function updates the data in EEPROM when a specific selection is changed.
 *
 * @param MemoryIndx The index of the memory position to be modified (0-52).
 * @return None
 */
void ModifyData(uint8_t MemoryIndx);
/**
 * @brief Resets the EEPROM data to default values.
 *
 * This function initializes the EEPROM with default values as defined in
 * DefaultMenuOps.
 *
 * @param  None
 * @return None
 */
void FactoryReset(void);
/**
 * @brief Packs and writes data to the EEPROM.
 *
 * This function combines displayed and selected data from the menu and stores
 * it in the EEPROM at the specified index.
 *
 * @param indx The index at which to store the packed data.
 * @return None
 */
void BitPackDataWrite(uint8_t indx);
/**
 * @brief Reads and unpacks saved memory data from the EEPROM.
 *
 * This function retrieves the packed data from the EEPROM and populates
 * the corresponding memory locations.
 *
 * @param  None
 * @return None
 */
void ReadSavedMemory(void);

#endif /* EEPROM_MEM_H_ */
