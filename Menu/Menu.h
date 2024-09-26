/*
 * Menu.h
 *
 *  Created on: Sep 9, 2024
 *      Author: lenovo
 */

#ifndef MENU_MENU_H_
#define MENU_MENU_H_
#include "stdbool.h"
#include "stdint.h"
typedef enum{
    MainMenu = 0,
    SubMenu
}menuState;
typedef enum{
    MainDisp = 0,
    MenuDisp
}DisplayState;
typedef struct {
    int indx;
    uint8_t SelOption;
}MenuItem;

extern bool Display;
extern MenuItem arr[53];
extern DisplayState DispState;
extern menuState MenuState;
extern uint8_t MemIndx;
extern uint8_t MainMenuIndx;
extern uint8_t SubMenuIndx;
void switchDisp(void);
bool DisplayMenu(int mainIndx, int subIndx);
void settingsBtn(menuState state);
void incrBtn(void);
void decrBtn(void);

#endif /* MENU_MENU_H_ */
