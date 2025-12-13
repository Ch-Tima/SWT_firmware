/*
 * UI_SetDate.c
 *
 *  Created on: Dec 5, 2025
 *      Author: tim
 * SWT
 * Copyright (C) 2025  <Ch-Tima>
 *
 * This program is free software: you can redistribute it and/or modify 
 * it under the terms of the GNU Affero General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */


#include "UI/UI_SetDate.h"

uint8_t d = 0; // dd
uint8_t m = 0; // MM
uint8_t y = 0; // yy
uint8_t w = 0; // www

uint8_t mod = 0; // 0 - day | 1 - month | 2 - year | 3 - week
uint8_t *value = NULL;

char dateStr[8] = {0};
extern RTC_DateTypeDef clkDate;

void UI_Date_Init(){
    d = clkDate.Date;
    m = clkDate.Month;
    y = clkDate.Year;
    w = clkDate.WeekDay;
    value = &d;
}

void UI_Date_BTN(ButtonStatus_t btnup_status, ButtonStatus_t btndown_status){
    //SAVE
    if(btnup_status == BUTTON_HOLD){
        Update_RTCDate(d, m, y, w);
        delinit();
        return;
    }
    //NOT SAVE (BACK TO MAIN)
    if(btndown_status == BUTTON_HOLD){
        UI_SetView(MAIN_VIEW);
        delinit();
        return;
    }

    //change the scale
    {
        if(btnup_status == BUTTON_LONG){
            mod = (mod+1)%4;
        }
        if(btndown_status == BUTTON_LONG){
            mod = mod == 0 ? 3 : mod - 1;
        }
        value = (mod == 0) ? &d : (mod == 1) ? &m : (mod == 2) ? &y : &w; 
    }

    if(btnup_status == BUTTON_SHORT){
        if(mod == 0){//day
            (*value) > 30 ? ((*value) = 1) : ((*value)++);
        }else if(mod == 1){//month
            (*value) > 11 ? ((*value) = 1) : ((*value)++);
        }else if(mod == 3){//week
            (*value) > 5 ? ((*value) = 0) : ((*value)++);
        }else{//year
            (*value)++;
        }
    }

    if(btndown_status == BUTTON_SHORT){
        if(mod == 0){
            (*value) < 2 ? ((*value) = 31) : ((*value)--);
        }else if(mod == 1){
            (*value) < 2 ? ((*value) = 12) : ((*value)--);
        }else if(mod == 3){
            (*value) < 1 ? ((*value) = 6) : ((*value)--);
        }
        else{
            (*value)--;
        }
    }
}

void UI_Date_Draw(ButtonStatus_t btnup_status, ButtonStatus_t btndown_status){
    
    //============BUTTONS_BEGIN============//
    UI_Date_BTN(btnup_status, btndown_status);
    //============BUTTONS_END============//

    update_dateStr();
    
    //============DRAW_BEGIN============//
    LCD_DrawText(4, 4, "SETUP_DATE:", 0);//title
    //ddMMyy
    LCD_DrawText(4, 18, dateStr, 1);

    LCD_DrawText(40, 40, weekDays[w], 1);

    if(mod != 3){
        LCD_DrawCharX2((10+(7*mod*6)+(mod*3)), 20, '_');
    }else{
        LCD_DrawText(25, 40, ">   <", 1);//4+(16*4)+20
    }
    
    //============DRAW_END============//
    
}

void update_dateStr(){
    dateStr[0] = '0' + d/10;
    dateStr[1] = '0' + d % 10;
    dateStr[2] = '/';
    dateStr[3] = '0' + m/10;
    dateStr[4] = '0' + m % 10;
    dateStr[5] = '/';
    dateStr[6] = '0' + y/10;
    dateStr[7] = '0' + y % 10;
}

void delinit(){
    value = NULL; //сбрасываем указатель для предотвращения висячей ссылки
    mod = 0;
}