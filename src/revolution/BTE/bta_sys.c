/******************************************************************************
 *
 *  NOTICE OF CHANGES
 *  2024/03/26:
 *      - Added #defines for RVL target
 *      - Modify bta_sys_init to match RVL version
 *      - Modify bta_sys_event to match RVL version
 *      - Modify bta_sys_register to match RVL version
 *      - Modify bta_sys_disable to match RVL version
 *
 *  Compile with REVOLUTION defined to include these changes.
 *
 ******************************************************************************/

/******************************************************************************
 *
 *  Copyright (C) 2003-2012 Broadcom Corporation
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
 *  This file contains the BTA system manager entry points, its protocol
 *  timer and the small utilities the BTA layers share.
 *
 ******************************************************************************/

#include "bt_target.h"
#include "bt_trace.h"
#include "bt_types.h"
#include "data_types.h"

#include "btm_api.h"
#include "bta_api.h"
#include "bta_sys.h"
#include "bta_sys_int.h"
#include "bta_dm_int.h"
#include "gki.h"
#include "gki_target.h"
#include "ptim.h"

#include <stddef.h>
#include <string.h>

/* GKI task mailbox event for BTA. */
#ifndef BTA_MBOX_EVT
#define BTA_MBOX_EVT                TASK_MBOX_2_EVT_MASK
#endif

/* GKI task mailbox for BTA. */
#ifndef BTA_MBOX
#define BTA_MBOX                    TASK_MBOX_2
#endif

/* GKI timer id used for protocol timer for BTA. */
#ifndef BTA_TIMER
#define BTA_TIMER                   TIMER_1
#endif

/* protocol timer update period, in milliseconds */
#ifndef BTA_SYS_TIMER_PERIOD
#define BTA_SYS_TIMER_PERIOD        1000
#endif

/* bta_sys_cfg and p_bta_sys_cfg are defined by other units of the library. */
extern const tBTA_SYS_CFG bta_sys_cfg;
extern tBTA_SYS_CFG *p_bta_sys_cfg;

/* system manager control block definition */
#if BTA_DYNAMIC_MEMORY == FALSE
tBTA_SYS_CB bta_sys_cb;
#endif

/* trace level */

#ifdef REVOLUTION
UINT8 appl_trace_level = BT_TRACE_LEVEL_NONE;
#else
/* TODO Bluedroid - Hard-coded trace levels -  Needs to be configurable */
UINT8 appl_trace_level = BT_TRACE_LEVEL_DEBUG; //APPL_INITIAL_TRACE_LEVEL;
#endif

/*******************************************************************************
**
** Function         bta_sys_rm_register
**
** Description      Called by BTA DM to register the connection manager
**                  callback.
**
** Returns          void
**
*******************************************************************************/
void bta_sys_rm_register(tBTA_SYS_CONN_CBACK *p_cback)
{
    bta_sys_cb.prm_cb = p_cback;
}

/*******************************************************************************
**
** Function         bta_sys_compress_register
**
** Description      Called by BTA DM to register the compression callback.
**
** Returns          void
**
*******************************************************************************/
void bta_sys_compress_register(tBTA_SYS_CONN_CBACK *p_cback)
{
    bta_sys_cb.compress_cb = p_cback;
}

/*******************************************************************************
**
** Function         bta_sys_pm_register
**
** Description      Called by BTA DM to register the power manager callback.
**
** Returns          void
**
*******************************************************************************/
void bta_sys_pm_register(tBTA_SYS_CONN_CBACK *p_cback)
{
    bta_sys_cb.ppm_cb = p_cback;
}

/*******************************************************************************
**
** Function         bta_sys_conn_open
**
** Description      Called when a connection to a peer is opened.
**
** Returns          void
**
*******************************************************************************/
void bta_sys_conn_open(UINT8 id, UINT8 app_id, BD_ADDR peer_addr)
{
    if (bta_sys_cb.prm_cb)
    {
        (*bta_sys_cb.prm_cb)(BTA_SYS_CONN_OPEN, id, app_id, peer_addr);
    }

    if (bta_sys_cb.ppm_cb)
    {
        (*bta_sys_cb.ppm_cb)(BTA_SYS_CONN_OPEN, id, app_id, peer_addr);
    }

    if (bta_sys_cb.compress_cb)
    {
        (*bta_sys_cb.compress_cb)(BTA_SYS_CONN_OPEN, id, app_id, peer_addr);
    }
}

/*******************************************************************************
**
** Function         bta_sys_conn_close
**
** Description      Called when a connection to a peer is closed.
**
** Returns          void
**
*******************************************************************************/
void bta_sys_conn_close(UINT8 id, UINT8 app_id, BD_ADDR peer_addr)
{
    if (bta_sys_cb.prm_cb)
    {
        (*bta_sys_cb.prm_cb)(BTA_SYS_CONN_CLOSE, id, app_id, peer_addr);
    }

    if (bta_sys_cb.ppm_cb)
    {
        (*bta_sys_cb.ppm_cb)(BTA_SYS_CONN_CLOSE, id, app_id, peer_addr);
    }

    if (bta_sys_cb.compress_cb)
    {
        (*bta_sys_cb.compress_cb)(BTA_SYS_CONN_CLOSE, id, app_id, peer_addr);
    }
}

/*******************************************************************************
**
** Function         bta_sys_sco_close
**
** Description      Called when a SCO connection to a peer is closed.
**
** Returns          void
**
*******************************************************************************/
void bta_sys_sco_close(UINT8 id, UINT8 app_id, BD_ADDR peer_addr)
{
    if (bta_sys_cb.ppm_cb)
    {
        (*bta_sys_cb.ppm_cb)(BTA_SYS_SCO_CLOSE, id, app_id, peer_addr);
    }
}

/*******************************************************************************
**
** Function         bta_sys_idle
**
** Description      Called when a connection becomes idle.
**
** Returns          void
**
*******************************************************************************/
void bta_sys_idle(UINT8 id, UINT8 app_id, BD_ADDR peer_addr)
{
    if (bta_sys_cb.ppm_cb)
    {
        (*bta_sys_cb.ppm_cb)(BTA_SYS_CONN_IDLE, id, app_id, peer_addr);
    }
}

/*******************************************************************************
**
** Function         bta_sys_busy
**
** Description      Called when a connection becomes busy.
**
** Returns          void
**
*******************************************************************************/
void bta_sys_busy(UINT8 id, UINT8 app_id, BD_ADDR peer_addr)
{
    if (bta_sys_cb.ppm_cb)
    {
        (*bta_sys_cb.ppm_cb)(BTA_SYS_CONN_BUSY, id, app_id, peer_addr);
    }
}

/*******************************************************************************
**
** Function         bta_sys_init
**
** Description      BTA initialization; called from main().
**
** Returns          void
**
*******************************************************************************/
void bta_sys_init(void)
{
    memset(&bta_sys_cb, 0, sizeof bta_sys_cb);

    ptim_init(&bta_sys_cb.ptim_cb, BTA_SYS_TIMER_PERIOD, p_bta_sys_cfg->timer);

    bta_sys_cb.task_id = GKI_get_taskid();

    appl_trace_level = p_bta_sys_cfg->trace_level;
}

/*******************************************************************************
**
** Function         bta_sys_event
**
** Description      BTA event handler; called from task event handler.
**
** Returns          void
**
*******************************************************************************/
void bta_sys_event(BT_HDR *p_msg)
{
    UINT8 id;
    BOOLEAN freebuf = TRUE;

    APPL_TRACE_EVENT1("BTA got event 0x%x", p_msg->event);

    /* get subsystem id from event */
    id = (UINT8) (p_msg->event >> 8);

    /* verify id and dispatch to subsystem */
    if (bta_sys_cb.events_disabled)
    {
        if (p_msg->event == BTA_DM_API_DISABLE_EVT)
        {
            bta_dm_immediate_disable();
        }

        GKI_freebuf(p_msg);
        return;
    }

    if (id < BTA_ID_MAX && bta_sys_cb.reg[id])
    {
        freebuf = (*bta_sys_cb.reg[id]->evt_hdlr)(p_msg);
    }
    else
    {
        APPL_TRACE_WARNING1("BTA got unregistered event id %d", id);
    }

    if (freebuf)
    {
        GKI_freebuf(p_msg);
    }
}

/*******************************************************************************
**
** Function         bta_sys_timer_update
**
** Description      Process any timer expires.
**
** Returns          void
**
*******************************************************************************/
void bta_sys_timer_update(void)
{
    if (!bta_sys_cb.timers_disabled)
    {
        ptim_timer_update(&bta_sys_cb.ptim_cb);
    }
}

/*******************************************************************************
**
** Function         bta_sys_register
**
** Description      Called by other BTA subsystems to register their event
**                  handler.
**
** Returns          void
**
*******************************************************************************/
void bta_sys_register(UINT8 id, tBTA_SYS_REG const *p_reg)
{
    bta_sys_cb.reg[id] = (tBTA_SYS_REG *) p_reg;
}

/*******************************************************************************
**
** Function         bta_sys_sendmsg
**
** Description      Send a message to BTA.
**
** Returns          void
**
*******************************************************************************/
void bta_sys_sendmsg(void *p_msg)
{
    GKI_send_msg(bta_sys_cb.task_id, p_bta_sys_cfg->mbox, p_msg);
}

/*******************************************************************************
**
** Function         bta_sys_start_timer
**
** Description      Start a protocol timer for the specified amount of time
**                  in milliseconds.
**
** Returns          void
**
*******************************************************************************/
void bta_sys_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, INT32 timeout)
{
    ptim_start_timer(&bta_sys_cb.ptim_cb, p_tle, type, timeout);
}

/*******************************************************************************
**
** Function         bta_sys_stop_timer
**
** Description      Stop a BTA timer.
**
** Returns          void
**
*******************************************************************************/
void bta_sys_stop_timer(TIMER_LIST_ENT *p_tle)
{
    ptim_stop_timer(&bta_sys_cb.ptim_cb, p_tle);
}

/*******************************************************************************
**
** Function         bta_sys_disable
**
** Description      For each registered subsystem execute its disable function.
**
** Returns          void
**
*******************************************************************************/
void bta_sys_disable(void)
{
    int i;

    for (i = 0; i < BTA_ID_MAX; ++i)
    {
        if (bta_sys_cb.reg[i] && bta_sys_cb.reg[i]->disable)
        {
            (*bta_sys_cb.reg[i]->disable)();
        }
    }
}

/*******************************************************************************
**
** Function         bta_sys_set_trace_level
**
** Description      Set trace level for BTA.
**
** Returns          void
**
*******************************************************************************/
void bta_sys_set_trace_level(UINT8 level)
{
    appl_trace_level = level;
}

/*******************************************************************************
**
** Function         ptim_init
**
** Description      Initialize the timer list and its period and timer id.
**
** Returns          void
**
*******************************************************************************/
void ptim_init(tPTIM_CB *p_cb, UINT16 period, UINT8 timer_id)
{
    GKI_init_timer_list(&p_cb->timer_queue);
    p_cb->period = period;
    p_cb->timer_id = timer_id;
}

/*******************************************************************************
**
** Function         ptim_timer_update
**
** Description      Update the timer list, firing every expired timer.
**
** Returns          void
**
*******************************************************************************/
void ptim_timer_update(tPTIM_CB *p_cb)
{
    TIMER_LIST_ENT *p_tle;
    BT_HDR *p_msg;

    GKI_update_timer_list(&p_cb->timer_queue, p_cb->period);

    while (p_cb->timer_queue.p_first && p_cb->timer_queue.p_first->ticks <= 0)
    {
        p_tle = p_cb->timer_queue.p_first;
        GKI_remove_from_timer_list(&p_cb->timer_queue, p_tle);

        if (p_tle->p_cback)
        {
            (*p_tle->p_cback)(p_tle);
        }
        else if (p_tle->event && (p_msg = GKI_getbuf(sizeof *p_msg)) != NULL)
        {
            p_msg->event = p_tle->event;
            bta_sys_sendmsg(p_msg);
        }
    }

    if (!p_cb->timer_queue.p_first)
    {
        GKI_stop_timer(p_cb->timer_id);
    }
}

/*******************************************************************************
**
** Function         ptim_start_timer
**
** Description      Start a timer in the timer list.
**
** Returns          void
**
*******************************************************************************/
void ptim_start_timer(tPTIM_CB *p_cb, TIMER_LIST_ENT *p_tle, UINT16 type, INT32 timeout)
{
    if (!p_cb->timer_queue.p_first)
    {
        GKI_start_timer(p_cb->timer_id, GKI_MS_TO_TICKS(p_cb->period), TRUE);
    }

    GKI_remove_from_timer_list(&p_cb->timer_queue, p_tle);

    p_tle->event = type;
    p_tle->ticks = timeout;

    GKI_add_to_timer_list(&p_cb->timer_queue, p_tle);
}

/*******************************************************************************
**
** Function         ptim_stop_timer
**
** Description      Stop a timer in the timer list.
**
** Returns          void
**
*******************************************************************************/
void ptim_stop_timer(tPTIM_CB *p_cb, TIMER_LIST_ENT *p_tle)
{
    GKI_remove_from_timer_list(&p_cb->timer_queue, p_tle);

    if (!p_cb->timer_queue.p_first)
    {
        GKI_stop_timer(p_cb->timer_id);
    }
}

/*******************************************************************************
**
** Function         utl_freebuf
**
** Description      This function calls GKI_freebuf to free the buffer passed
**                  in, if buffer pointer is not NULL, and also initializes
**                  buffer pointer to NULL.
**
** Returns          Nothing.
**
*******************************************************************************/
void utl_freebuf(void **p)
{
    if (*p)
    {
        GKI_freebuf(*p);
        *p = NULL;
    }
}
