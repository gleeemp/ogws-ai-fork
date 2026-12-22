
/******************************************************************************
 *
 *  This file contains functions that handle inquiries. These include
 *  setting discoverable mode, controlling the mode of the Baseband, and
 *  maintaining a small database of inquiry responses, with API for people
 *  to browse it.
 *
 ******************************************************************************/

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stddef.h>

#include "bt_types.h"
#include "gki.h"
#include "hcimsgs.h"
#include "btu.h"
#include "btm_api.h"
#include "btm_int.h"
#include "hcidefs.h"

tBTM_CB btm_cb;

/*******************************************************************************
**
** Function         btm_init
**
** Description      This function is called at BTM startup to initialize
**
*******************************************************************************/
void btm_init (void)
{
    /* All fields are cleared; nonzero fields are reinitialized in appropriate function */
    memset(&btm_cb, 0, sizeof(tBTM_CB));

    btm_cb.trace_level = BT_TRACE_LEVEL_NONE;    /* No traces */

    /* Initialize BTM component structures */
    btm_inq_db_init();                  /* Inquiry Database and Structures */
    btm_acl_init();                     /* ACL Database and Structures */
    btm_sec_init(BTM_SEC_MODE_SERVICE);  /* Security Manager Database and Structures */
    btm_sco_init();                     /* SCO Database and Structures (If included) */
    btm_dev_init();                     /* Device Manager Structures & HCI_Reset */
}
