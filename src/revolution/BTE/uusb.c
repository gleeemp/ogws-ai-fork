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
#include <revolution/IPC.h>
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

UINT32 __ntd_pid;
UINT32 __ntd_vid;
UINT8 __ntd_pid_vid_specified;
UINT32 __ntd_ohci_init_flag;
UINT32 __ntd_ohci;
UINT8 uusb_g_trace_state_initialized;
UINT8 uusb_g_usb_devid_found;

#define UUSB_STACK_SIZE 0x1000

UINT8 __uusb_ppc_stack1[UUSB_STACK_SIZE] ALIGN(32);
UINT8 __uusb_ppc_stack2[UUSB_STACK_SIZE] ALIGN(32);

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

void uusb_ReleaseCmdBufferPool(void);
void uusb_ReleaseAclBufferPool(void);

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

void uusb_ReadIntrDataCB(IPCResult result, void* p_data)
{
    UINT32 len = 0;
    int i;
    UINT8* p_bytes;
    void* p_buffer;
    HC_BT_HDR* p_buf = p_data;

    if (usb.trace != 0)
    {
        OSReport("HCISU_LOG: uusb_ReadIntrDataCB called\n");
    }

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

    if (p_buf == (HC_BT_HDR*)NULL)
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

    len = sizeof(HC_BT_HDR) + p_buf->len + p_buf->offset;
    len = (len >> 2 << 2) + 4;
    memcpy(p_buffer, p_buf, len);

    if (usb.trace != 0)
    {
        OSReport("HCISU_LOG: uusb_ReadIntrDataCB: len(%d) offset (%d) cp_len(%d) data = ",
                 ((BT_HDR*)p_buffer)->len, ((BT_HDR*)p_buffer)->offset, len);
    }

    p_bytes = (UINT8*)p_buffer + ((BT_HDR*)p_buffer)->offset + sizeof(BT_HDR);
    for (i = 0; i < result; i++)
    {
        if (usb.trace != 0)
        {
            OSReport("%02x ", p_bytes[i]);
        }
    }

    if (usb.trace != 0)
    {
        OSReport("\n");
    }

    OSSwitchFiberEx((UINT32)p_buffer, 0, 0, 0, (void*)bta_ci_hci_msg_handler, (void*)(__uusb_ppc_stack1 + UUSB_STACK_SIZE));

    GKI_freebuf(p_buf);
    p_buf = NULL;

end:
    uusb_issue_intr_read();
}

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
    for (i = 0; i < ((BT_HDR*)p_buffer)->len; i++)
    {
        if (usb.trace != 0)
        {
            OSReport("%02x ", p_bytes[i]);
        }
    }

    if (usb.trace != 0)
    {
        OSReport("\n");
    }

    p_buffer = l2cap_link_chk_pkt_start((BT_HDR*)p_buffer);

    if (p_buffer != (void*)NULL && l2cap_link_chk_pkt_end())
    {
        OSSwitchFiberEx((UINT32)p_buffer, 0, 0, 0, (void*)bta_ci_hci_msg_handler, (void*)(__uusb_ppc_stack2 + UUSB_STACK_SIZE));
        p_buffer = NULL;
    }

    GKI_freebuf(p_buf);
    p_buf = NULL;

end:
    uusb_issue_bulk_read();
}

void uusb_issue_bulk_read(void)
{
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
            OSReport("HCISU_ERR: ****\n* uusb_issue_bulk_read(): unable to get buffer - try again\n****\n");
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
            OSReport("HCISU_ERR: uusb_issue_bulk_read: IUSB_ReadBlkMsgAsync failed with err = %d\n", ret);
        }
        if (usb.trace != 0)
        {
            OSReport("HCISU_ERR: ****\n* uusb_issue_bulk_read: IUSB_ReadBlkMsgAsync failed with err = %d\n****\n", ret);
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

void uusb_issue_intr_read(void)
{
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
            OSReport("HCISU_ERR: ****\n* uusb_issue_intr_read(): unable to get buffer - try again\n****\n");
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
            OSReport("HCISU_ERR: IUSB_ReadIntrMsgAsync failed with err = %d\n", ret);
        }
        if (usb.trace != 0)
        {
            OSReport("HCISU_ERR: ****\n* uusb_issue_intr_read(): IUSB_ReadIntrMsgAsync failed with err = %d\n****\n", ret);
        }
        GKI_freebuf(p_buf);
    }

    usb.reading_intr_data = 1;
}

void uusb_WriteCtrlDataCB(IPCResult result, void* p_data)
{
    HC_BT_HDR* p_buf = NULL;
    UINT8* p_buffer;
    IPCResult ret;

    if (usb.trace != 0)
    {
        OSReport("HCISU_LOG: uusb_WriteCtrlDataCB called with err = %d\n", result);
    }

    if (result < 0)
    {
        if (usb.trace != 0)
        {
            OSReport("HCISU_ERR: uusb_WriteCtrlDataCB(): Got error (%d)\n", result);
        }
    }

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
        if (usb.trace != 0)
        {
            OSReport("HCISU_ERR: uusb_WriteCtrlDataCB(): error - unable to write data packet\n");
        }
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

    if (usb.trace != 0)
    {
        OSReport("HCISU_LOG: uusb_WriteBulkDataCB called with err = %d\n", result);
    }

    if (result < 0)
    {
        if (usb.trace != 0)
        {
            OSReport("HCISU_ERR: uusb_WriteBulkDataCB(): Got error (%d)\n", result);
        }
    }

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
        if (usb.trace != 0)
        {
            OSReport("HCISU_ERR: uusb_WriteBulkDataCB(): error - unable to write data packet\n");
        }
        GKI_enqueue_head(&usb.bulk_q, p_buf);
    }
    else
    {
        GKI_disable();
        ++usb.at_0x38;
        GKI_enable();
    }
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
            OSReport("HCISU_ERR: ERROR from IUSB_OpenDeviceIds (%d) : Device (vendor 0x%x product 0x%x) not found\n", fd, 0x57E, 0x305);
        }
        if (usb.trace != 0)
        {
            OSReport("HCISU_ERR: No suitable Bluetooth Device was found. Exiting...\n");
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
    memset(&usb, 0, sizeof usb);

    GKI_disable();
    usb.state = 5;
    GKI_enable();

    if (!uusb_g_trace_state_initialized)
    {
        usb.trace = 0;
        uusb_g_trace_state_initialized = 1;
    }

    if (IPCCltInit() != 0)
    {
        if (usb.trace != 0)
        {
            OSReport("HCISU_ERR: UUSB_Register: ERROR - failed IPCCltInit\n");
        }
        return;
    }

    if (IUSB_OpenLib() != 0)
    {
        if (usb.trace != 0)
        {
            OSReport("HCISU_ERR: UUSB_Register: ERROR - failed IUSB_OpenLib\n");
        }
        return;
    }

    usb.p_uusb_cfg = p_uusb;

    if (__ntd_pid_vid_specified == 1)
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

    if (uusb_get_devId(usb.vid, usb.pid) < 0)
    {
        if (usb.trace != 0)
        {
            OSReport("HCISU_ERR: UUSB_Register: Error returned from get_devId()\n");
        }
        return;
    }

    if (usb.trace != 0)
    {
        OSReport("HCISU_LOG: UUSB_Register: uusb_get_dev_id returned with usb.devId = %d\n", usb.p_dev);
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
        if (usb.trace != 0)
        {
            OSReport("HCISU_LOG: UUSB_Register: Unable to create memory pools\n");
        }
        return;
    }

    if (usb.trace != 0)
    {
        OSReport("HCISU_LOG: UUSB_Register: hci_cmd_usb_pool_id (%d) hci_acl_usb_pool_id(%d)\n", usb.cmd_buffer_pool, usb.acl_buffer_pool);
    }

    GKI_disable();
    usb.state = 4;
    GKI_enable();

    wait4hci = 1;
}

void UUSB_Open(void* p_uusb, tUUSB_CBACK* cback)
{

    if (usb.state != 4)
    {
        if (usb.trace != 0)
        {
            OSReport("HCISU_LOG: UUSB_Open: USB is not in registered state, unable to open\n");
        }
        return;
    }

    if (usb.cmd_buffer_pool == GKI_INVALID_POOL || usb.acl_buffer_pool == GKI_INVALID_POOL)
    {
        if (usb.trace != 0)
        {
            OSReport("HCISU_LOG: UUSB_Open: USB Buffer Pool's Invalid\n");
        }
        if (usb.trace != 0)
        {
            OSReport("HCISU_LOG: UUSB_Open: hci_cmd_usb_pool_id = %d\n", usb.cmd_buffer_pool);
        }
        if (usb.trace != 0)
        {
            OSReport("HCISU_LOG: UUSB_Open: hci_acl_usb_pool_id = %d\n", usb.acl_buffer_pool);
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

UINT16 UUSB_Read(UINT8 chan, void* p_buf, UINT16 len)
{
    return 0;
}

UINT16 UUSB_Write(UINT8 chan, void* p_data, UINT16 len, void* p_param)
{
    IPCResult ret = 0;
    UINT16 i;
    void* p_buffer;
    HC_BT_HDR* p_buf;

    if (usb.state != 2)
    {
        if (usb.trace != 0)
        {
            OSReport("HCISU_ERR: UUSB_Write: usb_state != UUSB_PPC_OPENED_ST\n");
        }
        return 0;
    }

    if (usb.trace != 0)
    {
        OSReport("HCISU_LOG: buffer size = %d\n", GKI_get_buf_size(p_param) - 8);
    }

    if (usb.trace != 0)
    {
        OSReport("HCISU_LOG: UUSB_Write: ep(%d) len(%d) data = ", chan, len);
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
                OSReport("HCISU_ERR: UUSB_Write: Unable to get buffer from hci_cmd_usb_pool\n");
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
                OSReport("HCISU_ERR: UUSB_WRITE(): Ctrl Queue count =  %d\n", usb.intr_q.count);
            }
            return 0;
        }

        if (ret != 0)
        {
            if (usb.trace != 0)
            {
                OSReport("HCISU_ERR: *************************************************************************************\n");
            }
            if (usb.trace != 0)
            {
                OSReport("HCISU_ERR: *************************************************************************************\n");
            }
            if (usb.trace != 0)
            {
                OSReport("HCISU_ERR: * UUSB_Write(): IUSB_WriteCtrlMsgAsync error...  (%d), writes outstanding (%d)\n", ret, usb.at_0x48);
            }
            if (ret != -0x16)
            {
                if (usb.trace != 0)
                {
                    OSReport("HCISU_ERR: * UUSB_Write(): IUSB_WriteCtrlMsgAsync error... IOS_ERROR_FAIL_ALLOC  (%d), writes outstanding (%d)\n", ret, usb.at_0x38);
                }
            }
            if (ret == -0x8)
            {
                if (usb.trace != 0)
                {
                    OSReport("HCISU_ERR: * UUSB_Write(): IUSB_WriteCtrlMsgAsync error... IOS_ERROR_QFULL  (%d), writes outstanding (%d)\n", ret, usb.at_0x38);
                }
            }
            if (usb.trace != 0)
            {
                OSReport("HCISU_ERR: *************************************************************************************\n");
            }
            if (usb.trace != 0)
            {
                OSReport("HCISU_ERR: *************************************************************************************\n");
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
                OSReport("HCISU_ERR: UUSB_Write: Unable to get buffer from hci_acl_usb_pool\n");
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
                OSReport("HCISU_ERR: UUSB_Write - writing mem data\n");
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
                OSReport("HCISU_ERR: UUSB_WRITE(): Bulk Queue count =  %d\n", usb.bulk_q.count);
            }
            return 0;
        }

        if (ret != 0)
        {
            if (usb.trace != 0)
            {
                OSReport("HCISU_ERR: *************************************************************************************\n");
            }
            if (usb.trace != 0)
            {
                OSReport("HCISU_ERR: *************************************************************************************\n");
            }
            if (usb.trace != 0)
            {
                OSReport("HCISU_ERR: * UUSB_Write(): IUSB_WriteBlkMsgAsync error...  (%d), writes outstanding (%d)\n", ret, usb.at_0x38);
            }
            if (ret != -0x16)
            {
                if (usb.trace != 0)
                {
                    OSReport("HCISU_ERR: * UUSB_Write(): IUSB_WriteBlkMsgAsync error... IOS_ERROR_FAIL_ALLOC  (%d), writes outstanding (%d)\n", ret, usb.at_0x38);
                }
            }
            if (ret == -0x8)
            {
                if (usb.trace != 0)
                {
                    OSReport("HCISU_ERR: * UUSB_Write(): IUSB_WriteBlkMsgAsync error... IOS_ERROR_QFULL  (%d), writes outstanding (%d)\n", ret, usb.at_0x38);
                }
            }
            if (usb.trace != 0)
            {
                OSReport("HCISU_ERR: *************************************************************************************\n");
            }
            if (usb.trace != 0)
            {
                OSReport("HCISU_ERR: *************************************************************************************\n");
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

void UUSB_Close(void)
{
    GKI_disable();
    usb.state = 0;
    GKI_enable();

    if (usb.bulk_q.count)
    {
        while (usb.bulk_q.count)
        {
            GKI_freebuf(GKI_dequeue(&usb.bulk_q));
        }
    }

    if (usb.intr_q.count)
    {
        while (usb.intr_q.count)
        {
            GKI_freebuf(GKI_dequeue(&usb.intr_q));
        }
    }

    IUSB_CloseDeviceAsync((s32)usb.p_dev, (USBCallback)uusb_CloseDeviceCB, NULL);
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
