/**
 * \mainpage Hybrid Inverter LCD Driver Documentation
 *
 * \section intro_sec Introduction
 * This project implements a segmented LCD driver for a hybrid inverter system.
 * The LCD is used to display various system parameters and provides user interaction for configuration settings.
 *
 * \section features_sec Key Features
 * - **Segmented LCD Driver**: Displays real-time inverter data, such as voltage, current, power output, and system status.
 * - **Configuration Settings**: Allows users to configure inverter parameters directly through the LCD interface.
 * - **Touch Control Buttons**: Integrated touch buttons enable easy navigation and modification of system settings.
 *
 * \section usage_sec Usage
 * The driver is designed to work with the inverter's control system, providing both display functionality and user interaction capabilities.
 *
 * \section future_sec Future Improvements
 * - Optimization of power consumption.
 * - Expansion of the display to support additional inverter modes.
 *
 * \section contact_sec Contact
 * For any questions or contributions, feel free to contact the development team.
 */



/**
 * @file main.c
 * @brief This file contains the main function to control the display state and handle the configuration menu system.
 *
 * It initializes various peripherals such as EEPROM, LCD, and the TouchPad and displays either the main screen or the menu based on the display state.
 */


#include "stdio.h"
#include "stdint.h"
#include "stdbool.h"
#include "inc/tm4c123gh6pm.h"
#include "GPIO.h"
#include "VendorsFiles/B00236A.h"
#include "CustomConfig/Config.h"
#include "LCDDriver/LCD_Driver.h"
#include "SubMenuDisplay/MenuDisp.h"
#include "Menu/Menu.h"
#include "EEPROM/Mem.h"

/**
 * @enum DisplayState
 * @brief Represents the current display state of the system.
 */
DisplayState DispState = MainDisp;
/**
 * @enum menuState
 * @brief Represents the current menu state of the system.
 */
menuState MenuState = MainMenu;

uint8_t MemIndx;
uint8_t MainMenuIndx;
uint8_t SubMenuIndx;

/**
 * @brief The main function of the system.
 *
 * This function is responsible for initializing the EEPROM, LCD, and TouchPad.
 * It then continuously checks the current display state and updates the screen accordingly.
 */
void main(void){
    Day_Disp    = Disable;
    Year_Disp   = Disable;
    Setting     = Enable;
    SettingSign = Enable;

    initEEPROM();
    initLCD();
    initTouchPad();
    ReadSavedMemory();
    while(1)
    {
        if(DispState == MainDisp){
            mainDisplay();
        }else if(DispState == MenuDisp){
            DisplayMenu(MainMenuIndx, SubMenuIndx);
        }
    }
}
