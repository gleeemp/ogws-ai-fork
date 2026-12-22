// Behaviour-equivalent tier: every host device slot is released, the HID channels dropped, and the profile
// no longer registered with BTM.
#include "gki.h"
#include "bt_types.h"
#include "btu.h"

#include "hidh_int.h"

/* Retail's tHID_CONN is 0x24 bytes and its timer entry 0x18, so a device slot is 0x34 and the profile byte sits
 * at 0x400; this tree's bluedroid revision carries the timer's callback pointer as well, which makes the slot 0x50
 * and puts the profile at 0x5F8. The slot and the block as retail lays them out. */
typedef struct HidHostRetailDev {
    UINT8 in_use;               // at 0x00
    BD_ADDR addr;               // at 0x01
    UINT16 attr_mask;           // at 0x08
    UINT8 state;                // at 0x0A
    UINT8 conn_substate;        // at 0x0B
    UINT8 conn_tries;           // at 0x0C
    UINT8 unk0D[0x10 - 0x0D];
    UINT8 conn_state;           // at 0x10
    UINT8 conn_flags;           // at 0x11
    UINT8 ctrl_id;              // at 0x12
    UINT16 ctrl_cid;            // at 0x14
    UINT16 intr_cid;            // at 0x16
    UINT16 rem_mtu_size;        // at 0x18
    UINT16 disc_reason;         // at 0x1A
    UINT8 timer_entry[0x18];    // at 0x1C
} HidHostRetailDev;

typedef struct HidHostRetailCb {
    HidHostRetailDev devices[HID_HOST_MAX_DEVICES];
    UINT8 unk340[0x400 - 0x34 * HID_HOST_MAX_DEVICES];
    BOOLEAN reg_flag;           // at 0x400
} HidHostRetailCb;

extern HidHostRetailCb lbl_8046FE78;

#define hh_cb lbl_8046FE78

tHID_STATUS HID_HostDeregister(void) {
    HidHostRetailDev *dev;
    UINT8 i;

    if (!hh_cb.reg_flag) {
        return HID_ERR_NOT_REGISTERED;
    }

    for (i = 0; i < HID_HOST_MAX_DEVICES; i++) {
        dev = &hh_cb.devices[i];

        if (!dev->in_use) {
            continue;
        }

        dev->conn_tries = HID_HOST_MAX_CONN_RETRY + 1;
        btu_stop_timer((TIMER_LIST_ENT *)dev->timer_entry);

        if (dev->state == HID_DEV_CONNECTED) {
            dev->conn_tries = HID_HOST_MAX_CONN_RETRY + 1;
            hidh_conn_disconnect(i);
        }

        dev->in_use = FALSE;
        dev->conn_state = HID_CONN_STATE_UNUSED;
        dev->ctrl_cid = dev->intr_cid = 0;
    }

    hidh_conn_dereg();
    hh_cb.reg_flag = FALSE;

    return HID_SUCCESS;
}
