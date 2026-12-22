
/******************************************************************************
 *
 *  This file contains functions for managing the SCO connection.
 *
 ******************************************************************************/

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stddef.h>
#include "bt_types.h"
#include "gki.h"
#include "hcimsgs.h"
#include "btu.h"
#include "btm_api.h"
#include "btm_int.h"
#include "l2c_int.h"
#include "hcidefs.h"
#include "bt_target.h"

enum
{
    SCO_ST_UNUSED,
    SCO_ST_LISTENING,
    SCO_ST_W4_CONN_RSP,
    SCO_ST_CONNECTING,
    SCO_ST_CONNECTED,
    SCO_ST_DISCONNECTING,
    SCO_ST_PEND_UNPARK
};

UINT8 btm_sec_execute_procedure(tBTM_SEC_DEV_REC* p_dev_rec);

static tBTM_SEC_SERV_REC* btm_sec_find_first_serv(UINT16 psm);
static tBTM_SEC_SERV_REC* btm_sec_find_next_serv(tBTM_SEC_SERV_REC* p_cur);
static tBTM_SEC_SERV_REC* btm_sec_find_mx_serv(UINT8 is_originator, UINT16 psm, UINT32 mx_proto_id, UINT32 mx_chan_id);
UINT8 btm_sec_start_authorization(tBTM_SEC_DEV_REC* p_dev_rec);
void btm_sec_collision_timeout(TIMER_LIST_ENT* p_tle);

BOOLEAN BTM_SecRegister(tBTM_APPL_INFO* p_cb_info) {
    btm_cb.api = *p_cb_info;

    BTM_TRACE_EVENT0("BTM_Sec: application registered");

    return TRUE;
}

/*******************************************************************************
**
** Function         BTM_SecAddRmtNameNotifyCallback
**
** Description      Any profile can register to be notified when name of the
**                  remote device is resolved.
**
** Returns          TRUE if registered OK, else FALSE
**
*******************************************************************************/
BOOLEAN  BTM_SecAddRmtNameNotifyCallback (tBTM_RMT_NAME_CALLBACK *p_callback)
{
    int i;

    for (i = 0; i < BTM_SEC_MAX_RMT_NAME_CALLBACKS; i++)
    {
        if (btm_cb.p_rmt_name_callback[i] == NULL)
        {
            btm_cb.p_rmt_name_callback[i] = p_callback;
            return(TRUE);
        }
    }

    return(FALSE);
}

BOOLEAN BTM_SecDeleteRmtNameNotifyCallback(tBTM_RMT_NAME_CALLBACK* p_callback) {
    int i;

    for (i = 0; i < BTM_SEC_MAX_RMT_NAME_CALLBACKS; ++i) {
        if (btm_cb.p_rmt_name_callback[i] != p_callback)
            continue;

        btm_cb.p_rmt_name_callback[i] = NULL;
        return TRUE;
    }

    return FALSE;
}

/*******************************************************************************
**
** Function         BTM_SetSecurityMode
**
** Description      Set security mode for the device
**
** Returns          void
**
*******************************************************************************/
void BTM_SetSecurityMode(UINT8 security_mode) {
    UINT8 old_mode = btm_cb.security_mode;

    BTM_TRACE_API1("BTM_SetSecurityMode: mode:%d", security_mode);

    switch (security_mode) {
    case BTM_SEC_MODE_UNDEFINED:
    case BTM_SEC_MODE_NONE:
    case BTM_SEC_MODE_SERVICE:
        if (old_mode == BTM_SEC_MODE_LINK) {
            BTM_TRACE_DEBUG0("BTM_SetSecurityMode: Authen Enable -> FALSE");
            btsnd_hcic_write_auth_enable(FALSE);
            btsnd_hcic_write_encr_mode(HCI_ENCRYPT_MODE_DISABLED);
        }
        btm_cb.security_mode = security_mode;
        break;

    case BTM_SEC_MODE_LINK:
        if (old_mode != BTM_SEC_MODE_LINK) {
            BTM_TRACE_DEBUG0("BTM_SetSecurityMode: Authen Enable -> TRUE");
            btsnd_hcic_write_auth_enable(TRUE);
            btsnd_hcic_write_encr_mode(HCI_ENCRYPT_MODE_POINT_TO_POINT);
        }
        btm_cb.security_mode = security_mode;
        break;
    }
}

void BTM_SetPinType(UINT8 pin_type, PIN_CODE pin_code, UINT8 pin_code_len) {
    BTM_TRACE_API3("BTM_SetPinType: pin type %d [variable-0, fixed-1], code %s, length %d", pin_type, pin_code, pin_code_len);

    if (btm_cb.devcb.state > BTM_DEV_STATE_WAIT_AFTER_RESET)
        btsnd_hcic_write_pin_type(pin_type);

    btm_cb.cfg.pin_type = pin_type;
    btm_cb.cfg.pin_code_len = pin_code_len;
    memcpy(btm_cb.cfg.pin_code, pin_code, pin_code_len);
}

// TODO(fork): 99.70%: first mismatch at +0x14 (retail loads btm_cb before the loop base); first_unused_record init 0xFFFF is a guess, check the loop shape.
BOOLEAN BTM_SetSecurityLevel(BOOLEAN is_originator, char* p_name, UINT8 service_id, UINT8 sec_level, UINT16 psm,
                             UINT32 mx_proto_id, UINT32 mx_chan_id) {
    tBTM_SEC_SERV_REC* p_srec;
    UINT16 index;
    UINT16 first_unused_record = 0xFFFF;
    BOOLEAN record_allocated = FALSE;

    p_srec = btm_cb.sec_serv_rec;

    for (index = 0; index < BTM_SEC_MAX_SERVICE_RECORDS; index++, p_srec++) {
        if (p_srec->security_flags & BTM_SEC_IN_USE) {
            if (p_srec->psm != psm) {
                continue;
            }

            if (p_srec->mx_proto_id != mx_proto_id) {
                continue;
            }

            if (service_id != p_srec->service_id) {
                continue;
            }

            if (strncmp(p_name, (char*)p_srec->orig_service_name, BTM_SEC_SERVICE_NAME_LEN) != 0 &&
                strncmp(p_name, (char*)p_srec->term_service_name, BTM_SEC_SERVICE_NAME_LEN) != 0) {
                continue;
            }

            record_allocated = TRUE;
            break;
        }

        if (!record_allocated) {
            record_allocated = TRUE;
            first_unused_record = index;
        }
    }

    if (record_allocated) {
        if (index >= BTM_SEC_MAX_SERVICE_RECORDS) {
            index = first_unused_record;
            p_srec = &btm_cb.sec_serv_rec[index];
        }

        p_srec->psm = psm;
        p_srec->service_id = service_id;
        p_srec->mx_proto_id = mx_proto_id;

        if (is_originator) {
            p_srec->orig_mx_chan_id = mx_chan_id;
            p_srec->security_flags &= ~0x38;

            strncpy((char*)p_srec->orig_service_name, p_name, BTM_SEC_SERVICE_NAME_LEN);
        } else {
            p_srec->term_mx_chan_id = mx_chan_id;
            p_srec->security_flags &= ~0x07;

            strncpy((char*)p_srec->term_service_name, p_name, BTM_SEC_SERVICE_NAME_LEN);
        }

        p_srec->security_flags |= (UINT8)(sec_level | BTM_SEC_IN_USE);

        BTM_TRACE_API6("BTM_SEC_REG[%d]: id %d, is_orig %d, psm 0x%04x, proto_id %d, chan_id %d", index, service_id, is_originator, psm, mx_proto_id, mx_chan_id);

        BTM_TRACE_API3("               : sec: 0x%x, service name [%s] (up to %d chars saved)", p_srec->security_flags, p_name, BTM_SEC_SERVICE_NAME_LEN);
    } else {
        BTM_TRACE_WARNING1("BTM_SEC_REG: Out of Service Records (%d)", BTM_SEC_MAX_SERVICE_RECORDS);
    }

    return record_allocated;
}

void BTM_PINCodeReply(BD_ADDR bd_addr, UINT8 res, UINT8 pin_len, UINT8* p_pin, UINT32* trusted_mask) {
    tBTM_SEC_DEV_REC* p_dev_rec;
    int trst;

    if (!btm_cb.sec_pin_code_req_tle.param) {
        return;
    }

    btu_stop_timer(&btm_cb.sec_pin_code_req_tle);

    btm_cb.sec_pin_code_req_tle.param = (TIMER_PARAM_TYPE)0;

    memset(btm_cb.sec_pin_code_req_bd_addr, 0xff, BD_ADDR_LEN);

    if (res) {
        btm_cb.acl_disc_reason = 14;

        btsnd_hcic_pin_code_neg_reply(bd_addr);
    } else {
        btm_cb.acl_disc_reason = 0;

        btsnd_hcic_pin_code_req_reply(bd_addr, pin_len, p_pin);

        if ((p_dev_rec = btm_find_dev(bd_addr)) != NULL) {
            BTM_SEC_COPY_TRUSTED_DEVICE(trusted_mask, p_dev_rec->trusted_mask);
        }
    }
}

void BTM_DeviceAuthorized(BD_ADDR bd_addr, UINT8 res, UINT32* trusted_mask) {
    tBTM_SEC_DEV_REC* p_dev_rec;
    tBTM_STATUS status;

    if ((p_dev_rec = btm_find_dev(bd_addr)) == NULL) {
        BTM_TRACE_WARNING6("Security Manager: Attempting Authorization of Unknown Device Address [%02x%02x%02x%02x%02x%02x]", bd_addr[0], bd_addr[1], bd_addr[2], bd_addr[3], bd_addr[4], bd_addr[5]);
        return;
    }

    BTM_TRACE_EVENT2("Security Manager: authorized status:%d State:%d", res, p_dev_rec ? p_dev_rec->sec_state : 0);

    if (res == BTM_SUCCESS) {
        p_dev_rec->sec_flags |= BTM_SEC_AUTHORIZED;

        BTM_SEC_COPY_TRUSTED_DEVICE(trusted_mask, p_dev_rec->trusted_mask);
    }

    if (p_dev_rec->sec_state != BTM_SEC_STATE_AUTHORIZING)
        return;

    p_dev_rec->sec_state = BTM_SEC_STATE_IDLE;

    if (res != BTM_SUCCESS) {
        if (p_dev_rec->p_callback) {
            if (p_dev_rec->is_originator && p_dev_rec->p_cur_service != NULL &&
                p_dev_rec->p_cur_service->mx_proto_id == BTM_SEC_PROTO_RFCOMM) {
                p_dev_rec->p_cur_service->orig_mx_chan_id = 0;
            }

            (*p_dev_rec->p_callback)(bd_addr, p_dev_rec->p_ref_data, res);
            p_dev_rec->p_callback = NULL;
        }

        return;
    }

    if ((status = btm_sec_execute_procedure(p_dev_rec)) != BTM_CMD_STARTED) {
        if (p_dev_rec->p_callback != NULL) {
            if (p_dev_rec->is_originator && p_dev_rec->p_cur_service != NULL &&
                p_dev_rec->p_cur_service->mx_proto_id == BTM_SEC_PROTO_RFCOMM) {
                p_dev_rec->p_cur_service->orig_mx_chan_id = 0;
            }

            (*p_dev_rec->p_callback)(bd_addr, p_dev_rec->p_ref_data, status);
            p_dev_rec->p_callback = NULL;
        }
    }
}

tBTM_STATUS BTM_SecBond(BD_ADDR bd_addr, UINT8 pin_len, UINT8* p_pin, UINT32* trusted_mask) {
    tBTM_SEC_DEV_REC* p_dev_rec;
    tBTM_INQ_INFO* p_inq_info;
    UINT8* p_features;
    BOOLEAN allow_switch;
    BOOLEAN result;

    BTM_TRACE_API6("BTM_SecBond BDA: %02x:%02x:%02x:%02x:%02x:%02x", bd_addr[0], bd_addr[1], bd_addr[2], bd_addr[3], bd_addr[4], bd_addr[5]);

    if (pin_len > 16) {
        BTM_TRACE_ERROR1("BTM_SecBond: Illegal Pin len:%d", pin_len);
        return 5;
    }

    p_dev_rec = btm_find_dev(bd_addr);
    if (!p_dev_rec) {
        p_dev_rec = btm_sec_alloc_dev(bd_addr);
        if (!p_dev_rec) {
            BTM_TRACE_ERROR0("BTM_SecBond: no device block");

            return 3;
        }
    }

    if (p_dev_rec->hci_handle != BTM_SEC_INVALID_HANDLE && p_dev_rec->sec_flags & BTM_SEC_AUTHENTICATED) {
        BTM_TRACE_WARNING0("BTM_SecBond -> Already Paired");

        return 0;
    }

    if (BTM_DeleteStoredLinkKey(bd_addr, NULL) != BTM_SUCCESS)
        return BTM_NO_RESOURCES;

    p_dev_rec->security_required = BTM_SEC_BOND | BTM_SEC_OUT_AUTHENTICATE;
    p_dev_rec->is_originator = TRUE;
    BTM_SEC_COPY_TRUSTED_DEVICE(trusted_mask, p_dev_rec->trusted_mask);

    btm_cb.pin_code_len = pin_len;
    if (pin_len)
        memcpy(btm_cb.pin_code, p_pin, pin_len);

    p_dev_rec->sec_flags &= ~(BTM_SEC_LINK_KEY_KNOWN | BTM_SEC_AUTHENTICATED | BTM_SEC_ENCRYPTED);

    if ((p_dev_rec->dev_class[1] & BTM_COD_MAJOR_CLASS_MASK) == BTM_COD_MAJOR_PERIPHERAL && p_dev_rec->dev_class[2] & BTM_COD_MINOR_KEYBOARD &&
        btm_cb.cfg.pin_type != HCI_PIN_TYPE_FIXED) {
        btm_cb.pin_type_changed = TRUE;
        btsnd_hcic_write_pin_type(HCI_PIN_TYPE_FIXED);
    }

    btm_cb.disconnect_after_bond_reason = 0;

    if (p_dev_rec->hci_handle != BTM_SEC_INVALID_HANDLE) {
        p_dev_rec->sec_flags &= ~0x10;
        p_dev_rec->sec_state = BTM_SEC_STATE_AUTHENTICATING;

        if (!btsnd_hcic_auth_request(p_dev_rec->hci_handle)) {
            return BTM_NO_RESOURCES;
        }

        btm_cb.bond_created_connection = FALSE;

        return BTM_CMD_STARTED;
    }

    if (btm_cb.security_mode != 3) {
        BTM_TRACE_DEBUG0("BTM_SecBond: Authen Enable -> TRUE");

        if (!btsnd_hcic_write_auth_enable(TRUE)) {
            BTM_TRACE_ERROR0("BTM_SecBond: no buffer");
            return 3;
        }

        btm_cb.security_mode_changed = TRUE;
    }

    btm_cb.bond_created_connection = TRUE;

    p_features = BTM_ReadLocalFeatures();

    if (p_features[0] & 0x20)
        allow_switch = TRUE;
    else
        allow_switch = FALSE;

    p_dev_rec->sec_acl_connected = 0;

    if ((p_inq_info = BTM_InqDbRead(bd_addr)) != NULL) {
        result = btsnd_hcic_create_conn(bd_addr, 24, p_inq_info->results.page_scan_rep_mode, p_inq_info->results.page_scan_mode,
                                        p_inq_info->results.clock_offset | 0x8000, allow_switch);
    } else {
        result = btsnd_hcic_create_conn(bd_addr, 24, 1, 0, p_dev_rec->clock_offset, allow_switch);
    }

    if (result)
        return 1;

    BTM_TRACE_ERROR0("BTM_SecBond: no buffer");

    if (btm_cb.security_mode_changed) {
        btm_cb.security_mode_changed = FALSE;
        BTM_TRACE_DEBUG1("btm_restore_mode: Authen Enable -> %d", (btm_cb.security_mode == BTM_SEC_MODE_LINK));
        btsnd_hcic_write_auth_enable((UINT8)(btm_cb.security_mode == BTM_SEC_MODE_LINK));
    }

    return 3;
}

/*******************************************************************************
**
** Function         BTM_SetEncryption
**
** Description      This function is called to ensure that connection is
**                  encrypted.  Should be called only on an open connection.
**
*******************************************************************************/
tBTM_STATUS BTM_SetEncryption (BD_ADDR bd_addr, tBTM_SEC_CBACK *p_callback,
                               void *p_ref_data)
{
    tBTM_SEC_DEV_REC  *p_dev_rec;
    tBTM_STATUS       rc;


    p_dev_rec = btm_find_dev (bd_addr);
    if (!p_dev_rec || (p_dev_rec->hci_handle == BTM_SEC_INVALID_HANDLE))
    {
        /* Connection should be up and runnning */
        BTM_TRACE_WARNING0 ("Security Manager: BTM_SetEncryption not connected");

        if (p_callback)
            (*p_callback) (bd_addr, p_ref_data, BTM_WRONG_MODE);

        return(BTM_WRONG_MODE);
    }


    if (
       (p_dev_rec->sec_flags & (BTM_SEC_AUTHENTICATED | BTM_SEC_ENCRYPTED))
       == (BTM_SEC_AUTHENTICATED | BTM_SEC_ENCRYPTED))
    {
        BTM_TRACE_EVENT0 ("Security Manager: BTM_SetEncryption already encrypted");

        if (p_callback)
            (*p_callback) (bd_addr, p_ref_data, BTM_SUCCESS);

        return(BTM_SUCCESS);
    }

    if (p_dev_rec->p_callback)
    {
        /* Connection should be up and runnning */
        BTM_TRACE_WARNING0 ("Security Manager: BTM_SetEncryption busy");

        if (p_callback)
            (*p_callback) (bd_addr, p_ref_data, BTM_BUSY);

        return(BTM_BUSY);
    }

    p_dev_rec->p_callback        = p_callback;
    p_dev_rec->p_ref_data        = p_ref_data;
    p_dev_rec->security_required |= (BTM_SEC_IN_AUTHENTICATE | BTM_SEC_IN_ENCRYPT);
    p_dev_rec->is_originator     = FALSE;

    BTM_TRACE_API4 ("Security Manager: BTM_SetEncryption Handle:%d State:%d Flags:0x%x Required:0x%x",
                    p_dev_rec->hci_handle, p_dev_rec->sec_state, p_dev_rec->sec_flags,
                    p_dev_rec->security_required);
    rc = btm_sec_execute_procedure (p_dev_rec);

    if ( rc != BTM_CMD_STARTED)
    {
        if (p_callback)
        {
            p_dev_rec->p_callback = NULL;
            (*p_callback) (bd_addr, p_dev_rec->p_ref_data, rc);
        }
    }
    return(rc);
}

tBTM_STATUS btm_sec_l2cap_access_req(BD_ADDR bd_addr, UINT16 psm, UINT16 handle, BOOLEAN is_originator,
                                    tBTM_SEC_CALLBACK* p_callback)
{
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
            BTM_TRACE_WARNING1("Security Manager: l2cap_access_req PSM:%d no resources", psm);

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
        BTM_TRACE_WARNING1("Security Manager: l2cap_access_req PSM:%d no application registerd", psm);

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
        BTM_TRACE_EVENT1("Security Manager: l2cap_access_req PSM:%d postponed for multiplexer", psm);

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

    BTM_TRACE_EVENT5("Security Manager: l2cap_access_req PSM:%d Handle:%d State:%d Flags:0x%x Required:0x%x", psm, handle, p_dev_rec->sec_state, p_dev_rec->sec_flags,
                     security_required);

    if (!is_originator && (security_required & 1))
    {
        p_dev_rec->sec_flags &= ~1;

        BTM_TRACE_EVENT3("Security Manager: trusted:0x%04x%04x Flags:0x%x", p_dev_rec->trusted_mask[1], p_dev_rec->trusted_mask[0],
                         p_dev_rec->sec_flags);
    }

    if (((rc = btm_sec_execute_procedure(p_dev_rec)) != 1) && p_callback)
    {
        (*p_callback)(bd_addr, p_dev_rec->p_ref_data, rc);
        p_dev_rec->p_callback = NULL;
    }

    return rc;
}

// TODO(fork): 66.83%: first mismatch at +0x30 (the retail search is 8 loop turns of 3 records, unrolled; ours is a plain 24-record loop).
void btm_sec_mx_access_request(BD_ADDR bd_addr, UINT16 psm, BOOLEAN is_originator, UINT32 mx_proto_id, UINT32 mx_chan_id,
                                      tBTM_SEC_CALLBACK* p_callback, void* p_ref_data) {
    tBTM_SEC_DEV_REC* p_dev_rec;
    tBTM_SEC_SERV_REC* p_serv_rec;
    tBTM_STATUS rc;

    p_dev_rec = btm_find_dev(bd_addr);
    if (!p_dev_rec) {
        p_dev_rec = btm_sec_alloc_dev(bd_addr);
        if (!p_dev_rec) {
            if (p_callback)
                (*p_callback)(bd_addr, p_ref_data, BTM_NO_RESOURCES);
            return;
        }
    }

    p_serv_rec = btm_sec_find_mx_serv(is_originator, psm, mx_proto_id, mx_chan_id);

    if (!p_serv_rec) {
        if (p_callback)
            (*p_callback)(bd_addr, p_ref_data, BTM_MODE_UNSUPPORTED);

        BTM_TRACE_ERROR3("Security Manager: MX service not found PSM:%d Proto:%d SCN:%d", psm, mx_proto_id, mx_chan_id);
        return;
    }

    p_dev_rec->p_cur_service = p_serv_rec;
    p_dev_rec->security_required = p_serv_rec->security_flags;
    p_dev_rec->is_originator = is_originator;
    p_dev_rec->p_callback = p_callback;
    p_dev_rec->p_ref_data = p_ref_data;

    p_dev_rec->sec_flags &= ~BTM_SEC_AUTHORIZED;

    rc = btm_sec_execute_procedure(p_dev_rec);
    if (rc != BTM_CMD_STARTED) {
        if (p_callback) {
            if (p_dev_rec->is_originator && p_dev_rec->p_cur_service && p_dev_rec->p_cur_service->mx_proto_id == BTM_SEC_PROTO_RFCOMM)
                p_dev_rec->p_cur_service->orig_mx_chan_id = 0;

            (*p_callback)(bd_addr, p_ref_data, (UINT8)rc);
            p_dev_rec->p_callback = NULL;
        }
    }
}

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
                LogMsg_0(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_EVENT, "Security Manager: connect request from not paired device");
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

/******************************************************************************
 *
 *  This file contains functions for the Bluetooth security manager.
 *
 ******************************************************************************/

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
        LogMsg_2(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_EVENT, "Security Manager: rmt_name_complete status:%d State:%d", status,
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
        if ((p_dev_rec->security_required & BTM_SEC_BOND) && !p_dev_rec->sec_acl_connected)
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

    if ((p_dev_rec->security_required & BTM_SEC_BOND) && (p_dev_rec->sec_flags & BTM_SEC_AUTHENTICATED))
    {
        p_dev_rec->security_required &= ~(BTM_SEC_BOND | BTM_SEC_OUT_AUTHENTICATE);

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

void btm_sec_auth_complete(UINT16 handle, UINT8 status)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev_by_handle(handle);

    if (btm_cb.trace_level >= BT_TRACE_LEVEL_EVENT)
    {
        LogMsg_2(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_EVENT, "Security Manager: auth_complete status:%d State:%d", status,
                 p_dev_rec != NULL ? p_dev_rec->sec_state : 0);
    }

    if (btm_cb.security_mode_changed)
    {
        btm_cb.security_mode_changed = FALSE;

        if (btm_cb.trace_level >= BT_TRACE_LEVEL_DEBUG)
        {
            LogMsg_1(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_DEBUG, "btm_restore_mode: Authen Enable -> %d",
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

void btm_sec_mkey_comp_event(UINT16 handle, UINT8 status, UINT8 key_flag)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev_by_handle(handle);
    BD_ADDR bd_addr = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

    if (btm_cb.trace_level >= BT_TRACE_LEVEL_EVENT)
    {
        LogMsg_2(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_EVENT, "Security Manager: mkey comp status:%d State:%d", status,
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

void btm_sec_encrypt_change(UINT16 handle, UINT8 status, UINT8 encr_enable)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev_by_handle(handle);

    if (btm_cb.trace_level >= BT_TRACE_LEVEL_EVENT)
    {
        LogMsg_2(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_EVENT, "Security Manager: encrypt_change status:%d State:%d", status,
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

BOOLEAN btm_sec_is_bonding(UINT16 handle)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev_by_handle(handle);

    if (p_dev_rec != NULL && (p_dev_rec->security_required & BTM_SEC_BOND) != 0)
    {
        return TRUE;
    }

    return FALSE;
}

void btm_sec_connected(BD_ADDR bda, UINT16 handle, UINT8 status, UINT8 enc_mode)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev(bda);
    int i;

    if (btm_cb.trace_level >= BT_TRACE_LEVEL_EVENT)
    {
        LogMsg_3(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_EVENT, "Security Manager: btm_sec_connected handle:%d status:%d enc_mode:%d", handle, status,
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

    if ((p_dev_rec->security_required & BTM_SEC_BOND) != 0)
    {
        if (btm_cb.security_mode_changed)
        {
            btm_cb.security_mode_changed = FALSE;

            if (btm_cb.trace_level >= BT_TRACE_LEVEL_DEBUG)
            {
                LogMsg_1(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_DEBUG, "btm_restore_mode: Authen Enable -> %d",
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
            (p_dev_rec->security_required & BTM_SEC_BOND) != 0)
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

    if ((p_dev_rec->security_required & BTM_SEC_BOND) != 0 && p_dev_rec->link_key_not_sent)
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

tBTM_STATUS btm_sec_disconnect(UINT16 handle, UINT8 reason)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev_by_handle(handle);
    UINT8 old_state;

    if (p_dev_rec == NULL)
    {
        return BTM_ILLEGAL_VALUE;
    }

    if ((p_dev_rec->security_required & BTM_SEC_BOND) != 0)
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

void btm_sec_disconnected(UINT16 handle, UINT8 reason)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev_by_handle(handle);

    if (p_dev_rec == NULL)
    {
        return;
    }

    if ((p_dev_rec->security_required & BTM_SEC_BOND) != 0 && btm_cb.api.p_auth_complete_callback != NULL)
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

    BTM_TRACE_EVENT6("btm_sec_link_key_notification()  BDA: %02x:%02x:%02x:%02x:%02x:%02x", p_bda[0], p_bda[1], p_bda[2], p_bda[3], p_bda[4], p_bda[5]);
    BTM_TRACE_EVENT1("                                TYPE: %d", key_type);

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
        ((p_dev_rec->security_required & BTM_SEC_BOND) && !p_dev_rec->sec_acl_connected))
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

void btm_sec_link_key_request(BD_ADDR p_bda)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev(p_bda);
    LINK_KEY link_key;

    BTM_TRACE_EVENT6("btm_sec_link_key_request()  BDA: %02x:%02x:%02x:%02x:%02x:%02x", p_bda[0], p_bda[1], p_bda[2], p_bda[3], p_bda[4], p_bda[5]);

    if (p_dev_rec != NULL && (p_dev_rec->sec_flags & BTM_SEC_LINK_KEY_KNOWN) != 0)
    {
        btsnd_hcic_link_key_req_reply(p_bda, p_dev_rec->link_key);
        return;
    }

    if (p_dev_rec == NULL)
    {
        p_dev_rec = btm_sec_alloc_dev(p_bda);
    }

    if ((p_dev_rec->security_required & BTM_SEC_BOND) == 0 && btm_cb.api.p_link_key_req_callback != NULL)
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

void btm_sec_pin_code_request_timeout(void) {
    tBTM_CB* p_cb = &btm_cb;

    if (p_cb->trace_level >= BT_TRACE_LEVEL_EVENT) {
        LogMsg_0(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_EVENT, "btm_sec_pin_code_request_timeout()");
    }

    p_cb->sec_pin_code_req_tle.param = (TIMER_PARAM_TYPE)0;
    memset(btm_cb.sec_pin_code_req_bd_addr, 0xFF, BD_ADDR_LEN);

    btsnd_hcic_pin_code_neg_reply(p_cb->connecting_bda);
}

/*******************************************************************************
**
** Function         btm_sec_pin_code_request
**
** Description      This function is called when controller requests PIN code
**
** Returns          void
**
*******************************************************************************/
void btm_sec_pin_code_request(UINT8* p_bda)
{
    tBTM_SEC_DEV_REC* p_dev_rec;
    tBTM_CB* p_cb = &btm_cb;
    BOOLEAN reject = FALSE;
    int i = 0;

    BTM_TRACE_EVENT6("btm_sec_pin_code_request()  BDA: %02x:%02x:%02x:%02x:%02x:%02x", p_bda[0], p_bda[1], p_bda[2], p_bda[3], p_bda[4], p_bda[5]);

    if (!p_cb->pairing_disabled && p_cb->cfg.pin_type == HCI_PIN_TYPE_FIXED)
    {
        /* a new device needs a free record in the database */
        if (btm_find_dev(p_bda) == NULL)
        {
            for (p_dev_rec = &btm_cb.sec_dev_rec[0]; i < BTM_SEC_MAX_DEVICE_RECORDS; i++, p_dev_rec++)
            {
                if (!(p_dev_rec->sec_flags & BTM_SEC_IN_USE))
                    break;
            }
        }

        if (i >= BTM_SEC_MAX_DEVICE_RECORDS)
            btsnd_hcic_pin_code_neg_reply(p_bda);
        else
            btsnd_hcic_pin_code_req_reply(p_bda, p_cb->cfg.pin_code_len, p_cb->cfg.pin_code);

        return;
    }

    if ((p_dev_rec = btm_find_dev(p_bda)) == NULL)
        p_dev_rec = btm_sec_alloc_dev(p_bda);

    memcpy(btm_cb.sec_pin_code_req_bd_addr, p_bda, BD_ADDR_LEN);

    if (p_dev_rec != NULL)
    {
        /* Use the connecting device's CoD for the connection */
        if (!memcmp(p_bda, p_cb->connecting_bda, BD_ADDR_LEN))
            memcpy(p_dev_rec->dev_class, p_cb->connecting_dc, DEV_CLASS_LEN);

        /* We could have started connection after asking user for the PIN code */
        if (p_dev_rec->security_required & BTM_SEC_BOND)
        {
            BTM_TRACE_EVENT0("btm_sec_pin_code_request bonding sending reply");
            btsnd_hcic_pin_code_req_reply(p_bda, p_cb->pin_code_len, p_cb->pin_code);

            if (btm_cb.security_mode_changed)
            {
                btm_cb.security_mode_changed = FALSE;
                BTM_TRACE_DEBUG1("btm_sec_pin_code_request: Authen Enable -> %d", (btm_cb.security_mode == BTM_SEC_MODE_LINK));
                btsnd_hcic_write_auth_enable((UINT8)(btm_cb.security_mode == BTM_SEC_MODE_LINK));
            }
        }
        /* If pairing disabled OR no PIN callback, or a keyboard tries to connect, reject the request */
        else if (p_cb->pairing_disabled || p_cb->api.p_pin_callback == NULL ||
                 (!p_dev_rec->is_originator &&
                  (p_dev_rec->dev_class[1] & BTM_COD_MAJOR_CLASS_MASK) == BTM_COD_MAJOR_PERIPHERAL &&
                  (p_dev_rec->dev_class[2] & BTM_COD_MINOR_KEYBOARD)))
        {
            reject = TRUE;
        }
        /* Notify upper layer of PIN request and start expiration timer */
        else
        {
            memcpy(p_cb->connecting_bda, p_bda, BD_ADDR_LEN);
            memcpy(p_cb->connecting_dc, p_dev_rec->dev_class, DEV_CLASS_LEN);

            p_cb->sec_pin_code_req_tle.param = (TIMER_PARAM_TYPE)btm_sec_pin_code_request_timeout;
            btu_start_timer(&p_cb->sec_pin_code_req_tle, BTU_TTYPE_USER_FUNC, 60);

            (*p_cb->api.p_pin_callback)(p_bda, p_dev_rec->dev_class, p_dev_rec->sec_bd_name);
        }
    }
    else
    {
        reject = TRUE;
    }

    if (reject)
    {
        BTM_TRACE_WARNING3("btm_sec_pin_code_request(): Pairing disabled:%d; PIN callback:%x, Dev Rec:%x!", p_cb->pairing_disabled,
                           p_cb->api.p_pin_callback, p_dev_rec);
        btsnd_hcic_pin_code_neg_reply(p_bda);
    }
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

UINT8 btm_sec_execute_procedure(tBTM_SEC_DEV_REC* p_dev_rec)
{
    tL2C_LCB* p_lcb;
    // Retail addresses its pooled trace strings through one base register

    BTM_TRACE_EVENT3("btm_sec_execute_procedure: Required:0x%x Flags:0x%x State:%d", p_dev_rec->security_required,
                     p_dev_rec->sec_flags, p_dev_rec->sec_state);

    if (p_dev_rec->sec_state != BTM_SEC_STATE_IDLE)
    {
        return BTM_CMD_STARTED;
    }

    if (p_dev_rec->hci_handle == BTM_SEC_INVALID_HANDLE)
    {
        if ((p_lcb = l2cu_allocate_lcb(p_dev_rec->bd_addr)) == NULL)
        {
            L2CAP_TRACE_WARNING0("L2CAP - no LCB for L2CA_conn_req");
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
        BTM_TRACE_EVENT0("Security Manager: Start get name");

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
        BTM_TRACE_EVENT0("Security Manager: Start authentication");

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
        BTM_TRACE_EVENT0("Security Manager: Start encryption");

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
            BTM_TRACE_EVENT0("Security Manager: Start authorization");
            return btm_sec_start_authorization(p_dev_rec);
        }
    }

    p_dev_rec->security_required &= 0xC0;

    BTM_TRACE_EVENT2("Security Manager: trusted:0x%04x%04x", p_dev_rec->trusted_mask[1], p_dev_rec->trusted_mask[0]);
    BTM_TRACE_EVENT0("Security Manager: access granted");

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

/*******************************************************************************
**
** Function         btm_sec_find_mx_serv
**
** Description      Look for the record in the service database with specified
**                  PSM and multiplexor channel information
**
** Returns          Pointer to the record or NULL
**
*******************************************************************************/
static tBTM_SEC_SERV_REC* btm_sec_find_mx_serv(UINT8 is_originator, UINT16 psm, UINT32 mx_proto_id, UINT32 mx_chan_id)
{
    tBTM_SEC_SERV_REC* p_serv_rec = &btm_cb.sec_serv_rec[0];
    int i;

    for (i = 0; i < BTM_SEC_MAX_SERVICE_RECORDS; i++, p_serv_rec++)
    {
        if ((p_serv_rec->security_flags & BTM_SEC_IN_USE) && (p_serv_rec->psm == psm) &&
            (p_serv_rec->mx_proto_id == mx_proto_id) &&
            ((is_originator && (p_serv_rec->orig_mx_chan_id == mx_chan_id)) ||
             (!is_originator && (p_serv_rec->term_mx_chan_id == mx_chan_id))))
        {
            return (p_serv_rec);
        }
    }

    return (NULL);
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

void btm_sec_collision_timeout(TIMER_LIST_ENT* p_tle)
{
    tBTM_STATUS status;

    if (btm_cb.trace_level >= BT_TRACE_LEVEL_EVENT)
    {
        LogMsg_0(TRACE_CTRL_GENERAL | TRACE_LAYER_BTM | TRACE_ORG_STACK | TRACE_TYPE_EVENT, "btm_sec_collision_timeout()");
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

UINT32* btm_read_trusted_mask(BD_ADDR bd_addr)
{
    tBTM_SEC_DEV_REC* p_dev_rec = btm_find_dev(bd_addr);

    if (p_dev_rec != NULL)
    {
        return p_dev_rec->trusted_mask;
    }

    return NULL;
}
