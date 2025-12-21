/*
 * Config.c
 *
 *  Created on: Dec 18, 2025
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

#include "Config.h"

void loadBattery(BatteryConfig *out){
    out->max_v = *(float*)(SETTINGS_FLASH_ADDR);
    out->min_v = *(float*)(SETTINGS_FLASH_ADDR + 4);
    out->normal_v = *(float*)(SETTINGS_FLASH_ADDR + 8);
    out->div_ratio = *(float*)(SETTINGS_FLASH_ADDR + 12);
}

void saveBattery(const BatteryConfig *in){
    HAL_FLASH_Unlock();

    FLASH_EraseInitTypeDef erase = {0};
    uint32_t page_error;
    erase.TypeErase = FLASH_TYPEERASE_PAGES;
    erase.PageAddress = SETTINGS_FLASH_ADDR;
    erase.NbPages = 1;

    if(HAL_FLASHEx_Erase(&erase, &page_error) != HAL_OK){
        return HAL_FLASH_GetError();
    }

    uint32_t* data = (uint32_t*)in;
    uint32_t addr_w = SETTINGS_FLASH_ADDR;
    for (uint8_t i = 0; i < sizeof(BatteryConfig)/4; i++){
        HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, addr_w, data[i]);
        addr_w += 4;
    }
    

    HAL_FLASH_Lock();
}

uint8_t batteryFlashIsEmpty(void){
    uint32_t* addr = (uint32_t*)SETTINGS_FLASH_ADDR;
    for(uint8_t i = 0; i < 4; i++){
        if(addr[i] != 0xFFFFFFFF){
            return 0;
        }
    }
    return 1;
}
