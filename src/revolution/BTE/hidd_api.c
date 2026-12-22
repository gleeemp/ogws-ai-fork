/******************************************************************************
 *
 *  Copyright (C) 2002-2012 Broadcom Corporation
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at:
 *
 *  http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 *
 ******************************************************************************/

/******************************************************************************
 *
 *  This file contains the HID device implementation.
 *
 ******************************************************************************/

#include <string.h>

#include "bt_types.h"
#include "gki.h"
#include "bt_trace.h"
#include "btu.h"
#include "hidd_api.h"
#include "btm_api.h"
#include "l2c_api.h"
#include "hid_conn.h"

typedef void(tHID_DEV_CBACK)(UINT8 event, UINT8 subevent, void* p_data);

typedef struct
{
    BD_ADDR host_addr;             // at 0x00
    UINT8 pad06[2];                // at 0x06
    UINT8 state;                   // at 0x08
    UINT8 conn_tries;              // at 0x09
    UINT8 pad0A[4];                // at 0x0A
    tHID_CONN conn;                // at 0x10
    TIMER_LIST_ENT pm_timer;       // at 0x34
    tBTM_PM_PWR_MD pm_params[2];   // at 0x4C
    UINT8 pad60[0xA];              // at 0x60
    UINT8 pm_mode;                 // at 0x6A
    UINT8 pad6B;                   // at 0x6B
    UINT16 pm_interval;            // at 0x6C
    UINT8 pm_busy;                 // at 0x6E
    UINT8 pm_flag;                 // at 0x6F
    tBTM_PM_PWR_MD cur_pm;         // at 0x70
    UINT8 pad7A[0x4A];             // at 0x7A
    tHID_DEV_CBACK* p_cback;       // at 0xC4
    tL2CAP_CFG_INFO l2cap_ctrl_cfg; // at 0xC8
    tL2CAP_CFG_INFO l2cap_int_cfg;  // at 0x104
    UINT8 pm_registered;           // at 0x140
    UINT8 trace_level;             // at 0x141
    UINT8 pad142[2];               // at 0x142
} tHID_DEV_CB;

tHID_DEV_CB hd_cb;
void hidd_proc_repage_timeout(void* p_tle);

/*******************************************************************************
 *
 * Function         HID_DevInit
 *
 * Description      Initializes control block
 *
 * Returns          void
 *
 ******************************************************************************/
void HID_DevInit(void)
{
    memset(&hd_cb, 0, sizeof hd_cb);

    hd_cb.l2cap_ctrl_cfg.mtu_present = TRUE;
    hd_cb.l2cap_ctrl_cfg.mtu = 64;

    hd_cb.l2cap_int_cfg.mtu_present = TRUE;
    hd_cb.l2cap_int_cfg.mtu = 64;

    hd_cb.conn.timer_entry.param = (TIMER_PARAM_TYPE)hidd_proc_repage_timeout;

    hd_cb.trace_level = BT_TRACE_LEVEL_NONE;
}
