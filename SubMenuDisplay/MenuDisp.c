/*
 * MenuDisp.c
 *
 *  Created on: Sep 12, 2024
 *      Author: Danish
 *
 *  @brief This file contains the implementation of the display functions
 *         for the menu system on the LCD. It includes functions to clear
 *         segments, display strings, and show numeric values on the LCD
 *         for both main and submenus.
 *
 *  @details The display functions manage the segments of the LCD to show
 *           the current menu options and values. Functions include:
 *           - Clearing lower segments of the LCD.
 *           - Displaying a string or number on specified segments.
 *           - Handling overflow conditions for values exceeding
 *             display capabilities.
 */

#include "MenuDisp.h"
#include "LCDDriver/LCD_Driver.h"
#include "CustomConfig/Config.h"

/*
 * @brief ClearLowerSegs is used to clear
 * segments at the lower side of LCD
 * @param  Null
 * @return Null
*/
void ClearLowerSegs(){
    int i;
    for (i = 32; i < 38; i++) {
        ClearSeg(i);
    }
}
/*
 * @brief displayString is used to clear
 * segments at the lower side of LCD
 * @param  str : pointer to string to display
 * @return Null
*/
void displayString(const char* str) {
    char ch[6];
    int i;
    for(i=0;i<6;i++){
        ch[i] = ' ';
    }

    for(i=0;i<6;i++){
        if (str[i] != '\0'){
            ch[i] = str[i];
        }else{
            break;
        }
    }

    ClearLowerSegs();
    DispAlphabet(ch[0], 37);
    DispAlphabet(ch[1], 36);
    DispAlphabet(ch[2], 35);
    DispAlphabet(ch[3], 34);
    DispAlphabet(ch[4], 33);
    DispAlphabet(ch[5], 32);

}
/*
 * @brief displayStringNum is used to show floating value at seg (34-32)
 * @param  Val : Display Number
 * @return Null
*/
void displayStringNum(float Val) {
    uint8_t x=0,y=0,z=0;
    uint8_t decimal_part = 0;

    if(Val>999){
        while(1){

        }
    }

    if(Val>=100){
        x = Val/100;
        y = (Val-(x*100))/10;
        z = (Val-((x*100)+(y*10)));
        DispCount(x, 34);
        DispCount(y, 33);
        DispCount(z, 32);
    }
    else if(Val<100&&Val>=10){
        x = (Val)/10;
        y = (Val-(x*10));
        decimal_part = (uint8_t)((Val - (int)Val) * 10);
        z = decimal_part;
        DispCount(x, 33);
        DispCount(y, 32);

    }else if(Val<10&&Val>=0){

        x = Val;
        decimal_part = (uint8_t)((Val - (int)Val) * 100);
        y = decimal_part/10;
        z = decimal_part-(y*10);
        DispCount(x, 32);
    }

}
/*
 * @brief displayMenuNum is used to show Main Menu Number at seg (15-13)
 * @param  Val : Menu Number
 * @return Null
*/
void displayMenuNum(float Val) {
    uint8_t x=0,y=0,z=0;
    uint8_t decimal_part = 0;

    if(Val>999){
        while(1){

        }
    }

    Write_Byte2(10,0x0);
    Write_Byte2(9,0x0);
    Write_Byte2(12,0x0);
    Write_Byte2(11,(ACOVdp1_Disp)|0x0);
    Write_Byte2(14,0x0);
    Write_Byte2(13,(ACOVdp2_Disp)|0x0);

    if(Val>=100){
        x = Val/100;
        y = (Val-(x*100))/10;
        z = (Val-((x*100)+(y*10)));
        DispCount(x, 15);
        DispCount(y, 14);
        DispCount(z, 13);
    }
    else if(Val<100&&Val>=10){
        x = (Val)/10;
        y = (Val-(x*10));
        decimal_part = (uint8_t)((Val - (int)Val) * 10);
        z = decimal_part;
        DispCount(x, 14);
        DispCount(y, 13);

    }else if(Val<10&&Val>=0){

        x = Val;
        decimal_part = (uint8_t)((Val - (int)Val) * 100);
        y = decimal_part/10;
        z = decimal_part-(y*10);
        DispCount(x, 13);
    }

}
