/* Behaviour-equivalent tier (plan 96, milestone 2): the HID host's answer to an
 * L2CAP configuration confirmation. */
#include "bt_target.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gki.h"
#include "bt_types.h"

#include "l2cdefs.h"
#include "l2c_api.h"

#include "btu.h"
#include "btm_api.h"
#include "btm_int.h"

#include "hiddefs.h"

#include "hidh_api.h"
#include "hidh_int.h"

#include "sdp_api.h"
#include "sdpdefs.h"

/* the retail headers name the peer side "their", our bluedroid revision "his" */
#define HID_CONN_FLAGS_THEIR_CTRL_CFG_DONE HID_CONN_FLAGS_HIS_CTRL_CFG_DONE
#define HID_CONN_FLAGS_THEIR_INTR_CFG_DONE HID_CONN_FLAGS_HIS_INTR_CFG_DONE
#define HID_CONN_FLAGS_OUR_CTRL_CFG_DONE HID_CONN_FLAGS_MY_CTRL_CFG_DONE
#define HID_CONN_FLAGS_OUR_INTR_CFG_DONE HID_CONN_FLAGS_MY_INTR_CFG_DONE

static UINT8 find_conn_by_cid(UINT16 cid) {
    UINT8 xx;

    for (xx = 0; xx < HID_HOST_MAX_DEVICES; xx++) {
        if ((hh_cb.devices[xx].in_use) &&
            (hh_cb.devices[xx].conn.conn_state != HID_CONN_STATE_UNUSED) &&
            ((hh_cb.devices[xx].conn.ctrl_cid == cid) ||
             (hh_cb.devices[xx].conn.intr_cid == cid)))
            break;
    }

    return (xx);
}

void hidh_l2cif_config_cfm(UINT16 l2cap_cid, tL2CAP_CFG_INFO* p_cfg) {
    UINT8 dhandle;
    tHID_CONN* p_hcon = NULL;
    UINT32 reason;

    HIDH_TRACE_EVENT2("HID - Rcvd cfg cfm, CID: 0x%x  Result: %d", l2cap_cid,
                      p_cfg->result);

    if ((dhandle = find_conn_by_cid(l2cap_cid)) != HID_HOST_MAX_DEVICES)
        p_hcon = &hh_cb.devices[dhandle].conn;

    if (p_hcon == NULL) {
        HIDH_TRACE_WARNING1("HID - Rcvd L2CAP cfg ind, unknown CID: 0x%x",
                            l2cap_cid);
        return;
    }

    if (p_cfg->result != L2CAP_CFG_OK) {
        hidh_conn_disconnect(dhandle);

        reason = HID_L2CAP_CFG_FAIL | p_cfg->result;
        (*hh_cb.callback)(dhandle, HID_HDEV_EVT_CLOSE, reason, NULL);
        return;
    }

    if (l2cap_cid == p_hcon->ctrl_cid)
        p_hcon->conn_flags |= HID_CONN_FLAGS_OUR_CTRL_CFG_DONE;
    else
        p_hcon->conn_flags |= HID_CONN_FLAGS_OUR_INTR_CFG_DONE;

    if ((p_hcon->conn_flags & HID_CONN_FLAGS_ALL_CONFIGURED) ==
            HID_CONN_FLAGS_ALL_CONFIGURED &&
        p_hcon->conn_state == HID_CONN_STATE_CONFIG) {
        p_hcon->conn_state = HID_CONN_STATE_CONNECTED;

        hh_cb.devices[dhandle].state = HID_DEV_CONNECTED;
        (*hh_cb.callback)(dhandle, HID_HDEV_EVT_OPEN, 0, NULL);
    }
}
