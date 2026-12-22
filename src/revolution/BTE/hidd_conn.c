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
void hidd_proc_repage_timeout(void* p_tle);

extern tHID_DEV_CB hd_cb;

/*******************************************************************************
 *
 * Function         hidd_conn_initiate
 *
 * Description      Initiates a connection to the host
 *
 * Returns          tHID_STATUS
 *
 ******************************************************************************/
tHID_STATUS hidd_conn_initiate(void)
{
    tHID_CONN* p_hcon = &hd_cb.conn;

    HIDD_TRACE_EVENT0("HID - Originate started");

    p_hcon->ctrl_cid = 0;
    p_hcon->intr_cid = 0;
    p_hcon->conn_flags = HID_CONN_FLAGS_IS_ORIG;

    if ((p_hcon->ctrl_cid = L2CA_ConnectReq(BT_PSM_HIDC, hd_cb.host_addr)) == 0)
    {
        HIDD_TRACE_WARNING0("HID - Originate failed");
        return HID_ERR_L2CAP_FAILED;
    }
    else
    {
        p_hcon->conn_state = HID_CONN_STATE_CONNECTING_CTRL;
        return HID_SUCCESS;
    }
}

/*******************************************************************************
 *
 * Function         hidd_proc_repage_timeout
 *
 * Description      Timeout callback for a connection attempt
 *
 * Returns          void
 *
 ******************************************************************************/
void hidd_proc_repage_timeout(void* p_tle)
{
    HIDD_TRACE_DEBUG0("hidd_proc_repage_timeout");

    hd_cb.conn_tries++;

    if (hidd_conn_initiate() != HID_SUCCESS)
    {
        if (hd_cb.conn_tries > 15)
        {
            hd_cb.state = 0;
            hd_cb.p_cback(HID_DHOST_EVT_CLOSE, 0, NULL);
        }
        else
        {
            btu_start_timer(&hd_cb.conn.timer_entry, BTU_TTYPE_USER_FUNC, 1);
        }
    }
    else
    {
        // @bug Retail reports GET_REPORT here, not OPEN.
        hd_cb.p_cback(HID_DHOST_EVT_GET_REPORT, hd_cb.conn_tries, NULL);
    }
}
