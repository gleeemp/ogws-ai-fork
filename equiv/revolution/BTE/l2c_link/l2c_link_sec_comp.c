// Behaviour-equivalent tier (plan 96): security procedures completed on a link. Retail walks the
// link's channel queue and hands every channel on it the security event; its warning tests the
// trace level byte of the L2CAP control block retail keeps at lbl_80470280. The revision in this
// tree's src/ stops at the first channel that is p_ref_data and arms a delay-check timer instead.
#include "bt_target.h"

#include <string.h>

#include "gki.h"
#include "bt_types.h"
#include "hcimsgs.h"
#include "l2cdefs.h"
#include "l2c_int.h"
#include "l2c_api.h"
#include "btu.h"
#include "btm_api.h"
#include "btm_int.h"

/* Retail's object holds the L2CAP control block's trace-level byte first, where this tree's
 * tL2C_CB (a later bluedroid revision) keeps it at the end. */
typedef struct L2CDataArea {
    UINT8 l2cap_trace_level;
} L2CDataArea;

extern L2CDataArea lbl_80470280;

void l2c_link_sec_comp(BD_ADDR p_bda, void* p_ref_data, UINT8 status) {
    tL2C_CONN_INFO ci;
    tL2C_LCB* p_lcb;
    tL2C_CCB* p_ccb;
    tL2C_CCB* p_next_ccb;
    UINT8 event;

    ci.status = status;
    memcpy(ci.bd_addr, p_bda, BD_ADDR_LEN);

    p_lcb = l2cu_find_lcb_by_bd_addr(p_bda);

    /* If we don't have one, this is an error */
    if (!p_lcb) {
        if (lbl_80470280.l2cap_trace_level >= BT_TRACE_LEVEL_WARNING) {
            BT_TRACE_0(TRACE_LAYER_L2CAP, TRACE_TYPE_WARNING,
                       "L2CAP got sec_comp for unknown BD_ADDR");
        }
        return;
    }

    event = status == BTM_SUCCESS ? L2CEVT_SEC_COMP : L2CEVT_SEC_COMP_NEG;

    for (p_ccb = p_lcb->ccb_queue.p_first_ccb; p_ccb; p_ccb = p_next_ccb) {
        p_next_ccb = p_ccb->p_next_ccb;
        l2c_csm_execute(p_ccb, event, &ci);
    }
}
