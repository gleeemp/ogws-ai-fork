/******************************************************************************
 *
 *  Copyright (C) 1999-2012 Broadcom Corporation
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at:
 *
 *  http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 *
 ******************************************************************************/

/******************************************************************************
 *
 *  USB transport for the Bluetooth stack
 *
 ******************************************************************************/

#include <string.h>
#include <revolution/USB.h>
#include <revolution/OS.h>
#include "gki.h"
#include "bt_types.h"
#include "l2c_int.h"

typedef struct
{
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} HC_BT_HDR;

typedef void tUUSB_CBACK(UINT8, INT8);

typedef struct
{
    void* p_dev;                                 // at 0x00
    UINT8 pad04[0x0C];
    UINT8 bulkEndpoint1;                         // at 0x10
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

UINT32 volatile wait4hci = 1;
s32 __ntd_ios_file_descriptor = -1;

UINT8 uusb_g_usb_devid_found;
UINT8 uusb_g_trace_state_initialized;

UINT32 __ntd_ohci;
UINT32 __ntd_ohci_init_flag;
UINT8 __ntd_pid_vid_specified;
UINT32 __ntd_vid;
UINT32 __ntd_pid;

extern char lbl_803AF790[];
extern char lbl_803AFD60[];
extern char lbl_803AFDC0[];
extern char lbl_80469480[];
extern UINT8 __uusb_ppc_stack2[];

extern void bta_ci_hci_msg_handler(void* p_data);

void uusb_CloseDeviceCB(int status);
void UUSB_Register(void* p_uusb);
void UUSB_Open(void* p_uusb, tUUSB_CBACK* cback);
void uusb_issue_intr_read(void);
void uusb_issue_bulk_read(void);
void uusb_ReadIntrDataCB(IPCResult result, void* p_data);
void uusb_ReadBulkDataCB(IPCResult result, void* p_data);
void uusb_WriteCtrlDataCB(IPCResult result, void* p_data);
void uusb_WriteBulkDataCB(IPCResult result, void* p_data);

UINT16 UUSB_Read(UINT8 chan, void* p_buf, UINT16 len)
{
    return 0;
}

void UUSB_Unregister(void)
{
    IUSB_CloseLib();

    GKI_disable();
    usb.state = 5;
    usb.trace = 0;
    uusb_g_trace_state_initialized = 0;
    GKI_enable();
}

void uusb_CloseDeviceCB(int status)
{
    usb.p_dev = NULL;
    usb.bulkEndpoint1 = 0;
    usb.bulkEndpoint2 = 0;
    usb.intrEndpoint1 = 0;
    usb.at_0x13 = 0;
    uusb_g_usb_devid_found = 0;

    IUSB_CloseLib();

    GKI_disable();
    usb.trace = 0;
    usb.state = 5;
    uusb_g_trace_state_initialized = 0;
    GKI_enable();

    if (usb.cback != NULL)
    {
        usb.cback(4, status);
    }
}

void UUSB_Close(void)
{
    GKI_disable();
    usb.state = 0;
    GKI_enable();

    while (usb.bulk_q.count)
    {
        GKI_freebuf(GKI_dequeue(&usb.bulk_q));
    }

    while (usb.intr_q.count)
    {
        GKI_freebuf(GKI_dequeue(&usb.intr_q));
    }

    IUSB_CloseDeviceAsync((s32)usb.p_dev, (USBCallback)uusb_CloseDeviceCB, NULL);
}

s32 uusb_get_devId(UINT32 vid, UINT32 pid)
{
    s32 fd;

    if (__ntd_ohci_init_flag == 1)
    {
        if (__ntd_ohci == 0)
        {
            fd = IUSB_OpenDeviceIds("oh0", vid, pid, (IPCResult*)&usb);
        }
        else if (__ntd_ohci == 1)
        {
            fd = IUSB_OpenDeviceIds("oh1", vid, pid, (IPCResult*)&usb);
        }
    }
    else
    {
        fd = IUSB_OpenDeviceIds("oh1", vid, pid, (IPCResult*)&usb);
    }

    if (fd < 0)
    {
        if (usb.trace != 0)
        {
            OSReport(lbl_803AFD60, fd, 0x57E, 0x305);
        }
        if (usb.trace != 0)
        {
            OSReport(lbl_803AFDC0);
        }
    }
    else
    {
        __ntd_ios_file_descriptor = fd;
    }

    return fd;
}

void UUSB_Register(void* p_uusb)
{
    IPCResult ret;

    memset(&usb, 0, sizeof usb);

    GKI_disable();
    usb.state = 3;
    GKI_enable();

    if (!uusb_g_trace_state_initialized)
    {
        usb.trace = 0;
        uusb_g_trace_state_initialized = 1;
    }

    ret = IUSB_OpenLib();
    if (ret != 0)
    {
        return;
    }

    usb.p_uusb_cfg = p_uusb;

    if (__ntd_pid_vid_specified)
    {
        usb.vid = __ntd_vid;
        usb.pid = __ntd_pid;
    }
    else
    {
        usb.vid = 0x057E;
        usb.pid = 0x0305;
    }

    usb.bulkEndpoint1 = 0;
    usb.bulkEndpoint2 = 0;
    usb.intrEndpoint1 = 0;
    usb.at_0x13 = 0;

    if (uusb_get_devId((UINT16)usb.vid, (UINT16)usb.pid) < 0)
    {
        return;
    }

    usb.bulkEndpoint1 = 2;
    usb.bulkEndpoint2 = 130;
    usb.intrEndpoint1 = 129;
    usb.at_0x13 = 0;

    GKI_init_q(&usb.bulk_q);
    usb.at_0x38 = 0;

    GKI_init_q(&usb.intr_q);
    usb.at_0x48 = 0;

    usb.cmd_buffer_pool = GKI_create_pool(660, 45, 1, NULL);
    usb.acl_buffer_pool = GKI_create_pool(1800, 30, 1, NULL);

    if (usb.cmd_buffer_pool == GKI_INVALID_POOL || usb.acl_buffer_pool == GKI_INVALID_POOL)
    {
        return;
    }

    GKI_disable();
    usb.state = 4;
    GKI_enable();

    wait4hci = 1;
}

void UUSB_Open(void* p_uusb, tUUSB_CBACK* cback)
{
    char* p_msg = lbl_803AF790;

    if (usb.state != 4)
    {
        if (usb.trace != 0)
        {
            OSReport(p_msg + 0x7F0);
        }
        return;
    }

    if (usb.cmd_buffer_pool == GKI_INVALID_POOL || usb.acl_buffer_pool == GKI_INVALID_POOL)
    {
        if (usb.trace != 0)
        {
            OSReport(p_msg + 0x838);
        }
        if (usb.trace != 0)
        {
            OSReport(p_msg + 0x870, usb.cmd_buffer_pool);
        }
        if (usb.trace != 0)
        {
            OSReport(p_msg + 0x8A0, usb.acl_buffer_pool);
        }
        return;
    }

    GKI_disable();
    usb.cback = cback;
    usb.state = 2;
    GKI_enable();

    uusb_issue_intr_read();
    uusb_issue_bulk_read();

    wait4hci = 0;
}

void uusb_issue_intr_read(void)
{
    char* p_msg = lbl_803AF790;
    HC_BT_HDR* p_buf;
    UINT8* p_buffer;
    IPCResult ret;

    while (1)
    {
        p_buf = GKI_getpoolbuf(usb.cmd_buffer_pool);
        if (p_buf != NULL)
            break;
        if (usb.trace != 0)
        {
            OSReport(p_msg + 0x378);
        }
    }

    p_buf->event = 0x1000;
    p_buf->len = 0;

    p_buffer = ROUND_UP_PTR((UINT8*)(p_buf + 1), 32);
    p_buf->offset = (UINT16)((UINT8*)p_buffer - (UINT8*)(p_buf + 1));

    ret = IUSB_ReadIntrMsgAsync((s32)usb.p_dev, usb.intrEndpoint1, GKI_get_buf_size(p_buf) - 0x28 - p_buf->offset, p_buffer, uusb_ReadIntrDataCB, p_buf);

    if (ret != 0)
    {
        if (usb.trace != 0)
        {
            OSReport(p_msg + 0x3CC, ret);
        }
        if (usb.trace != 0)
        {
            OSReport(p_msg + 0x404, ret);
        }
        GKI_freebuf(p_buf);
    }

    usb.reading_intr_data = 1;
}

void uusb_issue_bulk_read(void)
{
    char* p_msg = lbl_803AF790;
    HC_BT_HDR* p_buf;
    UINT8* p_buffer;
    IPCResult ret;

    while (1)
    {
        p_buf = GKI_getpoolbuf(usb.acl_buffer_pool);
        if (p_buf != NULL)
            break;
        if (usb.trace != 0)
        {
            OSReport(p_msg + 0x280);
        }
    }

    p_buf->event = 0x1100;
    p_buf->len = 0;

    p_buffer = ROUND_UP_PTR((UINT8*)(p_buf + 1), 32);
    p_buf->offset = (UINT16)((UINT8*)p_buffer - (UINT8*)(p_buf + 1));

    ret = IUSB_ReadBlkMsgAsync((s32)usb.p_dev, usb.bulkEndpoint2, GKI_get_buf_size(p_buf) - 0x28 - p_buf->offset, p_buffer, uusb_ReadBulkDataCB, p_buf);

    if (ret != 0)
    {
        if (usb.trace != 0)
        {
            OSReport(p_msg + 0x2D4, ret);
        }
        if (usb.trace != 0)
        {
            OSReport(p_msg + 0x320, ret);
        }
        GKI_freebuf(p_buf);
    }
}

void uusb_ReleaseCmdBufferPool(void)
{
    GKI_delete_pool(usb.cmd_buffer_pool);
    usb.cmd_buffer_pool = GKI_INVALID_POOL;
}

void uusb_ReleaseAclBufferPool(void)
{
    GKI_delete_pool(usb.acl_buffer_pool);
    usb.acl_buffer_pool = GKI_INVALID_POOL;
}

// TODO(fork): 98.93% registers: the len intermediate lands in r0 where retail keeps it
// in r26, and the usb base sits one saved register higher than retail's r27.
void uusb_ReadIntrDataCB(IPCResult result, void* p_data)
{
    UINT32 len;
    int i;
    UINT8* p_bytes;
    void* p_buffer;
    HC_BT_HDR* p_buf = p_data;

    if (usb.trace != 0)
    {
        OSReport("HCISU_LOG: uusb_ReadIntrDataCB called\n");
    }

    len = 0;
    usb.reading_intr_data = 0;

    if (usb.state != 2)
    {
        if (usb.trace != 0)
        {
            OSReport("HCISU_ERR: uusb_ReadIntrDataCB: usb_state != UUSB_PPC_OPENED_ST\n");
        }
        if (usb.trace != 0)
        {
            OSReport("HCISU_ERR: ************\n* uusb_ReadIntrDataCB(): usb_state != UUSB_PPC_OPENED_ST - stop reading\n************\n");
        }
        GKI_freebuf(p_buf);
        p_buf = NULL;
        uusb_ReleaseCmdBufferPool();
        return;
    }

    if (p_buf == NULL)
    {
        goto end;
    }

    if (result <= 0)
    {
        if (usb.trace != 0)
        {
            OSReport("HCISU_ERR: uusb_ReadIntrDataCB(): Got Error code %d\n", result);
        }
        GKI_freebuf(p_buf);
        p_buf = NULL;
        goto end;
    }

    p_buffer = GKI_getpoolbuf(GKI_POOL_ID_2);
    if (!p_buffer)
    {
        GKI_freebuf(p_buf);
        p_buf = NULL;
        goto end;
    }

    p_buf->event = 0x1000;
    p_buf->len = (UINT16)result;

    len = ((sizeof(HC_BT_HDR) + p_buf->len + p_buf->offset) >> 2 << 2) + 4;
    memcpy(p_buffer, p_buf, len);

    if (usb.trace != 0)
    {
        OSReport("HCISU_LOG: uusb_ReadIntrDataCB: len(%d) offset (%d) cp_len(%d) data = ",
                 ((BT_HDR*)p_buffer)->len, ((BT_HDR*)p_buffer)->offset, len);
    }

    p_bytes = (UINT8*)p_buffer + ((BT_HDR*)p_buffer)->offset + sizeof(BT_HDR);
    for (i = 0; i < result; i++, p_bytes++)
    {
        if (usb.trace != 0)
        {
            OSReport("%02x ", *p_bytes);
        }
    }

    if (usb.trace != 0)
    {
        OSReport("\n");
    }

    OSSwitchFiberEx((UINT32)p_buffer, 0, 0, 0, (void*)bta_ci_hci_msg_handler, (void*)(lbl_80469480 + 0x1000));

    GKI_freebuf(p_buf);
    p_buf = NULL;

end:
    uusb_issue_intr_read();
}

// TODO(fork): 97.50% registers: i, p_bytes and the usb base rotate one slot against
// retail's r27/r28/r29; the body shape and every trace offset match.
void uusb_ReadBulkDataCB(IPCResult result, void* p_data)
{
    UINT32 len;
    int i;
    UINT8* p_bytes;
    void* p_buffer;
    HC_BT_HDR* p_buf = p_data;

    len = 0;

    if (usb.state != 2)
    {
        if (usb.trace != 0)
        {
            OSReport("HCISU_ERR: uusb_readBulkDataCB: usb_state != UUSB_PPC_OPENED_ST\n");
        }
        if (usb.trace != 0)
        {
            OSReport("HCISU_ERR: ****\n* uusb_readBulkDataCB(): usb_state != UUSB_PPC_OPENED_ST - stop reading\n****\n");
        }
        GKI_freebuf(p_buf);
        p_buf = NULL;
        uusb_ReleaseAclBufferPool();
        return;
    }

    if (result <= 0)
    {
        if (usb.trace != 0)
        {
            OSReport("HCISU_ERR: uusb_ReadBulkDataCB(): Got Error code %d\n", result);
        }
        GKI_freebuf(p_buf);
        p_buf = NULL;
        goto end;
    }

    p_buf->len = (UINT16)result;

    p_buffer = GKI_getpoolbuf(GKI_POOL_ID_3);
    if (!p_buffer)
    {
        GKI_freebuf(p_buf);
        p_buf = NULL;
        goto end;
    }

    len = sizeof(HC_BT_HDR) + p_buf->len + p_buf->offset;
    len = (len >> 2 << 2) + 4;
    memcpy(p_buffer, p_buf, len);

    if (usb.trace != 0)
    {
        OSReport("HCISU_LOG: uusb_ReadBulkDataCB: len(%d) offset(%d) cp_len(%d) data = ",
                 ((BT_HDR*)p_buffer)->len, ((BT_HDR*)p_buffer)->offset, len);
    }

    p_bytes = (UINT8*)p_buffer + ((BT_HDR*)p_buffer)->offset + sizeof(BT_HDR);
    for (i = 0; i < ((BT_HDR*)p_buffer)->len; i++, p_bytes++)
    {
        if (usb.trace != 0)
        {
            OSReport("%02x ", *p_bytes);
        }
    }

    if (usb.trace != 0)
    {
        OSReport("\n");
    }

    p_buffer = l2cap_link_chk_pkt_start((BT_HDR*)p_buffer);

    if (p_buffer != NULL && l2cap_link_chk_pkt_end())
    {
        OSSwitchFiberEx((UINT32)p_buffer, 0, 0, 0, (void*)bta_ci_hci_msg_handler, (void*)(__uusb_ppc_stack2 + 0x1000));
        p_buffer = NULL;
    }

    GKI_freebuf(p_buf);
    p_buf = NULL;

end:
    uusb_issue_bulk_read();
}

void uusb_WriteCtrlDataCB(IPCResult result, void* p_data)
{
    HC_BT_HDR* p_buf = NULL;
    UINT8* p_buffer;
    IPCResult ret;

    if (p_data != NULL)
    {
        GKI_freebuf(p_data);
        p_data = NULL;

        GKI_disable();
        --usb.at_0x48;
        GKI_enable();
    }

    if (usb.at_0x48 >= 5)
    {
        return;
    }

    if (usb.intr_q.count == 0)
    {
        return;
    }

    p_buf = GKI_dequeue(&usb.intr_q);
    p_buffer = (UINT8*)(p_buf + 1) + p_buf->offset;

    ret = IUSB_WriteCtrlMsgAsync((s32)usb.p_dev, 0x20, 0, 0, 0, p_buf->len, p_buffer, uusb_WriteCtrlDataCB, p_buf);

    if (ret < 0)
    {
        GKI_enqueue_head(&usb.intr_q, p_buf);
    }
    else
    {
        GKI_disable();
        ++usb.at_0x48;
        GKI_enable();
    }
}

void uusb_WriteBulkDataCB(IPCResult result, void* p_data)
{
    HC_BT_HDR* p_buf = NULL;
    UINT8* p_buffer;
    IPCResult ret;

    if (p_data != NULL)
    {
        GKI_freebuf(p_data);
        p_data = NULL;

        GKI_disable();
        --usb.at_0x38;
        GKI_enable();
    }

    if (usb.at_0x38 >= 5)
    {
        return;
    }

    if (usb.bulk_q.count == 0)
    {
        return;
    }

    p_buf = GKI_dequeue(&usb.bulk_q);
    p_buffer = (UINT8*)(p_buf + 1) + p_buf->offset;

    ret = IUSB_WriteBlkMsgAsync((s32)usb.p_dev, usb.bulkEndpoint1, p_buf->len, p_buffer, uusb_WriteBulkDataCB, p_buf);

    if (ret < 0)
    {
        GKI_enqueue_head(&usb.bulk_q, p_buf);
    }
    else
    {
        GKI_disable();
        ++usb.at_0x38;
        GKI_enable();
    }
}

UINT16 UUSB_Write(UINT8 chan, void* p_data, UINT16 len, void* p_param)
{
    char* p_msg = lbl_803AF790;
    IPCResult ret = 0;
    UINT16 i;
    void* p_buffer;
    HC_BT_HDR* p_buf;

    if (usb.state != 2)
    {
        if (usb.trace != 0)
        {
            OSReport(p_msg + 0x8D0);
        }
        return 0;
    }

    if (usb.trace != 0)
    {
        OSReport(p_msg + 0x908, GKI_get_buf_size(p_param) - 8);
    }

    if (usb.trace != 0)
    {
        OSReport(p_msg + 0x928, chan, len);
    }

    for (i = 0; i < len; i++)
    {
        if (usb.trace != 0)
        {
            OSReport("%02x ", ((UINT8*)p_data)[i]);
        }
    }

    if (usb.trace != 0)
    {
        OSReport("\n");
    }

    switch (chan)
    {
    case 0:
        p_buf = GKI_getpoolbuf(usb.cmd_buffer_pool);

        if (p_buf == NULL)
        {
            if (usb.trace != 0)
            {
                OSReport(p_msg + 0x958);
            }
            return 0;
        }

        p_buffer = ROUND_UP_PTR((UINT8*)(p_buf + 1), 32);
        p_buf->len = len;
        p_buf->offset = (UINT16)((UINT8*)p_buffer - (UINT8*)(p_buf + 1));

        memcpy(p_buffer, p_data, len);

        if (usb.at_0x48 < 5 && usb.intr_q.count == 0)
        {
            ret = IUSB_WriteCtrlMsgAsync((s32)usb.p_dev, 0x20, 0, 0, 0, len, p_buffer, uusb_WriteCtrlDataCB, p_buf);
        }
        else
        {
            GKI_enqueue(&usb.intr_q, p_buf);
            if (usb.trace != 0)
            {
                OSReport(p_msg + 0x99C, usb.intr_q.count);
            }
            return 0;
        }

        if (ret != 0)
        {
            if (usb.trace != 0)
            {
                OSReport(p_msg + 0x9D0);
            }
            if (usb.trace != 0)
            {
                OSReport(p_msg + 0x9D0);
            }
            if (usb.trace != 0)
            {
                OSReport(p_msg + 0xA34, ret, usb.at_0x48);
            }
            if (ret != -0x16)
            {
                if (usb.trace != 0)
                {
                    OSReport(p_msg + 0xA90, ret, usb.at_0x38);
                }
            }
            if (ret == -0x8)
            {
                if (usb.trace != 0)
                {
                    OSReport(p_msg + 0xB00, ret, usb.at_0x38);
                }
            }
            if (usb.trace != 0)
            {
                OSReport(p_msg + 0x9D0);
            }
            if (usb.trace != 0)
            {
                OSReport(p_msg + 0x9D0);
            }
            GKI_freebuf(p_buf);
        }
        else
        {
            GKI_disable();
            ++usb.at_0x48;
            GKI_enable();
        }

        break;

    case 2:
        p_buf = GKI_getpoolbuf(usb.acl_buffer_pool);

        if (p_buf == NULL)
        {
            if (usb.trace != 0)
            {
                OSReport(p_msg + 0xB6C);
            }
            return 0;
        }

        p_buffer = ROUND_UP_PTR((UINT8*)(p_buf + 1), 32);
        p_buf->len = len;
        p_buf->offset = (UINT16)((UINT8*)p_buffer - (UINT8*)(p_buf + 1));

        memcpy(p_buffer, p_data, len);

        if (len > 0xBE)
        {
            if (usb.trace != 0)
            {
                OSReport(p_msg + 0xBB0);
            }
        }

        if (usb.at_0x38 < 5 && usb.bulk_q.count == 0)
        {
            ret = IUSB_WriteBlkMsgAsync((s32)usb.p_dev, usb.bulkEndpoint1, len, p_buffer, uusb_WriteBulkDataCB, p_buf);
        }
        else
        {
            GKI_enqueue(&usb.bulk_q, p_buf);
            if (usb.trace != 0)
            {
                OSReport(p_msg + 0xBDC, usb.bulk_q.count);
            }
            return 0;
        }

        if (ret != 0)
        {
            if (usb.trace != 0)
            {
                OSReport(p_msg + 0x9D0);
            }
            if (usb.trace != 0)
            {
                OSReport(p_msg + 0x9D0);
            }
            if (usb.trace != 0)
            {
                OSReport(p_msg + 0xC10, ret, usb.at_0x38);
            }
            if (ret != -0x16)
            {
                if (usb.trace != 0)
                {
                    OSReport(p_msg + 0xC6C, ret, usb.at_0x38);
                }
            }
            if (ret == -0x8)
            {
                if (usb.trace != 0)
                {
                    OSReport(p_msg + 0xCDC, ret, usb.at_0x38);
                }
            }
            if (usb.trace != 0)
            {
                OSReport(p_msg + 0x9D0);
            }
            if (usb.trace != 0)
            {
                OSReport(p_msg + 0x9D0);
            }
            GKI_freebuf(p_buf);
        }
        else
        {
            GKI_disable();
            ++usb.at_0x38;
            GKI_enable();
        }

        break;

    case 3:
        break;
    }

    return ret;
}
