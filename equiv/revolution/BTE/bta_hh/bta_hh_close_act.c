/* Behaviour-equivalent tier: the HID host's close event.  Either the connection
 * never came up, in which case the open event carries the failure reason, or it
 * closes down and, when it was the last one while the service waits to be
 * disabled, the control block is torn down. */
#define HID_HOST_MAX_DEVICES 16
#define BTA_HH_DEBUG TRUE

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

/* Retail reaches the HID host control block through the bss object it was linked as. */
extern tBTA_HH_CB lbl_8046CF88;

#define bta_hh_cb lbl_8046CF88

/* All connections are closed: deregister with the lower layer, release the
 * report descriptors and hand the callback the disable event. */
void bta_hh_disc_cmpl(void)
{
    UINT8 xx;
    tBTA_HH_STATUS status = BTA_HH_OK;

    if (HID_HostDeregister() != HID_SUCCESS)
        status = BTA_HH_ERR;

    for (xx = 0; xx < BTA_HH_MAX_KNOWN; xx++)
        utl_freebuf((void **)&bta_hh_cb.kdev[xx].dscp_info.dsc_list);
    utl_freebuf((void **)&bta_hh_cb.p_disc_db);

    (*bta_hh_cb.p_cback)(BTA_HH_DISABLE_EVT, (tBTA_HH *)&status);

    memset(&bta_hh_cb, 0, sizeof(tBTA_HH_CB));
}

void bta_hh_close_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data)
{
    tBTA_HH_CONN conn_dat;
    tBTA_HH_CBDATA disc_dat = {BTA_HH_OK, 0};
    UINT32 reason = p_data->hid_cback.data;
    UINT16 event = p_cb->vp ? BTA_HH_VC_UNPLUG_EVT : BTA_HH_CLOSE_EVT;

    disc_dat.handle = p_cb->hid_handle;
    disc_dat.status = p_data->hid_cback.data;

    if ((reason & (HID_L2CAP_CONN_FAIL | HID_L2CAP_REQ_FAIL | HID_L2CAP_CFG_FAIL)) ||
        reason == HID_ERR_AUTH_FAILED || reason == HID_ERR_L2CAP_FAILED || !p_cb->opened)
    {
        conn_dat.handle = p_cb->hid_handle;
        conn_dat.status = reason == HID_ERR_AUTH_FAILED ? BTA_HH_ERR_AUTH_FAILED : BTA_HH_ERR;
        bdcpy(conn_dat.bda, p_cb->addr);
        HID_HostCloseDev(p_cb->hid_handle);

        (*bta_hh_cb.p_cback)(BTA_HH_OPEN_EVT, (tBTA_HH *)&conn_dat);

        bta_hh_trace_dev_db();
        return;
    }

    bta_hh_co_close(p_cb->hid_handle, p_cb->app_id);
    bta_sys_conn_close(BTA_ID_HH, p_cb->app_id, p_cb->addr);

    --bta_hh_cb.cnt_num;

    p_cb->opened = FALSE;

    if (disc_dat.status)
        disc_dat.status = BTA_HH_ERR;

    (*bta_hh_cb.p_cback)(event, (tBTA_HH *)&disc_dat);

    if (p_cb->vp)
    {
        HID_HostRemoveDev(p_cb->hid_handle);
        bta_hh_clean_up_kdev(p_cb);
    }

    bta_hh_trace_dev_db();

    p_cb->vp = FALSE;
    p_cb->w4_evt = 0;

    if (bta_hh_cb.cnt_num == 0 && bta_hh_cb.w4_disable)
        bta_hh_disc_cmpl();
}

#endif /* defined(BTA_HH_INCLUDED) && (BTA_HH_INCLUDED == TRUE) */
