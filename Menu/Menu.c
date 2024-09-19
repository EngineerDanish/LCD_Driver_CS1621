/*
 * Menu.c
 *
 *  Created on: Sep 9, 2024
 *      Author: lenovo
 */

#include "Menu.h"
#include "stdio.h"
#include "stdbool.h"
#include "SubMenuDisplay/MenuDisp.h"
#include "LCDDriver/LCD_Driver.h"

void intToString(int num, char* str) {
    sprintf(str, "%d", num);
}

/*void displayStringNum(){

}*/

bool DisplayMenu(int mainIndx, int subIndx){
    int x;
    Month = Disable;
    Setting = Disable;
    SettingSign = Disable;
    Fault_Disp = Disable;
    bool check = true;
    switch(mainIndx){
    case 0:
        displayMenuNum(0);
        switch(subIndx){
        case 0:
            displayString("ESC");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 1:
        displayMenuNum(1);
        switch(subIndx){
        case 0:
            displayString("USB");
            break;
        case 1:
            displayString("SUB");
            break;
        case 2:
            displayString("SBU");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 2:
        displayMenuNum(2);
        if(subIndx>=0&& subIndx<10){
            ClearLowerSegs();
            x = 10;
            x = x+(subIndx*10);
            displayStringNum((float)x);
        }else{
            check = false;
        }
        break;
    case 3:
        displayMenuNum(3);
        switch(subIndx){
        case 0:
            displayString("APL");
            break;
        case 1:
            displayString("UPS");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 5:
        displayMenuNum(5);
        switch(subIndx){
        case 0:
            displayString("AGN");
            break;
        case 1:
            displayString("FLD");
            break;
        case 2:
            displayString("USE");
            break;
        case 3:
            displayString("PYL");
            break;
        case 4:
            displayString("WEC");
            break;
        case 5:
            displayString("SOL");
            break;
        case 6:
            displayString("LIB");
            break;
        case 7:
            displayString("LIC");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 6:
        displayMenuNum(6);
        switch(subIndx){
        case 0:
            displayString("LRD");
            break;
        case 1:
            displayString("LRE");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 7:
        displayMenuNum(7);
        switch(subIndx){
        case 0:
            displayString("TRD");
            break;
        case 1:
            displayString("TRE");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 9:
        displayMenuNum(9);
        switch(subIndx){
        case 0:
            displayString("50");
            break;
        case 1:
            displayString("60");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 10:
        displayMenuNum(10);
        switch(subIndx){
        case 0:
            displayString("220");
            break;
        case 1:
            displayString("230");
            break;
        case 2:
            displayString("240");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 11:
        displayMenuNum(11);
        switch(subIndx){
        case 0:
            displayString("UTI 10");
            break;
        case 1:
            displayString("UTI 20");
            break;
        case 2:
            displayString("UTI 30");
            break;
        case 3:
            displayString("UTI 40");
            break;
        case 4:
            displayString("UTI 50");
            break;
        case 5:
            displayString("UTI 60");
            break;
        case 6:
            displayString("UTI 70");
            break;
        case 7:
            displayString("UTI 80");
            break;
        case 8:
            displayString("UTI 90");
            break;
        case 9:
            displayString("UTI100");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 12:
        displayMenuNum(12);

        // For Voltage Selection option
        if(subIndx>=0&& subIndx<10){
            x = 220;
            x = x+(subIndx*5);
            ClearLowerSegs();
            DispfloatingPoint(1,0);
            displayStringNum(x);
        }else{
            check = false;
        }

        // For SOC Selection option
        switch(subIndx){
        case 0:
            displayString("SOC 10");
            break;
        case 1:
            displayString("SOC 20");
            break;
        case 2:
            displayString("SOC 30");
            break;
        case 3:
            displayString("SOC 40");
            break;
        case 4:
            displayString("SOC 50");
            break;
        case 5:
            displayString("SOC 60");
            break;
        case 6:
            displayString("SOC 70");
            break;
        case 7:
            displayString("SOC 80");
            break;
        case 8:
            displayString("SOC 90");
            break;
        case 9:
            displayString("SOC100");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 13:
        displayMenuNum(13);
        // For SOC Selection option
        switch(subIndx){
        case 0:
            displayString("SOC 10");
            break;
        case 1:
            displayString("SOC 20");
            break;
        case 2:
            displayString("SOC 30");
            break;
        case 3:
            displayString("SOC 40");
            break;
        case 4:
            displayString("SOC 50");
            break;
        case 5:
            displayString("SOC 60");
            break;
        case 6:
            displayString("SOC 70");
            break;
        case 7:
            displayString("SOC 80");
            break;
        case 8:
            displayString("SOC 90");
            break;
        case 9:
            displayString("SOC100");
            break;
        default:
            check = false;
            break;
        }
        // For Voltage Selection option
        switch(subIndx){
        case 0:
            displayString("24");
            break;
        case 1:
            displayString("25");
            break;
        case 2:
            displayString("26");
            break;
        case 3:
            displayString("27");
            break;
        case 4:
            displayString("28");
            break;
        case 5:
            displayString("29");
            break;
        default:
            check = false;
            break;
        }
        break;



    case 16:
        displayMenuNum(16);
        switch(subIndx){
        case 0:
            displayString("CSO");
            break;
        case 1:
            displayString("SNU");
            break;
        case 2:
            displayString("OSO");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 18:
        displayMenuNum(18);
        switch(subIndx){
        case 0:
            displayString("BON");
            break;
        case 1:
            displayString("BOF");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 19:
        displayMenuNum(19);
        switch(subIndx){
        case 0:
            displayString("ESP");
            break;
        case 1:
            displayString("REP");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 20:
        displayMenuNum(20);
        switch(subIndx){
        case 0:
            displayString("LON");
            break;
        case 1:
            displayString("LOF");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 22:
        displayMenuNum(22);
        switch(subIndx){
        case 0:
            displayString("AON");
            break;
        case 1:
            displayString("AOF");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 23:
        displayMenuNum(23);
        switch(subIndx){
        case 0:
            displayString("BYD");
            break;
        case 1:
            displayString("BYE");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 25:
        displayMenuNum(25);
        switch(subIndx){
        case 0:
            displayString("FEN");
            break;
        case 1:
            displayString("FDS");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 26:
        displayMenuNum(26);
        if(subIndx>=0&& subIndx<66){
        displayString("CV");
            x = 250;

            x = x+(subIndx*1);
            DispfloatingPoint(1,0);
            displayStringNum(x);
        }else{
            check = false;
        }
        break;
    case 27:

        displayMenuNum(27);
        if(subIndx>=0&& subIndx<66){
        displayString("FLV");
            x = 250;

            x = x+(subIndx*1);
            DispfloatingPoint(1,0);
            displayStringNum(x);
        }else{
            check = false;
        }
        break;
    case 29:
        displayMenuNum(29);
        if(subIndx>=0 && subIndx<30){
        displayString("COV");
            x = 210;

            x = x+(subIndx*1);
            DispfloatingPoint(1,0);
            displayStringNum(x);
        }else{
            check = false;
        }


        if(subIndx>=0 && subIndx<10){
        displayString("SOC");
            x = 0;

            x = x+(subIndx*10);

            displayStringNum(x);
        }else{
            check = false;
        }
        break;
    case 30:
        displayMenuNum(30);
        switch(subIndx){
        case 0:
            displayString("EEN");
            break;
        case 1:
            displayString("EDS");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 31:
        displayMenuNum(31);
        if(subIndx>=0 && subIndx<66){
        displayString("EV");
            x = 250;
            x = x+(subIndx*1);
            DispfloatingPoint(1,0);
            displayStringNum(x);
        }else{
            check = false;
        }
        break;
    case 33:
        displayMenuNum(33);
        if(subIndx>=0 && subIndx<180){
            ClearLowerSegs();
            x = 5;
            x = x+(subIndx*5);
            displayStringNum(x);
        }else{
            check = false;
        }
        break;
    case 34:
        displayMenuNum(34);
        if(subIndx>=0 && subIndx<180){
            ClearLowerSegs();
            x = 5;
            x = x+(subIndx*5);
            displayStringNum(x);
        }else{
            check = false;
        }
        break;
    case 35:
        displayMenuNum(35);
        if(subIndx>=0 && subIndx<31){
            ClearLowerSegs();
            x = 1;
            x = x+(subIndx*1);
            displayStringNum(x);
        }else{
            check = false;
        }
        break;
    case 36:
        displayMenuNum(36);
        switch(subIndx){
        case 0:
            displayString("AEN");
            break;
        case 1:
            displayString("ADS");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 37:
        displayMenuNum(37);
        switch(subIndx){
        case 0:
            displayString("NRT");
            break;
        case 1:
            displayString("FSE");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 38:
        displayMenuNum(38);
        switch(subIndx){
        case 0:
            displayString("GRD");
            break;
        case 1:
            displayString("GRE");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 60:
        displayMenuNum(60);
        if(subIndx>=0 && subIndx<101){
            ClearLowerSegs();
            x = 210;

            x = x+(subIndx*1);
            DispfloatingPoint(1,0);
            displayStringNum(x);
        }else{
            check = false;
        }
        if(subIndx>=0 && subIndx<20){
        displayString("SOC");
            x = 0;

            x = x+(subIndx*5);

            displayStringNum(x);
        }else{
            check = false;
        }
        break;
    case 61:
        displayMenuNum(61);
        if(subIndx>=0 && subIndx<199){
            if(subIndx == 0){
                displayString("DDS");
            }else{
                x = 0;
                x = x+(subIndx*5);
                ClearLowerSegs();
                displayStringNum(x);
            }
        }else{
            check = false;
        }
        break;
    case 62:
        displayMenuNum(61);
//      Will done it later
        break;
    case 63:
        displayMenuNum(63);
        if(subIndx>=0 && subIndx<101){
            ClearLowerSegs();
            x = 215;

            x = x+(subIndx*1);

            displayStringNum(x);
        }else{
            check = false;
        }
        if(subIndx>=0 && subIndx<20){
        displayString("SOC");
            x = 5;

            x = x+(subIndx*5);

            displayStringNum(x);
        }else{
            check = false;
        }
        break;
    case 64:
        displayMenuNum(64);
        if(subIndx>=0 && subIndx<199){
            ClearLowerSegs();
            x = 0;

            x = x+(subIndx*5);

            displayStringNum(x);
        }else{
            check = false;
        }
        break;
    case 83:
        displayMenuNum(83);
        switch(subIndx){
        case 0:
            displayString("NRT");
            break;
        case 1:
            displayString("FST");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 84:
        displayMenuNum(84);
        // Will done it later
        break;
    case 85:
        displayMenuNum(85);
        if(subIndx>=0 && subIndx<60){
        displayString("MIN");
            x = 0;

            x = x+(subIndx*1);

            displayStringNum(x);
        }else{
            check = false;
        }
        break;
    case 86:
        displayMenuNum(86);
        if(subIndx>=0 && subIndx<24){
        displayString("HOU");
            x = 0;

            x = x+(subIndx*1);

            displayStringNum(x);
        }else{
            check = false;
        }
        break;
    case 87:
        displayMenuNum(87);
        if(subIndx>=0 && subIndx<31){
        ClearLowerSegs();
            x = 1;

            x = x+(subIndx*1);

            displayStringNum(x);
        }else{
            check = false;
        }
        break;
    case 88:
        displayMenuNum(88);
        if(subIndx>=0 && subIndx<12){
        ClearLowerSegs();
            x = 1;

            x = x+(subIndx*1);

            displayStringNum(x);
        }else{
            check = false;
        }
        break;
    case 89:
        displayMenuNum(89);
        if(subIndx>=0 && subIndx<83){
        ClearLowerSegs();
            x = 17;

            x = x+(subIndx*1);

            displayStringNum(x);
        }else{
            check = false;
        }
        break;
    case 91:
        displayMenuNum(91);
        switch(subIndx){
        case 0:
            displayString("LEN");
            break;
        case 1:
            displayString("LDS");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 92:
        displayMenuNum(92);
        switch(subIndx){
        case 0:
            displayString("LO");
            break;
        case 1:
            displayString("NOR");
            break;
        case 2:
            displayString("HI");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 93:
        displayMenuNum(93);
        switch(subIndx){
        case 0:
            displayString("LO");
            break;
        case 1:
            displayString("NOR");
            break;
        case 2:
            displayString("HI");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 94:
        displayMenuNum(94);
        switch(subIndx){
        case 0:
            displayString("PCY");
            break;
        case 1:
            displayString("PVH");
            break;
        case 2:
            displayString("PCH");
            break;
        case 3:
            displayString("SOL");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 95:
        displayMenuNum(95);
        switch(subIndx){
        case 0:
            displayString("PVW");
            break;
        case 1:
            displayString("BTP");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 96:
        displayMenuNum(96);
        switch(subIndx){
        case 0:
            displayString("LDP");
            break;
        case 1:
            displayString("EGS");
            break;
        case 2:
            displayString("BTS");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 97:
        displayMenuNum(97);
        switch(subIndx){
        case 0:
            displayString("PIN");
            break;
        case 1:
            displayString("ORA");
            break;
        case 2:
            displayString("YEL");
            break;
        case 3:
            displayString("GRE");
            break;
        case 4:
            displayString("BLU");
            break;
        case 5:
            displayString("SBL");
            break;
        case 6:
            displayString("PUR");
            break;
        case 7:
            displayString("OTH");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 98:
        displayMenuNum(98);
        switch(subIndx){
        case 0:
            displayString("PIN");
            break;
        case 1:
            displayString("ORA");
            break;
        case 2:
            displayString("YEL");
            break;
        case 3:
            displayString("GRE");
            break;
        case 4:
            displayString("BLU");
            break;
        case 5:
            displayString("SBL");
            break;
        case 6:
            displayString("PUR");
            break;
        case 7:
            displayString("OTH");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 99:
        displayMenuNum(99);
        switch(subIndx){
        case 0:
            displayString("USB");
            break;
        case 1:
            displayString("SUB");
            break;
        case 2:
            displayString("SBU");
            break;
        default:
            check = false;
            break;
        }
        break;
    case 100:
        displayMenuNum(100);
        switch(subIndx){
        case 0:
            displayString("SCO");
            break;
        case 1:
            displayString("SNU");
            break;
        case 2:
            displayString("OSO");
            break;
        default:
            check = false;
            break;
        }
        break;
    }
    if(check){
        return true;
    }else{
        return false;
    }
}
