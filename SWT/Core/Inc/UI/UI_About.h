/*
 * UI_About.h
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
#ifndef UI_ABOUT_H
#define UI_ABOUT_H

#include "display.h"
#include "Utils.h"
#include "ButtonManager.h"
#include "UIManager.h"

void UI_About_Init();
void UI_About_Draw(ButtonStatus_t btnup_status, ButtonStatus_t btndown_status);

#endif UI_ABOUT_H