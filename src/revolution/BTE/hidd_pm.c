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

UINT8 hidd_pm_set_now(tBTM_PM_PWR_MD* p_params);
void hidd_pm_inact_timeout(void);

extern tHID_DEV_CB hd_cb;

/*******************************************************************************
 *
 * Function         hidd_pm_set_now
 *
 * Description      Sets the power mode of the connection
 *
 * Returns          UINT8
 *
 ******************************************************************************/
UINT8 hidd_pm_set_now(tBTM_PM_PWR_MD* p_params)
{
    UINT8 status;
    tBTM_PM_PWR_MD md = {0, 0, 0, 0, 0};

    status = 0;

    if (hd_cb.pm_busy != 0 ||
        (p_params->mode == hd_cb.pm_mode &&
         (p_params->mode == 0 ||
          (hd_cb.pm_interval >= p_params->min && hd_cb.pm_interval <= p_params->max))))
    {
        hd_cb.cur_pm.mode = 0xFF;
        return 1;
    }

    switch (p_params->mode)
    {
    case 0:
        if (hd_cb.pm_mode == BTM_PM_MD_SNIFF)
        {
            status = BTM_SetPowerMode(BTM_PM_SET_ONLY_ID, hd_cb.host_addr, &md);
            hd_cb.pm_busy = 1;
        }
        else if (hd_cb.pm_mode == BTM_PM_MD_PARK)
        {
            status = BTM_SetPowerMode(BTM_PM_SET_ONLY_ID, hd_cb.host_addr, &md);
            hd_cb.pm_busy = 1;
        }
        break;
    case BTM_PM_MD_SNIFF:
        if (hd_cb.pm_mode != BTM_PM_MD_ACTIVE)
        {
            hidd_pm_set_now(&md);
        }
        else
        {
            status = BTM_SetPowerMode(BTM_PM_SET_ONLY_ID, hd_cb.host_addr, p_params);
            hd_cb.pm_busy = 1;
        }
        break;
    case BTM_PM_MD_PARK:
        if (hd_cb.pm_mode != BTM_PM_MD_ACTIVE)
        {
            hidd_pm_set_now(&md);
        }
        else
        {
            status = BTM_SetPowerMode(BTM_PM_SET_ONLY_ID, hd_cb.host_addr, p_params);
            hd_cb.pm_busy = 1;
        }
        break;
    }

    if (status <= BTM_CMD_STARTED)
        return 1;

    status += 0x37;
    if (hd_cb.p_cback)
        hd_cb.p_cback(HID_DHOST_EVT_SET_REPORT, hd_cb.pm_flag, &status);

    return 0;
}

/*******************************************************************************
 *
 * Function         hidd_pm_proc_mode_change
 *
 * Description      Handles a power mode change event
 *
 * Returns          void
 *
 ******************************************************************************/
// TODO(fork): 87.90% (was 87.83%): the 0xFF block of retail reloads hd_cb (lis/addi) and the interval test is laid out as ble; the status callback is retail's event 4, which is SET_REPORT in the public header, not VC_UNPLUG (no name found for it yet)
void hidd_pm_proc_mode_change(UINT8 status, UINT8 mode, UINT16 interval)
{
    if (!hd_cb.pm_registered)
        return;

    hd_cb.pm_busy = 0;

    if (status != 0)
    {
        if (hd_cb.p_cback)
            hd_cb.p_cback(HID_DHOST_EVT_SET_REPORT, hd_cb.pm_flag, &status);

        return;
    }

    hd_cb.pm_mode = mode;
    hd_cb.pm_interval = interval;

    if (hd_cb.cur_pm.mode != 0xFF)
    {
        if (hd_cb.cur_pm.mode != mode ||
            (hd_cb.cur_pm.mode != 0 && (interval < hd_cb.cur_pm.min || interval > hd_cb.cur_pm.max)))
            hidd_pm_set_now(&hd_cb.cur_pm);
        else
            hd_cb.cur_pm.mode = 0xFF;
    }
    else if (mode == 0)
    {
        memcpy(&hd_cb.cur_pm, &hd_cb.pm_params[0], sizeof(tBTM_PM_PWR_MD));
        hidd_pm_set_now(&hd_cb.pm_params[0]);

        hd_cb.pm_flag = 0;
        hd_cb.pm_timer.param = (TIMER_PARAM_TYPE)hidd_pm_inact_timeout;
        btu_start_timer(&hd_cb.pm_timer, BTU_TTYPE_USER_FUNC, 60);
    }

    if (hd_cb.p_cback)
        hd_cb.p_cback(HID_DHOST_EVT_SET_PROTOCOL, mode, &interval);
}

/*******************************************************************************
 *
 * Function         hidd_pm_inact_timeout
 *
 * Description      Timeout callback for the inactivity timer
 *
 * Returns          void
 *
 ******************************************************************************/
void hidd_pm_inact_timeout(void)
{
    memcpy(&hd_cb.cur_pm, &hd_cb.pm_params[1], sizeof(tBTM_PM_PWR_MD));
    hidd_pm_set_now(&hd_cb.pm_params[1]);

    hd_cb.pm_flag = 1;
}
