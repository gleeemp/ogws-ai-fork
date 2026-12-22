/* Behaviour-equivalent tier (plan 96, milestone 2): finishes an interrupt read on
 * the USB transport and hands the packet to the HCI message handler. */
#include <string.h>
#include <revolution/USB.h>
#include <revolution/OS.h>

#include "gki.h"
#include "bt_types.h"
#include "l2c_int.h"

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} HC_BT_HDR;

typedef void tUUSB_CBACK(UINT8, INT8);

typedef struct {
    void* p_dev;                                // at 0x00
    UINT8 pad04[0x0C];
    UINT8 bulkEndpoint1;                        // at 0x10
    UINT8 bulkEndpoint2;                        // at 0x11
    UINT8 intrEndpoint1;                        // at 0x12
    UINT8 at_0x13;                              // at 0x13
    UINT32 vid;                                 // at 0x14
    UINT32 pid;                                 // at 0x18
    UINT8 cmd_buffer_pool;                      // at 0x1C
    UINT8 acl_buffer_pool;                      // at 0x1D
    UINT8 pad1E[0x02];
    tUUSB_CBACK* cback;                         // at 0x20
    void* p_uusb_cfg;                           // at 0x24
    UINT8 trace;                                // at 0x28
    UINT8 state;                                // at 0x29
    UINT8 pad2A[0x01];
    UINT8 reading_intr_data;                    // at 0x2B
    BUFFER_Q bulk_q;                            // at 0x2C
    UINT8 at_0x38;                              // at 0x38
    UINT8 pad39[0x03];
    BUFFER_Q intr_q;                            // at 0x3C
    UINT8 at_0x48;                              // at 0x48
    UINT8 pad49[0x03];
} tUUSB_CB;

static tUUSB_CB usb;

extern char lbl_80469480[];

extern void bta_ci_hci_msg_handler(void* p_data);
void uusb_issue_intr_read(void);

void uusb_ReleaseCmdBufferPool(void) {
    GKI_delete_pool(usb.cmd_buffer_pool);
    usb.cmd_buffer_pool = GKI_INVALID_POOL;
}

void uusb_ReadIntrDataCB(IPCResult result, void* p_data) {
    UINT32 len;
    int i;
    UINT8* p_bytes;
    void* p_buffer;
    HC_BT_HDR* p_buf = p_data;

    if (usb.trace != 0) {
        OSReport("HCISU_LOG: uusb_ReadIntrDataCB called\n");
    }

    len = 0;
    usb.reading_intr_data = 0;

    if (usb.state != 2) {
        if (usb.trace != 0) {
            OSReport("HCISU_ERR: uusb_ReadIntrDataCB: usb_state != "
                     "UUSB_PPC_OPENED_ST\n");
        }
        if (usb.trace != 0) {
            OSReport("HCISU_ERR: ************\n* uusb_ReadIntrDataCB(): "
                     "usb_state != UUSB_PPC_OPENED_ST - stop "
                     "reading\n************\n");
        }
        GKI_freebuf(p_buf);
        p_buf = NULL;
        uusb_ReleaseCmdBufferPool();
        return;
    }

    if (p_buf == NULL) {
        goto end;
    }

    if (result <= 0) {
        if (usb.trace != 0) {
            OSReport("HCISU_ERR: uusb_ReadIntrDataCB(): Got Error code %d\n",
                     result);
        }
        GKI_freebuf(p_buf);
        p_buf = NULL;
        goto end;
    }

    p_buffer = GKI_getpoolbuf(GKI_POOL_ID_2);
    if (!p_buffer) {
        GKI_freebuf(p_buf);
        p_buf = NULL;
        goto end;
    }

    p_buf->event = 0x1000;
    p_buf->len = (UINT16)result;

    len = ((sizeof(HC_BT_HDR) + p_buf->len + p_buf->offset) >> 2 << 2) + 4;
    memcpy(p_buffer, p_buf, len);

    if (usb.trace != 0) {
        OSReport("HCISU_LOG: uusb_ReadIntrDataCB: len(%d) offset (%d) cp_len(%d) "
                 "data = ",
                 ((BT_HDR*)p_buffer)->len, ((BT_HDR*)p_buffer)->offset, len);
    }

    p_bytes = (UINT8*)p_buffer + ((BT_HDR*)p_buffer)->offset + sizeof(BT_HDR);
    for (i = 0; i < result; i++, p_bytes++) {
        if (usb.trace != 0) {
            OSReport("%02x ", *p_bytes);
        }
    }

    if (usb.trace != 0) {
        OSReport("\n");
    }

    OSSwitchFiberEx((UINT32)p_buffer, 0, 0, 0, (void*)bta_ci_hci_msg_handler,
                    (void*)(lbl_80469480 + 0x1000));

    GKI_freebuf(p_buf);
    p_buf = NULL;

end:
    uusb_issue_intr_read();
}
