/* Behaviour-equivalent tier: the HID host's debug dump of its device table, one
 * line per slot plus an optional attribute line, all behind the application
 * trace level. */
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

void bta_hh_trace_dev_db(void) __attribute__((never_inline));
void bta_hh_trace_dev_db(void)
{
    UINT8 xx;

    APPL_TRACE_DEBUG0("bta_hh_trace_dev_db:: Device DB list********************");

    for (xx = 0; xx < BTA_HH_MAX_KNOWN; xx++)
    {
        APPL_TRACE_DEBUG3("kdev[%d] in_use[%d]  handle[%d] ", xx,
                          bta_hh_cb.kdev[xx].in_use, bta_hh_cb.kdev[xx].hid_handle);

        APPL_TRACE_DEBUG4("\t\t\t attr_mask[%04x] state [%d] sub_class[%02x] index = %d",
                          bta_hh_cb.kdev[xx].attr_mask, bta_hh_cb.kdev[xx].state,
                          bta_hh_cb.kdev[xx].sub_class, bta_hh_cb.kdev[xx].index);
    }

    APPL_TRACE_DEBUG0("*********************************************************");
}

#endif /* defined(BTA_HH_INCLUDED) && (BTA_HH_INCLUDED == TRUE) */
