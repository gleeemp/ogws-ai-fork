/* Behaviour-equivalent tier (plan 96): a failed authentication is reported to the
 * application as a BTA_DM_AUTH_CMPL_EVT with the peer's address and name and the
 * success and key-present flags cleared. */
#include <string.h>

#include "gki.h"
#include "bt_types.h"
#include "bt_target.h"
#include "data_types.h"
#include "bd.h"
#include "bta_sys.h"
#include "btm_api.h"
#include "bta_api.h"
#include "bta_dm_int.h"

tBTM_STATUS bta_dm_authentication_complete_cback(BD_ADDR bd_addr, DEV_CLASS dev_class, BD_NAME bd_name, int result) {
    tBTA_DM_SEC sec_event;

    if (result != BTM_SUCCESS) {
        bdcpy(sec_event.auth_cmpl.bd_addr, bd_addr);

        memcpy(sec_event.auth_cmpl.bd_name, bd_name, BTA_DM_REMOTE_DEVICE_NAME_LENGTH - 1);
        sec_event.auth_cmpl.bd_name[BTA_DM_REMOTE_DEVICE_NAME_LENGTH - 1] = '\0';
        sec_event.auth_cmpl.key_present = FALSE;
        sec_event.auth_cmpl.success = FALSE;

        if (bta_dm_cb.p_sec_cback)
            (*bta_dm_cb.p_sec_cback)(BTA_DM_AUTH_CMPL_EVT, &sec_event);
    }

    return BTM_SUCCESS;
}
