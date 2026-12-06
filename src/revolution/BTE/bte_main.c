/******************************************************************************
 *
 *  Copyright (C) 2001-2012 Broadcom Corporation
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
 *  This file contains the BTE main task, the logging helpers and the
 *  Bluetooth device address helpers.
 *
 ******************************************************************************/

#include <stdio.h>
#include <stdarg.h>
#include "bt_types.h"
#include "gki.h"
#include <revolution/OS.h>
#include <revolution/OS/OSError.h>

#include "gap_api.h"
#include "gki_target.h"
#include "hidd_api.h"
#include "hidh_api.h"
#include "btu.h"
#include "port_api.h"

extern void LogMsg (UINT32 trace_set_mask, const char *fmt_str, ...);

enum
{
    BTE_MODE_SERIAL_APP,
    BTE_MODE_APPL,
    BTE_MODE_RESERVED,
    BTE_MODE_SAMPLE_APPS,
    BTE_MODE_DONGLE,
    BTE_MODE_APPL_PROTOCOL_TRACE,
    BTE_MODE_INVALID
};

#define BTE_LOG_BUF_SIZE 2000

UINT8 volatile bte_target_mode;

typedef void (*tBTE_APP_INFO_CBACK)(UINT8);

/* HCI serial transport interface */
typedef struct
{
    void (*init)(int, int, int); // at 0x0
    void (*open)(void*);        // at 0x4
    void (*close)(void);        // at 0x8
    void (*send)(BT_HDR*);      // at 0xC
} tHCISU_IF;

tHCISU_IF* p_hcisu_if;
void* p_hcisu_cfg;
tBTE_APP_INFO_CBACK* _bte_app_info;
OSAlarm _bte_alarm;

UINT8 btu_count;
UINT32 execute_btu;
UINT32 _btu_g_count;
UINT32 _btu_last_timer_tick;

void LogMsg(UINT32 trace_set_mask, char const* fmt_str, ...) {
    static char tmp[BTE_LOG_BUF_SIZE];

    va_list ap;

    va_start(ap, fmt_str);

    vsprintf(tmp, fmt_str, ap);
    sprintf(tmp, "%s\n", tmp);  // add newline

    OSReport(tmp);

    va_end(ap);

    (void)trace_set_mask;
}

void LogMsg_0(UINT32 trace_set_mask, char const* fmt_str) {
    if (bte_target_mode == BTE_MODE_SERIAL_APP)
        LogMsg(trace_set_mask, fmt_str);
}

void LogMsg_1(UINT32 trace_set_mask, char const* fmt_str, UINT32 p1) {
    if (bte_target_mode == BTE_MODE_SERIAL_APP)
        LogMsg(trace_set_mask, fmt_str, p1);
}

void LogMsg_2(UINT32 trace_set_mask, char const* fmt_str, UINT32 p1, UINT32 p2) {
    if (bte_target_mode == BTE_MODE_SERIAL_APP)
        LogMsg(trace_set_mask, fmt_str, p1, p2);
}

void LogMsg_3(UINT32 trace_set_mask, char const* fmt_str, UINT32 p1, UINT32 p2, UINT32 p3) {
    if (bte_target_mode == BTE_MODE_SERIAL_APP)
        LogMsg(trace_set_mask, fmt_str, p1, p2, p3);
}

void LogMsg_4(UINT32 trace_set_mask, char const* fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4) {
    if (bte_target_mode == BTE_MODE_SERIAL_APP)
        LogMsg(trace_set_mask, fmt_str, p1, p2, p3, p4);
}

void LogMsg_5(UINT32 trace_set_mask, char const* fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4, UINT32 p5) {
    if (bte_target_mode == BTE_MODE_SERIAL_APP)
        LogMsg(trace_set_mask, fmt_str, p1, p2, p3, p4, p5);
}

void LogMsg_6(UINT32 trace_set_mask, char const* fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4, UINT32 p5, UINT32 p6) {
    if (bte_target_mode == BTE_MODE_SERIAL_APP)
        LogMsg(trace_set_mask, fmt_str, p1, p2, p3, p4, p5, p6);
}

void bdcpy(BD_ADDR a, BD_ADDR const b)
{
	int i;

	for (i = BD_ADDR_LEN; i != 0; --i)
		*a++ = *b++;
}

int bdcmp(BD_ADDR const a, BD_ADDR const b)
{
	int i;

	for (i = BD_ADDR_LEN; i != 0; i--)
	{
		if (*a++ != *b++)
			return -1;
	}

	return 0;
}

void BTE_InitStack(void)
{
	RFCOMM_Init();
	GAP_Init();
	HID_DevInit();
	HID_HostInit();
}

void bta_ci_hci_msg_handler(void *p_data)
{
	BT_HDR *p_msg = p_data;

	GKI_send_msg(BTU_TASK, BTU_HCI_RCV_MBOX, p_msg);
}

void btu_start_timer (TIMER_LIST_ENT *p_tle, UINT16 type, UINT32 timeout)
{
    GKI_remove_from_timer_list (&btu_cb.timer_queue, p_tle);

    p_tle->event = type;
    p_tle->ticks = timeout;

    GKI_add_to_timer_list (&btu_cb.timer_queue, p_tle);
}

void btu_stop_timer (TIMER_LIST_ENT *p_tle)
{
    GKI_remove_from_timer_list (&btu_cb.timer_queue, p_tle);
}

void bte_hcisu_send(BT_HDR *p_msg, UINT16 event)
{
    p_msg->event = event;

    if (p_hcisu_if)
        (*p_hcisu_if->send)(p_msg);
    else
        GKI_freebuf(p_msg);
}

void bte_hcisu_task(UINT8 param)
{
    if (p_hcisu_if)
    {
        if (p_hcisu_if->init)
            (*p_hcisu_if->init)(2, 1, 0x800);

        if (p_hcisu_if->open)
            (*p_hcisu_if->open)(p_hcisu_cfg);
    }
}

void bte_hcisu_close(void);

void BTA_CleanUp(tBTE_APP_INFO_CBACK *p_cb)
{
    _bte_app_info = p_cb;

    OSCancelAlarm(&_bte_alarm);
    bte_hcisu_close();

    GKI_shutdown();
}

void bte_hcisu_close(void)
{
    if (p_hcisu_if)
    {
        if (p_hcisu_if->close)
            (*p_hcisu_if->close)();
    }
}

void bta_usb_close_evt(INT8 param)
{
    tBTE_APP_INFO_CBACK* p_cb = _bte_app_info;

    if (p_cb)
    {
        if (param >= 0)
            (*p_cb)(0);
        else
            (*p_cb)(1);
    }
}

void btu_task_init(void)
{
    btu_count = 1;
    execute_btu = 1;
    _btu_g_count = 0;
    _btu_last_timer_tick = 0;

    btu_init_core();
    BTE_InitStack();
    bta_sys_init();
}

extern char lbl_8046BC60[];

typedef void (tUSER_TIMEOUT_FUNC)(TIMER_LIST_ENT* p_tle);

extern void btm_dev_timeout(TIMER_LIST_ENT* p_tle);
extern void btm_acl_timeout(TIMER_LIST_ENT* p_tle);
extern void btm_discovery_timeout(void);
extern void btm_inq_rmt_name_failed(void);
extern void l2c_process_timeout(TIMER_LIST_ENT* p_tle);
extern void sdp_conn_timeout(void* p_cb);
extern void rfcomm_process_timeout(TIMER_LIST_ENT* p_tle);
extern void hidh_proc_repage_timeout(TIMER_LIST_ENT* p_tle);
extern void bta_sys_event(BT_HDR* p_msg);
extern void bta_sys_timer_update(void);
extern void l2c_rcv_acl_data(BT_HDR* p_msg);
extern void l2c_link_segments_xmitted(BT_HDR* p_msg);
extern void btm_route_sco_data(BT_HDR* p_msg);

void btu_task_msg_handler(void* p_param)
{
    UINT16 event;
    BT_HDR* p_msg;
    UINT8 i;
    UINT16 mask;
    BOOLEAN handled;
    BOOLEAN idle = FALSE;

    OSGetTime();
    _btu_g_count++;

    GKI_disable();

    if (execute_btu) {
        execute_btu = 0;
        btu_count = 1;
    } else {
        btu_count++;
        GKI_enable();
        return;
    }

    GKI_enable();

    event = TASK_MBOX_0_EVT_MASK | TASK_MBOX_2_EVT_MASK;

    if (_btu_g_count > _btu_last_timer_tick + 500) {
        _btu_last_timer_tick = _btu_g_count;
        event |= TIMER_0_EVT_MASK | TIMER_1_EVT_MASK;
    }

    while (!idle) {
        idle = TRUE;

        if (event & TASK_MBOX_0_EVT_MASK) {
            while ((p_msg = (BT_HDR*)GKI_read_mbox(BTU_HCI_RCV_MBOX)) != NULL) {
                idle = FALSE;

                switch (p_msg->event & BT_EVT_MASK) {
                case BT_EVT_TO_BTU_HCI_ACL:
                    l2c_rcv_acl_data(p_msg);
                    break;

                case BT_EVT_TO_BTU_L2C_SEG_XMIT:
                    l2c_link_segments_xmitted(p_msg);
                    break;

                case BT_EVT_TO_BTU_HCI_SCO:
                    btm_route_sco_data(p_msg);
                    break;

                case BT_EVT_TO_BTU_HCI_EVT:
                    btu_hcif_process_event(p_msg);
                    GKI_freebuf(p_msg);
                    break;

                case BT_EVT_TO_BTU_HCI_CMD:
                    btu_hcif_send_cmd(p_msg);
                    break;

                default:
                    i = 0;
                    mask = (UINT16)(p_msg->event & BT_EVT_MASK);
                    handled = FALSE;

                    for (; !handled && i < BTU_MAX_REG_EVENT; i++) {
                        if (btu_cb.event_reg[i].event_cb == NULL)
                            continue;

                        if (mask == btu_cb.event_reg[i].event_range) {
                            if (btu_cb.event_reg[i].event_cb) {
                                btu_cb.event_reg[i].event_cb(p_msg);
                                handled = TRUE;
                            }
                        }
                    }

                    if (handled == FALSE)
                        GKI_freebuf(p_msg);

                    break;
                }
            }
        }

        if (event & TIMER_0_EVT_MASK) {
            TIMER_LIST_ENT* p_tle;

            GKI_update_timer_list(&btu_cb.timer_queue, 1);
            event = (UINT16)(event & ~TIMER_0_EVT_MASK);

            while ((btu_cb.timer_queue.p_first) && (!btu_cb.timer_queue.p_first->ticks)) {
                idle = FALSE;
                p_tle = btu_cb.timer_queue.p_first;
                GKI_remove_from_timer_list(&btu_cb.timer_queue, p_tle);

                switch (p_tle->event) {
                case BTU_TTYPE_BTM_DEV_CTL:
                    btm_dev_timeout(p_tle);
                    break;

                case BTU_TTYPE_BTM_ACL:
                    btm_acl_timeout(p_tle);
                    break;

                case BTU_TTYPE_L2CAP_LINK:
                case BTU_TTYPE_L2CAP_CHNL:
                case BTU_TTYPE_L2CAP_HOLD:
                    l2c_process_timeout(p_tle);
                    break;

                case BTU_TTYPE_SDP:
                    sdp_conn_timeout((void*)p_tle->param);
                    break;

                case BTU_TTYPE_BTM_RMT_NAME:
                    btm_inq_rmt_name_failed();
                    break;

                case 8:
                    btm_discovery_timeout();
                    break;

                case BTU_TTYPE_RFCOMM_MFC:
                case BTU_TTYPE_RFCOMM_PORT:
                    rfcomm_process_timeout(p_tle);
                    break;

                case BTU_TTYPE_BTU_CMD_CMPL:
                    btu_hcif_cmd_timeout();
                    break;

                case BTU_TTYPE_HID_HOST_REPAGE_TO:
                    hidh_proc_repage_timeout(p_tle);
                    break;

                case BTU_TTYPE_USER_FUNC: {
                    tUSER_TIMEOUT_FUNC* p_uf = (tUSER_TIMEOUT_FUNC*)p_tle->param;
                    (*p_uf)(p_tle);
                    break;
                }

                default:
                    i = 0;
                    handled = FALSE;

                    for (; !handled && i < BTU_MAX_REG_TIMER; i++) {
                        if (btu_cb.timer_reg[i].timer_cb == NULL)
                            continue;

                        if (btu_cb.timer_reg[i].p_tle == p_tle) {
                            btu_cb.timer_reg[i].timer_cb(p_tle);
                            handled = TRUE;
                        }
                    }

                    break;
                }
            }
        }

        if (event & TASK_MBOX_2_EVT_MASK) {
            while ((p_msg = (BT_HDR*)GKI_read_mbox(TASK_MBOX_2)) != NULL) {
                idle = FALSE;
                bta_sys_event(p_msg);
            }
        }

        if (event & TIMER_1_EVT_MASK) {
            event = (UINT16)(event & ~TIMER_1_EVT_MASK);
            bta_sys_timer_update();
        }

        if (event & EVENT_MASK(APPL_EVT_7))
            break;
    }

    execute_btu = 1;
}

void BTUInterruptHandler(OSAlarm* p_alarm, OSContext* p_ctx)
{
    OSSwitchFiber((void*)btu_task_msg_handler, (void*)(lbl_8046BC60 + 0x1000));
}

extern tHCISU_IF hcisu_h2;
extern UINT32 bte_hcisu_h2_cfg;
extern UINT32 wait4hci;
extern BOOLEAN BTA_DmIsDeviceUp(void);

UINT32 BTA_Init(void)
{
    _bte_app_info = NULL;

    GKI_init();
    GKI_enable();
    BTE_Init();

    p_hcisu_cfg = &bte_hcisu_h2_cfg;
    p_hcisu_if = &hcisu_h2;
    bte_hcisu_task(0);

    while (wait4hci)
        GKI_delay(100);

    btu_task_init();

    OSCreateAlarm(&_bte_alarm);
    OSSetPeriodicAlarm(&_bte_alarm, OSGetTime(), OS_MSEC_TO_TICKS(2), BTUInterruptHandler);

    GKI_run(0);

    while (!BTA_DmIsDeviceUp())
        GKI_delay(2000);

    return 0;
}
