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

DisplayState DispState = MainDisp;
menuState MenuState = MainMenu;
uint8_t MemIndx;
uint8_t MainMenuIndx;
uint8_t SubMenuIndx;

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
