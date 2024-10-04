/*
 * Menu.h
 *
 *  Created on: Sep 9, 2024
 *      Author: Danish
 */

#ifndef MENU_MENU_H_
#define MENU_MENU_H_

#include "stdbool.h"
#include "stdint.h"

/**
 * @enum menuState
 * @brief Enumeration for the current state of the menu.
 *
 * This enum defines the possible states of the menu, which can be either
 * MainMenu or SubMenu.
 */
typedef enum {
    MainMenu = 0, /**< The main menu state */
    SubMenu       /**< The submenu state */
} menuState;

/**
 * @enum DisplayState
 * @brief Enumeration for the current display state.
 *
 * This enum defines the display states: MainDisp and MenuDisp.
 */
typedef enum {
    MainDisp = 0, /**< The main display state */
    MenuDisp      /**< The menu display state */
} DisplayState;

/**
 * @struct MenuItem
 * @brief Structure representing an item in the menu.
 *
 * This structure contains the index of the menu item and the selected option.
 */
typedef struct {
    int indx;           /**< Index of the menu item */
    uint8_t SelOption;  /**< Selected option for the menu item */
} MenuItem;

/** @brief Global variable to control the display state.
 *
 * This boolean variable indicates whether to display the menu or not.
 */
extern bool Display;

/** @brief Array of menu items.
 *
 * This array holds the menu items, with a maximum of 53 items.
 */
extern MenuItem arr[53];

/** @brief Current state of the display.
 *
 * This variable indicates the current display state (MainDisp or MenuDisp).
 */
extern DisplayState DispState;

/** @brief Current state of the menu.
 *
 * This variable indicates the current menu state (MainMenu or SubMenu).
 */
extern menuState MenuState;

/** @brief Index for memory management.
 *
 * This variable holds the memory index used in the menu system.
 */
extern uint8_t MemIndx;

/** @brief Index for the main menu.
 *
 * This variable holds the index for the main menu.
 */
extern uint8_t MainMenuIndx;

/** @brief Index for the submenu.
 *
 * This variable holds the index for the submenu.
 */
extern uint8_t SubMenuIndx;

/**
 * @brief Switch the display between different states.
 *
 * This function toggles the display state, allowing the user to switch
 * between the main menu and the submenu.
 */
void switchDisp(void);

/**
 * @brief Display the menu.
 *
 * This function displays the menu based on the provided main and submenu indices.
 *
 * @param mainIndx Index of the main menu to display.
 * @param subIndx Index of the submenu to display.
 * @return True if the menu is displayed successfully, false otherwise.
 */
bool DisplayMenu(int mainIndx, int subIndx);

/**
 * @brief Handle the settings button press.
 *
 * This function is called when the settings button is pressed,
 * updating the menu state accordingly.
 *
 * @param state The new state of the menu (MainMenu or SubMenu).
 */
void settingsBtn(menuState state);

/**
 * @brief Increment the current menu option.
 *
 * This function increments the selected option in the menu,
 * wrapping around if necessary.
 */
void incrBtn(void);

/**
 * @brief Decrement the current menu option.
 *
 * This function decrements the selected option in the menu,
 * wrapping around if necessary.
 */
void decrBtn(void);

#endif /* MENU_MENU_H_ */
