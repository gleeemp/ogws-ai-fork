/* Behaviour-equivalent tier (plan 96, milestone 2): L2CAP held packets when the
 * connection completes or the hold timer expires. */
#include "bt_target.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gki.h"
#include "hcimsgs.h"
#include "l2cdefs.h"
#include "l2c_int.h"
#include "l2c_api.h"
#include "btu.h"
#include "btm_int.h"

/* Retail's object reaches the L2CAP control block through one BTE data blob:
 * l2cb sits 0x7C0 bytes into it. */
typedef struct L2CDataArea {
    u8 pad0[0x7C0];
    tL2C_CB l2cb;
} L2CDataArea;

extern L2CDataArea lbl_80470280;

#define l2cb (lbl_80470280.l2cb)

void l2c_process_held_packets(BOOLEAN timed_out) {
    BUFFER_Q* p_rcv_hold_q = &l2cb.rcv_hold_q;
    BT_HDR *p_buf, *p_buf1;

    if (l2cb.rcv_hold_q.count == 0)
        return;

    if (!timed_out) {
        btu_stop_timer(&l2cb.rcv_hold_tle);
        L2CAP_TRACE_WARNING0("L2CAP HOLD CONTINUE");
    } else {
        L2CAP_TRACE_WARNING0("L2CAP HOLD TIMEOUT");
    }

    /* Update the timeouts in the hold queue */
    for (p_buf = (BT_HDR*)GKI_getfirst(p_rcv_hold_q); p_buf; p_buf = p_buf1) {
        p_buf1 = (BT_HDR*)GKI_getnext(p_buf);
        if (!timed_out || (!p_buf->layer_specific) ||
            (--p_buf->layer_specific == 0)) {
            GKI_remove_from_queue(p_rcv_hold_q, p_buf);
            p_buf->layer_specific = 0xFFFF;
            l2c_rcv_acl_data(p_buf);
        }
    }

    /* If anyone still in the queue, restart the timeout */
    if (p_rcv_hold_q->count)
        btu_start_timer(&l2cb.rcv_hold_tle, BTU_TTYPE_L2CAP_HOLD,
                        BT_1SEC_TIMEOUT);
}
