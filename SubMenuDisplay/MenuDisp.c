/*
 * MenuDisp.c
 *
 *  Created on: Sep 12, 2024
 *      Author: lenovo
 */

#include "MenuDisp.h"
#include "LCDDriver/LCD_Driver.h"
#include "CustomConfig/Config.h"



//#define MAX_OPTIONS 100
//
//typedef enum {
//    OPT_TYPE_NUMERIC,
//    OPT_TYPE_STRING,
//    OPT_TYPE_ALPHANUMERIC
//} OptionType;
//
//typedef struct {
//    char* stringPart;
//    int numericPart;
//} AlphanumericValue;
//
//typedef union {
//    int numeric;
//    char* string;
//    AlphanumericValue  alphanumeric;
//} OptionValue;
//
//typedef struct {
//    int indx;
//    int totalOpts;
//    OptionType optTypes[MAX_OPTIONS];
//    OptionValue opts[MAX_OPTIONS];
//} MenuItem;
//
//MenuItem arr[100];
//
//void populateMenu() {
//    arr[0].indx = 0;
//    arr[0].totalOpts = 1;
//    arr[0].optTypes[0] = OPT_TYPE_STRING;
//    arr[0].opts[0].string = "ESC";
//
//    arr[1].indx = 1;
//    arr[1].totalOpts = 3;
//    arr[1].opts[0].string = "USB";
//    arr[1].opts[1].string = "SUB";
//    arr[1].opts[2].string = "SBU";
//
//    arr[2].indx = 2;
//    arr[2].totalOpts = 3;
//    arr[2].opts[0].alphanumeric.stringPart = "ABD";
//    arr[2].opts[0].alphanumeric.numericPart = 120;
//    arr[2].opts[1].string = "APL";
//    arr[2].opts[2].string = "UPS";
//
//    arr[3].indx = 5;
//    arr[3].totalOpts = 7;
//    arr[3].opts[0].string = "AGN";
//    arr[3].opts[1].string = "USE";
//    arr[3].opts[2].string = "PYL";
//    arr[3].opts[3].string = "WEC";
//    arr[3].opts[4].string = "SOL";
//    arr[3].opts[5].string = "LIB";
//    arr[3].opts[6].string = "LIC";
//
//    arr[4].indx = 6;
//    arr[4].totalOpts = 2;
//    arr[4].opts[0].string = "LTD";
//    arr[4].opts[1].string = "LTE";
//
//    arr[5].indx = 7;
//    arr[5].totalOpts = 2;
//    arr[5].opts[0].string = "LTD";
//    arr[5].opts[1].string = "LTE";
//
//    arr[6].indx = 9;
//    arr[6].totalOpts = 2;
//    arr[6].opts[0].string = " 50";
//    arr[6].opts[1].string = " 60";
//
//    arr[7].indx = 10;
//    arr[7].totalOpts = 3;
//    arr[7].opts[0].string = "220";
//    arr[7].opts[1].string = "230";
//    arr[7].opts[2].string = "240";
//
//    arr[8].indx = 11;
//    arr[8].totalOpts = 1;
//    arr[8].opts[0].string = "UTI 10";
//    arr[8].opts[1].string = "UTI 20";
//    arr[8].opts[2].string = "UTI 30";
//    arr[8].opts[3].string = "UTI 40";
//    arr[8].opts[4].string = "UTI 50";
//    arr[8].opts[5].string = "UTI 60";
//    arr[8].opts[6].string = "UTI 70";
//    arr[8].opts[7].string = "UTI 80";
//    arr[8].opts[8].string = "UTI 90";
//    arr[8].opts[9].string = "UTI100";
//
//    arr[9].indx = 12;
//    arr[9].totalOpts = 2;
//    arr[9].opts[0].string = "22";
//    arr[9].opts[1].string = "22.5";
//    arr[9].opts[2].string = "23";
//    arr[9].opts[3].string = "23.5";
//    arr[9].opts[4].string = "24";
//    arr[9].opts[5].string = "24.5";
//    arr[9].opts[6].string = "25";
//    arr[9].opts[7].string = "25.5";
//    arr[9].opts[8].string = "SOC 10";
//
//    arr[10].indx = 13;
//    arr[10].totalOpts = 3;
//    arr[10].opts[0].string = "FUL";
//    arr[10].opts[1].string = "27";
//    arr[10].opts[2].string = "SOC 10";
//    arr[10].opts[3].string = "SOC 20";
//    arr[10].opts[4].string = "SOC 30";
//    arr[10].opts[5].string = "SOC 40";
//    arr[10].opts[6].string = "SOC 50";
//    arr[10].opts[7].string = "SOC 60";
//    arr[10].opts[8].string = "SOC 70";
//    arr[10].opts[9].string = "SOC 80";
//    arr[10].opts[10].string = "SOC 90";
//    arr[10].opts[11].string = "SOC100";
//
//    arr[11].indx = 16;
//    arr[11].totalOpts = 3;
//    arr[11].opts[0].string = "CSO";
//    arr[11].opts[1].string = "SNU";
//    arr[11].opts[2].string = "OSO";
//
//    arr[12].indx = 18;
//    arr[12].totalOpts = 2;
//    arr[12].opts[0].string = "BON";
//    arr[12].opts[1].string = "BOF";
//
//    arr[13].indx = 19;
//    arr[13].totalOpts = 2;
//    arr[13].opts[0].string = "ESP";
//    arr[13].opts[1].string = "TEP";
//
//    arr[14].indx = 20;
//    arr[14].totalOpts = 2;
//    arr[14].opts[0].string = "LON";
//    arr[14].opts[1].string = "LOF";
//
//    arr[15].indx = 22;
//    arr[15].totalOpts = 2;
//    arr[15].opts[0].string = "AON";
//    arr[15].opts[1].string = "AOF";
//
//    arr[16].indx = 23;
//    arr[16].totalOpts = 2;
//    arr[16].opts[0].string = "BYD";
//    arr[16].opts[1].string = "BYE";
//
//    arr[17].indx = 25;
//    arr[17].totalOpts = 2;
//    arr[17].opts[0].string = "FEN";
//    arr[17].opts[1].string = "FDS";
//
//    arr[18].indx = 26;
//    arr[18].totalOpts = 2;
//    arr[18].opts[0].string = "CV 25.0";
//    arr[18].opts[1].string = "CV 25.1";
//    arr[18].opts[2].string = "CV 25.2";
//    arr[18].opts[3].string = "CV 25.3";
//    arr[18].opts[4].string = "CV 25.4";
//    arr[18].opts[5].string = "CV 25.5";
//    arr[18].opts[6].string = "CV 25.6";
//    arr[18].opts[7].string = "CV 25.7";
//    arr[18].opts[8].string = "CV 25.8";
//    arr[18].opts[9].string = "CV 25.9";
//    arr[18].opts[10].string = "CV 26.0";
//    arr[18].opts[11].string = "CV 26.1";
//    arr[18].opts[12].string = "CV 26.2";
//    arr[18].opts[13].string = "CV 26.3";
//    arr[18].opts[14].string = "CV 26.4";
//    arr[18].opts[15].string = "CV 26.5";
//    arr[18].opts[16].string = "CV 26.6";
//    arr[18].opts[17].string = "CV 26.7";
//    arr[18].opts[18].string = "CV 26.8";
//    arr[18].opts[19].string = "CV 26.9";
//    arr[18].opts[20].string = "CV 27.0";
//    arr[18].opts[21].string = "CV 27.1";
//    arr[18].opts[22].string = "CV 27.2";
//    arr[18].opts[23].string = "CV 27.3";
//    arr[18].opts[24].string = "CV 27.4";
//    arr[18].opts[25].string = "CV 27.5";
//    arr[18].opts[26].string = "CV 27.6";
//    arr[18].opts[27].string = "CV 27.7";
//    arr[18].opts[28].string = "CV 27.8";
//    arr[18].opts[29].string = "CV 27.9";
//    arr[18].opts[30].string = "CV 28.0";
//    arr[18].opts[31].string = "CV 28.1";
//    arr[18].opts[32].string = "CV 28.2";
//    arr[18].opts[33].string = "CV 28.3";
//    arr[18].opts[34].string = "CV 28.4";
//    arr[18].opts[35].string = "CV 28.5";
//    arr[18].opts[36].string = "CV 28.6";
//    arr[18].opts[37].string = "CV 28.7";
//    arr[18].opts[38].string = "CV 28.8";
//    arr[18].opts[39].string = "CV 28.9";
//    arr[18].opts[40].string = "CV 29.0";
//    arr[18].opts[41].string = "CV 29.1";
//    arr[18].opts[42].string = "CV 29.2";
//    arr[18].opts[43].string = "CV 29.3";
//    arr[18].opts[44].string = "CV 29.4";
//    arr[18].opts[45].string = "CV 29.5";
//    arr[18].opts[46].string = "CV 29.6";
//    arr[18].opts[47].string = "CV 29.7";
//    arr[18].opts[48].string = "CV 29.8";
//    arr[18].opts[49].string = "CV 29.9";
//    arr[18].opts[50].string = "CV 30.0";
//    arr[18].opts[51].string = "CV 30.1";
//    arr[18].opts[52].string = "CV 30.2";
//    arr[18].opts[53].string = "CV 30.3";
//    arr[18].opts[54].string = "CV 30.4";
//    arr[18].opts[55].string = "CV 30.5";
//    arr[18].opts[56].string = "CV 30.6";
//    arr[18].opts[57].string = "CV 30.7";
//    arr[18].opts[58].string = "CV 30.8";
//    arr[18].opts[59].string = "CV 30.9";
//    arr[18].opts[60].string = "CV 31.0";
//    arr[18].opts[61].string = "CV 31.1";
//    arr[18].opts[62].string = "CV 31.2";
//    arr[18].opts[63].string = "CV 31.3";
//    arr[18].opts[64].string = "CV 31.4";
//    arr[18].opts[65].string = "CV 31.5";
//
//    arr[19].indx = 27;
//    arr[19].totalOpts = 2;
//    arr[19].opts[0].string = "FLV25.0";
//    arr[19].opts[1].string = "FLV25.1";
//    arr[19].opts[2].string = "FLV25.2";
//    arr[19].opts[3].string = "FLV25.3";
//    arr[19].opts[4].string = "FLV25.4";
//    arr[19].opts[5].string = "FLV25.5";
//    arr[19].opts[6].string = "FLV25.6";
//    arr[19].opts[7].string = "FLV25.7";
//    arr[19].opts[8].string = "FLV25.8";
//    arr[19].opts[9].string = "FLV25.9";
//    arr[19].opts[10].string = "FLV26.0";
//    arr[19].opts[11].string = "FLV26.1";
//    arr[19].opts[12].string = "FLV26.2";
//    arr[19].opts[13].string = "FLV26.3";
//    arr[19].opts[14].string = "FLV26.4";
//    arr[19].opts[15].string = "FLV26.5";
//    arr[19].opts[16].string = "FLV26.6";
//    arr[19].opts[17].string = "FLV26.7";
//    arr[19].opts[18].string = "FLV26.8";
//    arr[19].opts[19].string = "FLV26.9";
//    arr[19].opts[20].string = "FLV27.0";
//    arr[19].opts[21].string = "FLV27.1";
//    arr[19].opts[22].string = "FLV27.2";
//    arr[19].opts[23].string = "FLV27.3";
//    arr[19].opts[24].string = "FLV27.4";
//    arr[19].opts[25].string = "FLV27.5";
//    arr[19].opts[26].string = "FLV27.6";
//    arr[19].opts[27].string = "FLV27.7";
//    arr[19].opts[28].string = "FLV27.8";
//    arr[19].opts[29].string = "FLV27.9";
//    arr[19].opts[30].string = "FLV28.0";
//    arr[19].opts[31].string = "FLV28.1";
//    arr[19].opts[32].string = "FLV28.2";
//    arr[19].opts[33].string = "FLV28.3";
//    arr[19].opts[34].string = "FLV28.4";
//    arr[19].opts[35].string = "FLV28.5";
//    arr[19].opts[36].string = "FLV28.6";
//    arr[19].opts[37].string = "FLV28.7";
//    arr[19].opts[38].string = "FLV28.8";
//    arr[19].opts[39].string = "FLV28.9";
//    arr[19].opts[40].string = "FLV29.0";
//    arr[19].opts[41].string = "FLV29.1";
//    arr[19].opts[42].string = "FLV29.2";
//    arr[19].opts[43].string = "FLV29.3";
//    arr[19].opts[44].string = "FLV29.4";
//    arr[19].opts[45].string = "FLV29.5";
//    arr[19].opts[46].string = "FLV29.6";
//    arr[19].opts[47].string = "FLV29.7";
//    arr[19].opts[48].string = "FLV29.8";
//    arr[19].opts[49].string = "FLV29.9";
//    arr[19].opts[50].string = "FLV30.0";
//    arr[19].opts[51].string = "FLV30.1";
//    arr[19].opts[52].string = "FLV30.2";
//    arr[19].opts[53].string = "FLV30.3";
//    arr[19].opts[54].string = "FLV30.4";
//    arr[19].opts[55].string = "FLV30.5";
//    arr[19].opts[56].string = "FLV30.6";
//    arr[19].opts[57].string = "FLV30.7";
//    arr[19].opts[58].string = "FLV30.8";
//    arr[19].opts[59].string = "FLV30.9";
//    arr[19].opts[60].string = "FLV31.0";
//    arr[19].opts[61].string = "FLV31.1";
//    arr[19].opts[62].string = "FLV31.2";
//    arr[19].opts[63].string = "FLV31.3";
//    arr[19].opts[64].string = "FLV31.4";
//    arr[19].opts[65].string = "FLV31.5";
//
//    arr[20].indx = 29;
//    arr[20].totalOpts = 31;
//    arr[20].opts[0].string = "COV21.0";
//    arr[20].opts[1].string = "COV21.1";
//    arr[20].opts[2].string = "COV21.2";
//    arr[20].opts[3].string = "COV21.3";
//    arr[20].opts[4].string = "COV21.4";
//    arr[20].opts[5].string = "COV21.5";
//    arr[20].opts[6].string = "COV21.6";
//    arr[20].opts[7].string = "COV21.7";
//    arr[20].opts[8].string = "COV21.8";
//    arr[20].opts[9].string = "COV21.9";
//    arr[20].opts[10].string = "COV22.0";
//    arr[20].opts[11].string = "COV22.1";
//    arr[20].opts[12].string = "COV22.2";
//    arr[20].opts[13].string = "COV22.3";
//    arr[20].opts[14].string = "COV22.4";
//    arr[20].opts[15].string = "COV22.5";
//    arr[20].opts[16].string = "COV22.6";
//    arr[20].opts[17].string = "COV22.7";
//    arr[20].opts[18].string = "COV22.8";
//    arr[20].opts[19].string = "COV22.9";
//    arr[20].opts[20].string = "COV23.0";
//    arr[20].opts[21].string = "COV23.1";
//    arr[20].opts[22].string = "COV23.2";
//    arr[20].opts[23].string = "COV23.3";
//    arr[20].opts[24].string = "COV23.4";
//    arr[20].opts[25].string = "COV23.5";
//    arr[20].opts[26].string = "COV23.6";
//    arr[20].opts[27].string = "COV23.7";
//    arr[20].opts[28].string = "COV23.8";
//    arr[20].opts[29].string = "COV23.9";
//    arr[20].opts[30].string = "COV24.0";
//
//    arr[21].indx = 30;
//    arr[21].totalOpts = 2;
//    arr[21].opts[0].string = "EEN";
//    arr[21].opts[1].string = "EDS";
//
//    arr[22].indx = 31;
//    arr[22].totalOpts = 2;
//    arr[22].opts[0].string = "EV25.0";
//    arr[22].opts[1].string = "EV25.1";
//    arr[22].opts[2].string = "EV25.2";
//    arr[22].opts[3].string = "EV25.3";
//    arr[22].opts[4].string = "EV25.4";
//    arr[22].opts[5].string = "EV25.5";
//    arr[22].opts[6].string = "EV25.6";
//    arr[22].opts[7].string = "EV25.7";
//    arr[22].opts[8].string = "EV25.8";
//    arr[22].opts[9].string = "EV25.9";
//    arr[22].opts[10].string = "EV26.0";
//    arr[22].opts[11].string = "EV26.1";
//    arr[22].opts[12].string = "EV26.2";
//    arr[22].opts[13].string = "EV26.3";
//    arr[22].opts[14].string = "EV26.4";
//    arr[22].opts[15].string = "EV26.5";
//    arr[22].opts[16].string = "EV26.6";
//    arr[22].opts[17].string = "EV26.7";
//    arr[22].opts[18].string = "EV26.8";
//    arr[22].opts[19].string = "EV26.9";
//    arr[22].opts[20].string = "EV27.0";
//    arr[22].opts[21].string = "EV27.1";
//    arr[22].opts[22].string = "EV27.2";
//    arr[22].opts[23].string = "EV27.3";
//    arr[22].opts[24].string = "EV27.4";
//    arr[22].opts[25].string = "EV27.5";
//    arr[22].opts[26].string = "EV27.6";
//    arr[22].opts[27].string = "EV27.7";
//    arr[22].opts[28].string = "EV27.8";
//    arr[22].opts[29].string = "EV27.9";
//    arr[22].opts[30].string = "EV28.0";
//    arr[22].opts[31].string = "EV28.1";
//    arr[22].opts[32].string = "EV28.2";
//    arr[22].opts[33].string = "EV28.3";
//    arr[22].opts[34].string = "EV28.4";
//    arr[22].opts[35].string = "EV28.5";
//    arr[22].opts[36].string = "EV28.6";
//    arr[22].opts[37].string = "EV28.7";
//    arr[22].opts[38].string = "EV28.8";
//    arr[22].opts[39].string = "EV28.9";
//    arr[22].opts[40].string = "EV29.0";
//    arr[22].opts[41].string = "EV29.1";
//    arr[22].opts[42].string = "EV29.2";
//    arr[22].opts[43].string = "EV29.3";
//    arr[22].opts[44].string = "EV29.4";
//    arr[22].opts[45].string = "EV29.5";
//    arr[22].opts[46].string = "EV29.6";
//    arr[22].opts[47].string = "EV29.7";
//    arr[22].opts[48].string = "EV29.8";
//    arr[22].opts[49].string = "EV29.9";
//    arr[22].opts[50].string = "EV30.0";
//    arr[22].opts[51].string = "EV30.1";
//    arr[22].opts[52].string = "EV30.2";
//    arr[22].opts[53].string = "EV30.3";
//    arr[22].opts[54].string = "EV30.4";
//    arr[22].opts[55].string = "EV30.5";
//    arr[22].opts[56].string = "EV30.6";
//    arr[22].opts[57].string = "EV30.7";
//    arr[22].opts[58].string = "EV30.8";
//    arr[22].opts[59].string = "EV30.9";
//    arr[22].opts[60].string = "EV31.0";
//    arr[22].opts[61].string = "EV31.1";
//    arr[22].opts[62].string = "EV31.2";
//    arr[22].opts[63].string = "EV31.3";
//    arr[22].opts[64].string = "EV31.4";
//    arr[22].opts[65].string = "EV31.5";
//
//
//    arr[22].indx = 31;
//    arr[22].totalOpts = 2;
//
//
//}

//void dispsubMenu() {
//    uint8_t i;
//    for (i = 0; i < arr[0].totalOpts; i++) {
//        if (arr[0].opts[i].string != 0) {
//            displayString(arr[0].opts[i].string);
//        }
//    }
//}
void ClearLowerSegs(){
    int i;
    for (i = 32; i < 38; i++) {
        ClearSeg(i);
    }
}
void displayString(const char* str) {
    char ch[6];
    Delayms(500);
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



    Delayms(500);
}
void displayMenuNum(float Val) {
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
