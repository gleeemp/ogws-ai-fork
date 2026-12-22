// Behaviour-equivalent tier (plan 96, pilot 2): a host device slot is released, and its
// connection closed first when the device was connected.
#include "gki.h"
#include "bt_types.h"
#include "btu.h"

#include "hidh_int.h"

tHID_STATUS HID_HostRemoveDev(UINT8 dev_handle) {
    if (!hh_cb.reg_flag) {
        return HID_ERR_NOT_REGISTERED;
    }

    if (dev_handle > HID_HOST_MAX_DEVICES || !hh_cb.devices[dev_handle].in_use) {
        return HID_ERR_INVALID_PARAM;
    }

    HID_HostCloseDev(dev_handle);

    hh_cb.devices[dev_handle].in_use = FALSE;
    hh_cb.devices[dev_handle].conn.conn_state = HID_CONN_STATE_UNUSED;
    hh_cb.devices[dev_handle].conn.ctrl_cid = 0;
    hh_cb.devices[dev_handle].conn.intr_cid = 0;

    return HID_SUCCESS;
}
