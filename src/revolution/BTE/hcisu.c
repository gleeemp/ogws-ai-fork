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
 *  HCI USB transport (H2)
 *
 ******************************************************************************/

#include "gki.h"
#include "bt_types.h"

typedef struct
{
    UINT8 pad00[0x12];
    UINT16 hdr_len;     // at 0x12
    UINT8 pad14[6];
    UINT8 state;        // at 0x1A
    UINT8 pad1B;        // at 0x1B
    UINT8 pad1C;        // at 0x1C
    UINT8 pad1D;        // at 0x1D
    UINT8 opened;       // at 0x1E
    UINT8 usb_handle;   // at 0x1F
    UINT8 unk20;        // at 0x20
    UINT8 pad21[0x1F];
} tHCISU_CB;

static tHCISU_CB hcisu_cb;

extern void bta_usb_close_evt(INT8 event);
extern void UUSB_Close(void);
extern UINT16 UUSB_Open(void* p_cfg, void* p_cback);
extern UINT16 UUSB_Read(UINT8 chan, void* p_buf, UINT16 len);
extern void UUSB_Register(void* p_cfg);
extern void UUSB_Unregister(void);
extern UINT16 UUSB_Write(UINT8 chan, void* p_buf, UINT16 len, BT_HDR* p_msg);

extern int hcisu_h2_receive_msg(UINT16 len, tHCISU_CB* p_cb);
#include "btu.h"

#define MSG_HC_TO_STACK_L2C_SEG_XMIT   0x1900
#define MSG_STACK_TO_HC_HCI_ACL        0x2100
#define MSG_STACK_TO_HC_HCI_SCO        0x2200
#define MSG_STACK_TO_HC_HCI_CMD        0x2000

#define H4_TYPE_COMMAND         1
#define H4_TYPE_ACL_DATA        2
#define H4_TYPE_SCO_DATA        3
#define HCI_ACL_PREAMBLE_SIZE   4

void hcisu_h2_send_msg_now(tHCISU_CB *cb, BT_HDR *p_msg)
{
	UINT8 type = 0;
	UINT16 handle;
	UINT16 bytes_to_send;
	UINT8 *p = (UINT8 *)(p_msg + 1) + p_msg->offset;
	UINT16 bytes_sent;
	UINT8 num;

	if (p_msg->event == MSG_STACK_TO_HC_HCI_ACL)
	{
		type = H4_TYPE_ACL_DATA;
		num = 2;
	}
	else if (p_msg->event == MSG_STACK_TO_HC_HCI_SCO)
	{
		type = H4_TYPE_SCO_DATA;
		num = 3;
	}
	else if (p_msg->event == MSG_STACK_TO_HC_HCI_CMD)
	{
		type = H4_TYPE_COMMAND;
		num = 0;
	}

	if (p_msg->event == MSG_STACK_TO_HC_HCI_ACL
	    && p_msg->len > btu_cb.hcit_acl_pkt_size)
	{
		handle = p[0] + ((p[1] << 8) & 0xFF00);
		p += 2;

		handle = (handle & 0xcfff) | 0x1000;

		while (p_msg->len > btu_cb.hcit_acl_pkt_size)
		{
			bytes_to_send = btu_cb.hcit_acl_pkt_size;
			bytes_sent = UUSB_Write(num, p, bytes_to_send, p_msg);

			p_msg->offset += btu_cb.hcit_acl_data_size;
			p_msg->len -= btu_cb.hcit_acl_data_size;

			p = (UINT8 *)(p_msg + 1) + p_msg->offset;

			UINT16_TO_STREAM(p, handle);

			if (p_msg->len > btu_cb.hcit_acl_pkt_size)
			{
				UINT16_TO_STREAM(p, btu_cb.hcit_acl_data_size);
			}
			else
			{
				UINT16_TO_STREAM(p, p_msg->len - HCI_ACL_PREAMBLE_SIZE);
			}

			if (p_msg->layer_specific)
			{
				if (--p_msg->layer_specific == 0)
				{
					p_msg->event = MSG_HC_TO_STACK_L2C_SEG_XMIT;

					GKI_send_msg(hcisu_cb.usb_handle, 0, p_msg);

					return;
				}
			}
		}
	}

	bytes_to_send = p_msg->len;
	bytes_sent = UUSB_Write(num, p, bytes_to_send, p_msg);

	GKI_freebuf(p_msg);

	(void)cb;
}


static void hcisu_h2_usb_cback(UINT8 status, UINT8 event)
{
    switch (status)
    {
    case 0:
        break;
    case 4:
        bta_usb_close_evt((INT8)event);
        break;
    }
}

void hcisu_h2_init(UINT8 usb_handle, UINT8 unk20, UINT16 hdr_len)
{
    hcisu_cb.opened = 0;
    hcisu_cb.state = 0;
    hcisu_cb.pad1B = 0;
    hcisu_cb.pad1C = 0;
    hcisu_cb.usb_handle = usb_handle;
    hcisu_cb.unk20 = unk20;
    hcisu_cb.hdr_len = hdr_len;
}

UINT16 hcisu_h2_open(UINT16* p_cfg)
{
    struct
    {
        UINT16 unk0;
        UINT16 unk2;
        UINT16 max_packet;
        UINT16 unk6;
        UINT16 usb_handle;
        UINT8 unkA;
        UINT8 unkB;
    } cfg;

    cfg.unkB = 0;
    cfg.max_packet = p_cfg[0];
    cfg.unk6 = p_cfg[1];
    cfg.usb_handle = hcisu_cb.usb_handle;
    hcisu_cb.opened = 2;

    UUSB_Register(&cfg);
    UUSB_Open(&cfg, hcisu_h2_usb_cback);

    return 1;
}

void hcisu_h2_close(void)
{
    hcisu_cb.opened = 0;
    UUSB_Close();
    UUSB_Unregister();
}

UINT16 hcisu_h2_send(BT_HDR* p_msg)
{
    hcisu_h2_send_msg_now(&hcisu_cb, p_msg);
    return 1;
}

UINT16 hcisu_h2_handle_event(UINT16 event)
{
    hcisu_h2_receive_msg((UINT16)(event - 8 - hcisu_cb.hdr_len), &hcisu_cb);
    return 0;
}

UINT32 __ntd_get_allocated_mem_size(void)
{
    return 0x14A78;
}
