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
 *  This file contains functions for the Bluetooth security manager.
 *
 ******************************************************************************/

#include <string.h>

#include "bt_target.h"
#include "bt_types.h"
#include "btu.h"
#include "btm_api.h"
#include "btm_int.h"
#include "gki.h"
#include "hcidefs.h"
#include "hcimsgs.h"
#include "l2c_int.h"

void btm_sec_init(UINT8 sec_mode)
{
    btm_cb.security_mode = sec_mode;
    memset(btm_cb.sec_pin_code_req_bd_addr, 0xFF, BD_ADDR_LEN);
}

void btm_sec_dev_reset(void)
{
    if (btm_cb.security_mode == BTM_SEC_MODE_LINK)
    {
        btsnd_hcic_write_auth_enable(TRUE);
        btsnd_hcic_write_encr_mode(TRUE);
    }
}

BOOLEAN btm_sec_is_bonding(UINT16 handle)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev_by_handle(handle);

    if (p_dev_rec != NULL && (p_dev_rec->security_required & BTM_SEC_ROLE_SWITCHED) != 0)
    {
        return TRUE;
    }

    return FALSE;
}

UINT32* btm_read_trusted_mask(BD_ADDR bd_addr)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev(bd_addr);

    if (p_dev_rec != NULL)
    {
        return p_dev_rec->trusted_mask;
    }

    return NULL;
}

void btm_sec_abort_access_req(BD_ADDR bd_addr)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev(bd_addr);

    if (p_dev_rec == NULL)
    {
        return;
    }

    if (btm_cb.api.p_abort_callback != NULL)
    {
        (*btm_cb.api.p_abort_callback)(bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name);
    }

    if (p_dev_rec->sec_state != BTM_SEC_STATE_AUTHORIZING && p_dev_rec->sec_state != BTM_SEC_STATE_AUTHENTICATING)
    {
        return;
    }

    p_dev_rec->sec_state = BTM_SEC_STATE_IDLE;

    if (p_dev_rec->is_originator && p_dev_rec->p_cur_service != NULL &&
        p_dev_rec->p_cur_service->mx_proto_id == BTM_SEC_PROTO_RFCOMM)
    {
        p_dev_rec->p_cur_service->orig_mx_chan_id = 0;
    }

    p_dev_rec->p_callback = NULL;
}

extern char lbl_803B2378[];

void btm_sec_mkey_comp_event(UINT16 handle, UINT8 status, UINT8 key_flag)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev_by_handle(handle);
    BD_ADDR bd_addr = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

    if (btm_cb.trace_level >= BT_TRACE_LEVEL_EVENT)
    {
        LogMsg_2(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_EVENT, lbl_803B2378, status,
                 p_dev_rec != NULL ? p_dev_rec->sec_state : 0);
    }

    if (btm_cb.mkey_cback != NULL)
    {
        if (p_dev_rec == NULL)
        {
            (*btm_cb.mkey_cback)(bd_addr, status, key_flag);
        }
        else
        {
            (*btm_cb.mkey_cback)(p_dev_rec->bd_addr, status, key_flag);
        }
    }
}

extern char lbl_803B272C[];

UINT8 btm_sec_execute_procedure(tBTM_SEC_DEV_REC* p_dev_rec);

void btm_sec_collision_timeout(TIMER_LIST_ENT* p_tle)
{
    tBTM_STATUS status;

    if (btm_cb.trace_level >= BT_TRACE_LEVEL_EVENT)
    {
        LogMsg_0(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_EVENT, lbl_803B272C);
    }

    btm_cb.sec_collision_tle.param = 0;

    status = btm_sec_execute_procedure(btm_cb.p_collided_dev_rec);

    if (status == BTM_CMD_STARTED)
    {
        return;
    }

    if (btm_cb.p_collided_dev_rec->p_callback != NULL)
    {
        if (btm_cb.p_collided_dev_rec->is_originator && btm_cb.p_collided_dev_rec->p_cur_service != NULL &&
            btm_cb.p_collided_dev_rec->p_cur_service->mx_proto_id == BTM_SEC_PROTO_RFCOMM)
        {
            btm_cb.p_collided_dev_rec->p_cur_service->orig_mx_chan_id = 0;
        }

        (*btm_cb.p_collided_dev_rec->p_callback)(btm_cb.p_collided_dev_rec->bd_addr,
                                                 btm_cb.p_collided_dev_rec->p_ref_data, status);
        btm_cb.p_collided_dev_rec->p_callback = NULL;
    }
}

extern char lbl_803B2490[];

void btm_sec_link_key_request(BD_ADDR p_bda)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev(p_bda);
    LINK_KEY link_key;

    BTM_TRACE_EVENT6(lbl_803B2490, p_bda[0], p_bda[1], p_bda[2], p_bda[3], p_bda[4], p_bda[5]);

    if (p_dev_rec != NULL && (p_dev_rec->sec_flags & BTM_SEC_LINK_KEY_KNOWN) != 0)
    {
        btsnd_hcic_link_key_req_reply(p_bda, p_dev_rec->link_key);
        return;
    }

    if (p_dev_rec == NULL)
    {
        p_dev_rec = btm_sec_alloc_dev(p_bda);
    }

    if ((p_dev_rec->security_required & BTM_SEC_ROLE_SWITCHED) == 0 && btm_cb.api.p_link_key_req_callback != NULL)
    {
        if (p_dev_rec != NULL)
        {
            if (!(*btm_cb.api.p_link_key_req_callback)(p_bda, p_dev_rec->link_key))
            {
                btsnd_hcic_link_key_req_reply(p_bda, p_dev_rec->link_key);
                return;
            }
        }
        else if (!(*btm_cb.api.p_link_key_req_callback)(p_bda, link_key))
        {
            btsnd_hcic_link_key_req_reply(p_bda, link_key);
            return;
        }
    }

    btsnd_hcic_link_key_neg_reply(p_bda);
}

tBTM_STATUS btm_sec_disconnect(UINT16 handle, UINT8 reason)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev_by_handle(handle);
    UINT8 old_state;

    if (p_dev_rec == NULL)
    {
        return BTM_ILLEGAL_VALUE;
    }

    if ((p_dev_rec->security_required & BTM_SEC_ROLE_SWITCHED) != 0)
    {
        btm_cb.disconnect_after_bond_reason = reason;
        return BTM_SUCCESS;
    }

    old_state = p_dev_rec->sec_state;

    if (old_state == BTM_SEC_STATE_SWITCHING_ROLE)
    {
        return BTM_CMD_STARTED;
    }

    p_dev_rec->sec_state = BTM_SEC_STATE_SWITCHING_ROLE;

    if (btsnd_hcic_disconnect(handle, reason))
    {
        return BTM_CMD_STARTED;
    }

    p_dev_rec->sec_state = old_state;
    return BTM_NO_RESOURCES;
}

void btm_sec_update_clock_offset(UINT16 handle, UINT16 clock_offset) {
    tBTM_SEC_DEV_REC* p_dev_rec;
    tBTM_INQ_INFO* p_inq_info;

    if ((p_dev_rec = btm_find_dev_by_handle(handle)) == NULL)
        return;

    p_dev_rec->clock_offset = clock_offset | BTM_CLOCK_OFFSET_VALID;

    if ((p_inq_info = BTM_InqDbRead(p_dev_rec->bd_addr)) == NULL)
        return;

    p_inq_info->results.clock_offset = clock_offset | BTM_CLOCK_OFFSET_VALID;
}

extern char lbl_803B24D0[];

void btm_sec_pin_code_request_timeout(void) {
    tBTM_CB* p_cb = &btm_cb;

    if (p_cb->trace_level >= BT_TRACE_LEVEL_EVENT) {
        LogMsg_0(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_EVENT, lbl_803B24D0);
    }

    p_cb->sec_pin_code_req_tle.param = (TIMER_PARAM_TYPE)0;
    memset(btm_cb.sec_pin_code_req_bd_addr, 0xFF, BD_ADDR_LEN);

    btsnd_hcic_pin_code_neg_reply(p_cb->connecting_bda);
}

UINT8 btm_sec_start_authorization(tBTM_SEC_DEV_REC* p_dev_rec) {
    UINT8 result;
    UINT8 old_state;
    UINT8* p_service_name = NULL;
    UINT8 service_id;

    if (p_dev_rec->sec_flags & BTM_SEC_NAME_KNOWN || p_dev_rec->hci_handle == BTM_SEC_INVALID_HANDLE) {
        if (!btm_cb.api.p_authorize_callback)
            return BTM_MODE_UNSUPPORTED;

        if (p_dev_rec->p_cur_service) {
            if (p_dev_rec->is_originator)
                p_service_name = p_dev_rec->p_cur_service->orig_service_name;
            else
                p_service_name = p_dev_rec->p_cur_service->term_service_name;

            service_id = p_dev_rec->p_cur_service->service_id;
        } else {
            service_id = 0;
        }

        p_dev_rec->sec_state = BTM_SEC_STATE_AUTHORIZING;
        result = (*btm_cb.api.p_authorize_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name, p_service_name, service_id,
                                                    p_dev_rec->is_originator);

        if (result == BTM_SUCCESS) {
            p_dev_rec->sec_flags |= BTM_SEC_AUTHORIZED;
            p_dev_rec->sec_state = BTM_SEC_STATE_IDLE;
        }

        return result;
    }

    old_state = p_dev_rec->sec_state;
    p_dev_rec->sec_state = BTM_SEC_STATE_GETTING_NAME;

    if (btm_initiate_rem_name(p_dev_rec->bd_addr, NULL, BTM_RMT_NAME_SEC, 30, NULL) != BTM_CMD_STARTED) {
        p_dev_rec->sec_state = old_state;
    }

    return BTM_CMD_STARTED;
}

extern char lbl_803B22D0[];

void btm_sec_conn_req(BD_ADDR bda, DEV_CLASS dc)
{
    void* p_buf;
    tBTM_SEC_DEV_REC* p_dev_rec;

    if (btm_cb.connect_only_paired)
    {
        p_dev_rec = btm_find_dev(bda);

        if (p_dev_rec == NULL || (p_dev_rec->sec_flags & BTM_SEC_LINK_KEY_KNOWN) == 0)
        {
            if (btm_cb.trace_level >= BT_TRACE_LEVEL_EVENT)
            {
                LogMsg_0(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_EVENT, lbl_803B22D0);
            }

            if ((p_buf = GKI_getpoolbuf(HCI_CMD_POOL_ID)) != NULL)
            {
                btsnd_hcic_reject_conn(p_buf, bda, HCI_ERR_HOST_REJECT_DEVICE);
            }

            return;
        }
    }

    if (btm_cb.p_conn_filter_cb != NULL)
    {
        if (!(*btm_cb.p_conn_filter_cb)(bda, dc))
        {
            if ((p_buf = GKI_getpoolbuf(HCI_CMD_POOL_ID)) != NULL)
            {
                btsnd_hcic_reject_conn(p_buf, bda, HCI_ERR_HOST_REJECT_DEVICE);
            }

            return;
        }
    }

    memcpy(btm_cb.connecting_bda, bda, BD_ADDR_LEN);
    memcpy(btm_cb.connecting_dc, dc, DEV_CLASS_LEN);

    l2c_link_hci_conn_req(bda);
}

extern char lbl_803B2344[];
extern char lbl_803B2034[];

void btm_sec_auth_complete(UINT16 handle, UINT8 status)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev_by_handle(handle);

    if (btm_cb.trace_level >= BT_TRACE_LEVEL_EVENT)
    {
        LogMsg_2(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_EVENT, lbl_803B2344, status,
                 p_dev_rec != NULL ? p_dev_rec->sec_state : 0);
    }

    if (btm_cb.security_mode_changed)
    {
        btm_cb.security_mode_changed = FALSE;

        if (btm_cb.trace_level >= BT_TRACE_LEVEL_DEBUG)
        {
            LogMsg_1(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_DEBUG, lbl_803B2034,
                     btm_cb.security_mode == BTM_SEC_MODE_LINK);
        }

        btsnd_hcic_write_auth_enable(btm_cb.security_mode == BTM_SEC_MODE_LINK);
    }

    if (btm_cb.pin_type_changed)
    {
        btm_cb.pin_type_changed = FALSE;
        btsnd_hcic_write_pin_type(btm_cb.cfg.pin_type);
    }

    if (p_dev_rec != NULL && (p_dev_rec->security_required & BTM_SEC_BOND) && !btm_cb.bond_created_connection)
    {
        p_dev_rec->security_required &= ~(BTM_SEC_BOND | BTM_SEC_OUT_AUTHENTICATE);

        if (btm_cb.disconnect_after_bond_reason != 0)
        {
            btm_sec_disconnect(handle, btm_cb.disconnect_after_bond_reason);
        }
    }

    if (p_dev_rec == NULL)
    {
        return;
    }

    if (p_dev_rec->sec_state != BTM_SEC_STATE_AUTHENTICATING)
    {
        if (btm_cb.api.p_auth_complete_callback != NULL && status != 0)
        {
            (*btm_cb.api.p_auth_complete_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name, status);
        }

        return;
    }

    if (status == HCI_ERR_COMMAND_DISALLOWED &&
        (p_dev_rec->sec_flags & (BTM_SEC_AUTHENTICATED | BTM_SEC_ENCRYPTED)) == (BTM_SEC_AUTHENTICATED | BTM_SEC_ENCRYPTED))
    {
        status = BTM_SUCCESS;
    }

    if (btm_cb.api.p_auth_complete_callback != NULL)
    {
        (*btm_cb.api.p_auth_complete_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name, status);
    }

    p_dev_rec->sec_state = BTM_SEC_STATE_IDLE;

    if (p_dev_rec->security_required & BTM_SEC_BOND)
    {
        p_dev_rec->security_required &= ~(BTM_SEC_BOND | BTM_SEC_OUT_AUTHENTICATE);

        btsnd_hcic_disconnect(p_dev_rec->hci_handle, HCI_ERR_PEER_USER);
        return;
    }

    if (status != 0)
    {
        if (p_dev_rec->p_callback != NULL)
        {
            if (p_dev_rec->is_originator && p_dev_rec->p_cur_service != NULL &&
                p_dev_rec->p_cur_service->mx_proto_id == BTM_SEC_PROTO_RFCOMM)
            {
                p_dev_rec->p_cur_service->orig_mx_chan_id = 0;
            }

            (*p_dev_rec->p_callback)(p_dev_rec->bd_addr, p_dev_rec->p_ref_data, 10); // BTM_FAILED_ON_SECURITY in retail's SDK

            p_dev_rec->p_callback = NULL;
        }

        btsnd_hcic_disconnect(p_dev_rec->hci_handle, HCI_ERR_AUTH_FAILURE);
        return;
    }

    p_dev_rec->sec_flags |= BTM_SEC_AUTHENTICATED;

    status = btm_sec_execute_procedure(p_dev_rec);
    if (status != BTM_CMD_STARTED && p_dev_rec->p_callback != NULL)
    {
        if (p_dev_rec->is_originator && p_dev_rec->p_cur_service != NULL &&
            p_dev_rec->p_cur_service->mx_proto_id == BTM_SEC_PROTO_RFCOMM)
        {
            p_dev_rec->p_cur_service->orig_mx_chan_id = 0;
        }

        (*p_dev_rec->p_callback)(p_dev_rec->bd_addr, p_dev_rec->p_ref_data, status);

        p_dev_rec->p_callback = NULL;
    }
}
