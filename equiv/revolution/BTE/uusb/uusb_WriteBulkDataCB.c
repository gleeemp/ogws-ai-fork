// Behaviour-equivalent tier (plan 96, pilot 2): a bulk write has completed - give the buffer
// back, and start the next queued one while fewer than five writes are outstanding.
#include <string.h>
#include <revolution/USB.h>
#include <revolution/OS.h>

#include "gki.h"
#include "bt_types.h"

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} HC_BT_HDR;

typedef void tUUSB_CBACK(UINT8, INT8);

// the unit's own control block, at the offsets its asm uses
typedef struct {
    void* p_dev;         // at 0x00
    UINT8 pad04[0x0C];
    UINT8 bulkEndpoint1; // at 0x10
    UINT8 bulkEndpoint2; // at 0x11
    UINT8 intrEndpoint1; // at 0x12
    UINT8 at_0x13;       // at 0x13
    UINT32 vid;          // at 0x14
    UINT32 pid;          // at 0x18
    UINT8 cmd_buffer_pool; // at 0x1C
    UINT8 acl_buffer_pool; // at 0x1D
    UINT8 pad1E[0x02];
    tUUSB_CBACK* cback;   // at 0x20
    void* p_uusb_cfg;     // at 0x24
    UINT8 trace;          // at 0x28
    UINT8 state;          // at 0x29
    UINT8 pad2A[0x01];
    UINT8 reading_intr_data; // at 0x2B
    BUFFER_Q bulk_q;         // at 0x2C
    UINT8 at_0x38;           // at 0x38
    UINT8 pad39[0x03];
    BUFFER_Q intr_q;         // at 0x3C
    UINT8 at_0x48;           // at 0x48
    UINT8 pad49[0x03];
} tUUSB_CB;

static tUUSB_CB usb;

extern char lbl_803AF790[];

void uusb_WriteBulkDataCB(IPCResult result, void* p_data) {
    HC_BT_HDR* p_buf = NULL;
    UINT8* p_buffer;
    IPCResult ret;
    char* p_msg = lbl_803AF790;

    if (usb.trace) {
        OSReport(p_msg + 0x518, result);
    }

    if (result < 0) {
        if (usb.trace) {
            OSReport(p_msg + 0x550, result);
        }
    }

    if (p_data != NULL) {
        GKI_freebuf(p_data);
        p_data = NULL;

        GKI_disable();
        --usb.at_0x38;
        GKI_enable();
    }

    if (usb.at_0x38 >= 5) {
        return;
    }

    if (usb.bulk_q.count == 0) {
        return;
    }

    p_buf = GKI_dequeue(&usb.bulk_q);
    p_buffer = (UINT8*)(p_buf + 1) + p_buf->offset;

    ret = IUSB_WriteBlkMsgAsync((s32)usb.p_dev, usb.bulkEndpoint1, p_buf->len, p_buffer,
                                uusb_WriteBulkDataCB, p_buf);

    if (ret < 0) {
        if (usb.trace) {
            OSReport(p_msg + 0x588);
        }

        GKI_enqueue_head(&usb.bulk_q, p_buf);
    } else {
        GKI_disable();
        ++usb.at_0x38;
        GKI_enable();
    }
}
