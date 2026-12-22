
/******************************************************************************
 *
 *  This file contains the power management action functions and the device
 *  manager state machine handlers.
 *
 ******************************************************************************/

#include "gki.h"
#include "bt_types.h"

#include "bd.h"
#include "bta_api.h"
#include "bta_sys.h"
#include "bta_dm_int.h"
#include "btm_api.h"
#include "hcidefs.h"

#include <string.h>

/* type for action functions */
typedef void (*tBTA_DM_ACTION)(tBTA_DM_MSG* p_data);

#define BTA_DM_NUM_ACTIONS 2
#define BTA_DM_ST_IGNORE 0x0D
#define BTA_DM_NUM_COLS 3

#define BTA_DM_SEARCH_NUM_COLS 3
#define BTA_DM_SEARCH_NEXT_STATE_INDEX 2
#define BTA_DM_SEARCH_NUM_ACTIONS 2

tBTA_DM_SEARCH_CB bta_dm_search_cb;
tBTA_DM_CB bta_dm_cb;

/* action function list */
const tBTA_DM_ACTION bta_dm_action[] =
{
    bta_dm_enable,             /* 0 */
    bta_dm_disable,            /* 1 */
    bta_dm_set_dev_name,       /* 2 */
    bta_dm_set_visibility,     /* 3 */
    bta_dm_bond,               /* 4 */
    bta_dm_pin_reply,          /* 5 */
    bta_dm_auth_reply,         /* 6 */
    bta_dm_signal_strength,    /* 7 */
    bta_dm_acl_change,         /* 8 */
    bta_dm_pm_btm_status,      /* 9 */
    bta_dm_pm_timer,           /* 10 */
    bta_dm_keep_acl,           /* 11 */
    bta_dm_send_hci_reset,     /* 12 */
};

/* state table: action 1, action 2, next state */
const UINT8 bta_dm_st_table[][BTA_DM_NUM_COLS] =
{
/* ENABLE          */ {0, BTA_DM_ST_IGNORE, 0},
/* DISABLE         */ {1, BTA_DM_ST_IGNORE, 0},
/* SET_NAME        */ {2, BTA_DM_ST_IGNORE, 0},
/* SET_VISIBILITY  */ {3, BTA_DM_ST_IGNORE, 0},
/* BOND            */ {7, BTA_DM_ST_IGNORE, 0},
/* ACL_CHANGE      */ {8, BTA_DM_ST_IGNORE, 0},
/* AUTH_REPLY      */ {4, BTA_DM_ST_IGNORE, 0},
/* PIN_REPLY       */ {5, BTA_DM_ST_IGNORE, 0},
/* SIG_STRENGTH    */ {6, BTA_DM_ST_IGNORE, 0},
/* PM_BTM_STATUS   */ {9, BTA_DM_ST_IGNORE, 0},
/* PM_TIMER        */ {10, BTA_DM_ST_IGNORE, 0},
/* KEEP_ACL_LINKS  */ {11, BTA_DM_ST_IGNORE, 0},
/* RESET_HCI       */ {12, BTA_DM_ST_IGNORE, 0},
};

/* search state machine action list */
enum
{
    BTA_DM_API_SEARCH,
    BTA_DM_API_SEARCH_CANCEL,
    BTA_DM_API_DISCOVER,
    BTA_DM_INQUIRY_CMPL,
    BTA_DM_REMT_NAME,
    BTA_DM_SDP_RESULT,
    BTA_DM_SEARCH_CMPL,
    BTA_DM_FREE_SDP_DB,
    BTA_DM_DISC_RESULT,
    BTA_DM_SEARCH_RESULT,
    BTA_DM_QUEUE_SEARCH,
    BTA_DM_QUEUE_DISC,
    BTA_DM_SEARCH_CLEAR_QUEUE,
    BTA_DM_SEARCH_CANCEL_CMPL,
    BTA_DM_SEARCH_CANCEL_NOTIFY,
    BTA_DM_SEARCH_CANCEL_TRANSAC_CMPL,
    BTA_DM_DISC_RMT_NAME,
    BTA_DM_CANCEL_RMT_NAME,
    BTA_DM_SEARCH_IGNORE
};

/* action function list */
const tBTA_DM_ACTION bta_dm_search_action[] =
{
    bta_dm_search_start,
    bta_dm_search_cancel,
    bta_dm_discover,
    bta_dm_inq_cmpl,
    bta_dm_rmt_name,
    bta_dm_sdp_result,
    bta_dm_search_cmpl,
    bta_dm_free_sdp_db,
    bta_dm_disc_result,
    bta_dm_search_result,
    bta_dm_queue_search,
    bta_dm_queue_disc,
    bta_dm_search_clear_queue,
    bta_dm_search_cancel_cmpl,
    bta_dm_search_cancel_notify,
    bta_dm_search_cancel_transac_cmpl,
    bta_dm_disc_rmt_name,
    bta_dm_cancel_rmt_name,
};

const UINT8 bta_dm_search_idle_st_table[][BTA_DM_SEARCH_NUM_COLS] =
{

/* Event                        Action 1                            Action 2                    Next State */
/* API_SEARCH */            {BTA_DM_API_SEARCH,                BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_ACTIVE},
/* API_SEARCH_CANCEL */     {BTA_DM_SEARCH_CANCEL_NOTIFY,      BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_IDLE},
/* API_SEARCH_DISC */       {BTA_DM_API_DISCOVER,              BTA_DM_SEARCH_IGNORE,          BTA_DM_DISCOVER_ACTIVE},
/* INQUIRY_CMPL */          {BTA_DM_SEARCH_IGNORE,             BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_IDLE},
/* REMT_NAME_EVT */         {BTA_DM_SEARCH_IGNORE,             BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_IDLE},
/* REMT_NAME_RESP_EVT */  {BTA_DM_SEARCH_IGNORE, BTA_DM_SEARCH_IGNORE, BTA_DM_SEARCH_IDLE},
/* SDP_RESULT_EVT */        {BTA_DM_FREE_SDP_DB,               BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_IDLE},
/* SEARCH_CMPL_EVT */       {BTA_DM_SEARCH_IGNORE,             BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_IDLE},
/* DISCV_RES_EVT */         {BTA_DM_SEARCH_IGNORE,             BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_IDLE},

};

const UINT8 bta_dm_search_search_active_st_table[][BTA_DM_SEARCH_NUM_COLS] =
{

/* Event                        Action 1                            Action 2                    Next State */
/* API_SEARCH */            {BTA_DM_SEARCH_IGNORE,             BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_ACTIVE},
/* API_SEARCH_CANCEL */     {BTA_DM_API_SEARCH_CANCEL,         BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_CANCELLING},
/* API_SEARCH_DISC */       {BTA_DM_SEARCH_IGNORE,             BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_ACTIVE},
/* INQUIRY_CMPL */          {BTA_DM_INQUIRY_CMPL,              BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_ACTIVE},
/* REMT_NAME_EVT */         {BTA_DM_REMT_NAME,                 BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_ACTIVE},
/* REMT_NAME_RESP_EVT */  {BTA_DM_CANCEL_RMT_NAME, BTA_DM_SEARCH_IGNORE, BTA_DM_SEARCH_ACTIVE},
/* SDP_RESULT_EVT */        {BTA_DM_SDP_RESULT,                BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_ACTIVE},
/* SEARCH_CMPL_EVT */       {BTA_DM_SEARCH_CMPL,               BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_IDLE},
/* DISCV_RES_EVT */         {BTA_DM_SEARCH_RESULT,             BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_ACTIVE},


};

const UINT8 bta_dm_search_search_cancelling_st_table[][BTA_DM_SEARCH_NUM_COLS] =
{

/* Event                        Action 1                            Action 2                    Next State */
/* API_SEARCH */            {BTA_DM_QUEUE_SEARCH,               BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_CANCELLING},
/* API_SEARCH_CANCEL */     {BTA_DM_SEARCH_CLEAR_QUEUE,         BTA_DM_SEARCH_CANCEL_NOTIFY,   BTA_DM_SEARCH_CANCELLING},
/* API_SEARCH_DISC */       {BTA_DM_QUEUE_DISC,                 BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_CANCELLING},
/* INQUIRY_CMPL */          {BTA_DM_SEARCH_CANCEL_CMPL,         BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_IDLE},
/* REMT_NAME_EVT */         {BTA_DM_SEARCH_CANCEL_TRANSAC_CMPL, BTA_DM_SEARCH_CANCEL_CMPL,     BTA_DM_SEARCH_IDLE},
/* REMT_NAME_RESP_EVT */  {BTA_DM_SEARCH_IGNORE, BTA_DM_SEARCH_IGNORE, BTA_DM_SEARCH_CANCELLING},
/* SDP_RESULT_EVT */        {BTA_DM_SEARCH_CANCEL_TRANSAC_CMPL, BTA_DM_SEARCH_CANCEL_CMPL,     BTA_DM_SEARCH_IDLE},
/* SEARCH_CMPL_EVT */       {BTA_DM_SEARCH_CANCEL_CMPL,         BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_IDLE},
/* DISCV_RES_EVT */         {BTA_DM_SEARCH_CANCEL_CMPL,         BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_IDLE},


};

const UINT8 bta_dm_search_disc_active_st_table[][BTA_DM_SEARCH_NUM_COLS] =
{

/* Event                        Action 1                            Action 2                    Next State */
/* API_SEARCH */            {BTA_DM_SEARCH_IGNORE,             BTA_DM_SEARCH_IGNORE,          BTA_DM_DISCOVER_ACTIVE},
/* API_SEARCH_CANCEL */     {BTA_DM_SEARCH_CANCEL_NOTIFY,      BTA_DM_SEARCH_IGNORE,          BTA_DM_DISCOVER_ACTIVE},
/* API_SEARCH_DISC */       {BTA_DM_SEARCH_IGNORE,             BTA_DM_SEARCH_IGNORE,          BTA_DM_DISCOVER_ACTIVE},
/* INQUIRY_CMPL */          {BTA_DM_SEARCH_IGNORE,             BTA_DM_SEARCH_IGNORE,          BTA_DM_DISCOVER_ACTIVE},
/* REMT_NAME_EVT */         {BTA_DM_DISC_RMT_NAME,             BTA_DM_SEARCH_IGNORE,          BTA_DM_DISCOVER_ACTIVE},
/* REMT_NAME_RESP_EVT */  {BTA_DM_CANCEL_RMT_NAME, BTA_DM_SEARCH_IGNORE, BTA_DM_DISCOVER_ACTIVE},
/* SDP_RESULT_EVT */        {BTA_DM_SDP_RESULT,                BTA_DM_SEARCH_IGNORE,          BTA_DM_DISCOVER_ACTIVE},
/* SEARCH_CMPL_EVT */       {BTA_DM_SEARCH_IGNORE,               BTA_DM_SEARCH_IGNORE,          BTA_DM_SEARCH_IDLE},
/* DISCV_RES_EVT */         {BTA_DM_DISC_RESULT,               BTA_DM_SEARCH_IGNORE,          BTA_DM_DISCOVER_ACTIVE},

};

typedef const UINT8 (*tBTA_DM_ST_TBL)[BTA_DM_SEARCH_NUM_COLS];

/* state table */
const tBTA_DM_ST_TBL bta_dm_search_st_tbl[] =
{
    bta_dm_search_idle_st_table,
    bta_dm_search_search_active_st_table,
    bta_dm_search_search_cancelling_st_table,
    bta_dm_search_disc_active_st_table
};

BOOLEAN bta_dm_sm_execute(BT_HDR* p_msg)
{
    const UINT8(*state_table)[BTA_DM_NUM_COLS] = bta_dm_st_table;
    UINT8 action;
    int i;

    for (i = 0; i < BTA_DM_NUM_ACTIONS; ++i)
    {
        if ((action = state_table[p_msg->event & 0xff][i]) == BTA_DM_ST_IGNORE)
            break;
        (*bta_dm_action[action])((tBTA_DM_MSG*)p_msg);
    }

    return TRUE;
}

BOOLEAN bta_dm_search_sm_execute(BT_HDR* p_msg)
{
    const UINT8(*state_table)[BTA_DM_SEARCH_NUM_COLS] = bta_dm_search_st_tbl[bta_dm_search_cb.state];
    UINT8 action;
    int i;

    bta_dm_search_cb.state = state_table[p_msg->event & 0xff][BTA_DM_SEARCH_NEXT_STATE_INDEX];

    for (i = 0; i < BTA_DM_SEARCH_NUM_ACTIONS; ++i)
    {
        if ((action = state_table[p_msg->event & 0xff][i]) == BTA_DM_SEARCH_IGNORE)
            break;
        (*bta_dm_search_action[action])((tBTA_DM_MSG*)p_msg);
    }

    return TRUE;
}
