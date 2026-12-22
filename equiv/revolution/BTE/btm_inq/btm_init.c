/* Behaviour-equivalent tier: BTM's start-up initialiser - clears the control block and sets each
 * component up in turn, starting the device (and so the first HCI_Reset). */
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
 * view keeps the same object the trial seeds. The BTM control block is built
 * with BTM_DYNAMIC_MEMORY, where the unit's code still indexes the blob. */
typedef struct BTMDataArea {
    tBTM_CB btm_cb;
} BTMDataArea;

extern BTMDataArea lbl_8046D1B8;

#define btm_cb (lbl_8046D1B8.btm_cb)

void btm_init (void)
{
    /* All fields are cleared; nonzero fields are reinitialized in appropriate function */
    memset(&btm_cb, 0, sizeof(tBTM_CB));

    btm_cb.trace_level = BT_TRACE_LEVEL_NONE;    /* No traces */

    /* Initialize BTM component structures */
    btm_inq_db_init();                  /* Inquiry Database and Structures */
    btm_acl_init();                     /* ACL Database and Structures */
    btm_sec_init(BTM_SEC_MODE_SERVICE); /* Security Manager Database and Structures */
    btm_sco_init();                     /* SCO Database and Structures (If included) */
    btm_dev_init();                     /* Device Manager Structures & HCI_Reset */
}
