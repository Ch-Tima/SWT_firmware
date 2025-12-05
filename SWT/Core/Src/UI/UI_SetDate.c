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

char dateStr[8] = {0};
extern RTC_DateTypeDef clkDate;

void UI_Date_Init(){
    d = clkDate.Date;
    m = clkDate.Month;
    y = clkDate.Year;
    w = clkDate.WeekDay;
}

void UI_Date_BTN(const ButtonStatus_t* btnup_status, const ButtonStatus_t* btndown_status){
    //SAVE
    if(btnup_status == BUTTON_HOLD){
        //Update_RTCTime(hours, minutes, sec);
        //LCD_DrawText(64, 48, "$Save", 0);
        UI_SetView(MAIN_VIEW);
        return;
    }
    //NOT SAVE (BACK TO MAIN)
    if(btndown_status == BUTTON_HOLD){
        UI_SetView(MAIN_VIEW);
        return;
    }
}

void UI_Date_Draw(const ButtonStatus_t* btnup_status, const ButtonStatus_t* btndown_status){
    
    //============BUTTONS_BEGIN============//
    UI_Date_BTN(btnup_status, btndown_status);
    //============BUTTONS_END============//

    update_dateStr();
    
    //============DRAW_BEGIN============//
    LCD_DrawText(4, 4, "SETUP_DATE:", 0);//title
    //ddMMyy
    LCD_DrawText(4, 18, dateStr, 1);
    {
        const char *weekDay = weekDays[w];
        LCD_DrawText(8, 50, weekDay, 1);
        LCD_DrawText(54, 50, "<", 1);
    }
    LCD_DrawCharX2(15*(mod*2+1)+(15*mod), 36, '^');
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