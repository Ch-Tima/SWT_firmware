/*
 * Config.h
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
#ifndef UI_CONFIG_H
#define UI_CONFIG_H

#include <stdint.h>
#include "stm32f1xx_hal.h"

#define SETTINGS_FLASH_ADDR 0x08007800

typedef struct {
    float max_v;    // 0x08007800
    float min_v;    // 0x08007804
    float normal_v; // 0x08007808
    float div_ratio;// 0x0800780C
} BatteryConfig;

typedef struct {
    //...
} TermostorConfig;

void loadBattery(BatteryConfig *out);
void saveBattery(const BatteryConfig *in);
uint8_t batteryFlashIsEmpty(void);

//void loadTermostor(TermostorConfig *out);
//void saveTermostor(TermostorConfig tc);
//...

#endif
