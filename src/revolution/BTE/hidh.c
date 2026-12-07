/******************************************************************************
 *
 *  Copyright (C) 2002-2012 Broadcom Corporation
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
 *  This file contains the HID host interface functions.
 *
 ******************************************************************************/

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "gki.h"
#include "bt_types.h"

#include "l2cdefs.h"
#include "l2c_api.h"

#include "btu.h"
#include "btm_api.h"
#include "btm_int.h"

#include "hiddefs.h"

#include "hidh_api.h"
#include "hidh_int.h"

#include "sdp_api.h"
#include "sdpdefs.h"


/* the retail headers name the peer side "their", our bluedroid revision "his" */
#define HID_CONN_FLAGS_THEIR_CTRL_CFG_DONE HID_CONN_FLAGS_HIS_CTRL_CFG_DONE
#define HID_CONN_FLAGS_THEIR_INTR_CFG_DONE HID_CONN_FLAGS_HIS_INTR_CFG_DONE
#define HID_CONN_FLAGS_OUR_CTRL_CFG_DONE HID_CONN_FLAGS_MY_CTRL_CFG_DONE
#define HID_CONN_FLAGS_OUR_INTR_CFG_DONE HID_CONN_FLAGS_MY_INTR_CFG_DONE

static UINT8 find_conn_by_cid(UINT16 cid);
static void hidh_conn_retry(UINT8 dhandle);

static UINT8 find_conn_by_cid(UINT16 cid) {
    UINT8 xx;

    for (xx = 0; xx < HID_HOST_MAX_DEVICES; xx++) {
        if ((hh_cb.devices[xx].in_use) && (hh_cb.devices[xx].conn.conn_state != HID_CONN_STATE_UNUSED) &&
            ((hh_cb.devices[xx].conn.ctrl_cid == cid) || (hh_cb.devices[xx].conn.intr_cid == cid)))
            break;
    }

    return (xx);
}

static void hidh_search_callback(UINT16 sdp_result);
static void hidh_l2cif_connect_ind(BD_ADDR bd_addr, UINT16 l2cap_cid, UINT16 psm, UINT8 l2cap_id);
static void hidh_l2cif_connect_cfm(UINT16 l2cap_cid, UINT16 result);
static void hidh_l2cif_config_ind(UINT16 l2cap_cid, tL2CAP_CFG_INFO* p_cfg);
static void hidh_l2cif_config_cfm(UINT16 l2cap_cid, tL2CAP_CFG_INFO* p_cfg);
static void hidh_l2cif_disconnect_ind(UINT16 l2cap_cid, BOOLEAN ack_needed);
static void hidh_l2cif_disconnect_cfm(UINT16 l2cap_cid, UINT16 result);
static void hidh_l2cif_cong_ind(UINT16 l2cap_cid, BOOLEAN congested);

static const tL2CAP_APPL_INFO hst_reg_info = {
    hidh_l2cif_connect_ind,
    hidh_l2cif_connect_cfm,
    NULL,
    hidh_l2cif_config_ind,
    hidh_l2cif_config_cfm,
    hidh_l2cif_disconnect_ind,
    hidh_l2cif_disconnect_cfm,
    NULL,
    NULL, /*hidh_l2cif_data_ind,*/
    hidh_l2cif_cong_ind
};

tHID_STATUS HID_HostGetSDPRecord(BD_ADDR addr, tSDP_DISCOVERY_DB* p_db, UINT32 db_len, tHID_HOST_SDP_CALLBACK* sdp_cback) {
    tSDP_UUID uuid_list;

    if (hh_cb.sdp_busy)
        return HID_ERR_SDP_BUSY;

    uuid_list.len = LEN_UUID_16;
    uuid_list.uu.uuid16 = UUID_SERVCLASS_HUMAN_INTERFACE;

    hh_cb.p_sdp_db = p_db;
    SDP_InitDiscoveryDb(p_db, db_len, 1, &uuid_list, 0, NULL);

    if (SDP_ServiceSearchRequest(addr, p_db, &hidh_search_callback)) {
        hh_cb.sdp_cback = sdp_cback;
        hh_cb.sdp_busy = TRUE;

        return HID_SUCCESS;
    } else {
        return HID_ERR_NO_RESOURCES;
    }
}

static void hidh_search_callback(UINT16 sdp_result) {
    tSDP_DISCOVERY_DB* p_db = hh_cb.p_sdp_db;
    tSDP_DISC_REC* p_rec;
    tSDP_DISC_ATTR* p_attr;
    tSDP_DISC_ATTR* p_subattr1;
    tSDP_DISC_ATTR* p_subattr2;
    tSDP_DISC_ATTR* p_repdesc;
    tBT_UUID hid_uuid;
    tHID_DEV_SDP_INFO* p_nvi = &hh_cb.sdp_rec;
    UINT16 attr_mask = 0;

    hid_uuid.len = LEN_UUID_16;
    hid_uuid.uu.uuid16 = UUID_SERVCLASS_HUMAN_INTERFACE;

    hh_cb.sdp_busy = FALSE;

    if (sdp_result != SDP_SUCCESS) {
        (*hh_cb.sdp_cback)(sdp_result, 0, NULL);
        return;
    }

    if ((p_rec = SDP_FindServiceUUIDInDb(p_db, &hid_uuid, NULL)) == NULL) {
        (*hh_cb.sdp_cback)(HID_SDP_NO_SERV_UUID, 0, NULL);
        return;
    }

    memset(&hh_cb.sdp_rec, 0, sizeof hh_cb.sdp_rec);

    if (((p_attr = SDP_FindAttributeInRec(p_rec, ATTR_ID_HID_DESCRIPTOR_LIST)) == NULL) ||
        SDP_DISC_ATTR_TYPE(p_attr->attr_len_type) != DATA_ELE_SEQ_DESC_TYPE || ((p_subattr1 = p_attr->attr_value.v.p_sub_attr) == NULL) ||
        SDP_DISC_ATTR_TYPE(p_subattr1->attr_len_type) != DATA_ELE_SEQ_DESC_TYPE || ((p_subattr2 = p_subattr1->attr_value.v.p_sub_attr) == NULL) ||
        ((p_repdesc = p_subattr2->p_next_attr) == NULL) || SDP_DISC_ATTR_TYPE(p_repdesc->attr_len_type) != TEXT_STR_DESC_TYPE) {
        (*hh_cb.sdp_cback)(HID_SDP_MANDATORY_MISSING, 0, NULL);
        return;
    }

    if ((p_nvi->dscp_info.dl_len = SDP_DISC_ATTR_LEN(p_repdesc->attr_len_type)) != 0) {
        p_nvi->dscp_info.dsc_list = (UINT8*)&p_repdesc->attr_value;
    }

    if (((p_attr = SDP_FindAttributeInRec(p_rec, ATTR_ID_HID_VIRTUAL_CABLE)) != NULL) && p_attr->attr_value.v.u8) {
        attr_mask |= HID_VIRTUAL_CABLE;
    }

    if (((p_attr = SDP_FindAttributeInRec(p_rec, ATTR_ID_HID_RECONNECT_INITIATE)) != NULL) && p_attr->attr_value.v.u8) {
        attr_mask |= HID_RECONN_INIT;
    }

    if (((p_attr = SDP_FindAttributeInRec(p_rec, ATTR_ID_HID_NORMALLY_CONNECTABLE)) != NULL) && p_attr->attr_value.v.u8) {
        attr_mask |= HID_NORMALLY_CONNECTABLE;
    }

    if (((p_attr = SDP_FindAttributeInRec(p_rec, ATTR_ID_HID_SDP_DISABLE)) != NULL) && p_attr->attr_value.v.u8) {
        attr_mask |= HID_SDP_DISABLE;
    }

    if (((p_attr = SDP_FindAttributeInRec(p_rec, ATTR_ID_HID_BATTERY_POWER)) != NULL) && p_attr->attr_value.v.u8) {
        attr_mask |= HID_BATTERY_POWER;
    }

    if (((p_attr = SDP_FindAttributeInRec(p_rec, ATTR_ID_HID_REMOTE_WAKE)) != NULL) && p_attr->attr_value.v.u8) {
        attr_mask |= HID_REMOTE_WAKE;
    }

    hidh_get_str_attr(p_rec, ATTR_ID_SERVICE_NAME, HID_MAX_SVC_NAME_LEN, p_nvi->svc_name);
    hidh_get_str_attr(p_rec, ATTR_ID_SERVICE_DESCRIPTION, HID_MAX_SVC_DESCR_LEN, p_nvi->svc_descr);
    hidh_get_str_attr(p_rec, ATTR_ID_PROVIDER_NAME, HID_MAX_PROV_NAME_LEN, p_nvi->prov_name);

    if ((p_attr = SDP_FindAttributeInRec(p_rec, ATTR_ID_HID_DEVICE_RELNUM)) != NULL) {
        p_nvi->rel_num = p_attr->attr_value.v.u16;
    }

    if ((p_attr = SDP_FindAttributeInRec(p_rec, ATTR_ID_HID_COUNTRY_CODE)) != NULL) {
        p_nvi->ctry_code = p_attr->attr_value.v.u8;
    }

    if ((p_attr = SDP_FindAttributeInRec(p_rec, ATTR_ID_HID_DEVICE_SUBCLASS)) != NULL) {
        p_nvi->sub_class = p_attr->attr_value.v.u8;
    }

    if ((p_attr = SDP_FindAttributeInRec(p_rec, ATTR_ID_HID_PARSER_VERSION)) != NULL) {
        p_nvi->hpars_ver = p_attr->attr_value.v.u16;
    }

    if ((p_attr = SDP_FindAttributeInRec(p_rec, ATTR_ID_HID_LINK_SUPERVISION_TO)) != NULL) {
        attr_mask |= HID_SUP_TOUT_AVLBL;
        p_nvi->sup_timeout = p_attr->attr_value.v.u16;
    }

    hh_cb.sdp_rec.p_sdp_layer_rec = p_rec;
    (*hh_cb.sdp_cback)(SDP_SUCCESS, attr_mask, &hh_cb.sdp_rec);
}

void HID_HostInit(void) {
    memset(&hh_cb, 0, sizeof hh_cb);

    hh_cb.trace_level = BT_TRACE_LEVEL_NONE;
}

tHID_STATUS HID_HostRegister(tHID_HOST_DEV_CALLBACK* dev_cback) {
    tHID_STATUS st;

    if (hh_cb.reg_flag)
        return HID_ERR_ALREADY_REGISTERED;

    if (!dev_cback)
        return HID_ERR_INVALID_PARAM;

    if ((st = hidh_conn_reg()) != HID_SUCCESS)
        return st;

    hh_cb.callback = dev_cback;
    hh_cb.reg_flag = TRUE;

    return HID_SUCCESS;
}

tHID_STATUS HID_HostDeregister(void) {
    UINT8 i;

    if (!hh_cb.reg_flag)
        return HID_ERR_NOT_REGISTERED;

    for (i = 0; i < HID_HOST_MAX_DEVICES; i++)
        HID_HostRemoveDev(i);

    hidh_conn_dereg();
    hh_cb.reg_flag = FALSE;

    return HID_SUCCESS;
}

tHID_STATUS HID_HostAddDev(BD_ADDR addr, UINT16 attr_mask, UINT8* handle) {
    int i;

    if (!hh_cb.reg_flag)
        return HID_ERR_NOT_REGISTERED;

    for (i = 0; i < HID_HOST_MAX_DEVICES; i++) {
        if (memcmp(addr, hh_cb.devices[i].addr, BD_ADDR_LEN) == 0)
            break;
    }

    if (i == HID_HOST_MAX_DEVICES) {
        for (i = 0; i < HID_HOST_MAX_DEVICES; i++) {
            if (!hh_cb.devices[i].in_use)
                break;
        }
    }

    if (i == HID_HOST_MAX_DEVICES)
        return HID_ERR_NO_RESOURCES;

    if (!hh_cb.devices[i].in_use) {
        hh_cb.devices[i].in_use = TRUE;
        memcpy(hh_cb.devices[i].addr, addr, BD_ADDR_LEN);
        hh_cb.devices[i].state = HID_DEV_NO_CONN;
        hh_cb.devices[i].conn_tries = 0;
    }

    hh_cb.devices[i].attr_mask = attr_mask;

    *handle = i;

    return HID_SUCCESS;
}

// TODO(fork): 27.78% inlining: retail inlines HID_HostCloseDev but calls hidh_conn_disconnect; in this merged TU disconnect also inlines
tHID_STATUS HID_HostRemoveDev(UINT8 dev_handle) {
    if (!hh_cb.reg_flag)
        return HID_ERR_NOT_REGISTERED;

    if (dev_handle > HID_HOST_MAX_DEVICES || !hh_cb.devices[dev_handle].in_use)
        return HID_ERR_INVALID_PARAM;

    HID_HostCloseDev(dev_handle);
    hh_cb.devices[dev_handle].in_use = FALSE;
    hh_cb.devices[dev_handle].conn.conn_state = HID_CONN_STATE_UNUSED;
    hh_cb.devices[dev_handle].conn.ctrl_cid = hh_cb.devices[dev_handle].conn.intr_cid = 0;

    return HID_SUCCESS;
}

tHID_STATUS HID_HostOpenDev(UINT8 dev_handle) {
    if (!hh_cb.reg_flag)
        return HID_ERR_NOT_REGISTERED;

    if (dev_handle > HID_HOST_MAX_DEVICES || !hh_cb.devices[dev_handle].in_use)
        return HID_ERR_INVALID_PARAM;

    if (hh_cb.devices[dev_handle].state != HID_DEV_NO_CONN)
        return HID_ERR_ALREADY_CONN;

    hh_cb.devices[dev_handle].conn_tries = 1;
    return hidh_conn_initiate(dev_handle);
}

tHID_STATUS HID_HostWriteDev(UINT8 dev_handle, UINT8 t_type, UINT8 param, UINT16 data, UINT8 report_id, BT_HDR* pbuf) {
    tHID_STATUS status = HID_SUCCESS;

    if (!hh_cb.reg_flag) {
        HIDH_TRACE_ERROR0("HID_ERR_NOT_REGISTERED");
        status = HID_ERR_NOT_REGISTERED;
    }

    if (dev_handle > HID_HOST_MAX_DEVICES || !hh_cb.devices[dev_handle].in_use) {
        HIDH_TRACE_ERROR0("HID_ERR_INVALID_PARAM");
        status = HID_ERR_INVALID_PARAM;
    }

    if (hh_cb.devices[dev_handle].state != HID_DEV_CONNECTED) {
        HIDH_TRACE_ERROR1("HID_ERR_NO_CONNECTION dev_handle %d", dev_handle);
        status = HID_ERR_NO_CONNECTION;
    }

    if (status != HID_SUCCESS) {
        if (pbuf)
            GKI_freebuf(pbuf);
    } else {
        status = hidh_conn_snd_data(dev_handle, t_type, param, data, report_id, pbuf);
    }

    return status;
}

// TODO(fork): 15.73% inlining: retail calls hidh_conn_disconnect (separate original TU); here it inlines
tHID_STATUS HID_HostCloseDev(UINT8 dev_handle) {
    if (!hh_cb.reg_flag)
        return HID_ERR_NOT_REGISTERED;

    if (dev_handle > HID_HOST_MAX_DEVICES || !hh_cb.devices[dev_handle].in_use)
        return HID_ERR_INVALID_PARAM;

    hh_cb.devices[dev_handle].conn_tries = HID_HOST_MAX_CONN_RETRY + 1;
    btu_stop_timer(&hh_cb.devices[dev_handle].conn.timer_entry);

    if (hh_cb.devices[dev_handle].state != HID_DEV_CONNECTED)
        return HID_ERR_NO_CONNECTION;

    hh_cb.devices[dev_handle].conn_tries = HID_HOST_MAX_CONN_RETRY + 1;
    return hidh_conn_disconnect(dev_handle);
}

tHID_STATUS HID_HostSetSecurityLevel(char* serv_name, UINT8 sec_lvl) {
    if (!BTM_SetSecurityLevel(FALSE, serv_name, BTM_SEC_SERVICE_HID_SEC_CTRL, sec_lvl, HID_PSM_CONTROL, BTM_SEC_PROTO_HID, HID_SEC_CHN)) {
        HIDH_TRACE_ERROR0("Security Registration 1 failed");
        return HID_ERR_NO_RESOURCES;
    }

    if (!BTM_SetSecurityLevel(TRUE, serv_name, BTM_SEC_SERVICE_HID_SEC_CTRL, sec_lvl, HID_PSM_CONTROL, BTM_SEC_PROTO_HID, HID_SEC_CHN)) {
        HIDH_TRACE_ERROR0("Security Registration 2 failed");
        return HID_ERR_NO_RESOURCES;
    }

    if (!BTM_SetSecurityLevel(FALSE, serv_name, BTM_SEC_SERVICE_HID_NOSEC_CTRL, BTM_SEC_NONE, HID_PSM_CONTROL, BTM_SEC_PROTO_HID, HID_NOSEC_CHN)) {
        HIDH_TRACE_ERROR0("Security Registration 3 failed");
        return HID_ERR_NO_RESOURCES;
    }

    if (!BTM_SetSecurityLevel(TRUE, serv_name, BTM_SEC_SERVICE_HID_NOSEC_CTRL, BTM_SEC_NONE, HID_PSM_CONTROL, BTM_SEC_PROTO_HID, HID_NOSEC_CHN)) {
        HIDH_TRACE_ERROR0("Security Registration 4 failed");
        return HID_ERR_NO_RESOURCES;
    }

    if (!BTM_SetSecurityLevel(TRUE, serv_name, BTM_SEC_SERVICE_HID_INTR, BTM_SEC_NONE, HID_PSM_INTERRUPT, BTM_SEC_PROTO_HID, 0)) {
        HIDH_TRACE_ERROR0("Security Registration 5 failed");
        return HID_ERR_NO_RESOURCES;
    }

    if (!BTM_SetSecurityLevel(FALSE, serv_name, BTM_SEC_SERVICE_HID_INTR, BTM_SEC_NONE, HID_PSM_INTERRUPT, BTM_SEC_PROTO_HID, 0)) {
        HIDH_TRACE_ERROR0("Security Registration 6 failed");
        return HID_ERR_NO_RESOURCES;
    }

    return HID_SUCCESS;
}

tHID_STATUS hidh_conn_reg(void) {
    int xx;

    hh_cb.l2cap_cfg.mtu_present = TRUE;
    hh_cb.l2cap_cfg.mtu = HID_HOST_MTU;
    hh_cb.l2cap_cfg.flush_to_present = TRUE;
    hh_cb.l2cap_cfg.flush_to = HID_HOST_FLUSH_TO;

    if (!L2CA_Register(HID_PSM_CONTROL, (tL2CAP_APPL_INFO*)&hst_reg_info)) {
        HIDH_TRACE_ERROR0("HID Control Registration failed");
        return HID_ERR_L2CAP_FAILED;
    }

    if (!L2CA_Register(HID_PSM_INTERRUPT, (tL2CAP_APPL_INFO*)&hst_reg_info)) {
        L2CA_Deregister(HID_PSM_CONTROL);
        HIDH_TRACE_ERROR0("HID Interrupt Registration failed");
        return HID_ERR_L2CAP_FAILED;
    }

    for (xx = 0; xx < HID_HOST_MAX_DEVICES; xx++) {
        hh_cb.devices[xx].in_use = FALSE;
        hh_cb.devices[xx].conn.conn_state = HID_CONN_STATE_UNUSED;
    }

    return HID_SUCCESS;
}

tHID_STATUS hidh_conn_disconnect(UINT8 dhandle) {
    tHID_CONN* p_hcon = &hh_cb.devices[dhandle].conn;

    HIDH_TRACE_EVENT0("HID - disconnect");

    if (p_hcon->ctrl_cid || p_hcon->intr_cid) {
        p_hcon->conn_state = HID_CONN_STATE_DISCONNECTING;

        if (p_hcon->intr_cid)
            L2CA_DisconnectReq(p_hcon->intr_cid);

        if (p_hcon->ctrl_cid)
            L2CA_DisconnectReq(p_hcon->ctrl_cid);
    } else {
        p_hcon->conn_state = HID_CONN_STATE_UNUSED;
    }

    return HID_SUCCESS;
}

void hidh_sec_check_complete_term(BD_ADDR bd_addr, void* p_ref_data, UINT8 res) {
    tHID_HOST_DEV_CTB* p_dev = p_ref_data;
    UINT8 dhandle = p_dev - hh_cb.devices;

    if (res == BTM_SUCCESS && p_dev->conn.conn_state == HID_CONN_STATE_SECURITY) {
        p_dev->conn.disc_reason = HID_SUCCESS;
        p_dev->conn.conn_state = HID_CONN_STATE_CONNECTING_INTR;

        L2CA_ConnectRsp(p_dev->addr, p_dev->conn.ctrl_id, p_dev->conn.ctrl_cid, L2CAP_CONN_OK, L2CAP_CONN_OK);

        L2CA_ConfigReq(p_dev->conn.ctrl_cid, &hh_cb.l2cap_cfg);
    } else if (res != BTM_SUCCESS) {
        p_dev->conn.disc_reason = HID_ERR_AUTH_FAILED;

        hidh_conn_disconnect(dhandle);
    }
}

static void hidh_l2cif_connect_ind(BD_ADDR bd_addr, UINT16 l2cap_cid, UINT16 psm, UINT8 l2cap_id) {
    tHID_CONN* p_hcon;
    BOOLEAN bAccept = TRUE;
    int i;
    tHID_HOST_DEV_CTB* p_dev;

    HIDH_TRACE_EVENT2("HID - Rcvd L2CAP conn ind, PSM: 0x%04x  CID 0x%x", psm, l2cap_cid);

    for (i = 0; i < HID_HOST_MAX_DEVICES; i++) {
        if (hh_cb.devices[i].in_use && memcmp(bd_addr, hh_cb.devices[i].addr, BD_ADDR_LEN) == 0) {
            break;
        }
    }

    if (i == HID_HOST_MAX_DEVICES) {
        L2CA_ConnectRsp(bd_addr, l2cap_id, l2cap_cid, L2CAP_CONN_SECURITY_BLOCK, 0);
        return;
    }

    p_hcon = &hh_cb.devices[i].conn;
    p_dev = &hh_cb.devices[i];

    if (psm == HID_PSM_INTERRUPT) {
        if (p_hcon->ctrl_cid == 0) {
            HIDH_TRACE_WARNING0("HID - Rcvd INTR L2CAP conn ind, but no CTL channel");
            bAccept = FALSE;
        }
        if (p_hcon->conn_state != HID_CONN_STATE_CONNECTING_INTR) {
            HIDH_TRACE_WARNING1("HID - Rcvd INTR L2CAP conn ind, wrong state: %d", p_hcon->conn_state);
            bAccept = FALSE;
        }
    } else {
        if (p_hcon->conn_state != HID_CONN_STATE_UNUSED) {
            HIDH_TRACE_WARNING1("HID - Rcvd CTL L2CAP conn ind, wrong state: %d", p_hcon->conn_state);
            bAccept = FALSE;
        }
    }

    if (!bAccept) {
        L2CA_ConnectRsp(bd_addr, l2cap_id, l2cap_cid, L2CAP_CONN_NO_RESOURCES, L2CAP_CONN_OK);
        return;
    }

    if (psm == HID_PSM_CONTROL) {
        p_hcon->conn_flags = 0;
        p_hcon->ctrl_cid = l2cap_cid;
        p_hcon->ctrl_id = l2cap_id;
        p_hcon->disc_reason = HID_L2CAP_CONN_FAIL;

        p_hcon->conn_state = HID_CONN_STATE_SECURITY;

        btm_sec_mx_access_request(p_dev->addr, HID_PSM_CONTROL, FALSE, BTM_SEC_PROTO_HID,
                                  p_dev->attr_mask & HID_SEC_REQUIRED ? HID_SEC_CHN : HID_NOSEC_CHN, &hidh_sec_check_complete_term, p_dev);

        return;
    }

    p_hcon->conn_state = HID_CONN_STATE_CONFIG;
    p_hcon->intr_cid = l2cap_cid;

    L2CA_ConnectRsp(bd_addr, l2cap_id, l2cap_cid, L2CAP_CONN_OK, L2CAP_CONN_OK);

    L2CA_ConfigReq(l2cap_cid, &hh_cb.l2cap_cfg);

    HIDH_TRACE_EVENT2("HID - Rcvd L2CAP conn ind, sent config req, PSM: 0x%04x  CID 0x%x", psm, l2cap_cid);
}

// TODO(fork): 36.25% inlining: retail inlines hidh_conn_initiate (same original TU as this function); here initiate is in hidh_conn.c
void hidh_proc_repage_timeout(TIMER_LIST_ENT* p_tle) {
    hidh_conn_initiate((UINT32)p_tle->param);

    ++hh_cb.devices[(UINT32)p_tle->param].conn_tries;

    (*hh_cb.callback)((UINT32)p_tle->param, HID_HDEV_EVT_RETRYING, hh_cb.devices[(UINT32)p_tle->param].conn_tries, NULL);
}

void hidh_sec_check_complete_orig(BD_ADDR bd_addr, void* p_ref_data, UINT8 res) {
    tHID_HOST_DEV_CTB* p_dev = p_ref_data;
    UINT8 dhandle = p_dev - hh_cb.devices;
    UINT32 reason;

    if (res == BTM_SUCCESS && p_dev->conn.conn_state == HID_CONN_STATE_SECURITY) {
        HIDH_TRACE_EVENT0("HID - Originator security pass.");
        p_dev->conn.disc_reason = HID_SUCCESS;

        if ((p_dev->conn.intr_cid = L2CA_ConnectReq(HID_PSM_INTERRUPT, hh_cb.devices[dhandle].addr)) == 0) {
            HIDH_TRACE_WARNING0("HID - INTR Originate failed");
            reason = HID_L2CAP_REQ_FAIL;

            hidh_conn_disconnect(dhandle);
            (*hh_cb.callback)(dhandle, HID_HDEV_EVT_CLOSE, reason, NULL);
            return;
        } else {
            p_dev->conn.conn_state = HID_CONN_STATE_CONNECTING_INTR;
        }
    }

    if (res != BTM_SUCCESS && p_dev->conn.conn_state == HID_CONN_STATE_SECURITY) {
        p_dev->conn.disc_reason = HID_ERR_AUTH_FAILED;
        hidh_conn_disconnect(dhandle);
    }
}

static void hidh_l2cif_connect_cfm(UINT16 l2cap_cid, UINT16 result) {
    UINT8 dhandle;
    tHID_CONN* p_hcon = NULL;
    UINT32 reason;
    tHID_HOST_DEV_CTB* p_dev = NULL;

    if ((dhandle = find_conn_by_cid(l2cap_cid)) != HID_HOST_MAX_DEVICES) {
        p_dev = &hh_cb.devices[dhandle];
        p_hcon = &hh_cb.devices[dhandle].conn;
    }

    if (!p_hcon || !(p_hcon->conn_flags & HID_CONN_FLAGS_IS_ORIG) ||
        (l2cap_cid == p_hcon->ctrl_cid && p_hcon->conn_state != HID_CONN_STATE_CONNECTING_CTRL) ||
        (l2cap_cid == p_hcon->intr_cid && p_hcon->conn_state != HID_CONN_STATE_CONNECTING_INTR)) {
        HIDH_TRACE_WARNING1("HID - Rcvd unexpected conn cnf, CID 0x%x ", l2cap_cid);
        return;
    }

    if (result != L2CAP_CONN_OK) {
        if (l2cap_cid == p_hcon->ctrl_cid)
            p_hcon->ctrl_cid = 0;
        else
            p_hcon->intr_cid = 0;

        hidh_conn_disconnect(dhandle);

        reason = HID_L2CAP_CONN_FAIL | result;
        (*hh_cb.callback)(dhandle, HID_HDEV_EVT_CLOSE, reason, NULL);
        return;
    }

    if (l2cap_cid == p_hcon->ctrl_cid) {
        p_hcon->conn_state = HID_CONN_STATE_SECURITY;
        p_hcon->disc_reason = HID_L2CAP_CONN_FAIL;

        btm_sec_mx_access_request(p_dev->addr, HID_PSM_CONTROL, TRUE, BTM_SEC_PROTO_HID,
                                  p_dev->attr_mask & HID_SEC_REQUIRED ? HID_SEC_CHN : HID_NOSEC_CHN, &hidh_sec_check_complete_orig, p_dev);
    } else {
        p_hcon->conn_state = HID_CONN_STATE_CONFIG;
    }

    L2CA_ConfigReq(l2cap_cid, &hh_cb.l2cap_cfg);

    HIDH_TRACE_EVENT1("HID - got CTRL conn cnf, sent cfg req, CID: 0x%x", l2cap_cid);
}

static void hidh_l2cif_config_ind(UINT16 l2cap_cid, tL2CAP_CFG_INFO* p_cfg) {
    UINT8 dhandle;
    tHID_CONN* p_hcon = NULL;
    tHID_HOST_DEV_CTB* p_dev;

    if ((dhandle = find_conn_by_cid(l2cap_cid)) != HID_HOST_MAX_DEVICES) {
        p_dev = &hh_cb.devices[dhandle];
        p_hcon = &hh_cb.devices[dhandle].conn;
    }

    if (!p_hcon) {
        HIDH_TRACE_WARNING1("HID - Rcvd L2CAP cfg ind, unknown CID: 0x%x", l2cap_cid);
        return;
    }

    HIDH_TRACE_EVENT1("HID - Rcvd cfg ind, sent cfg cfm, CID: 0x%x", l2cap_cid);

    if (!p_cfg->mtu_present || p_cfg->mtu > HID_HOST_MTU)
        p_hcon->rem_mtu_size = HID_HOST_MTU;
    else
        p_hcon->rem_mtu_size = p_cfg->mtu;

    p_cfg->flush_to_present = FALSE;
    p_cfg->mtu_present = FALSE;
    p_cfg->result = L2CAP_CFG_OK;

    L2CA_ConfigRsp(l2cap_cid, p_cfg);

    if (l2cap_cid == p_hcon->ctrl_cid)
        p_hcon->conn_flags |= HID_CONN_FLAGS_THEIR_CTRL_CFG_DONE;
    else
        p_hcon->conn_flags |= HID_CONN_FLAGS_THEIR_INTR_CFG_DONE;

    if ((p_hcon->conn_flags & HID_CONN_FLAGS_ALL_CONFIGURED) == HID_CONN_FLAGS_ALL_CONFIGURED && p_hcon->conn_state == HID_CONN_STATE_CONFIG) {
        p_hcon->conn_state = HID_CONN_STATE_CONNECTED;

        hh_cb.devices[dhandle].state = HID_DEV_CONNECTED;
        (*hh_cb.callback)(dhandle, HID_HDEV_EVT_OPEN, 0, NULL);
    }
}

static void hidh_l2cif_config_cfm(UINT16 l2cap_cid, tL2CAP_CFG_INFO* p_cfg) {
    UINT8 dhandle;
    tHID_CONN* p_hcon = NULL;
    UINT32 reason;

    HIDH_TRACE_EVENT2("HID - Rcvd cfg cfm, CID: 0x%x  Result: %d", l2cap_cid, p_cfg->result);

    if ((dhandle = find_conn_by_cid(l2cap_cid)) != HID_HOST_MAX_DEVICES)
        p_hcon = &hh_cb.devices[dhandle].conn;

    if (p_hcon == NULL) {
        HIDH_TRACE_WARNING1("HID - Rcvd L2CAP cfg ind, unknown CID: 0x%x", l2cap_cid);
        return;
    }

    if (p_cfg->result != L2CAP_CFG_OK) {
        hidh_conn_disconnect(dhandle);

        reason = HID_L2CAP_CFG_FAIL | p_cfg->result;
        (*hh_cb.callback)(dhandle, HID_HDEV_EVT_CLOSE, reason, NULL);
        return;
    }

    if (l2cap_cid == p_hcon->ctrl_cid)
        p_hcon->conn_flags |= HID_CONN_FLAGS_OUR_CTRL_CFG_DONE;
    else
        p_hcon->conn_flags |= HID_CONN_FLAGS_OUR_INTR_CFG_DONE;

    if ((p_hcon->conn_flags & HID_CONN_FLAGS_ALL_CONFIGURED) == HID_CONN_FLAGS_ALL_CONFIGURED && p_hcon->conn_state == HID_CONN_STATE_CONFIG) {
        p_hcon->conn_state = HID_CONN_STATE_CONNECTED;

        hh_cb.devices[dhandle].state = HID_DEV_CONNECTED;
        (*hh_cb.callback)(dhandle, HID_HDEV_EVT_OPEN, 0, NULL);
    }
}

static void hidh_l2cif_disconnect_ind(UINT16 l2cap_cid, BOOLEAN ack_needed) {
    UINT8 dhandle;
    tHID_CONN* p_hcon = NULL;
    UINT16 disc_res = HCI_SUCCESS;
    UINT16 hid_close_evt_reason;

    if ((dhandle = find_conn_by_cid(l2cap_cid)) != HID_HOST_MAX_DEVICES)
        p_hcon = &hh_cb.devices[dhandle].conn;

    if (p_hcon == NULL) {
        HIDH_TRACE_WARNING1("HID - Rcvd L2CAP disc, unknown CID: 0x%x", l2cap_cid);
        return;
    }

    if (ack_needed)
        L2CA_DisconnectRsp(l2cap_cid);

    HIDH_TRACE_EVENT1("HID - Rcvd L2CAP disc, CID: 0x%x", l2cap_cid);

    p_hcon->conn_state = HID_CONN_STATE_DISCONNECTING;

    if (l2cap_cid == p_hcon->ctrl_cid)
        p_hcon->ctrl_cid = 0;
    else
        p_hcon->intr_cid = 0;

    if (!p_hcon->ctrl_cid && !p_hcon->intr_cid) {
        hh_cb.devices[dhandle].state = HID_DEV_NO_CONN;
        p_hcon->conn_state = HID_CONN_STATE_UNUSED;

        if (!ack_needed)
            disc_res = btm_get_acl_disc_reason_code();

        hid_close_evt_reason = p_hcon->disc_reason;

        if (disc_res == HCI_ERR_AUTH_FAILURE || disc_res == HCI_ERR_KEY_MISSING || disc_res == HCI_ERR_HOST_REJECT_SECURITY ||
            disc_res == HCI_ERR_PAIRING_NOT_ALLOWED || disc_res == HCI_ERR_UNIT_KEY_USED || disc_res == HCI_ERR_PAIRING_WITH_UNIT_KEY_NOT_SUPPORTED ||
            disc_res == HCI_ERR_ENCRY_MODE_NOT_ACCEPTABLE || disc_res == HCI_ERR_REPEATED_ATTEMPTS) {
            hid_close_evt_reason = HID_ERR_AUTH_FAILED;
        }

        (*hh_cb.callback)(dhandle, HID_HDEV_EVT_CLOSE, hid_close_evt_reason, NULL);
    }
}

static void hidh_l2cif_disconnect_cfm(UINT16 l2cap_cid, UINT16 result) {
    UINT8 dhandle;
    tHID_CONN* p_hcon = NULL;

    if ((dhandle = find_conn_by_cid(l2cap_cid)) != HID_HOST_MAX_DEVICES)
        p_hcon = &hh_cb.devices[dhandle].conn;

    if (!p_hcon) {
        HIDH_TRACE_WARNING1("HID - Rcvd L2CAP disc cfm, unknown CID: 0x%x", l2cap_cid);
        return;
    }

    HIDH_TRACE_EVENT1("HID - Rcvd L2CAP disc cfm, CID: 0x%x", l2cap_cid);

    if (l2cap_cid == p_hcon->ctrl_cid)
        p_hcon->ctrl_cid = 0;
    else
        p_hcon->intr_cid = 0;

    if (!p_hcon->ctrl_cid && !p_hcon->intr_cid) {
        hh_cb.devices[dhandle].state = HID_DEV_NO_CONN;
        p_hcon->conn_state = HID_CONN_STATE_UNUSED;
        (*hh_cb.callback)(dhandle, HID_HDEV_EVT_CLOSE, p_hcon->disc_reason, NULL);
    }
}

static void hidh_l2cif_cong_ind(UINT16 l2cap_cid, BOOLEAN congested) {
    UINT8 dhandle;
    tHID_CONN* p_hcon = NULL;

    if ((dhandle = find_conn_by_cid(l2cap_cid)) != HID_HOST_MAX_DEVICES)
        p_hcon = &hh_cb.devices[dhandle].conn;

    if (!p_hcon) {
        HIDH_TRACE_WARNING1("HID - Rcvd L2CAP congestion status, unknown CID: 0x%x", l2cap_cid);
        return;
    }

    HIDH_TRACE_EVENT2("HID - Rcvd L2CAP congestion status, CID: 0x%x  Cong: %d", l2cap_cid, congested);

    if (congested)
        p_hcon->conn_flags |= HID_CONN_FLAGS_CONGESTED;
    else
        p_hcon->conn_flags &= ~HID_CONN_FLAGS_CONGESTED;
}
