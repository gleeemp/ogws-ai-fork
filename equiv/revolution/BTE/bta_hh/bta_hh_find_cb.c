/* Behaviour-equivalent tier: find the HID host control block for a device address - the
 * active entry that already holds it, else the first free slot, which takes the address. */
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

/* Retail reaches the HID host control block through the bss object it was linked as. */
extern tBTA_HH_CB lbl_8046CF88;

#define bta_hh_cb lbl_8046CF88

/* The all-zero address lives in the unit's read-only small data under this label. */
extern const BD_ADDR lbl_804C6A10;

#define bd_addr_null lbl_804C6A10

UINT8 bta_hh_find_cb(BD_ADDR bda)
{
    UINT8 xx;

    for (xx = 0; xx < BTA_HH_MAX_KNOWN; ++xx) {
        if (bdcmp(bda, bta_hh_cb.kdev[xx].addr) == 0 && bdcmp(bda, bd_addr_null) != 0) {
            APPL_TRACE_DEBUG2("found kdev_cb[%d] hid_handle = %d ", xx, bta_hh_cb.kdev[xx].hid_handle);

            return xx;
        } else {
            APPL_TRACE_DEBUG4("in_use ? [%d] kdev[%d].hid_handle = %d state = [%d]", bta_hh_cb.kdev[xx].in_use, xx,
                              bta_hh_cb.kdev[xx].hid_handle, bta_hh_cb.kdev[xx].state);
        }
    }

    for (xx = 0; xx < BTA_HH_MAX_KNOWN; ++xx) {
        if (!bta_hh_cb.kdev[xx].in_use) {
            bdcpy(bta_hh_cb.kdev[xx].addr, bda);
            break;
        }
    }

    APPL_TRACE_DEBUG2("bta_hh_find_cb:: index = %d while max = %d", xx, BTA_HH_MAX_KNOWN);

    return xx;
}

#endif /* defined(BTA_HH_INCLUDED) && (BTA_HH_INCLUDED == TRUE) */
