// Behaviour-equivalent tier (plan 96, pilot 2): the L2CAP control block, zeroed and put
// on its initial footing - every channel block on the free queue, one idle timeout.
//
// TODO(fork): NOT EQUIVALENT, and not reachable without a type fix. This tree's tL2C_CB is a
// later bluedroid revision: ccb_pool sits at 0x2A8 where retail has it at 0x178, tL2C_CCB is
// 0xBC bytes where retail's is 0x7C, and sizeof(tL2C_CB) is 0xD60 where retail zeroes 0x7E8.
// The body below is retail's behaviour written against these types, so every store lands at
// the fork's offsets, not retail's; the harness reports the memset size first (0xCCA here, the
// size up to the fields the later revision appends, against retail's 0x7E8).
#include "gki.h"
#include "bt_types.h"
#include "l2c_int.h"

#include <stddef.h>

void l2c_init(void) {
    INT16 xx;

    /* retail's tL2C_CB ends where this tree's bluedroid revision appends its fields */
    memset(&l2cb, 0, offsetof(tL2C_CB, non_flushable_pbf));

    /* Put all the channel control blocks on the free queue */
    for (xx = 0; xx < MAX_L2CAP_CHANNELS - 1; xx++) {
        l2cb.ccb_pool[xx].p_next_ccb = &l2cb.ccb_pool[xx + 1];
    }

    l2cb.p_free_ccb_first = &l2cb.ccb_pool[0];
    l2cb.p_free_ccb_last = &l2cb.ccb_pool[MAX_L2CAP_CHANNELS - 1];
    l2cb.desire_role = HCI_ROLE_SLAVE;
    l2cb.idle_timeout = L2CAP_LINK_INACTIVITY_TOUT;
    l2cb.l2cap_trace_level = BT_TRACE_LEVEL_NONE;
}
