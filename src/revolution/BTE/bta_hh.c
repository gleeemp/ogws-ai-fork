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

#if defined(BTA_HH_INCLUDED) && (BTA_HH_INCLUDED == TRUE)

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
**  Local Function prototypes
*****************************************************************************/
void bta_hh_cback(UINT8 dev_handle, UINT8 event, UINT32 data,
                  BT_HDR *pdata);
static char* bta_hh_get_w4_event(UINT16 event);
static char * bta_hh_hid_event_name(UINT16 event);
static char const*bta_hh_evt_code(tBTA_HH_INT_EVT evt_code);
static char *bta_hh_state_code(tBTA_HH_STATE state_code);
/* Retail keeps these out of line; this file holds every unit of the stack, so
   the compiler would otherwise inline them into their callers. */
void bta_hh_add_device_to_list(tBTA_HH_DEV_CB *p_cb, UINT8 handle,
                               UINT16 attr_mask,
                               tHID_DEV_DSCP_INFO *p_dscp_info,
                               UINT8 sub_class, UINT8 app_id) __attribute__((never_inline));
void bta_hh_trace_dev_db(void) __attribute__((never_inline));

/*****************************************************************************
**  Global data
*****************************************************************************/
#if BTA_DYNAMIC_MEMORY == FALSE
tBTA_HH_CB  bta_hh_cb;
#endif

/*******************************************************************************
**
** Function         bta_hh_api_enable
**
** Description      Perform necessary operations to enable HID host.
**
** Returns          void
**
*******************************************************************************/
void bta_hh_api_enable(tBTA_HH_DATA *p_data)
{
    tBTA_HH_STATUS      status = BTA_HH_ERR;
    UINT8               xx;

    /* initialize BTE HID */
    HID_HostInit();

    memset(&bta_hh_cb, 0, sizeof(tBTA_HH_CB));

    HID_HostSetSecurityLevel("", p_data->api_enable.sec_mask);

    /* Register with L2CAP */
    if ( HID_HostRegister (bta_hh_cback) == HID_SUCCESS)
    {
        /* store parameters */
        bta_hh_cb.p_cback = p_data->api_enable.p_cback;

        status = BTA_HH_OK;
        /* initialize device CB */
        for (xx = 0; xx < BTA_HH_MAX_KNOWN; xx ++)
        {
            bta_hh_cb.kdev[xx].state        = BTA_HH_IDLE_ST;
            bta_hh_cb.kdev[xx].hid_handle   = BTA_HH_INVALID_HANDLE;
            bta_hh_cb.kdev[xx].index        = xx;
            /* initialize control block map */
            bta_hh_cb.cb_index[xx]          = BTA_HH_MAX_KNOWN;
        }
    }

    /* signal BTA call back event */
    (* bta_hh_cb.p_cback)(BTA_HH_ENABLE_EVT, (tBTA_HH *)&status);
}

/*******************************************************************************
**
** Function         bta_hh_api_disable
**
** Description      Perform necessary operations to disable HID host.
**
** Returns          void
**
*******************************************************************************/
void bta_hh_api_disable(void)
{
    UINT8 xx;

    /* service is not enabled */
    if (bta_hh_cb.p_cback == NULL)
        return;

    /* no live connection, signal DISC_CMPL_EVT directly */
    if (!bta_hh_cb.cnt_num)
    {
        UINT8           yy;
        tBTA_HH_STATUS  status = BTA_HH_OK;

        if (HID_HostDeregister() != HID_SUCCESS)
            status = BTA_HH_ERR;

        for (yy = 0; yy < BTA_HH_MAX_KNOWN; yy++)
            utl_freebuf((void **)&bta_hh_cb.kdev[yy].dscp_info.dsc_list);
        utl_freebuf((void **)&bta_hh_cb.p_disc_db);

        (*bta_hh_cb.p_cback)(BTA_HH_DISABLE_EVT, (tBTA_HH *)&status);
        memset(&bta_hh_cb, 0, sizeof(tBTA_HH_CB));
    }
    else /* otherwise, disconnect all live connections */
    {
        bta_hh_cb.w4_disable = TRUE;

        for(xx = 0; xx < BTA_HH_MAX_KNOWN; xx ++)
        {
            /* send API_CLOSE event to every connected device */
            if ( bta_hh_cb.kdev[xx].state == BTA_HH_CONN_ST )
            {
                /* disconnect all connected devices */
                bta_hh_sm_execute(&bta_hh_cb.kdev[xx],
                                BTA_HH_API_CLOSE_EVT,
                                NULL);
            }
        }
    }

    return;
}

/*******************************************************************************
**
** Function         bta_hh_disc_cmpl
**
** Description      All connections have been closed, disable service.
**
** Returns          void
**
*******************************************************************************/
void bta_hh_disc_cmpl(void) __attribute__((never_inline));
void bta_hh_disc_cmpl(void)
{
    UINT8   xx;
    tBTA_HH_STATUS  status = BTA_HH_OK;

    /* Deregister with lower layer */
    if (HID_HostDeregister()!= HID_SUCCESS)
        status = BTA_HH_ERR;

    /* free buffer in CB holding report descriptors */
    for(xx = 0; xx < BTA_HH_MAX_KNOWN; xx ++)
    {
        utl_freebuf((void **)&bta_hh_cb.kdev[xx].dscp_info.dsc_list);
    }
    utl_freebuf((void **)&bta_hh_cb.p_disc_db);

    (* bta_hh_cb.p_cback)(BTA_HH_DISABLE_EVT, (tBTA_HH *)&status);
    /* all connections are down, no waiting for diconnect */
    memset(&bta_hh_cb, 0, sizeof(tBTA_HH_CB));
}

/*******************************************************************************
**
** Function         bta_hh_sdp_cback
**
** Description      SDP callback function.
**
** Returns          void
**
*******************************************************************************/
static void bta_hh_sdp_cback(UINT16 result, UINT16 attr_mask, tHID_DEV_SDP_INFO* sdp_rec) {
    tBTA_HH_DEV_CB* p_cb = bta_hh_cb.p_cur;
    UINT8 hdl;
    tBTA_HH_STATUS status = BTA_HH_ERR_16;

    if (result == SDP_SUCCESS) {
        if (p_cb->sec_mask)
            attr_mask |= HID_SEC_REQUIRED;

        // NOTE: Do not touch
        APPL_TRACE_EVENT3( "bta_hh_sdp_cback: p_cb: %d result 0x%02x, \
                            attr_mask 0x%02x",
                   p_cb, result, attr_mask);

        if (bta_hh_tod_spt(p_cb, sdp_rec->sub_class)) {
            if (p_cb->hid_handle == BTA_HH_INVALID_HANDLE) {
                if ((status = HID_HostAddDev(p_cb->addr, attr_mask, &hdl)) == HID_SUCCESS) {
                    bta_hh_cb.cb_index[hdl] = p_cb->index;

                    bta_hh_add_device_to_list(p_cb, hdl, attr_mask, &sdp_rec->dscp_info, sdp_rec->sub_class, p_cb->app_id);
                } else {
                    p_cb->app_id = 0;
                }
            }
        } else {
            status = HID_ERR_INVALID;
        }
    }

    utl_freebuf((void**)&bta_hh_cb.p_disc_db);

    bta_hh_sm_execute(p_cb, BTA_HH_SDP_CMPL_EVT, (tBTA_HH_DATA*)&status);
}

/*******************************************************************************
**
** Function         bta_hh_start_sdp
**
** Description      Start SDP service search, and obtain necessary SDP records.
**
** Returns          void
**
*******************************************************************************/
void bta_hh_start_sdp(tBTA_HH_DEV_CB* p_cb, tBTA_HH_DATA* p_data) {
    tBTA_HH_STATUS status = BTA_HH_ERR_16;
    UINT8 hdl;

    p_cb->sec_mask = p_data->api_conn.sec_mask;
    p_cb->mode = p_data->api_conn.mode;

    if (p_cb->app_id != 0) {
        status = BTA_HH_OK;

        APPL_TRACE_DEBUG0( "bta_hh_start_sdp:: skip SDP for known devices");

        if (p_cb->hid_handle == BTA_HH_INVALID_HANDLE) {
            if ((status = HID_HostAddDev(p_cb->addr, p_cb->attr_mask, &hdl)) == HID_SUCCESS) {
                bta_hh_add_device_to_list(p_cb, hdl, p_cb->attr_mask, NULL, p_cb->sub_class, p_cb->app_id);

                bta_hh_cb.cb_index[hdl] = p_cb->index;
            }
        }

        bta_hh_sm_execute(p_cb, BTA_HH_SDP_CMPL_EVT, (tBTA_HH_DATA*)&status);

        return;
    }

    if (!bta_hh_cb.p_disc_db) {
        bta_hh_cb.p_disc_db = GKI_getbuf(p_bta_hh_cfg->sdp_db_size);

        bta_hh_cb.p_cur = p_cb;

        if ((status = HID_HostGetSDPRecord(p_data->api_conn.bd_addr, bta_hh_cb.p_disc_db, p_bta_hh_cfg->sdp_db_size, &bta_hh_sdp_cback)) !=
            SDP_SUCCESS) {
            // NOTE: Do not touch
            APPL_TRACE_DEBUG1( "bta_hh_start_sdp:  HID_HostGetSDPRecord failed: \
                Status 0x%2X",
                       status);

            status = BTA_HH_ERR_SDP;
            utl_freebuf((void**)&bta_hh_cb.p_disc_db);
        }
    }

    if (status != BTA_HH_OK)
        bta_hh_sm_execute(p_cb, BTA_HH_SDP_CMPL_EVT, (tBTA_HH_DATA*)&status);
}

/*******************************************************************************
**
** Function         bta_hh_sdp_cmpl
**
** Description      When SDP completed, initiate a connection or report error depend
**                  on SDP result.
**
** Returns          void
**
*******************************************************************************/
void bta_hh_sdp_cmpl(tBTA_HH_DEV_CB* p_cb, tBTA_HH_DATA* p_data) {
    tBTA_HH_CONN conn_dat;
    tBTA_HH_STATUS status;

    APPL_TRACE_DEBUG1( "bta_hh_sdp_cmpl:  status 0x%2X", p_data->status);

    memset(&conn_dat, 0, sizeof conn_dat);
    conn_dat.handle = p_cb->hid_handle;
    bdcpy(conn_dat.bda, p_cb->addr);

    status = p_data->status;

    if (status == BTA_HH_OK) {
        if (!p_cb->incoming_conn) {
            HID_HostSetSecurityLevel("", p_cb->sec_mask);

            if ((status = HID_HostOpenDev(p_cb->hid_handle)) != HID_SUCCESS) {
                // NOTE: Do not touch
                APPL_TRACE_DEBUG1( "bta_hh_sdp_cmpl:  HID_HostOpenDev failed: \
                    Status 0x%2X",
                           status);

                HID_HostRemoveDev(p_cb->hid_handle);
            }
        } else {
            bta_hh_sm_execute(p_cb, BTA_HH_OPEN_CMPL_EVT, NULL);
        }
    }

    if (status != BTA_HH_OK) {
        if (p_data->status == HID_ERR_INVALID)
            conn_dat.status = BTA_HH_ERR_TOD_UNSPT;
        else
            conn_dat.status = BTA_HH_ERR_SDP;

        (*bta_hh_cb.p_cback)(BTA_HH_OPEN_EVT, (tBTA_HH*)&conn_dat);

        bta_hh_sm_execute(p_cb, BTA_HH_API_CLOSE_EVT, NULL);

        if (p_cb->app_id == 0 && !p_cb->incoming_conn)
            bta_hh_clean_up_kdev(p_cb);

        bta_hh_trace_dev_db();
    }
}

/*******************************************************************************
**
** Function         bta_hh_api_disc_act
**
** Description      HID Host initiate a disconnection.
**
** Returns          void
**
*******************************************************************************/
void bta_hh_api_disc_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data)
{
    tBTA_HH_CBDATA    disc_dat;
    tHID_STATUS     status;

    /* found an active connection */
    disc_dat.handle = p_data ?(UINT8)p_data->hdr.layer_specific :p_cb->hid_handle;
    disc_dat.status = BTA_HH_ERR;

    status = HID_HostCloseDev(disc_dat.handle);

    if (status)
        (* bta_hh_cb.p_cback)(BTA_HH_CLOSE_EVT, (tBTA_HH *)&disc_dat);

    return;
}

/*******************************************************************************
**
** Function         bta_hh_open_cmpl_act
**
** Description      HID host connection completed
**
** Returns          void
**
*******************************************************************************/
void bta_hh_open_cmpl_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data)
{
    tBTA_HH_CONN        conn ;
    UINT8   dev_handle = p_data ? (UINT8)p_data->hid_cback.hdr.layer_specific : \
                        p_cb->hid_handle;

    memset((void *)&conn, 0, sizeof (tBTA_HH_CONN));
    conn.handle = dev_handle;
    bdcpy(conn.bda, p_cb->addr);

    /* increase connection number */
    bta_hh_cb.cnt_num ++;

    /* initialize device driver */
    bta_hh_co_open(p_cb->hid_handle, p_cb->sub_class,
                   p_cb->attr_mask,  p_cb->app_id);

    /* inform role manager */
    bta_sys_conn_open( BTA_ID_HH ,p_cb->app_id, p_cb->addr);

    /* set protocol mode when not default report mode */
    if (p_cb->mode != BTA_HH_PROTO_RPT_MODE)
    {
        if ((conn.status = HID_HostWriteDev(dev_handle,
                              HID_TRANS_SET_PROTOCOL, p_cb->mode,
                              0,
                              0, NULL)) != HID_SUCCESS)
        {
            /* HID connection is up, while SET_PROTO fail */
            conn.status = BTA_HH_ERR_PROTO;
            (* bta_hh_cb.p_cback)(BTA_HH_OPEN_EVT, (tBTA_HH *)&conn);
        }
        else
        {
            p_cb->w4_evt = BTA_HH_OPEN_EVT;
        }
    }
    else
    {
        p_cb->opened = TRUE;
        (* bta_hh_cb.p_cback)(BTA_HH_OPEN_EVT, (tBTA_HH *)&conn);
    }

    p_cb->incoming_conn = FALSE;

}

/*******************************************************************************
**
** Function         bta_hh_open_act
**
** Description      HID host receive HID_OPEN_EVT .
**
** Returns          void
**
*******************************************************************************/
void bta_hh_open_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data)
{
    tBTA_HH_API_CONN    conn_data;
    UINT8               handle = p_data ? (UINT8)p_data->hid_cback.hdr.layer_specific
                                        : p_cb->hid_handle;

    APPL_TRACE_EVENT1 ("bta_hh_open_act:  Device[%d] connected", handle);

    /* SDP has been done */
    if (p_cb->app_id != 0)
    {
        bta_hh_sm_execute(p_cb, BTA_HH_OPEN_CMPL_EVT, p_data);
    }
    else
    /*  app_id == 0 indicates an incoming conenction request arrives without SDP
        performed, do it first */
    {
        p_cb->incoming_conn = TRUE;

        memset(&conn_data, 0, sizeof(tBTA_HH_API_CONN));
        bdcpy(conn_data.bd_addr, p_cb->addr);
        bta_hh_start_sdp(p_cb, (tBTA_HH_DATA *)&conn_data);
    }

    return;
}

/*******************************************************************************
**
** Function         bta_hh_data_act
**
** Description      HID Host process a data report
**
** Returns          void
**
*******************************************************************************/
void bta_hh_data_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA * p_data)
{
    BT_HDR  *pdata = p_data->hid_cback.p_data;
    UINT8   *p_rpt = (UINT8 *)(pdata + 1) + pdata->offset;

    bta_hh_co_data((UINT8)p_data->hid_cback.hdr.layer_specific, p_rpt, pdata->len,
                    p_cb->mode, p_cb->sub_class, p_cb->app_id);

    utl_freebuf((void **)&pdata);
}

/*******************************************************************************
**
** Function         bta_hh_handsk_act
**
** Description      HID Host process a handshake acknoledgement.
**
** Returns          void
**
*******************************************************************************/
void bta_hh_handsk_act(tBTA_HH_DEV_CB* p_cb, tBTA_HH_DATA* p_data) {
    tBTA_HH_CBDATA cback_data;
    tBTA_HH_HSDATA hs_data;
    tBTA_HH_CONN conn;

    APPL_TRACE_DEBUG2( "HANDSHAKE received for: event = %s data= %d", bta_hh_get_w4_event(p_cb->w4_evt), p_data->hid_cback.data);

    switch (p_cb->w4_evt) {
    case BTA_HH_GET_PROTO_EVT:
    case BTA_HH_GET_RPT_EVT:
    case BTA_HH_GET_IDLE_EVT:
        memset(&hs_data, 0, sizeof hs_data);
        hs_data.handle = p_cb->hid_handle;
        hs_data.status = bta_hh_get_trans_status(p_data->hid_cback.data);

        (*bta_hh_cb.p_cback)(p_cb->w4_evt, (tBTA_HH*)&hs_data);

        p_cb->w4_evt = 0;
        break;

    case BTA_HH_SET_RPT_EVT:
    case BTA_HH_SET_PROTO_EVT:
    case BTA_HH_SET_IDLE_EVT:
        cback_data.handle = p_cb->hid_handle;
        cback_data.status = bta_hh_get_trans_status(p_data->hid_cback.data);

        (*bta_hh_cb.p_cback)(p_cb->w4_evt, (tBTA_HH*)&cback_data);

        p_cb->w4_evt = 0;
        break;

    case BTA_HH_OPEN_EVT:
        conn.status = p_data->hid_cback.data ? BTA_HH_ERR_PROTO : BTA_HH_OK;
        conn.handle = p_cb->hid_handle;
        bdcpy(conn.bda, p_cb->addr);

        (*bta_hh_cb.p_cback)(p_cb->w4_evt, (tBTA_HH*)&conn);

        bta_hh_trace_dev_db();

        p_cb->w4_evt = 0;

        if (conn.status == BTA_HH_OK)
            p_cb->opened = TRUE;

        break;

    default:
        APPL_TRACE_DEBUG0( "unknown transaction type");
        break;
    }

    bta_sys_idle(BTA_ID_HH, p_cb->app_id, p_cb->addr);
}

/*******************************************************************************
**
** Function         bta_hh_ctrl_dat_act
**
** Description      HID Host process a data report from control channel.
**
** Returns          void
**
*******************************************************************************/
void bta_hh_ctrl_dat_act(tBTA_HH_DEV_CB* p_cb, tBTA_HH_DATA* p_data) {
    BT_HDR* pdata = p_data->hid_cback.p_data;
    UINT8* data = (UINT8*)(pdata + 1) + pdata->offset;
    tBTA_HH_HSDATA hs_data;

    APPL_TRACE_DEBUG1( "Ctrl DATA received w4: event[%s]", bta_hh_get_w4_event(p_cb->w4_evt));

    hs_data.status = BTA_HH_OK;
    hs_data.handle = p_cb->hid_handle;

    switch (p_cb->w4_evt) {
    case BTA_HH_GET_IDLE_EVT:
        hs_data.rsp_data.idle_rate = *data;
        break;

    case BTA_HH_GET_RPT_EVT:
        memcpy(&hs_data.rsp_data.hdr, pdata, sizeof hs_data.rsp_data.hdr);

        break;

    case BTA_HH_GET_PROTO_EVT:
        hs_data.rsp_data.proto_mode = (UINT8)*data;  // ?
        break;

    default:
    case BTA_HH_SET_PROTO_EVT:
    case BTA_HH_SET_RPT_EVT:
    case BTA_HH_SET_IDLE_EVT:
        APPL_TRACE_DEBUG1( "invalid  transaction type for DATA payload: 4_evt[%s]", bta_hh_get_w4_event(p_cb->w4_evt));

        break;
    }

    bta_sys_busy(BTA_ID_HH, p_cb->app_id, p_cb->addr);
    bta_sys_idle(BTA_ID_HH, p_cb->app_id, p_cb->addr);

    (*bta_hh_cb.p_cback)(p_cb->w4_evt, (tBTA_HH*)&hs_data);

    p_cb->w4_evt = 0;
    utl_freebuf((void**)&pdata);
}

/*******************************************************************************
**
** Function         bta_hh_close_act
**
** Description      HID Host process a close event
**
** Returns          void
**
*******************************************************************************/
void bta_hh_close_act(tBTA_HH_DEV_CB* p_cb, tBTA_HH_DATA* p_data) {
    tBTA_HH_CONN conn_dat;
    tBTA_HH_CBDATA disc_dat = {BTA_HH_OK, 0};
    UINT32 reason = p_data->hid_cback.data;
    UINT16 event = p_cb->vp ? BTA_HH_VC_UNPLUG_EVT : BTA_HH_CLOSE_EVT;

    disc_dat.handle = p_cb->hid_handle;
    disc_dat.status = p_data->hid_cback.data;

    if (reason & (HID_L2CAP_CONN_FAIL | HID_L2CAP_REQ_FAIL | HID_L2CAP_CFG_FAIL) || reason == HID_ERR_AUTH_FAILED || reason == HID_ERR_L2CAP_FAILED ||
        !p_cb->opened) {
        conn_dat.handle = p_cb->hid_handle;
        conn_dat.status = reason == HID_ERR_AUTH_FAILED ? BTA_HH_ERR_AUTH_FAILED : BTA_HH_ERR;
        bdcpy(conn_dat.bda, p_cb->addr);
        HID_HostCloseDev(p_cb->hid_handle);

        (*bta_hh_cb.p_cback)(BTA_HH_OPEN_EVT, (tBTA_HH*)&conn_dat);

        bta_hh_trace_dev_db();
        return;
    }

    bta_hh_co_close(p_cb->hid_handle, p_cb->app_id);
    bta_sys_conn_close(BTA_ID_HH, p_cb->app_id, p_cb->addr);

    --bta_hh_cb.cnt_num;

    p_cb->opened = FALSE;

    if (disc_dat.status)
        disc_dat.status = BTA_HH_ERR;

    (*bta_hh_cb.p_cback)(event, (tBTA_HH*)&disc_dat);

    if (p_cb->vp) {
        HID_HostRemoveDev(p_cb->hid_handle);
        bta_hh_clean_up_kdev(p_cb);
    }

    bta_hh_trace_dev_db();

    p_cb->vp = FALSE;
    p_cb->w4_evt = 0;

    if (bta_hh_cb.cnt_num == 0 && bta_hh_cb.w4_disable)
        bta_hh_disc_cmpl();
}

/*******************************************************************************
**
** Function         bta_hh_get_dscp_act
**
** Description      Get device report descriptor
**
** Returns          void
**
*******************************************************************************/
void bta_hh_get_dscp_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data)
{
    (*bta_hh_cb.p_cback)(BTA_HH_GET_DSCP_EVT, (tBTA_HH *)&p_cb->dscp_info);
}

/*******************************************************************************
**
** Function         bta_hh_maint_dev_act
**
** Description      HID Host maintain device list.
**
** Returns          void
**
*******************************************************************************/
void bta_hh_maint_dev_act(tBTA_HH_DEV_CB* p_cb, tBTA_HH_DATA* p_data) {
    tBTA_HH_MAINT_DEV* p_dev_info = &p_data->api_maintdev;
    tBTA_HH_DEV_INFO dev_info;
    UINT8 dev_handle;

    dev_info.status = BTA_HH_ERR;
    dev_info.handle = BTA_HH_INVALID_HANDLE;

    switch (p_dev_info->sub_event) {
    case BTA_HH_ADD_DEV_EVT:
        bdcpy(dev_info.bda, p_dev_info->bda);

        if (p_cb->hid_handle == BTA_HH_INVALID_HANDLE) {
            if (HID_HostAddDev(p_dev_info->bda, p_dev_info->attr_mask, &dev_handle) == HID_SUCCESS) {
                dev_info.handle = dev_handle;
                dev_info.status = BTA_HH_OK;

                bta_hh_add_device_to_list(p_cb, dev_handle, p_dev_info->attr_mask, NULL, p_dev_info->sub_class, p_dev_info->app_id);

                bta_hh_cb.cb_index[dev_handle] = p_cb->index;
            }
        } else {
            dev_info.handle = p_cb->hid_handle;
            dev_info.status = BTA_HH_OK;
        }

        bta_hh_trace_dev_db();

        break;

    case BTA_HH_RMV_DEV_EVT:
        dev_info.handle = p_dev_info->hdr.layer_specific;

        bdcpy(dev_info.bda, p_cb->addr);
        if (p_cb->state != BTA_HH_CONN_ST) {
            if (HID_HostRemoveDev(dev_info.handle) == HID_SUCCESS) {
                dev_info.status = BTA_HH_OK;

                bta_hh_clean_up_kdev(p_cb);
            }
        }

        break;

    default:
        APPL_TRACE_DEBUG0( "invalid command");
        break;
    }

    (*bta_hh_cb.p_cback)(p_dev_info->sub_event, (tBTA_HH*)&dev_info);
}

/*******************************************************************************
**
** Function         bta_hh_get_acl_q_info
**
** Description      Get the ACL queue information.
**
** Returns          void
**
*******************************************************************************/
void bta_hh_get_acl_q_info(void)
{
    tBTA_HH_ACL_Q_INFO q_info;
    tL2C_CCB *p_ccb;
    UINT8 xx;
    UINT8 num = 0;

    memset(&q_info, 0, sizeof(q_info));

    for (xx = 0; xx < BTA_HH_MAX_KNOWN; xx++)
    {
        if (bta_hh_cb.kdev[xx].in_use && bta_hh_cb.kdev[xx].state == BTA_HH_CONN_ST)
        {
            q_info.acl[num].handle = bta_hh_cb.kdev[xx].hid_handle;

            p_ccb = l2cu_find_ccb_by_cid(NULL, hh_cb.devices[bta_hh_cb.kdev[xx].hid_handle].conn.intr_cid);
            if (p_ccb != NULL && p_ccb->p_lcb != NULL && p_ccb->p_lcb->in_use)
            {
                q_info.acl[num].outstanding_pkts = p_ccb->p_lcb->sent_not_acked;
                q_info.acl[num].mtu = p_ccb->p_lcb->link_xmit_quota;
            }
            num++;
        }
    }

    q_info.round_robin_quota = l2cb.round_robin_quota;
    q_info.controller_xmit_window = l2cb.controller_xmit_window;
    q_info.num = num;

    (* bta_hh_cb.p_cback)(BTA_HH_GET_ACL_Q_EVT, (tBTA_HH *)&q_info);
}

/*******************************************************************************
**
** Function         bta_hh_write_dev_act
**
** Description      Write device action. can be SET/GET/DATA transaction.
**
** Returns          void
**
*******************************************************************************/
void bta_hh_write_dev_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data)
{
    tBTA_HH_CBDATA     cbdata = {BTA_HH_OK, 0};
    tHID_STATUS        status;
    UINT16  event = (p_data->api_sndcmd.t_type - BTA_HH_FST_BTE_TRANS_EVT) +
                        BTA_HH_FST_TRANS_CB_EVT;

    cbdata.handle = p_cb->hid_handle;

    if ((status = HID_HostWriteDev (p_cb->hid_handle,
                       p_data->api_sndcmd.t_type,
                       p_data->api_sndcmd.param,
                       p_data->api_sndcmd.data,
                       p_data->api_sndcmd.rpt_id,
                       p_data->api_sndcmd.p_data)) != HID_SUCCESS)
    {
        APPL_TRACE_ERROR1("HID_HostWriteDev Error %d", status);
        cbdata.status = BTA_HH_ERR;

        if (p_data->api_sndcmd.t_type != HID_TRANS_CONTROL &&
            p_data->api_sndcmd.t_type != HID_TRANS_DATA)
            (* bta_hh_cb.p_cback)(event, (tBTA_HH *)&cbdata);
        else if (p_data->api_sndcmd.param == BTA_HH_CTRL_VIRTUAL_CABLE_UNPLUG)
            (* bta_hh_cb.p_cback)(BTA_HH_VC_UNPLUG_EVT, (tBTA_HH *)&cbdata);
    }
    else
    {

        switch(p_data->api_sndcmd.t_type)
        {
        case HID_TRANS_SET_PROTOCOL:
            /* fall through */
        case HID_TRANS_GET_REPORT:
            /* fall through */
        case HID_TRANS_SET_REPORT:
            /* fall through */
        case HID_TRANS_GET_PROTOCOL:
            /* fall through */
        case HID_TRANS_GET_IDLE:
            /* fall through */
        case HID_TRANS_SET_IDLE:/* set w4_handsk event name for callback function use */
            p_cb->w4_evt = event;
            break;
        case HID_TRANS_DATA:  /* output report */
            /* fall through */
        case HID_TRANS_CONTROL:
            /* no handshake event will be generated */
            /* if VC_UNPLUG is issued, set flag */
            if (p_data->api_sndcmd.param == BTA_HH_CTRL_VIRTUAL_CABLE_UNPLUG)
                p_cb->vp = TRUE;

            break;
        /* currently not expected */
        case HID_TRANS_DATAC:
        default:
            APPL_TRACE_DEBUG1("bta_hh_write_dev_act:: cmd type = %d",
                            p_data->api_sndcmd.t_type);
            break;
        }

        /* if not control type transaction, notify PM for energy control */
        if (p_data->api_sndcmd.t_type != HID_TRANS_CONTROL)
        {
            /* inform PM for mode change */
            bta_sys_busy(BTA_ID_HH, p_cb->app_id, p_cb->addr);
            bta_sys_idle(BTA_ID_HH, p_cb->app_id, p_cb->addr);
        }
        else if (p_data->api_sndcmd.param == BTA_HH_CTRL_SUSPEND)
        {
            bta_sys_sco_close(BTA_ID_HH, p_cb->app_id, p_cb->addr);
        }
        else if (p_data->api_sndcmd.param == BTA_HH_CTRL_EXIT_SUSPEND)
        {
            bta_sys_busy(BTA_ID_HH, p_cb->app_id, p_cb->addr);
        }
    }


    return;
}

/*******************************************************************************
**
** Function         bta_hh_cback
**
** Description      BTA HH callback function.
**
** Returns          void
**
*******************************************************************************/
static void bta_hh_cback(UINT8 dev_handle, UINT8 event, UINT32 data, BT_HDR* pdata) {
    tBTA_HH_CBACK_DATA* p_buf = NULL;
    UINT16 sm_event = BTA_HH_INVALID_EVT;
    UINT8 xx = 0;

    APPL_TRACE_DEBUG1( "bta_hh_cback::HID_event [%s]", bta_hh_hid_event_name(event));

    switch (event) {
    case HID_HDEV_EVT_OPEN:
        sm_event = BTA_HH_INT_OPEN_EVT;
        break;

    case HID_HDEV_EVT_CLOSE:
        sm_event = BTA_HH_INT_CLOSE_EVT;
        break;

    case HID_HDEV_EVT_INTR_DATA:
        sm_event = BTA_HH_INT_DATA_EVT;
        break;

    case HID_HDEV_EVT_HANDSHAKE:
        sm_event = BTA_HH_INT_HANDSK_EVT;
        break;

    case HID_HDEV_EVT_CTRL_DATA:
        sm_event = BTA_HH_INT_CTRL_DATA;
        break;

    case HID_HDEV_EVT_RETRYING:
        break;

    case HID_HDEV_EVT_INTR_DATC:
    case HID_HDEV_EVT_CTRL_DATC:
        utl_freebuf((void**)&pdata);
        break;

    case HID_HDEV_EVT_VC_UNPLUG:
        for (xx = 0; xx < BTA_HH_MAX_KNOWN; ++xx) {
            if (bta_hh_cb.kdev[xx].hid_handle == dev_handle) {
                bta_hh_cb.kdev[xx].vp = TRUE;
                break;
            }
        }

        break;
    }

    if (sm_event != BTA_HH_INVALID_EVT && (p_buf = GKI_getbuf(sizeof *p_buf + sizeof *p_buf->p_data)) != NULL) {
        p_buf->hdr.event = sm_event;
        p_buf->hdr.layer_specific = dev_handle;
        p_buf->data = data;
        p_buf->p_data = pdata;

        bta_sys_sendmsg(p_buf);
    }
}

/*****************************************************************************
**  API Functions
*****************************************************************************/

/*****************************************************************************
**  Constants
*****************************************************************************/
static const tBTA_SYS_REG bta_hh_reg =
{
    bta_hh_hdl_event,
    BTA_HhDisable
};

/*******************************************************************************
**
** Function         BTA_HhEnable
**
** Description      Enable the HID host.
**
** Returns          void
**
*******************************************************************************/
void BTA_HhEnable(tBTA_SEC sec_mask, tBTA_HH_CBACK *p_cback)
{
    tBTA_HH_API_ENABLE *p_buf;

    /* register with BTA system manager */
    GKI_sched_lock();
    bta_sys_register(BTA_ID_HH, &bta_hh_reg);
    GKI_sched_unlock();

    p_buf = (tBTA_HH_API_ENABLE *)GKI_getbuf((UINT16)sizeof(tBTA_HH_API_ENABLE));

    if (p_buf != NULL)
    {
        memset(p_buf, 0, sizeof(tBTA_HH_API_ENABLE));

        p_buf->hdr.event = BTA_HH_API_ENABLE_EVT;
        p_buf->p_cback = p_cback;
        p_buf->sec_mask = sec_mask;

        bta_sys_sendmsg(p_buf);
    }
}

/*******************************************************************************
**
** Function         BTA_HhDisable
**
** Description      Disable the HID host.
**
** Returns          void
**
*******************************************************************************/
void BTA_HhDisable(void)
{
    BT_HDR  *p_buf;

    if ((p_buf = (BT_HDR *)GKI_getbuf(sizeof(BT_HDR))) != NULL)
    {
        p_buf->event = BTA_HH_API_DISABLE_EVT;
        bta_sys_sendmsg(p_buf);
    }
}

/*******************************************************************************
**
** Function         BTA_HhClose
**
** Description      Disconnect a connection.
**
** Returns          void
**
*******************************************************************************/
void BTA_HhClose(UINT8 dev_handle)
{
    BT_HDR    *p_buf;

    if ((p_buf = (BT_HDR *)GKI_getbuf((UINT16)sizeof(BT_HDR))) != NULL)
    {
        memset(p_buf, 0, sizeof(BT_HDR));
        p_buf->event            = BTA_HH_API_CLOSE_EVT;
        p_buf->layer_specific   = (UINT16) dev_handle;

        bta_sys_sendmsg(p_buf);
    }
}

/*******************************************************************************
**
** Function         BTA_HhOpen
**
** Description      Connect to a device of specified BD address in specified
**                  protocol mode and security level.
**
** Returns          void
**
*******************************************************************************/
void BTA_HhOpen(BD_ADDR dev_bda, tBTA_HH_PROTO_MODE mode, tBTA_SEC sec_mask)
{
    tBTA_HH_API_CONN *p_buf;

    p_buf = (tBTA_HH_API_CONN *)GKI_getbuf((UINT16)sizeof(tBTA_HH_API_CONN));

    if (p_buf!= NULL)
    {
        memset((void *)p_buf, 0, sizeof(tBTA_HH_API_CONN));

        p_buf->hdr.event            = BTA_HH_API_OPEN_EVT;
        p_buf->hdr.layer_specific   = BTA_HH_INVALID_HANDLE;
        p_buf->sec_mask             = sec_mask;
        p_buf->mode                 = mode;
        bdcpy(p_buf->bd_addr, dev_bda);

        bta_sys_sendmsg((void *)p_buf);
    }
    else
    {
        APPL_TRACE_ERROR0("No resource to send HID host Connect request.");
    }
}

/*******************************************************************************
**
** Function         bta_hh_snd_write_dev
**
** Description      Send a command/data to HID device.
**
** Returns          void
**
*******************************************************************************/
static void bta_hh_snd_write_dev(UINT8 dev_handle, UINT8 t_type, UINT8 param,
                                 UINT16 data, UINT8 rpt_id, BT_HDR  *p_data)
{
    tBTA_HH_CMD_DATA *p_buf;
    UINT16          len = (UINT16) (sizeof(tBTA_HH_CMD_DATA) );

    if ((p_buf = (tBTA_HH_CMD_DATA *)GKI_getbuf(len))!= NULL)
    {
        memset(p_buf, 0, sizeof(tBTA_HH_CMD_DATA));

        p_buf->hdr.event = BTA_HH_API_WRITE_DEV_EVT;
        p_buf->hdr.layer_specific   = (UINT16) dev_handle;
        p_buf->t_type   = t_type;
        p_buf->data     = data;
        p_buf->param    = param;
        p_buf->p_data   = p_data;
        p_buf->rpt_id   = rpt_id;

        bta_sys_sendmsg(p_buf);
    }
}

/*******************************************************************************
**
** Function         BTA_HhSendData
**
** Description      This function send DATA transaction to HID device.
**
** Returns          void
**
*******************************************************************************/
void BTA_HhSendData(UINT8 dev_handle, BT_HDR  *p_data)
{
    bta_hh_snd_write_dev(dev_handle, HID_TRANS_DATA, BTA_HH_RPTT_OUTPUT, 0, 0, p_data);
}

/*******************************************************************************
**
** Function         BTA_HhAddDev
**
** Description      Add a virtually cabled device into HID-Host device list
**                  to manage and assign a device handle for future API call.
**
** Returns          void
**
*******************************************************************************/
void BTA_HhAddDev(BD_ADDR bda, tBTA_HH_ATTR_MASK attr_mask, UINT8 sub_class,
                  UINT8 app_id, tBTA_HH_DEV_DESCR dscp_info)
{
    tBTA_HH_MAINT_DEV    *p_buf;

    p_buf = (tBTA_HH_MAINT_DEV *)GKI_getbuf((UINT16)sizeof(tBTA_HH_MAINT_DEV));

    if (p_buf != NULL)
    {
        memset(p_buf, 0, sizeof(tBTA_HH_MAINT_DEV));

        p_buf->hdr.event            = BTA_HH_API_MAINT_DEV_EVT;
        p_buf->sub_event            = BTA_HH_ADD_DEV_EVT;
        p_buf->hdr.layer_specific   = BTA_HH_INVALID_HANDLE;

        p_buf->attr_mask            = (UINT16) attr_mask;
        p_buf->sub_class            = sub_class;
        p_buf->app_id               = app_id;
        memcpy(&p_buf->dscp_info, &dscp_info, sizeof(tHID_DEV_DSCP_INFO));
        bdcpy(p_buf->bda, bda);

        bta_sys_sendmsg(p_buf);
    }
}

/*******************************************************************************
**
** Function         BTA_HhRemoveDev
**
** Description      Remove a device from the HID host devices list.
**
** Returns          void
**
*******************************************************************************/
void BTA_HhRemoveDev(UINT8 dev_handle )
{
    tBTA_HH_MAINT_DEV    *p_buf;

    p_buf = (tBTA_HH_MAINT_DEV *)GKI_getbuf((UINT16)sizeof(tBTA_HH_MAINT_DEV));

    if (p_buf != NULL)
    {
        memset(p_buf, 0, sizeof(tBTA_HH_MAINT_DEV));

        p_buf->hdr.event            = BTA_HH_API_MAINT_DEV_EVT;
        p_buf->sub_event            = BTA_HH_RMV_DEV_EVT;
        p_buf->hdr.layer_specific   = (UINT16) dev_handle;

        bta_sys_sendmsg(p_buf);
    }
}

/*******************************************************************************
**
** Function         BTA_HhGetAclQueueInfo
**
** Description      Get the ACL queue information.
**
** Returns          void
**
*******************************************************************************/
void BTA_HhGetAclQueueInfo(void)
{
    BT_HDR    *p_buf;

    if ((p_buf = (BT_HDR *)GKI_getbuf((UINT16)sizeof(BT_HDR))) != NULL)
    {
        memset(p_buf, 0, sizeof(BT_HDR));
        p_buf->event            = BTA_HH_API_GET_ACL_Q_EVT;
        bta_sys_sendmsg(p_buf);
    }
}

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

/* action functions */
const tBTA_HH_ACTION bta_hh_action[] =
{
    bta_hh_api_disc_act,
    bta_hh_open_act,
    bta_hh_close_act,
    bta_hh_data_act,
    bta_hh_ctrl_dat_act,
    bta_hh_handsk_act,
    bta_hh_start_sdp,
    bta_hh_sdp_cmpl,
    bta_hh_write_dev_act,
    bta_hh_get_dscp_act,
    bta_hh_maint_dev_act,
    bta_hh_open_cmpl_act
};

/* state table information */
#define BTA_HH_ACTION                   0       /* position of action */
#define BTA_HH_NEXT_STATE               1       /* position of next state */
#define BTA_HH_NUM_COLS                 2       /* number of columns */

/* state table for idle state */
const UINT8 bta_hh_st_idle[][BTA_HH_NUM_COLS] =
{
/* Event                          Action                    Next state */
/* BTA_HH_API_OPEN_EVT      */    {BTA_HH_START_SDP,     BTA_HH_W4_CONN_ST },
/* BTA_HH_API_CLOSE_EVT     */    {BTA_HH_IGNORE,        BTA_HH_IDLE_ST    },
/* BTA_HH_INT_OPEN_EVT      */    {BTA_HH_OPEN_ACT,      BTA_HH_W4_CONN_ST },
/* BTA_HH_INT_CLOSE_EVT     */    {BTA_HH_CLOSE_ACT,     BTA_HH_IDLE_ST    },
/* BTA_HH_INT_DATA_EVT      */    {BTA_HH_IGNORE,        BTA_HH_IDLE_ST    },
/* BTA_HH_INT_CTRL_DATA     */    {BTA_HH_IGNORE,        BTA_HH_IDLE_ST    },
/* BTA_HH_INT_HANDSK_EVT    */    {BTA_HH_IGNORE,        BTA_HH_IDLE_ST    },
/* BTA_HH_SDP_CMPL_EVT      */    {BTA_HH_IGNORE,        BTA_HH_IDLE_ST    },
/* BTA_HH_API_WRITE_DEV_EVT */    {BTA_HH_IGNORE,        BTA_HH_IDLE_ST    },
/* BTA_HH_API_GET_DSCP_EVT  */    {BTA_HH_IGNORE,        BTA_HH_IDLE_ST    },
/* BTA_HH_API_MAINT_DEV_EVT */    {BTA_HH_MAINT_DEV_ACT, BTA_HH_IDLE_ST    },
/* BTA_HH_OPEN_CMPL_EVT        */ {BTA_HH_IGNORE,        BTA_HH_IDLE_ST    },
/* BTA_HH_API_GET_ACL_Q_EVT  */ {BTA_HH_IGNORE,        BTA_HH_IDLE_ST    },
/* BTA_HH_DISC_CMPL_EVT      */ {BTA_HH_IGNORE,        BTA_HH_IDLE_ST    },
/* BTA_HH_INVALID_EVT        */ {BTA_HH_IGNORE,        BTA_HH_IDLE_ST    }

};

const UINT8 bta_hh_st_w4_conn[][BTA_HH_NUM_COLS] =
{
/* Event                          Action                 Next state */
/* BTA_HH_API_OPEN_EVT      */    {BTA_HH_IGNORE,        BTA_HH_W4_CONN_ST },
/* BTA_HH_API_CLOSE_EVT     */    {BTA_HH_IGNORE,        BTA_HH_IDLE_ST    },
/* BTA_HH_INT_OPEN_EVT      */    {BTA_HH_OPEN_ACT,      BTA_HH_W4_CONN_ST },
/* BTA_HH_INT_CLOSE_EVT     */    {BTA_HH_CLOSE_ACT,     BTA_HH_IDLE_ST    },
/* BTA_HH_INT_DATA_EVT      */    {BTA_HH_IGNORE,        BTA_HH_W4_CONN_ST },
/* BTA_HH_INT_CTRL_DATA     */    {BTA_HH_IGNORE,        BTA_HH_W4_CONN_ST },
/* BTA_HH_INT_HANDSK_EVT    */    {BTA_HH_IGNORE,        BTA_HH_W4_CONN_ST },
/* BTA_HH_SDP_CMPL_EVT      */    {BTA_HH_SDP_CMPL,      BTA_HH_W4_CONN_ST },
/* BTA_HH_API_WRITE_DEV_EVT */    {BTA_HH_IGNORE  ,      BTA_HH_W4_CONN_ST },
/* BTA_HH_API_GET_DSCP_EVT  */    {BTA_HH_IGNORE,        BTA_HH_W4_CONN_ST },
/* BTA_HH_API_MAINT_DEV_EVT */    {BTA_HH_MAINT_DEV_ACT, BTA_HH_IDLE_ST    },
/* BTA_HH_OPEN_CMPL_EVT        */ {BTA_HH_OPEN_CMPL_ACT, BTA_HH_CONN_ST    },
/* BTA_HH_API_GET_ACL_Q_EVT  */ {BTA_HH_IGNORE,        BTA_HH_W4_CONN_ST },
/* BTA_HH_DISC_CMPL_EVT      */ {BTA_HH_IGNORE,        BTA_HH_W4_CONN_ST },
/* BTA_HH_INVALID_EVT        */ {BTA_HH_IGNORE,        BTA_HH_W4_CONN_ST }
};


const UINT8 bta_hh_st_connected[][BTA_HH_NUM_COLS] =
{
/* Event                          Action                 Next state */
/* BTA_HH_API_OPEN_EVT      */    {BTA_HH_IGNORE,        BTA_HH_CONN_ST    },
/* BTA_HH_API_CLOSE_EVT     */    {BTA_HH_API_DISC_ACT,  BTA_HH_CONN_ST    },
/* BTA_HH_INT_OPEN_EVT      */    {BTA_HH_OPEN_ACT,      BTA_HH_CONN_ST    },
/* BTA_HH_INT_CLOSE_EVT     */    {BTA_HH_CLOSE_ACT,     BTA_HH_IDLE_ST    },
/* BTA_HH_INT_DATA_EVT      */    {BTA_HH_DATA_ACT,      BTA_HH_CONN_ST    },
/* BTA_HH_INT_CTRL_DATA     */    {BTA_HH_CTRL_DAT_ACT,  BTA_HH_CONN_ST    },
/* BTA_HH_INT_HANDSK_EVT    */    {BTA_HH_HANDSK_ACT,    BTA_HH_CONN_ST    },
/* BTA_HH_SDP_CMPL_EVT      */    {BTA_HH_IGNORE,        BTA_HH_CONN_ST    },
/* BTA_HH_API_WRITE_DEV_EVT */    {BTA_HH_WRITE_DEV_ACT, BTA_HH_CONN_ST    },
/* BTA_HH_API_GET_DSCP_EVT  */    {BTA_HH_GET_DSCP_ACT,  BTA_HH_CONN_ST    },
/* BTA_HH_API_MAINT_DEV_EVT */    {BTA_HH_MAINT_DEV_ACT, BTA_HH_CONN_ST    },
/* BTA_HH_OPEN_CMPL_EVT        */ {BTA_HH_IGNORE,        BTA_HH_CONN_ST    },
/* BTA_HH_API_GET_ACL_Q_EVT  */ {BTA_HH_IGNORE,        BTA_HH_CONN_ST    },
/* BTA_HH_DISC_CMPL_EVT      */ {BTA_HH_IGNORE,        BTA_HH_CONN_ST    },
/* BTA_HH_INVALID_EVT        */ {BTA_HH_IGNORE,        BTA_HH_CONN_ST    }
};

/* type for state table */
typedef const UINT8 (*tBTA_HH_ST_TBL)[BTA_HH_NUM_COLS];

/* state table */
const tBTA_HH_ST_TBL bta_hh_st_tbl[] =
{
    bta_hh_st_idle,
    bta_hh_st_w4_conn,
    bta_hh_st_connected
};

/*******************************************************************************
**
** Function         bta_hh_hdl_event
**
** Description      HID host main event handling function.
**
** Returns          void
**
*******************************************************************************/
BOOLEAN bta_hh_hdl_event(BT_HDR* p_msg) {
    UINT8 index = BTA_HH_MAX_KNOWN;
    tBTA_HH_DEV_CB* p_cb = NULL;

    switch (p_msg->event) {
    case BTA_HH_API_ENABLE_EVT:
        bta_hh_api_enable((tBTA_HH_DATA*)p_msg);
        break;

    case BTA_HH_API_DISABLE_EVT:
        bta_hh_api_disable();
        break;

    case BTA_HH_DISC_CMPL_EVT:
        bta_hh_disc_cmpl();
        break;

    case BTA_HH_API_GET_ACL_Q_EVT:
        bta_hh_get_acl_q_info();
        break;

    default:
        if (p_msg->event == BTA_HH_API_OPEN_EVT) {
            index = bta_hh_find_cb(((tBTA_HH_API_CONN*)p_msg)->bd_addr);
        } else if (p_msg->event == BTA_HH_API_MAINT_DEV_EVT) {
            if (((tBTA_HH_MAINT_DEV*)p_msg)->sub_event == BTA_HH_ADD_DEV_EVT)
                index = bta_hh_find_cb(((tBTA_HH_MAINT_DEV*)p_msg)->bda);
            else
                index = bta_hh_cb.cb_index[p_msg->layer_specific];
        } else if (p_msg->layer_specific < BTA_HH_MAX_KNOWN) {
            index = bta_hh_cb.cb_index[p_msg->layer_specific];
        }

        if (index != BTA_HH_MAX_KNOWN)
            p_cb = &bta_hh_cb.kdev[index];

        APPL_TRACE_DEBUG2( "bta_hh_hdl_event:: handle = %d dev_cb[%d] ", p_msg->layer_specific, index);

        bta_hh_sm_execute(p_cb, p_msg->event, (tBTA_HH_DATA*)p_msg);
    }

    return TRUE;
}

/*******************************************************************************
**
** Function         bta_hh_sm_execute
**
** Description      State machine event handling function for HID Host
**
** Returns          void
**
*******************************************************************************/
void bta_hh_sm_execute(tBTA_HH_DEV_CB* p_cb, UINT16 event, tBTA_HH_DATA* p_data) {
    tBTA_HH_ST_TBL state_table;
    UINT8 action;
    tBTA_HH cback_data;
    tBTA_HH_EVT cback_event = 0;
    tBTA_HH_STATE in_state;

    memset(&cback_data, 0, sizeof cback_data);

    if (!p_cb) {
        if (bta_hh_cb.p_cback) {
            switch (event) {
            case BTA_HH_API_OPEN_EVT:
                cback_event = BTA_HH_OPEN_EVT;

                bdcpy(cback_data.conn.bda, p_data->api_conn.bd_addr);
                cback_data.conn.status = BTA_HH_ERR_DB_FULL;
                cback_data.conn.handle = BTA_HH_INVALID_HANDLE;
                break;

            case BTA_HH_API_MAINT_DEV_EVT:
                cback_event = p_data->api_maintdev.sub_event;

                if (p_data->api_maintdev.sub_event == BTA_HH_ADD_DEV_EVT) {
                    bdcpy(cback_data.dev_info.bda, p_data->api_maintdev.bda);
                    cback_data.dev_info.status = BTA_HH_ERR_DB_FULL;
                    cback_data.dev_info.handle = BTA_HH_INVALID_HANDLE;
                } else {
                    cback_data.dev_info.status = BTA_HH_ERR_HDL;
                    cback_data.dev_info.handle = p_data->api_maintdev.hdr.layer_specific;
                }

                break;

            case BTA_HH_API_WRITE_DEV_EVT:
                cback_event = (p_data->api_sndcmd.t_type - BTA_HH_FST_BTE_TRANS_EVT) + BTA_HH_FST_TRANS_CB_EVT;

                if (p_data->api_sndcmd.t_type == HID_TRANS_SET_PROTOCOL || p_data->api_sndcmd.t_type == HID_TRANS_SET_REPORT ||
                    p_data->api_sndcmd.t_type == HID_TRANS_SET_IDLE) {
                    cback_data.dev_status.status = BTA_HH_ERR_HDL;
                    cback_data.dev_status.handle = p_data->api_sndcmd.hdr.layer_specific;
                } else if (p_data->api_sndcmd.t_type != HID_TRANS_DATA && p_data->api_sndcmd.t_type != HID_TRANS_CONTROL) {
                    cback_data.hs_data.handle = p_data->api_sndcmd.hdr.layer_specific;
                    cback_data.hs_data.status = BTA_HH_ERR_HDL;
                }

                break;

            case BTA_HH_API_CLOSE_EVT:
                cback_event = BTA_HH_CLOSE_EVT;

                cback_data.dev_status.status = BTA_HH_ERR_HDL;
                cback_data.dev_status.handle = p_data->api_sndcmd.hdr.layer_specific;
                break;

            default:
                APPL_TRACE_ERROR1( "wrong device handle: [%d]", p_data->hdr.layer_specific);
                break;
            }
            if (cback_event)
                (*bta_hh_cb.p_cback)(cback_event, &cback_data);
        }
    } else {
        in_state = p_cb->state;
        APPL_TRACE_EVENT3( "bta_hh_sm_execute: State 0x%02x [%s], Event [%s]", in_state, bta_hh_state_code(in_state), bta_hh_evt_code(event));

        state_table = bta_hh_st_tbl[p_cb->state - 1];

        event &= 0xff;

        p_cb->state = state_table[event][BTA_HH_NEXT_STATE];

        if ((action = state_table[event][BTA_HH_ACTION]) != BTA_HH_IGNORE)
            (*bta_hh_action[action])(p_cb, p_data);

        if (in_state != p_cb->state) {
            APPL_TRACE_DEBUG3( "HH State Change: [%s] -> [%s] after Event [%s]", bta_hh_state_code(in_state), bta_hh_state_code(p_cb->state),
                       bta_hh_evt_code(event));
        }
    }
}

/*******************************************************************************
**
** Function         bta_hh_evt_code
**
** Description      get string representation of HID host event code.
**
** Returns          void
**
*******************************************************************************/
static char const* bta_hh_evt_code(tBTA_HH_INT_EVT evt_code) {
    switch (evt_code) {
    case BTA_HH_API_DISABLE_EVT:
        return "BTA_HH_API_DISABLE_EVT";

    case BTA_HH_API_ENABLE_EVT:
        return "BTA_HH_API_ENABLE_EVT";

    case BTA_HH_API_OPEN_EVT:
        return "BTA_HH_API_OPEN_EVT";

    case BTA_HH_API_CLOSE_EVT:
        return "BTA_HH_API_CLOSE_EVT";

    case BTA_HH_INT_OPEN_EVT:
        return "BTA_HH_INT_OPEN_EVT";

    case BTA_HH_INT_CLOSE_EVT:
        return "BTA_HH_INT_CLOSE_EVT";

    case BTA_HH_INT_HANDSK_EVT:
        return "BTA_HH_INT_HANDSK_EVT";

    case BTA_HH_INT_DATA_EVT:
        return "BTA_HH_INT_DATA_EVT";

    case BTA_HH_INT_CTRL_DATA:
        return "BTA_HH_INT_CTRL_DATA";

    case BTA_HH_API_WRITE_DEV_EVT:
        return "BTA_HH_API_WRITE_DEV_EVT";

    case BTA_HH_SDP_CMPL_EVT:
        return "BTA_HH_SDP_CMPL_EVT";

    case BTA_HH_DISC_CMPL_EVT:
        return "BTA_HH_DISC_CMPL_EVT";

    case BTA_HH_API_MAINT_DEV_EVT:
        return "BTA_HH_API_MAINT_DEV_EVT";

    case BTA_HH_API_GET_DSCP_EVT:
        return "BTA_HH_API_GET_DSCP_EVT";

    case BTA_HH_OPEN_CMPL_EVT:
        return "BTA_HH_OPEN_CMPL_EVT";

    case BTA_HH_API_GET_ACL_Q_EVT:
        return "BTA_HH_API_GET_ACL_Q_EVT";

    default:
        return "unknown HID Host event code";
    }
}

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
void bta_hh_clean_up_kdev(tBTA_HH_DEV_CB *p_cb) __attribute__((never_inline));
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
** Function         bta_hh_trace_dev_db
**
** Description      Check to see if this type of device is supported
**
** Returns
**
*******************************************************************************/
void bta_hh_trace_dev_db(void) __attribute__((never_inline));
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

/*****************************************************************************
**  Debug Functions
*****************************************************************************/

static char* bta_hh_get_w4_event(UINT16 event)
{
    switch (event)
    {
    case BTA_HH_GET_RPT_EVT:
        return "BTA_HH_GET_RPT_EVT";
    case BTA_HH_SET_RPT_EVT:
        return "BTA_HH_SET_RPT_EVT";
    case BTA_HH_GET_PROTO_EVT:
        return "BTA_HH_GET_PROTO_EVT";
    case BTA_HH_SET_PROTO_EVT:
        return "BTA_HH_SET_PROTO_EVT";
    case BTA_HH_GET_IDLE_EVT:
        return "BTA_HH_GET_IDLE_EVT";
    case BTA_HH_SET_IDLE_EVT:
        return "BTA_HH_SET_IDLE_EVT";
    case BTA_HH_OPEN_EVT:
        return "BTA_HH_OPEN_EVT";
    default:
        return "Unknown event";
    }

}

static char * bta_hh_hid_event_name(UINT16 event)
{
    switch (event)
    {
    case HID_HDEV_EVT_OPEN:
        return "HID_HDEV_EVT_OPEN";
    case HID_HDEV_EVT_CLOSE:
        return "HID_HDEV_EVT_CLOSE";
    case HID_HDEV_EVT_RETRYING:
        return "HID_HDEV_EVT_RETRYING";
    case HID_HDEV_EVT_INTR_DATA:
        return "HID_HDEV_EVT_INTR_DATA";
    case HID_HDEV_EVT_INTR_DATC:
        return "HID_HDEV_EVT_INTR_DATC";
    case HID_HDEV_EVT_CTRL_DATA:
        return "HID_HDEV_EVT_CTRL_DATA";
    case HID_HDEV_EVT_CTRL_DATC:
        return "HID_HDEV_EVT_CTRL_DATC";
    case HID_HDEV_EVT_HANDSHAKE:
        return "HID_HDEV_EVT_HANDSHAKE";
    case HID_HDEV_EVT_VC_UNPLUG:
        return "HID_HDEV_EVT_VC_UNPLUG";
    default:
        return "Unknown HID event";
    }
}

static char *bta_hh_state_code(tBTA_HH_STATE state_code)
{
    switch (state_code)
    {
    case BTA_HH_NULL_ST:
        return"BTA_HH_NULL_ST";
    case BTA_HH_IDLE_ST:
        return "BTA_HH_IDLE_ST";
    case BTA_HH_W4_CONN_ST:
        return "BTA_HH_W4_CONN_ST";
    case BTA_HH_CONN_ST:
        return "BTA_HH_CONN_ST";
    default:
        return "unknown HID Host state";
    }
}

#endif /* BTA_HH_INCLUDED */
