/******************************************************************************
 *
 *  Copyright (C) 2005-2012 Broadcom Corporation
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
 *  This file contains the HID host (BTA HH) of the Bluetooth stack.
 *
 ******************************************************************************/

/* The retail build knows 16 HID devices and keeps the debug helpers. */
#define HID_HOST_MAX_DEVICES 16
#define BTA_HH_DEBUG TRUE

/* callback event for BTA_HhGetAclQueueInfo */
#define BTA_HH_GET_ACL_Q_EVT 15

#include "bt_target.h"

                                                         

#include <string.h>

#include "gki.h"
#include "bta_sys.h"
#include "btm_api.h"
#include "l2c_api.h"
#include "stack/l2cap/l2c_int.h"
#include "stack/hid/hidh_int.h"
#include "bta_hh_int.h"
#include "bta_hh_co.h"


/*****************************************************************************
**  Global data
*****************************************************************************/

/*****************************************************************************
**  API Functions
*****************************************************************************/

/*****************************************************************************
**  Main Functions
*****************************************************************************/

/* state machine action enumeration list */
enum
{
    BTA_HH_API_DISC_ACT,        /* HID host process API close action    */
    BTA_HH_OPEN_ACT,            /* HID host process BTA_HH_EVT_OPEN     */
    BTA_HH_CLOSE_ACT,           /* HID host process BTA_HH_EVT_CLOSE    */
    BTA_HH_DATA_ACT,            /* HID host receive data report         */
    BTA_HH_CTRL_DAT_ACT,
    BTA_HH_HANDSK_ACT,
    BTA_HH_START_SDP,           /* HID host inquery                     */
    BTA_HH_SDP_CMPL,
    BTA_HH_WRITE_DEV_ACT,
    BTA_HH_GET_DSCP_ACT,
    BTA_HH_MAINT_DEV_ACT,
    BTA_HH_OPEN_CMPL_ACT,
    BTA_HH_NUM_ACTIONS
};

#define BTA_HH_IGNORE       BTA_HH_NUM_ACTIONS

/* type for action functions */
typedef void (*tBTA_HH_ACTION)(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data);

/* state table information */
#define BTA_HH_ACTION                   0       /* position of action */
#define BTA_HH_NEXT_STATE               1       /* position of next state */
#define BTA_HH_NUM_COLS                 2       /* number of columns */

/* type for state table */
typedef const UINT8 (*tBTA_HH_ST_TBL)[BTA_HH_NUM_COLS];

#define BTA_HH_KB_ALT_MASK          0x44

#define BTA_HH_KB_CAPS_LOCK         0x39        /* caps lock */
#define BTA_HH_KB_NUM_LOCK          0x53        /* num lock */

/*****************************************************************************
**  Utility Functions
*****************************************************************************/

/*******************************************************************************
**
** Function         bta_hh_find_cb
**
** Description      Find best available control block according to BD address.
**
** Returns          void
**
*******************************************************************************/
UINT8 bta_hh_find_cb(BD_ADDR bda) {
    UINT8 xx;

    for (xx = 0; xx < BTA_HH_MAX_KNOWN; ++xx) {
        if (bdcmp(bda, bta_hh_cb.kdev[xx].addr) == 0 && bdcmp(bda, bd_addr_null) != 0) {
            APPL_TRACE_DEBUG2( "found kdev_cb[%d] hid_handle = %d ", xx, bta_hh_cb.kdev[xx].hid_handle);

            return xx;
        } else {
            APPL_TRACE_DEBUG4( "in_use ? [%d] kdev[%d].hid_handle = %d state = [%d]", bta_hh_cb.kdev[xx].in_use, xx, bta_hh_cb.kdev[xx].hid_handle,
                       bta_hh_cb.kdev[xx].state);
        }
    }

    for (xx = 0; xx < BTA_HH_MAX_KNOWN; ++xx) {
        if (!bta_hh_cb.kdev[xx].in_use) {
            bdcpy(bta_hh_cb.kdev[xx].addr, bda);
            break;
        }
    }

    APPL_TRACE_DEBUG2( "bta_hh_find_cb:: index = %d while max = %d", xx, BTA_HH_MAX_KNOWN);

    return xx;
}

/*******************************************************************************
**
** Function         bta_hh_clean_up_kdev
**
** Description      Clean up device control block when device is removed from
**                  manitainace list, and update control block index map.
**
** Returns          void
**
*******************************************************************************/
void bta_hh_clean_up_kdev(tBTA_HH_DEV_CB *p_cb)
{
    UINT8 index;

    if (p_cb->hid_handle != BTA_HH_INVALID_HANDLE )
        bta_hh_cb.cb_index[p_cb->hid_handle] = BTA_HH_MAX_KNOWN;

    /* reset device control block */
    index = p_cb->index;                        /* Preserve index for this control block */

    /* Free buffer for report descriptor info */
    utl_freebuf((void **)&p_cb->dscp_info.dsc_list);

    memset(p_cb, 0, sizeof (tBTA_HH_DEV_CB));   /* Reset control block */

    p_cb->index = index;                        /* Restore index for this control block */
    p_cb->state      = BTA_HH_IDLE_ST;
    p_cb->hid_handle = BTA_HH_INVALID_HANDLE;

}

/*******************************************************************************
**
** Function         bta_hh_add_device_to_list
**
** Description      Maintain a known device list for BTA HH.
**
** Returns          void
**
*******************************************************************************/
void bta_hh_add_device_to_list(tBTA_HH_DEV_CB *p_cb, UINT8 handle,
                               UINT16 attr_mask,
                               tHID_DEV_DSCP_INFO *p_dscp_info,
                               UINT8 sub_class, UINT8 app_id)
{
    APPL_TRACE_DEBUG1("subclass = 0x%2x", sub_class);

    p_cb->hid_handle = handle;
    p_cb->in_use = TRUE;
    p_cb->attr_mask = attr_mask;

    p_cb->sub_class = sub_class;
    p_cb->app_id    = app_id;

    /* store report descriptor info */
    if ( p_dscp_info)
    {
        utl_freebuf((void **)&p_cb->dscp_info.dsc_list);

        if (p_dscp_info->dl_len &&
        (p_cb->dscp_info.dsc_list =
            (UINT8 *)GKI_getbuf(p_dscp_info->dl_len)) != NULL)
        {
            p_cb->dscp_info.dl_len = p_dscp_info->dl_len;
            memcpy(p_cb->dscp_info.dsc_list, p_dscp_info->dsc_list,
                    p_dscp_info->dl_len);
        }
    }
    return;
}

/*******************************************************************************
**
** Function         bta_hh_tod_spt
**
** Description      Check to see if this type of device is supported
**
** Returns
**
*******************************************************************************/
BOOLEAN bta_hh_tod_spt(tBTA_HH_DEV_CB *p_cb,UINT8 sub_class)
{
    UINT8    xx;
    UINT8    cod = (sub_class >> 2); /* lower two bits are reserved */

    for (xx = 0 ; xx < p_bta_hh_cfg->max_devt_spt; xx ++)
    {
        if (cod == (UINT8) p_bta_hh_cfg->p_devt_list[xx].tod)
        {
            p_cb->app_id = p_bta_hh_cfg->p_devt_list[xx].app_id;
            return TRUE;
        }
    }
    return FALSE;
}

/*******************************************************************************
**
** Function         bta_hh_parse_keybd_rpt
**
** Description      This utility function parse a boot mode keyboard report.
**                  Nothing in the game calls it, so the linker leaves it out.
**
** Returns          void
**
*******************************************************************************/
void bta_hh_parse_keybd_rpt(tBTA_HH_BOOT_RPT *p_kb_data, UINT8 *p_report, UINT16 report_len)
{
    tBTA_HH_KB_CB       *p_kb = &bta_hh_cb.kb_cb;
    tBTA_HH_KEYBD_RPT   *p_data = &p_kb_data->data_rpt.keybd_rpt;
    UINT8               this_char, ctl_shift;
    UINT16              xx, yy, key_idx = 0;
    UINT8               this_report[BTA_HH_MAX_RPT_CHARS];

    APPL_TRACE_DEBUG2("bta_hh_parse_keybd_rpt:  (report=%p, report_len=%d) called", p_report, report_len);

    if (report_len < 2)
        return;

    ctl_shift = *p_report++;
    report_len--;

    if (report_len > BTA_HH_MAX_RPT_CHARS)
        report_len = BTA_HH_MAX_RPT_CHARS;

    memset(this_report, 0, BTA_HH_MAX_RPT_CHARS);
    memset(p_data, 0, sizeof(tBTA_HH_KEYBD_RPT));
    memcpy(this_report, p_report, report_len);

    if (ctl_shift & BTA_HH_KB_ALT_MASK)
    {
        APPL_TRACE_DEBUG0("Alt key pressed");
        p_kb->mod_key[BTA_HH_MOD_ALT_KEY] = TRUE;
    }
    else if (p_kb->mod_key[BTA_HH_MOD_ALT_KEY])
    {
        APPL_TRACE_DEBUG0("Alt key not pressed");
        p_kb->mod_key[BTA_HH_MOD_ALT_KEY] = FALSE;
    }
    p_data->mod_key[BTA_HH_MOD_ALT_KEY] = p_kb->mod_key[BTA_HH_MOD_ALT_KEY];

    /* remove all characters seen in the last report */
    for (xx = 0; xx < report_len; xx++)
    {
        for (yy = 0; yy < BTA_HH_MAX_RPT_CHARS; yy++)
        {
            if (this_report[xx] == p_kb->last_report[yy])
                this_report[xx] = 0;
        }
    }

    /* process the characters in the report, up to 6 keycodes */
    for (xx = 0; xx < report_len; xx++)
    {
        APPL_TRACE_DEBUG1("this_char = %02x", this_report[xx]);

        if ((this_char = this_report[xx]) == 0)
            continue;

        if (this_char == BTA_HH_KB_CAPS_LOCK)
            p_kb->caps_lock = p_kb->caps_lock ? FALSE : TRUE;
        else if (this_char == BTA_HH_KB_NUM_LOCK)
            p_kb->num_lock = p_kb->num_lock ? FALSE : TRUE;
        else if (key_idx < sizeof(p_data->this_char))
            p_data->this_char[key_idx++] = this_char;
        else
            APPL_TRACE_DEBUG1("BTA_HhParseKeybdRpt:  Cannot interpret scan code \
                0x%02x", this_char);

        p_data->caps_lock = p_kb->caps_lock;
        p_data->num_lock  = p_kb->num_lock;
    }

    memset(p_kb->last_report, 0, BTA_HH_MAX_RPT_CHARS);
    memcpy(p_kb->last_report, p_report, report_len);
}

/*******************************************************************************
**
** Function         bta_hh_parse_mice_rpt
**
** Description      This utility function parse a boot mode mouse report.
**                  Nothing in the game calls it, so the linker leaves it out.
**
** Returns          void
**
*******************************************************************************/
void bta_hh_parse_mice_rpt(tBTA_HH_BOOT_RPT *p_mice_data, UINT8 *p_report, UINT16 report_len)
{
    tBTA_HH_MICE_RPT   *p_data = &p_mice_data->data_rpt.mice_rpt;

    APPL_TRACE_DEBUG2("bta_hh_parse_mice_rpt:  bta_keybd_rpt_rcvd(report=%p, \
                report_len=%d) called", p_report, report_len);

    if (report_len < 3)
        return;

    /* only first bytes lower 3 bits valid */
    p_data->mouse_button = (p_report[0] & 0x07);

    /* x displacement */
    p_data->delta_x = p_report[1];

    /* y displacement */
    p_data->delta_y = p_report[2];

    APPL_TRACE_DEBUG1("mice button: 0x%2x", p_data->mouse_button);
    APPL_TRACE_DEBUG2("mice move: x = %d y = %d", p_data->delta_x, p_data->delta_y);
}

/*******************************************************************************
**
** Function         bta_hh_trace_dev_db
**
** Description      Check to see if this type of device is supported
**
** Returns
**
*******************************************************************************/
void bta_hh_trace_dev_db(void) {
    UINT8 xx;

    APPL_TRACE_DEBUG0( "bta_hh_trace_dev_db:: Device DB list********************");

    for (xx = 0; xx < BTA_HH_MAX_KNOWN; ++xx) {
        APPL_TRACE_DEBUG3( "kdev[%d] in_use[%d]  handle[%d] ", xx, bta_hh_cb.kdev[xx].in_use, bta_hh_cb.kdev[xx].hid_handle);

        APPL_TRACE_DEBUG4( "\t\t\t attr_mask[%04x] state [%d] sub_class[%02x] index = %d", bta_hh_cb.kdev[xx].attr_mask, bta_hh_cb.kdev[xx].state,
                   bta_hh_cb.kdev[xx].sub_class, bta_hh_cb.kdev[xx].index);
    }

    APPL_TRACE_DEBUG0( "*********************************************************");
}

     
 /* BTA_HH_INCLUDED */
