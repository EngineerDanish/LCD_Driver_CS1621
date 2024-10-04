/*
 * MenuDisp.h
 *
 *  Created on: Sep 12, 2024
 *      Author: lenovo
 *
 *  @brief This header file declares the functions for displaying
 *         information on the LCD as part of the menu system.
 *         These functions include clearing segments, displaying
 *         strings and numbers, and handling the representation
 *         of main menu numbers.
 *
 *  @details The following functions are declared in this file:
 *           - ClearLowerSegs: Clears the lower segments of the LCD.
 *           - displayString: Displays a string on the LCD.
 *           - displayStringNum: Displays a floating-point number on the LCD.
 *           - displayMenuNum: Displays the main menu number on the LCD.
 */

#ifndef SUBMENUDISPLAY_MENUDISP_H_
#define SUBMENUDISPLAY_MENUDISP_H_
/**
 * @brief Clears the lower segments of the LCD.
 *
 * This function is responsible for clearing the segments located
 * at the lower side of the LCD display.
 *
 * @param None
 * @return None
 */
void ClearLowerSegs();

/**
 * @brief Displays a string on the LCD.
 *
 * This function takes a pointer to a string and displays it on the
 * LCD. It ensures that only the first six characters are shown,
 * filling remaining segments with spaces if the string is shorter.
 *
 * @param str Pointer to the string to be displayed.
 * @return None
 */
void displayString(const char* str);

/**
 * @brief Displays a floating-point number on the LCD.
 *
 * This function displays a floating-point value on the LCD
 * by separating the integer and decimal parts and displaying
 * them appropriately on the designated segments.
 *
 * @param Val The floating-point number to display.
 * @return None
 */
void displayStringNum(float Val);
/**
 * @brief Displays the main menu number on the LCD.
 *
 * This function shows the main menu number on the LCD by handling
 * the display of both the integer and decimal parts of the number.
 *
 * @param Val The menu number to display.
 * @return None
 */
void displayMenuNum(float Val);
//void populateMenu();
//void dispsubMenu();

#endif /* SUBMENUDISPLAY_MENUDISP_H_ */
