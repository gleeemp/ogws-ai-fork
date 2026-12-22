/* Behaviour-equivalent tier: cancels an inquiry that is still in progress - stops the
 * event-filter wait or sends the HCI Inquiry Cancel - then clears the result storage and
 * bumps the inquiry counter. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

#include "bt_target.h"
#include "bt_types.h"
#include "btu.h"
#include "btm_api.h"
#include "btm_int.h"
#include "gki.h"
#include "hcidefs.h"
#include "hcimsgs.h"

/* Retail's object is one blob of the BTM control block; the unit reaches the members
 * through that object, so this view keeps the same object the trial seeds. */
typedef struct BTMDataArea {
    tBTM_CB btm_cb;
} BTMDataArea;

extern BTMDataArea lbl_8046D1B8;

#define btm_cb (lbl_8046D1B8.btm_cb)

static void btm_clr_inq_result_flt(void)
{
    tBTM_INQUIRY_VAR_ST *p_inq = &btm_cb.btm_inq_vars;

    if (p_inq->p_bd_db)
    {
        GKI_freebuf(p_inq->p_bd_db);
        p_inq->p_bd_db = NULL;
    }
    p_inq->num_bd_entries = 0;
    p_inq->max_bd_entries = 0;
}

tBTM_STATUS BTM_CancelInquiry(void)
{
    tBTM_STATUS           status = BTM_SUCCESS;
    tBTM_INQUIRY_VAR_ST *p_inq = &btm_cb.btm_inq_vars;

    BTM_TRACE_API0 ("BTM_CancelInquiry called");

    /*** Make sure the device is ready ***/
    if (!BTM_IsDeviceUp())
        return (BTM_WRONG_MODE);

    /* Only cancel if not in periodic mode, otherwise the caller should call BTM_CancelPeriodicMode */
    if (p_inq->inq_active &&
        (!(p_inq->inq_active & BTM_PERIODIC_INQUIRY_ACTIVE)))
    {
        p_inq->inq_active = BTM_INQUIRY_INACTIVE;
        p_inq->state = BTM_INQ_INACTIVE_STATE;
        p_inq->p_inq_results_cb = (tBTM_INQ_RESULTS_CB *) NULL; /* Do not notify caller anymore */
        p_inq->p_inq_cmpl_cb = (tBTM_CMPL_CB *) NULL;    /* Do not notify caller anymore */

        /* If the event filter is in progress, mark it so that the processing of the return
            event will be ignored */
        if (p_inq->inqfilt_active)
        {
            p_inq->inqfilt_active = FALSE;
            p_inq->pending_filt_complete_event++;
        }
         /* Initiate the cancel inquiry */
        else
        {
            if (!btsnd_hcic_inq_cancel())
                status = BTM_NO_RESOURCES;
        }

        p_inq->inq_counter++;
        btm_clr_inq_result_flt();
    }

    return (status);
}
