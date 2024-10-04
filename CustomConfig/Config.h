/*
 * Config.h
 *
 *  Created on: Aug 30, 2024
 *      Author: Danish
 *
 *  @brief Header file for custom configuration functions.
 *
 *  This file contains declarations for functions that handle
 *  delays, screen clearing, and main display operations.
 */

#ifndef CUSTOMCONFIG_CONFIG_H_
#define CUSTOMCONFIG_CONFIG_H_
/**
 * @brief Delays execution for a specified number of milliseconds.
 *
 * This function will block execution for the specified duration.
 *
 * @param ms The number of milliseconds to delay.
 */
void Delayms(unsigned int ms);
/**
 * @brief Clears the display screen.
 *
 * This function will clear the current content of the screen.
 */
void clearScreen(void);
/**
 * @brief Displays the main interface on the screen.
 *
 * This function handles the initialization and display of the main
 * interface elements.
 */
void mainDisplay(void);

#endif /* CUSTOMCONFIG_CONFIG_H_ */
