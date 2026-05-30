/**************************************************************************
 * Copyright (C) 2018-2027  Unisound
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, write to the Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
 **************************************************************************
 *
 * Description : uni_iot_ble_trans_data.h
 * Author      : 
 * Date        : 2018.06.19
 *
 **************************************************************************/

#ifndef _LE_TRANS_DATA_H
#define _LE_TRANS_DATA_H

#include <stdint.h>

typedef void (*on_iot_ble_msg)(uint8_t *data, uint16_t size);

void iot_ble_trans_data_register_msg_cb(on_iot_ble_msg on_msg);
int  iot_ble_trans_data_send(uint8_t *data, uint16_t size);

#endif
