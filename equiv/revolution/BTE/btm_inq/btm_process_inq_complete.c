/* Behaviour-equivalent tier: inquiry complete - gives up the inquiry's filter record and
 * its result storage, then reports the completion to the caller's callback unless the
 * inquiry is periodic. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

#include "bt_types.h"
#include "gki.h"
#include "hcimsgs.h"
#include "btu.h"
#include "btm_api.h"
#include "btm_int.h"
#include "hcidefs.h"

/* Retail's object reaches the BTM control block through one data blob, so this
 * view keeps the same object the trial seeds. */
typedef struct BTMDataArea {
    tBTM_CB btm_cb;
} BTMDataArea;

extern BTMDataArea lbl_8046D1B8;

#define btm_cb (lbl_8046D1B8.btm_cb)

void btm_process_inq_complete (UINT8 status, UINT8 mode)
{
    tBTM_CMPL_CB        *p_inq_cb = btm_cb.btm_inq_vars.p_inq_cmpl_cb;
    tBTM_INQUIRY_VAR_ST *p_inq = &btm_cb.btm_inq_vars;

    p_inq->inqparms.mode = 0;   /* XXX diag: retail has no store here */

    /* Ignore any stray or late complete messages if the inquiry is not active */
    if (p_inq->inq_active)
    {
        /* Increment so the start of a next inquiry has a new count */
        p_inq->inq_counter++;

        p_inq->inq_cmpl_info.status = (tBTM_STATUS)((status == HCI_SUCCESS) ?
                                    BTM_SUCCESS : BTM_ERR_PROCESSING);

        /* Notify caller that the inquiry has completed; (periodic inquiries do not send completion events */
        if (!(p_inq->inq_active & BTM_PERIODIC_INQUIRY_ACTIVE))
        {
            p_inq->p_inq_results_cb = (tBTM_INQ_RESULTS_CB *) NULL;
            p_inq->inq_active = BTM_INQUIRY_INACTIVE;
            p_inq->state = BTM_INQ_INACTIVE_STATE;
            p_inq->p_inq_cmpl_cb = (tBTM_CMPL_CB *) NULL;

            if (btm_cb.btm_inq_vars.p_bd_db)
            {
                GKI_freebuf(btm_cb.btm_inq_vars.p_bd_db);
                btm_cb.btm_inq_vars.p_bd_db = (tINQ_BDADDR *) NULL;
            }

            p_inq->num_bd_entries = 0;
            p_inq->max_bd_entries = 0;

            BTM_TRACE_DEBUG2 ("BTM Inq Compl Callback: status 0x%02x, num results %d",
                              p_inq->inq_cmpl_info.status, p_inq->inq_cmpl_info.num_resp);

            if (p_inq_cb)
                (*p_inq_cb)((tBTM_INQUIRY_CMPL *) &p_inq->inq_cmpl_info);
        }
    }
}
