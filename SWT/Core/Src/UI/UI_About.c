/*
 * UI_About.c
 *
 *  Created on: Dec 13, 2025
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

#include "UI/UI_About.h"
#include "system_stm32f1xx.h"

char fkb[32] = "Flash size:"; 
char clkcore[32] = "Core Clock:";
char uid[32] = "uID:";

void UI_About_Init(){
    // Flash size register
    // Base address: 0x1FFF F7E0
    // Read only = 0xXXXX where X is factory-programmed
    uint16_t flash_kb = *(uint16_t*)(0x1FFFF7E0);

    char temp[16] = {};
    uint16ToCharArrEx(temp, flash_kb, 'k');
    strcat(fkb, temp);

    //HAL_RCC_GetSysClockFreq
    uint16ToCharArr(temp, (HAL_RCC_GetSysClockFreq())/1000000);
    strcat(temp, "MHz");
    strcat(clkcore, temp);

    //ID codes and locking mechanism
    uint32_t dbgmcu_idcode = *(volatile uint32_t*)0xE0042000;
    uint16_t rev_id = (dbgmcu_idcode >> 16) & 0xFFFF; //REV_ID[15:0]
    uint16_t device_id = dbgmcu_idcode & 0xFFF; //DEV_ID[11:0]

    //Unique device ID register (96 bits)
    //Base address: 0x1FFF F7E8
    //Address offset: 0x00
    //Read only = 0xXXXX where X is factory-programmed
    uint16_t unique_id1 = *(uint16_t*)(0x1FFFF7E8);//[15:0]
    uint16_t unique_id2 = *(uint16_t*)(0x1FFFF7EA);//[31:16] offset 0x02
    uint16_t unique_id3 = *(uint16_t*)(0x1FFFF7EC);//[63:32] offset 0x04
    uint16_t unique_id4 = *(uint16_t*)(0x1FFFF7F0);//[95:64] offset 0x08
    
    uint16ToHexCharArr((unique_id1 ^ (unique_id2 << 7) ^ (unique_id3 >> 3)), temp);
    strcat(uid, temp);
    strcat(uid, " X ");

    uint16ToHexCharArr((unique_id4 ^ (unique_id1 << 5) ^ (unique_id2 >> 11)), temp);
    strcat(uid, temp);
   
}

void UI_About_BTN(ButtonStatus_t btnup_status, ButtonStatus_t btndown_status){
    if(btndown_status == BUTTON_HOLD){
        UI_SetView(MAIN_VIEW);
        return;
    }
}

void UI_About_Draw(ButtonStatus_t btnup_status, ButtonStatus_t btndown_status){
    UI_About_BTN(btnup_status, btndown_status);
    LCD_DrawText(4, 4, fkb, 0);
    LCD_DrawText(4, 16, clkcore, 0);
    LCD_DrawText(4, 28, uid, 0);
    LCD_DrawText(4, 40, "SWT.2b Ch-Tima", 0);
}
