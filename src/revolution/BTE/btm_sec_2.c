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

extern char lbl_803B230C[];

UINT8 btm_sec_execute_procedure(tBTM_SEC_DEV_REC* p_dev_rec);

void btm_sec_rmt_name_request_complete(BD_ADDR_PTR p_bd_addr, BD_NAME_PTR p_bd_name, UINT8 status)
{
    tBTM_SEC_DEV_REC* p_dev_rec;
    int i;

    if (p_bd_addr != NULL)
    {
        p_dev_rec = btm_find_dev(p_bd_addr);
    }
    else
    {
        p_dev_rec = btm_cb.sec_dev_rec;

        for (i = 0; i < BTM_SEC_MAX_DEVICE_RECORDS; i++, p_dev_rec++)
        {
            if ((p_dev_rec->sec_flags & BTM_SEC_IN_USE) && p_dev_rec->sec_state == BTM_SEC_STATE_GETTING_NAME)
            {
                break;
            }
        }

        if (i == BTM_SEC_MAX_DEVICE_RECORDS)
        {
            p_dev_rec = NULL;
        }
    }

    if (btm_cb.trace_level >= BT_TRACE_LEVEL_EVENT)
    {
        LogMsg_2(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_EVENT, lbl_803B230C, status,
                 p_dev_rec != NULL ? p_dev_rec->sec_state : 0);
    }

    if (p_dev_rec == NULL)
    {
        return;
    }

    if (status == 0)
    {
        memcpy(p_dev_rec->sec_bd_name, p_bd_name, 64);
        p_dev_rec->sec_flags |= BTM_SEC_NAME_KNOWN;

        for (i = 0; i < BTM_SEC_MAX_RMT_NAME_CALLBACKS; i++)
        {
            if (btm_cb.p_rmt_name_callback[i] != NULL)
            {
                (*btm_cb.p_rmt_name_callback[i])(p_bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name);
            }
        }
    }

    if (p_dev_rec->link_key_not_sent)
    {
        if ((p_dev_rec->security_required & BTM_SEC_ROLE_SWITCHED) && !p_dev_rec->sec_acl_connected)
        {
            return;
        }

        p_dev_rec->link_key_not_sent = FALSE;

        if (btm_cb.api.p_link_key_callback != NULL)
        {
            (*btm_cb.api.p_link_key_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name,
                                             p_dev_rec->link_key, p_dev_rec->link_key_type);
        }

        for (i = 0; i < BTM_SEC_MAX_LINK_KEY_CALLBACKS; i++)
        {
            if (btm_cb.p_link_key_callback[i] != NULL)
            {
                (*btm_cb.p_link_key_callback[i])(p_dev_rec->bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name,
                                                p_dev_rec->link_key, p_dev_rec->link_key_type);
            }
        }
    }

    if ((p_dev_rec->security_required & BTM_SEC_ROLE_SWITCHED) && (p_dev_rec->sec_flags & BTM_SEC_AUTHENTICATED))
    {
        p_dev_rec->security_required &= ~(BTM_SEC_ROLE_SWITCHED | 0x10);

        btsnd_hcic_disconnect(p_dev_rec->hci_handle, 19);
        return;
    }

    if (p_dev_rec->sec_state != BTM_SEC_STATE_GETTING_NAME)
    {
        return;
    }

    p_dev_rec->sec_state = BTM_SEC_STATE_IDLE;

    if (status != 0)
    {
        if (p_dev_rec->p_callback != NULL)
        {
            (*p_dev_rec->p_callback)(p_dev_rec->bd_addr, p_dev_rec->p_ref_data, 10);

            p_dev_rec->p_callback = NULL;
        }

        return;
    }

    status = btm_sec_execute_procedure(p_dev_rec);
    if (status != 1)
    {
        if (p_dev_rec->p_callback != NULL)
        {
            (*p_dev_rec->p_callback)(p_dev_rec->bd_addr, p_dev_rec->p_ref_data, status);

            p_dev_rec->p_callback = NULL;
        }
    }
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

extern char lbl_803B23A8[];

void btm_sec_encrypt_change(UINT16 handle, UINT8 status, UINT8 encr_enable)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev_by_handle(handle);

    if (btm_cb.trace_level >= BT_TRACE_LEVEL_EVENT)
    {
        LogMsg_2(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_EVENT, lbl_803B23A8, status,
                 p_dev_rec != NULL ? p_dev_rec->sec_state : 0);
    }

    if (p_dev_rec == NULL)
    {
        return;
    }

    if (status == HCI_ERR_LMP_ERR_TRANS_COLLISION)
    {
        btm_cb.p_collided_dev_rec = p_dev_rec;
        btm_cb.sec_collision_tle.param = (TIMER_PARAM_TYPE)btm_sec_collision_timeout;
        btu_start_timer(&btm_cb.sec_collision_tle, BTU_TTYPE_USER_FUNC, BT_1SEC_TIMEOUT);
        return;
    }

    if (status != HCI_SUCCESS)
    {
        if (p_dev_rec->p_callback != NULL)
        {
            (*p_dev_rec->p_callback)(p_dev_rec->bd_addr, p_dev_rec->p_ref_data, BTM_ERR_PROCESSING);
            p_dev_rec->p_callback = NULL;
        }

        return;
    }

    p_dev_rec->sec_flags |= (BTM_SEC_AUTHENTICATED | BTM_SEC_ENCRYPTED);

    if (p_dev_rec->sec_state != BTM_SEC_STATE_ENCRYPTING)
    {
        return;
    }

    p_dev_rec->sec_state = BTM_SEC_STATE_IDLE;
    status = btm_sec_execute_procedure(p_dev_rec);

    if (status != BTM_CMD_STARTED && p_dev_rec->p_callback != NULL)
    {
        (*p_dev_rec->p_callback)(p_dev_rec->bd_addr, p_dev_rec->p_ref_data, status);
        p_dev_rec->p_callback = NULL;
    }
}

void btm_sec_disconnected(UINT16 handle, UINT8 reason)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev_by_handle(handle);

    if (p_dev_rec == NULL)
    {
        return;
    }

    if ((p_dev_rec->security_required & BTM_SEC_ROLE_SWITCHED) != 0 && btm_cb.api.p_auth_complete_callback != NULL)
    {
        if (reason == HCI_ERR_REPEATED_ATTEMPTS)
        {
            (*btm_cb.api.p_auth_complete_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name,
                                                   HCI_ERR_REPEATED_ATTEMPTS);
        }
        else
        {
            (*btm_cb.api.p_auth_complete_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name,
                                                   HCI_ERR_AUTH_FAILURE);
        }
    }

    if (btm_cb.sec_pin_code_req_tle.param != 0 && memcmp(btm_cb.sec_pin_code_req_bd_addr, p_dev_rec->bd_addr, BD_ADDR_LEN) == 0)
    {
        btu_stop_timer(&btm_cb.sec_pin_code_req_tle);
        btm_cb.sec_pin_code_req_tle.param = (TIMER_PARAM_TYPE)0;
        memset(btm_cb.sec_pin_code_req_bd_addr, 0xFF, BD_ADDR_LEN);

        if (btm_cb.api.p_auth_complete_callback != NULL)
        {
            (*btm_cb.api.p_auth_complete_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name,
                                                   HCI_ERR_HOST_REJECT_SECURITY);
        }
    }

    p_dev_rec->hci_handle = BTM_SEC_INVALID_HANDLE;
    p_dev_rec->sec_state = BTM_SEC_STATE_IDLE;
    p_dev_rec->sec_flags &= ~(BTM_SEC_AUTHORIZED | BTM_SEC_AUTHENTICATED | BTM_SEC_ENCRYPTED);
    p_dev_rec->security_required &= BTM_SEC_IN_USE;
    p_dev_rec->p_callback = NULL;
}

extern char lbl_803B23DC[];

void btm_sec_connected(BD_ADDR bda, UINT16 handle, UINT8 status, UINT8 enc_mode)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev(bda);
    int i;

    if (btm_cb.trace_level >= BT_TRACE_LEVEL_EVENT)
    {
        LogMsg_3(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_EVENT, lbl_803B23DC, handle, status,
                 enc_mode);
    }

    if (p_dev_rec == NULL)
    {
        if (status == HCI_SUCCESS)
        {
            p_dev_rec = btm_sec_alloc_dev(bda);

            if (p_dev_rec == NULL)
            {
                return;
            }
        }
        else
        {
            return;
        }
    }
    else
    {
        p_dev_rec->timestamp = btm_cb.dev_rec_count++;
        p_dev_rec->sec_acl_connected = TRUE;
    }

    if ((p_dev_rec->security_required & BTM_SEC_ROLE_SWITCHED) != 0)
    {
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
    }

    if (status != HCI_SUCCESS)
    {
        if (status == HCI_ERR_AUTH_FAILURE || status == HCI_ERR_KEY_MISSING || status == HCI_ERR_HOST_REJECT_SECURITY ||
            status == HCI_ERR_PAIRING_NOT_ALLOWED || status == HCI_ERR_UNIT_KEY_USED ||
            status == HCI_ERR_PAIRING_WITH_UNIT_KEY_NOT_SUPPORTED || status == HCI_ERR_ENCRY_MODE_NOT_ACCEPTABLE ||
            status == HCI_ERR_REPEATED_ATTEMPTS || status == HCI_ERR_LMP_RESPONSE_TIMEOUT ||
            (p_dev_rec->security_required & BTM_SEC_ROLE_SWITCHED) != 0)
        {
            p_dev_rec->security_required &= ~(BTM_SEC_BOND | BTM_SEC_OUT_AUTHENTICATE);
            p_dev_rec->sec_flags &= ~BTM_SEC_LINK_KEY_KNOWN;

            if (btm_cb.sec_pin_code_req_tle.param != 0)
            {
                btu_stop_timer(&btm_cb.sec_pin_code_req_tle);
                status = HCI_ERR_HOST_REJECT_SECURITY;
                btm_cb.sec_pin_code_req_tle.param = (TIMER_PARAM_TYPE)0;
            }

            if (btm_cb.acl_disc_reason == HCI_ERR_HOST_REJECT_SECURITY)
            {
                status = HCI_ERR_HOST_REJECT_SECURITY;
            }

            if (btm_cb.api.p_auth_complete_callback != NULL)
            {
                (*btm_cb.api.p_auth_complete_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class,
                                                       p_dev_rec->sec_bd_name, status);
            }

            return;
        }

        if (p_dev_rec->p_callback == NULL)
        {
            return;
        }

        if (p_dev_rec->is_originator && p_dev_rec->p_cur_service != NULL &&
            p_dev_rec->p_cur_service->mx_proto_id == BTM_SEC_PROTO_RFCOMM)
        {
            p_dev_rec->p_cur_service->orig_mx_chan_id = 0;
        }

        if (status == HCI_ERR_CONNECTION_TOUT || status == HCI_ERR_UNSPECIFIED || status == HCI_ERR_PAGE_TIMEOUT)
        {
            (*p_dev_rec->p_callback)(p_dev_rec->bd_addr, p_dev_rec->p_ref_data, BTM_DEVICE_TIMEOUT);
        }
        else
        {
            (*p_dev_rec->p_callback)(p_dev_rec->bd_addr, p_dev_rec->p_ref_data, BTM_ERR_PROCESSING);
        }

        return;
    }

    if ((p_dev_rec->security_required & BTM_SEC_ROLE_SWITCHED) != 0 && p_dev_rec->link_key_not_sent)
    {
        p_dev_rec->link_key_not_sent = FALSE;

        if (btm_cb.api.p_link_key_callback != NULL)
        {
            (*btm_cb.api.p_link_key_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name,
                                              p_dev_rec->link_key, p_dev_rec->link_key_type);
        }

        for (i = 0; i < BTM_SEC_MAX_LINK_KEY_CALLBACKS; i++)
        {
            if (btm_cb.p_link_key_callback[i] != NULL)
            {
                (*btm_cb.p_link_key_callback[i])(p_dev_rec->bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name,
                                                 p_dev_rec->link_key, p_dev_rec->link_key_type);
            }
        }

        if (btm_cb.api.p_auth_complete_callback != NULL)
        {
            (*btm_cb.api.p_auth_complete_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name,
                                                   HCI_SUCCESS);
        }

        p_dev_rec->security_required &= ~(BTM_SEC_BOND | BTM_SEC_OUT_AUTHENTICATE);
        btsnd_hcic_disconnect(handle, HCI_ERR_PEER_USER);
        return;
    }

    p_dev_rec->hci_handle = handle;
    p_dev_rec->sec_flags &= ~(BTM_SEC_AUTHORIZED | BTM_SEC_AUTHENTICATED | BTM_SEC_ENCRYPTED);

    if (enc_mode != 0)
    {
        p_dev_rec->sec_flags |= (BTM_SEC_AUTHENTICATED | BTM_SEC_ENCRYPTED);
    }

    if (btm_cb.security_mode == BTM_SEC_MODE_LINK)
    {
        p_dev_rec->sec_flags |= BTM_SEC_AUTHENTICATED;
    }

    p_dev_rec->link_key_changed = FALSE;

    if (!(p_dev_rec->sec_flags & BTM_SEC_NAME_KNOWN) || p_dev_rec->is_originator)
    {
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
}

static BOOLEAN btm_sec_start_get_name(tBTM_SEC_DEV_REC* p_dev_rec)
{
    UINT8 old_state = p_dev_rec->sec_state;

    p_dev_rec->sec_state = BTM_SEC_STATE_GETTING_NAME;

    if (btm_initiate_rem_name(p_dev_rec->bd_addr, NULL, BTM_RMT_NAME_SEC, 30, NULL) != BTM_CMD_STARTED)
    {
        p_dev_rec->sec_state = old_state;
        return FALSE;
    }

    return TRUE;
}

static BOOLEAN btm_sec_start_authentication(tBTM_SEC_DEV_REC* p_dev_rec)
{
    p_dev_rec->sec_state = BTM_SEC_STATE_AUTHENTICATING;

    return btsnd_hcic_auth_request(p_dev_rec->hci_handle);
}

static BOOLEAN btm_sec_start_encryption(tBTM_SEC_DEV_REC* p_dev_rec)
{
    if (!btsnd_hcic_set_conn_encrypt(p_dev_rec->hci_handle, 1))
    {
        return FALSE;
    }

    p_dev_rec->sec_state = BTM_SEC_STATE_ENCRYPTING;

    return TRUE;
}

static BOOLEAN btm_sec_are_all_trusted(UINT32 p_mask[])
{
    UINT32 trusted_inx;

    for (trusted_inx = 0; trusted_inx < BTM_SEC_SERVICE_ARRAY_SIZE; trusted_inx++)
    {
        if (p_mask[trusted_inx] != BTM_SEC_TRUST_ALL)
        {
            return FALSE;
        }
    }

    return TRUE;
}

extern char lbl_803B1D38[];

UINT8 btm_sec_execute_procedure(tBTM_SEC_DEV_REC* p_dev_rec)
{
    tL2C_LCB* p_lcb;
    // Retail addresses its pooled trace strings through one base register
    char* p_trace = lbl_803B1D38;

    BTM_TRACE_EVENT3((p_trace + 0x8AC), p_dev_rec->security_required,
                     p_dev_rec->sec_flags, p_dev_rec->sec_state);

    if (p_dev_rec->sec_state != BTM_SEC_STATE_IDLE)
    {
        return BTM_CMD_STARTED;
    }

    if (p_dev_rec->hci_handle == BTM_SEC_INVALID_HANDLE)
    {
        if ((p_lcb = l2cu_allocate_lcb(p_dev_rec->bd_addr)) == NULL)
        {
            L2CAP_TRACE_WARNING0((p_trace + 0x8EC));
            return BTM_NO_RESOURCES;
        }

        if (!l2cu_create_conn(p_lcb))
        {
            return BTM_NO_RESOURCES;
        }

        p_dev_rec->is_originator = TRUE;
        return BTM_CMD_STARTED;
    }

    if (!(p_dev_rec->sec_flags & BTM_SEC_NAME_KNOWN) && p_dev_rec->hci_handle != BTM_SEC_INVALID_HANDLE)
    {
        BTM_TRACE_EVENT0((p_trace + 0x910));

        if (btm_sec_start_get_name(p_dev_rec))
        {
            return BTM_CMD_STARTED;
        }

        p_dev_rec->sec_flags |= BTM_SEC_NAME_KNOWN;
    }

    if (!(p_dev_rec->sec_flags & BTM_SEC_AUTHENTICATED) &&
        ((p_dev_rec->is_originator && (p_dev_rec->security_required & BTM_SEC_OUT_AUTHENTICATE)) ||
         (!p_dev_rec->is_originator && (p_dev_rec->security_required & BTM_SEC_IN_AUTHENTICATE))) &&
        p_dev_rec->hci_handle != BTM_SEC_INVALID_HANDLE)
    {
        BTM_TRACE_EVENT0((p_trace + 0x934));

        if (!btm_sec_start_authentication(p_dev_rec))
        {
            return BTM_NO_RESOURCES;
        }

        return BTM_CMD_STARTED;
    }

    if (!(p_dev_rec->sec_flags & BTM_SEC_ENCRYPTED) &&
        ((p_dev_rec->is_originator && (p_dev_rec->security_required & BTM_SEC_OUT_ENCRYPT)) ||
         (!p_dev_rec->is_originator && (p_dev_rec->security_required & BTM_SEC_IN_ENCRYPT))) &&
        p_dev_rec->hci_handle != BTM_SEC_INVALID_HANDLE)
    {
        BTM_TRACE_EVENT0((p_trace + 0x95C));

        if (!btm_sec_start_encryption(p_dev_rec))
        {
            return BTM_NO_RESOURCES;
        }

        return BTM_CMD_STARTED;
    }

    if (!(p_dev_rec->sec_flags & BTM_SEC_AUTHORIZED) &&
        ((p_dev_rec->is_originator && (p_dev_rec->security_required & BTM_SEC_OUT_AUTHORIZE)) ||
         (!p_dev_rec->is_originator && (p_dev_rec->security_required & BTM_SEC_IN_AUTHORIZE))))
    {
        if (!btm_sec_are_all_trusted(p_dev_rec->trusted_mask) &&
            p_dev_rec->p_cur_service->service_id < BTM_SEC_MAX_SERVICES &&
            !BTM_SEC_IS_SERVICE_TRUSTED(p_dev_rec->trusted_mask, p_dev_rec->p_cur_service->service_id))
        {
            BTM_TRACE_EVENT0((p_trace + 0x980));
            return btm_sec_start_authorization(p_dev_rec);
        }
    }

    p_dev_rec->security_required &= 0xC0;

    BTM_TRACE_EVENT2((p_trace + 0x9A8), p_dev_rec->trusted_mask[1], p_dev_rec->trusted_mask[0]);
    BTM_TRACE_EVENT0((p_trace + 0x9D0));

    return BTM_SUCCESS;
}

static tBTM_SEC_SERV_REC* btm_sec_find_first_serv(UINT16 psm)
{
    tBTM_SEC_SERV_REC* p_serv_rec = btm_cb.sec_serv_rec;
    int i;

    for (i = 0; i < BTM_SEC_MAX_SERVICE_RECORDS; i++, p_serv_rec++)
    {
        if ((p_serv_rec->security_flags & BTM_SEC_IN_USE) != 0 && p_serv_rec->psm == psm)
        {
            return p_serv_rec;
        }
    }

    return NULL;
}

static tBTM_SEC_SERV_REC* btm_sec_find_next_serv(tBTM_SEC_SERV_REC* p_cur)
{
    tBTM_SEC_SERV_REC* p_serv_rec = btm_cb.sec_serv_rec;
    BOOLEAN after_current = FALSE;
    int i;

    for (i = 0; i < BTM_SEC_MAX_SERVICE_RECORDS; i++, p_serv_rec++)
    {
        if ((p_serv_rec->security_flags & BTM_SEC_IN_USE) != 0 && p_serv_rec->psm == p_cur->psm)
        {
            if (!after_current)
            {
                if (p_cur == p_serv_rec)
                {
                    after_current = TRUE;
                }
            }
            else
            {
                return p_serv_rec;
            }
        }
    }

    return NULL;
}

tBTM_STATUS btm_sec_l2cap_access_req(BD_ADDR bd_addr, UINT16 psm, UINT16 handle, BOOLEAN is_originator,
                                    tBTM_SEC_CALLBACK* p_callback)
{
    char* p_trace = lbl_803B1D38;
    tBTM_SEC_DEV_REC* p_dev_rec;
    tBTM_SEC_SERV_REC* p_serv_rec;
    UINT8 security_required;
    tBTM_STATUS rc;

    p_dev_rec = btm_find_dev(bd_addr);
    if (!p_dev_rec)
    {
        p_dev_rec = btm_sec_alloc_dev(bd_addr);
        if (!p_dev_rec)
        {
            BTM_TRACE_WARNING1((p_trace + 0x410), psm);

            if (p_callback)
            {
                (*p_callback)(bd_addr, NULL, 3);
            }

            return 3;
        }
    }

    p_dev_rec->hci_handle = handle;

    p_serv_rec = btm_sec_find_first_serv(psm);
    if (!p_serv_rec)
    {
        BTM_TRACE_WARNING1((p_trace + 0x448), psm);

        if (p_callback)
        {
            (*p_callback)(bd_addr, NULL, BTM_MODE_UNSUPPORTED);
        }

        return BTM_MODE_UNSUPPORTED;
    }

    if (!is_originator || (is_originator && !p_dev_rec->p_cur_service))
    {
        p_dev_rec->p_cur_service = p_serv_rec;
    }

    security_required = p_serv_rec->security_flags;

    p_serv_rec = btm_sec_find_next_serv(p_serv_rec);
    if (p_serv_rec)
    {
        BTM_TRACE_EVENT1((p_trace + 0x48C), psm);

        if (p_callback)
        {
            (*p_callback)(bd_addr, NULL, 0);
        }

        return 0;
    }

    p_dev_rec->p_callback = p_callback;
    p_dev_rec->p_ref_data = NULL;
    p_dev_rec->security_required = security_required;
    p_dev_rec->is_originator = is_originator;

    BTM_TRACE_EVENT5((p_trace + 0x4D0), psm, handle, p_dev_rec->sec_state, p_dev_rec->sec_flags,
                     security_required);

    if (!is_originator && (security_required & 1))
    {
        p_dev_rec->sec_flags &= ~1;

        BTM_TRACE_EVENT3((p_trace + 0x528), p_dev_rec->trusted_mask[1], p_dev_rec->trusted_mask[0],
                         p_dev_rec->sec_flags);
    }

    if (((rc = btm_sec_execute_procedure(p_dev_rec)) != 1) && p_callback)
    {
        (*p_callback)(bd_addr, p_dev_rec->p_ref_data, rc);
        p_dev_rec->p_callback = NULL;
    }

    return rc;
}

extern char lbl_803B2420[];
extern char lbl_803B2464[];

void btm_sec_link_key_notification(BD_ADDR_PTR p_bda, UINT8* p_link_key, UINT8 key_type)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev(p_bda);
    int i;

    if (!p_dev_rec)
    {
        p_dev_rec = btm_sec_alloc_dev(p_bda);
        if (!p_dev_rec)
        {
            return;
        }
    }

    BTM_TRACE_EVENT6(lbl_803B2420, p_bda[0], p_bda[1], p_bda[2], p_bda[3], p_bda[4], p_bda[5]);
    BTM_TRACE_EVENT1(lbl_803B2464, key_type);

    if (btm_cb.devcb.local_version.hci_version < 1)
    {
        p_dev_rec->link_key_type = 0xFF;
    }
    else
    {
        p_dev_rec->link_key_type = key_type;
    }

    p_dev_rec->sec_flags |= 0x10;
    memcpy(p_dev_rec->link_key, p_link_key, LINK_KEY_LEN);

    if (!(p_dev_rec->sec_flags & 0x08) ||
        ((p_dev_rec->security_required & 0x40) && !p_dev_rec->sec_acl_connected))
    {
        p_dev_rec->link_key_not_sent = 1;
        return;
    }

    if (btm_cb.api.p_link_key_callback)
    {
        (*btm_cb.api.p_link_key_callback)(p_bda, p_dev_rec->dev_class, p_dev_rec->sec_bd_name,
                                          p_link_key, p_dev_rec->link_key_type);
    }

    for (i = 0; i < BTM_SEC_MAX_LINK_KEY_CALLBACKS; ++i)
    {
        if (btm_cb.p_link_key_callback[i])
        {
            (*btm_cb.p_link_key_callback[i])(p_bda, p_dev_rec->dev_class, p_dev_rec->sec_bd_name,
                                             p_link_key, p_dev_rec->link_key_type);
        }
    }
}
