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
 *  This file contains functions that handle BTM interface functions for the
 *  Bluetooth device including Reset, HCI buffer size and others.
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

#define BOOLIFY_TERNARY(expr_) ((expr_) ? 1 : 0)

/* The default class of device. */
#ifndef BTM_INIT_CLASS_OF_DEVICE
#define BTM_INIT_CLASS_OF_DEVICE "\x00\x1F\x00"
#endif

#ifndef BTM_DEV_RESET_TIMEOUT
#define BTM_DEV_RESET_TIMEOUT 4
#endif

#define BTM_DEV_REPLY_TIMEOUT 1
#define BTM_INFO_TIMEOUT 5

#ifndef BTM_SCO_HOST_BUF_SIZE
#define BTM_SCO_HOST_BUF_SIZE 0x1e
#endif

static tBTM_SEC_DEV_REC* btm_find_oldest_dev(void);
void btm_db_reset(void);
static void btm_dev_reset(void);
void btm_get_hci_buf_size(void);
void btm_get_local_version(void);
void btm_get_local_features(void);
static void btm_continue_reset(void);
static void btm_after_reset_hold_complete(void);

static LAP const general_inq_lap = {0x9e, 0x8b, 0x33};
static LAP const limited_inq_lap = {0x9e, 0x8b, 0x00};

tBTM_SEC_DEV_REC* btm_sec_alloc_dev(BD_ADDR bd_addr) {
    tBTM_SEC_DEV_REC* p_dev_rec = NULL;
    tBTM_INQ_INFO* p_inq_info;
    int i;

    for (i = 0; i < BTM_SEC_MAX_DEVICE_RECORDS; ++i) {
        if (!(btm_cb.sec_dev_rec[i].sec_flags & BTM_SEC_IN_USE)) {
            p_dev_rec = &btm_cb.sec_dev_rec[i];
            break;
        }
    }

    if (!p_dev_rec)
        p_dev_rec = btm_find_oldest_dev();

    memset(p_dev_rec, 0, sizeof(tBTM_SEC_DEV_REC));

    p_dev_rec->sec_flags = BTM_SEC_IN_USE;
    p_dev_rec->sec_acl_connected = FALSE;

    if ((p_inq_info = BTM_InqDbRead(bd_addr)) != NULL) {
        memcpy(p_dev_rec->dev_class, p_inq_info->results.dev_class, DEV_CLASS_LEN);
    } else {
        memcpy(p_dev_rec->dev_class, btm_cb.connecting_dc, DEV_CLASS_LEN);
    }

    memcpy(p_dev_rec->bd_addr, bd_addr, BD_ADDR_LEN);

    p_dev_rec->hci_handle = BTM_GetHCIConnHandle(bd_addr);
    p_dev_rec->timestamp = btm_cb.dev_rec_count++;

    return p_dev_rec;
}

tBTM_SEC_DEV_REC* btm_find_dev_by_handle(tHCI_HANDLE handle) {
    tBTM_SEC_DEV_REC* p_dev_rec = btm_cb.sec_dev_rec;
    int i;

    /* explicitly post-increment */
    for (i = 0; i < BTM_SEC_MAX_DEVICE_RECORDS; i++, p_dev_rec++) {
        if (p_dev_rec->sec_flags & BTM_SEC_IN_USE && p_dev_rec->hci_handle == handle) {
            return p_dev_rec;
        }
    }

    return NULL;
}

tBTM_SEC_DEV_REC* btm_find_dev(BD_ADDR bd_addr) {
    tBTM_SEC_DEV_REC* p_dev_rec = btm_cb.sec_dev_rec;
    int i;

    /* explicitly post-increment */
    for (i = 0; i < BTM_SEC_MAX_DEVICE_RECORDS; i++, p_dev_rec++) {
        if (p_dev_rec->sec_flags & BTM_SEC_IN_USE && memcmp(p_dev_rec->bd_addr, bd_addr, BD_ADDR_LEN) == 0) {
            return p_dev_rec;
        }
    }

    return NULL;
}

static tBTM_SEC_DEV_REC* btm_find_oldest_dev(void) {
    tBTM_SEC_DEV_REC* p_dev_rec = btm_cb.sec_dev_rec;
    tBTM_SEC_DEV_REC* p_oldest = p_dev_rec;
    UINT32 ot = 0xffffffff;
    int i;

    /* explicitly post-increment */
    for (i = 0; i < BTM_SEC_MAX_DEVICE_RECORDS; i++, p_dev_rec++) {
        if (p_dev_rec->sec_flags & BTM_SEC_IN_USE && !(p_dev_rec->sec_flags & BTM_SEC_LINK_KEY_KNOWN)) {
            if (p_dev_rec->timestamp < ot) {
                p_oldest = p_dev_rec;
                ot = p_dev_rec->timestamp;
            }
        }
    }

    if (ot != 0xffffffff)
        return p_oldest;

    p_dev_rec = btm_cb.sec_dev_rec;

    /* explicitly post-increment */
    for (i = 0; i < BTM_SEC_MAX_DEVICE_RECORDS; i++, p_dev_rec++) {
        if (p_dev_rec->sec_flags & BTM_SEC_IN_USE) {
            if (p_dev_rec->timestamp < ot) {
                p_oldest = p_dev_rec;
                ot = p_dev_rec->timestamp;
            }
        }
    }

    return p_oldest;
}

void btm_dev_init(void) {
    memcpy(btm_cb.devcb.dev_class, (UINT8*)BTM_INIT_CLASS_OF_DEVICE, DEV_CLASS_LEN);

    // TODO: constant?
    btm_cb.devcb.page_timeout = 0x1400;

    btm_cb.devcb.reset_timer.param = (TIMER_PARAM_TYPE)TT_DEV_RESET;
    btm_cb.devcb.rln_timer.param = (TIMER_PARAM_TYPE)TT_DEV_RLN;
    btm_cb.devcb.rlinkp_timer.param = (TIMER_PARAM_TYPE)TT_DEV_RLNKP;

    btm_cb.btm_acl_pkt_types_supported = BTM_ACL_PKT_TYPES_MASK_DH1 | BTM_ACL_PKT_TYPES_MASK_DM1 | BTM_ACL_PKT_TYPES_MASK_DH3 |
                                         BTM_ACL_PKT_TYPES_MASK_DM3 | BTM_ACL_PKT_TYPES_MASK_DH5 | BTM_ACL_PKT_TYPES_MASK_DM5;

    btm_cb.btm_sco_pkt_types_supported = BTM_SCO_PKT_TYPES_MASK_HV1 | BTM_SCO_PKT_TYPES_MASK_HV2 | BTM_SCO_PKT_TYPES_MASK_HV3 |
                                         BTM_SCO_PKT_TYPES_MASK_EV3 | BTM_SCO_PKT_TYPES_MASK_EV4 | BTM_SCO_PKT_TYPES_MASK_EV5;

    btm_cb.first_disabled_channel = BTM_AFH_NO_CHANNEL;
    btm_cb.last_disabled_channel = BTM_AFH_NO_CHANNEL;

    btm_dev_reset();
}

void btm_db_reset(void) {
    tBTM_CMPL_CB* p_cb;
    tBTM_STATUS status = BTM_DEV_RESET;

    btm_inq_db_reset();
    btm_discovery_db_reset();

    if (btm_cb.devcb.p_rln_cmpl_cb) {
        p_cb = btm_cb.devcb.p_rln_cmpl_cb;
        btm_cb.devcb.p_rln_cmpl_cb = NULL;

        if (p_cb)
            (*p_cb)(NULL);
    }

    if (btm_cb.devcb.p_rlinkp_cmpl_cb) {
        p_cb = btm_cb.devcb.p_rlinkp_cmpl_cb;
        btm_cb.devcb.p_rlinkp_cmpl_cb = NULL;

        if (p_cb)
            (*p_cb)(&status);
    }

    if (btm_cb.devcb.p_rssi_cmpl_cb) {
        p_cb = btm_cb.devcb.p_rssi_cmpl_cb;
        btm_cb.devcb.p_rssi_cmpl_cb = NULL;

        if (p_cb)
            (*p_cb)(&status);
    }
}

void BTM_DeviceReset(tBTM_CMPL_CB* p_cb) {
    if (!btm_cb.devcb.p_reset_cmpl_cb || btm_cb.devcb.p_reset_cmpl_cb == p_cb) {
        btm_acl_device_down();

        btm_db_reset();

        btm_cb.devcb.p_reset_cmpl_cb = p_cb;

        btm_dev_reset();

        btm_report_device_status(BTM_DEV_STATUS_DOWN);
    }
}

void BTM_SendHciReset(tBTM_CMPL_CB* p_cb) {
    if (!btm_cb.devcb.p_reset_cmpl_cb || btm_cb.devcb.p_reset_cmpl_cb == p_cb || btm_cb.devcb.p_reset_only_cmpl_cb == p_cb) {
        btm_acl_device_down();

        btm_db_reset();

        btm_cb.devcb.p_reset_only_cmpl_cb = p_cb;

        btm_dev_reset();

        btm_report_device_status(BTM_DEV_STATUS_DOWN);
    }
}

BOOLEAN BTM_IsDeviceUp(void) {
    return btm_cb.devcb.state == BTM_DEV_STATE_READY;
}

tBTM_STATUS BTM_SetAfhChannels(UINT8 first, UINT8 last) {
    BTM_TRACE_API4("BTM_SetAfhChannels first: %d (%d) last: %d (%d)", first, btm_cb.first_disabled_channel, last, btm_cb.last_disabled_channel);

    if (!HCI_LMP_AFH_CAP_MASTR_SUPPORTED(btm_cb.devcb.local_features) && !HCI_LMP_AFH_CLASS_SLAVE_SUPPORTED(btm_cb.devcb.local_features) &&
        !HCI_LMP_AFH_CLASS_MASTR_SUPPORTED(btm_cb.devcb.local_features)) {
        return BTM_MODE_UNSUPPORTED;
    }

    if (btm_cb.first_disabled_channel != first || btm_cb.last_disabled_channel != last) {
        if (btsnd_hcic_set_afh_channels(first, last)) {
            btm_cb.first_disabled_channel = first;
            btm_cb.last_disabled_channel = last;
        } else {
            return BTM_NO_RESOURCES;
        }
    }

    return BTM_SUCCESS;
}

void btm_dev_timeout(TIMER_LIST_ENT* p_tle) {
    TIMER_PARAM_TYPE timer_type = p_tle->param;

    if (timer_type == (TIMER_PARAM_TYPE)TT_DEV_RESET) {
        switch (btm_cb.devcb.state) {
        case BTM_DEV_STATE_WAIT_RESET_CMPLT:
            btm_dev_reset();
            break;

        case BTM_DEV_STATE_WAIT_AFTER_RESET:
            btm_after_reset_hold_complete();
            break;

        case BTM_DEV_STATE_2:
            btm_get_hci_buf_size();
            break;

        case BTM_DEV_STATE_3:
            btm_get_local_version();
            break;
        }
    } else if (timer_type == (TIMER_PARAM_TYPE)TT_DEV_RLN) {
        tBTM_CMPL_CB* p_cb = btm_cb.devcb.p_rln_cmpl_cb;

        btm_cb.devcb.p_rln_cmpl_cb = NULL;

        if (p_cb)
            (*p_cb)(NULL);
    }
}

void btm_reset_complete(void) {
    BTM_TRACE_EVENT0("btm_reset_complete");

    if (btm_cb.devcb.p_reset_only_cmpl_cb) {
        tBTM_CMPL_CB* p_cb = btm_cb.devcb.p_reset_only_cmpl_cb;

        btm_cb.devcb.p_reset_only_cmpl_cb = NULL;

        (*p_cb)(NULL);
    } else if (btm_cb.devcb.state == BTM_DEV_STATE_WAIT_RESET_CMPLT) {
        l2cu_device_reset();

        btm_cb.btm_inq_vars.inq_scan_window = HCI_DEF_INQUIRYSCAN_WINDOW;
        btm_cb.btm_inq_vars.inq_scan_period = HCI_DEF_INQUIRYSCAN_INTERVAL;
        btm_cb.btm_inq_vars.inq_scan_type = HCI_DEF_SCAN_TYPE;

        btm_cb.btm_inq_vars.page_scan_window = HCI_DEF_PAGESCAN_WINDOW;
        btm_cb.btm_inq_vars.page_scan_period = HCI_DEF_PAGESCAN_INTERVAL;
        btm_cb.btm_inq_vars.page_scan_type = HCI_DEF_SCAN_TYPE;

        btm_after_reset_hold_complete();
    }
}

void btm_read_hci_buf_size_complete(UINT8* p, UINT16 evt_len) {
    UINT8 status;
    UINT8 lm_sco_buf_size;
    UINT16 lm_num_acl_bufs;
    UINT16 lm_num_sco_bufs;
    UINT16 acl_buf_size;

    STREAM_TO_UINT8(status,p);

    if (status == HCI_SUCCESS) {
        STREAM_TO_UINT16(btu_cb.hcit_acl_data_size,p);
        STREAM_TO_UINT8(lm_sco_buf_size,p);
        STREAM_TO_UINT16(lm_num_acl_bufs,p);
        STREAM_TO_UINT16(lm_num_sco_bufs,p);

        btu_cb.hcit_acl_pkt_size = btu_cb.hcit_acl_data_size + HCI_DATA_PREAMBLE_SIZE;

        l2c_link_processs_num_bufs(lm_num_acl_bufs);

        acl_buf_size = L2CAP_MTU_SIZE;

        btsnd_hcic_set_host_buf_size(acl_buf_size, BTM_SCO_HOST_BUF_SIZE, L2CAP_HOST_FC_ACL_BUFS, 10);
    }

    btm_cb.devcb.state = BTM_DEV_STATE_3;
    btm_cb.devcb.retry_count = 5;

    btm_get_local_version();
}

void btm_read_local_version_complete(UINT8* p, UINT16 evt_len) {
    tBTM_VERSION_INFO* p_vi = &btm_cb.devcb.local_version;
    UINT8 status;

    STREAM_TO_UINT8(status,p);

    if (status == HCI_SUCCESS) {
        STREAM_TO_UINT8(p_vi->hci_version,p);
        STREAM_TO_UINT16(p_vi->hci_revision,p);
        STREAM_TO_UINT8(p_vi->lmp_version,p);
        STREAM_TO_UINT16(p_vi->manufacturer,p);
        STREAM_TO_UINT16(p_vi->lmp_subversion,p);
    }

    btm_cb.devcb.state = BTM_DEV_STATE_4;
    btm_cb.devcb.retry_count = 5;

    btm_get_local_features();
}

void btm_read_local_features_complete(UINT8* p, UINT16 evt_len) {
    tBTM_DEVCB* p_devcb = &btm_cb.devcb;
    tBTM_CMPL_CB* p_cb = p_devcb->p_reset_cmpl_cb;
    UINT8 status;
    UINT16 xx;
    UINT8 last;
    UINT8 first;

    p_devcb->p_reset_cmpl_cb = NULL;

    STREAM_TO_UINT8(status,p);

    if (status != HCI_SUCCESS)
        return;

    p_devcb->state = BTM_DEV_STATE_READY;

    for (xx = 0; xx < HCI_NUM_FEATURE_BYTES; ++xx)
        STREAM_TO_UINT8(p_devcb->local_features[xx],p);

    btm_cb.btm_acl_pkt_types_supported = BTM_ACL_PKT_TYPES_MASK_DH1 | BTM_ACL_PKT_TYPES_MASK_DM1;

    if (HCI_3_SLOT_PACKETS_SUPPORTED(p_devcb->local_features)) {
        btm_cb.btm_acl_pkt_types_supported |= BTM_ACL_PKT_TYPES_MASK_DH3 | BTM_ACL_PKT_TYPES_MASK_DM3;
    }

    if (HCI_5_SLOT_PACKETS_SUPPORTED(p_devcb->local_features)) {
        btm_cb.btm_acl_pkt_types_supported |= BTM_ACL_PKT_TYPES_MASK_DH5 | BTM_ACL_PKT_TYPES_MASK_DM5;
    }

    if (btm_cb.devcb.local_version.hci_version >= HCI_PROTO_VERSION_2_0) {
        if (!HCI_EDR_ACL_2MPS_SUPPORTED(p_devcb->local_features)) {
            btm_cb.btm_acl_pkt_types_supported |= BTM_ACL_PKT_TYPES_MASK_NO_2_DH1 | BTM_ACL_PKT_TYPES_MASK_NO_2_DH3 | BTM_ACL_PKT_TYPES_MASK_NO_2_DH5;
        }

        if (!HCI_EDR_ACL_3MPS_SUPPORTED(p_devcb->local_features)) {
            btm_cb.btm_acl_pkt_types_supported |= BTM_ACL_PKT_TYPES_MASK_NO_3_DH1 | BTM_ACL_PKT_TYPES_MASK_NO_3_DH3 | BTM_ACL_PKT_TYPES_MASK_NO_3_DH5;
        }

        if (HCI_EDR_ACL_2MPS_SUPPORTED(p_devcb->local_features) || HCI_EDR_ACL_3MPS_SUPPORTED(p_devcb->local_features)) {
            if (!HCI_3_SLOT_EDR_ACL_SUPPORTED(p_devcb->local_features)) {
                btm_cb.btm_acl_pkt_types_supported |= BTM_ACL_PKT_TYPES_MASK_NO_2_DH3 | BTM_ACL_PKT_TYPES_MASK_NO_3_DH3;
            }

            if (!HCI_5_SLOT_EDR_ACL_SUPPORTED(p_devcb->local_features)) {
                btm_cb.btm_acl_pkt_types_supported |= BTM_ACL_PKT_TYPES_MASK_NO_2_DH5 | BTM_ACL_PKT_TYPES_MASK_NO_3_DH5;
            }
        }
    }

    BTM_TRACE_DEBUG1("Local supported ACL packet types: 0x%04x", btm_cb.btm_acl_pkt_types_supported);

    btm_cb.btm_sco_pkt_types_supported = 0;
    btm_cb.sco_cb.esco_supported = FALSE;

    if (HCI_SCO_LINK_SUPPORTED(p_devcb->local_features)) {
        btm_cb.btm_sco_pkt_types_supported = BTM_SCO_PKT_TYPES_MASK_HV1;

        if (HCI_HV2_PACKETS_SUPPORTED(p_devcb->local_features))
            btm_cb.btm_sco_pkt_types_supported |= BTM_SCO_PKT_TYPES_MASK_HV2;

        if (HCI_HV3_PACKETS_SUPPORTED(p_devcb->local_features))
            btm_cb.btm_sco_pkt_types_supported |= BTM_SCO_PKT_TYPES_MASK_HV3;
    }

    if (HCI_ESCO_EV3_SUPPORTED(p_devcb->local_features))
        btm_cb.btm_sco_pkt_types_supported |= BTM_SCO_PKT_TYPES_MASK_EV3;

    if (HCI_ESCO_EV4_SUPPORTED(p_devcb->local_features))
        btm_cb.btm_sco_pkt_types_supported |= BTM_SCO_PKT_TYPES_MASK_EV4;

    if (HCI_ESCO_EV5_SUPPORTED(p_devcb->local_features))
        btm_cb.btm_sco_pkt_types_supported |= BTM_SCO_PKT_TYPES_MASK_EV5;

    if (btm_cb.btm_sco_pkt_types_supported & BTM_ESCO_LINK_ONLY_MASK) {
        btm_cb.sco_cb.esco_supported = TRUE;

        if (HCI_EDR_ESCO_2MPS_SUPPORTED(p_devcb->local_features)) {
            if (!HCI_3_SLOT_EDR_ESCO_SUPPORTED(p_devcb->local_features)) {
                btm_cb.btm_sco_pkt_types_supported |= BTM_SCO_PKT_TYPES_MASK_NO_2_EV5;
            }
        } else {
            btm_cb.btm_sco_pkt_types_supported |= BTM_SCO_PKT_TYPES_MASK_NO_2_EV3 | BTM_SCO_PKT_TYPES_MASK_NO_2_EV5;
        }

        if (HCI_EDR_ESCO_3MPS_SUPPORTED(p_devcb->local_features)) {
            if (!HCI_3_SLOT_EDR_ESCO_SUPPORTED(p_devcb->local_features)) {
                btm_cb.btm_sco_pkt_types_supported |= BTM_SCO_PKT_TYPES_MASK_NO_3_EV5;
            }
        } else {
            btm_cb.btm_sco_pkt_types_supported |= BTM_SCO_PKT_TYPES_MASK_NO_3_EV3 | BTM_SCO_PKT_TYPES_MASK_NO_3_EV5;
        }
    }

    BTM_TRACE_DEBUG1("Local supported SCO packet types: 0x%04x", btm_cb.btm_sco_pkt_types_supported);

    if (HCI_SWITCH_SUPPORTED(p_devcb->local_features))
        btm_cb.btm_def_link_policy |= HCI_ENABLE_MASTER_SLAVE_SWITCH;
    else
        btm_cb.btm_def_link_policy &= ~HCI_ENABLE_MASTER_SLAVE_SWITCH;

    if (HCI_HOLD_MODE_SUPPORTED(p_devcb->local_features))
        btm_cb.btm_def_link_policy |= HCI_ENABLE_HOLD_MODE;
    else
        btm_cb.btm_def_link_policy &= ~HCI_ENABLE_HOLD_MODE;

    if (HCI_SNIFF_MODE_SUPPORTED(p_devcb->local_features))
        btm_cb.btm_def_link_policy |= HCI_ENABLE_SNIFF_MODE;
    else
        btm_cb.btm_def_link_policy &= ~HCI_ENABLE_SNIFF_MODE;

    if (HCI_PARK_MODE_SUPPORTED(p_devcb->local_features))
        btm_cb.btm_def_link_policy |= HCI_ENABLE_PARK_MODE;
    else
        btm_cb.btm_def_link_policy &= ~HCI_ENABLE_PARK_MODE;

    btm_sec_dev_reset();

    if (btm_cb.last_disabled_channel != BTM_AFH_NO_CHANNEL) {
        last = btm_cb.last_disabled_channel;
        first = btm_cb.first_disabled_channel;
        btm_cb.last_disabled_channel = BTM_AFH_NO_CHANNEL;
        btm_cb.first_disabled_channel = BTM_AFH_NO_CHANNEL;
        BTM_SetAfhChannels(first, last);
    }

    if (HCI_LMP_INQ_RSSI_SUPPORTED(p_devcb->local_features))
        BTM_SetInquiryMode(BTM_INQ_RESULT_WITH_RSSI);

    BTM_SetPageScanType(BTM_DEFAULT_SCAN_TYPE);
    BTM_SetInquiryScanType(BTM_DEFAULT_SCAN_TYPE);

    btm_report_device_status(BTM_DEV_STATUS_UP);

    if (p_cb)
        (*p_cb)(NULL);
}

tBTM_STATUS BTM_SetLocalDeviceName(char* p_name) {
    void* p_buf;
    UINT8* p;

    if (!p_name)
        return BTM_ILLEGAL_VALUE;

    if (btm_cb.devcb.state == BTM_DEV_STATE_WAIT_RESET_CMPLT || btm_cb.devcb.state == BTM_DEV_STATE_WAIT_AFTER_RESET) {
        return BTM_DEV_RESET;
    }

    if ((p_buf = HCI_GET_CMD_BUF(HCIC_PARAM_SIZE_CHANGE_NAME)) != NULL) {
        p = (UINT8*)btm_cb.cfg.bd_name;
        if (p != (UINT8*)p_name) {
            memset(btm_cb.cfg.bd_name, 0, BTM_MAX_LOC_BD_NAME_LEN + 1);
            BCM_STRNCPY_S(btm_cb.cfg.bd_name, BTM_MAX_LOC_BD_NAME_LEN + 1, p_name, BTM_MAX_LOC_BD_NAME_LEN);
        }

        ((void (*)(void*, BD_NAME))btsnd_hcic_change_name)(p_buf, p);
        return BTM_CMD_STARTED;
    } else {
        return BTM_NO_RESOURCES;
    }
}

void btm_read_local_name_complete(UINT8* p, UINT16 evt_len) {
    tBTM_CMPL_CB* p_cb = btm_cb.devcb.p_rln_cmpl_cb;
    UINT8 status;

    btu_stop_timer(&btm_cb.devcb.rln_timer);

    btm_cb.devcb.p_rln_cmpl_cb = NULL;

    if (p_cb) {
        STREAM_TO_UINT8(status,p);

        if (status == HCI_SUCCESS)
            (*p_cb)(p);
        else
            (*p_cb)(NULL);
    }
}

tBTM_STATUS BTM_ReadLocalDeviceAddr(tBTM_CMPL_CB* p_cb) {
    if (p_cb)
        (*p_cb)(btm_cb.devcb.local_addr);

    return BTM_SUCCESS;
}

void btm_read_local_addr_complete(UINT8* p, UINT16 evt_len) {
    UINT8 status;

    STREAM_TO_UINT8(status,p);

    if (status == HCI_SUCCESS)
        STREAM_TO_BDADDR( btm_cb.devcb.local_addr,p);
}

tBTM_STATUS BTM_ReadLocalVersion(tBTM_VERSION_INFO* p_vers) {
    if (btm_cb.devcb.state < BTM_DEV_STATE_4)
        return BTM_DEV_RESET;

    *p_vers = btm_cb.devcb.local_version;

    return BTM_SUCCESS;
}

tBTM_STATUS BTM_SetDeviceClass(DEV_CLASS dev_class) {
    void* p_buf;

    memcpy(btm_cb.devcb.dev_class, dev_class, DEV_CLASS_LEN);

    if (btm_cb.devcb.state == BTM_DEV_STATE_WAIT_RESET_CMPLT || btm_cb.devcb.state == BTM_DEV_STATE_WAIT_AFTER_RESET) {
        return BTM_DEV_RESET;
    }

    if ((p_buf = HCI_GET_CMD_BUF(HCIC_PARAM_SIZE_WRITE_PARAM3)) != NULL) {
        ((void (*)(void*, DEV_CLASS))btsnd_hcic_write_dev_class)(p_buf, dev_class);
        return BTM_SUCCESS;
    }

    return BTM_NO_RESOURCES;
}

DEV_CLASS_PTR BTM_ReadDeviceClass(void) {
    return btm_cb.devcb.dev_class;
}

UINT8* BTM_ReadLocalFeatures(void) {
    return btm_cb.devcb.local_features;
}

tBTM_DEV_STATUS_CB* BTM_RegisterForDeviceStatusNotif(tBTM_DEV_STATUS_CB* p_cb) {
    tBTM_DEV_STATUS_CB* p_prev = btm_cb.devcb.p_dev_status_cb;

    btm_cb.devcb.p_dev_status_cb = p_cb;

    return p_prev;
}

tBTM_STATUS BTM_VendorSpecificCommand(UINT16 opcode, UINT8 param_len, UINT8* p_param_buf, tBTM_VSC_CMPL_CB* p_cb) {
    void* p_buf;

    BTM_TRACE_EVENT2("BTM: BTM_VendorSpecificCommand: Opcode: 0x%04X, ParamLen: %i.", opcode, param_len);

    if (btm_cb.devcb.vsc_busy) {
        BTM_TRACE_EVENT0("BTM: Unable to send vendor specific command "
                         "(controller is busy).");

        return BTM_BUSY;
    }

    if ((p_buf = GKI_getbuf(sizeof(BT_HDR) + param_len + HCIC_PREAMBLE_SIZE)) != NULL) {
        btm_cb.devcb.p_vsc_cmpl_cb = (tBTM_CMPL_CB*)p_cb;

        if (p_cb)
            btm_cb.devcb.vsc_busy = TRUE;

        ((void (*)(void*, UINT16, UINT8, UINT8*))btsnd_hcic_vendor_spec_cmd)(p_buf, opcode, param_len, p_param_buf);

        if (p_cb)
            return BTM_CMD_STARTED;
        else
            return BTM_SUCCESS;
    } else {
        return BTM_NO_RESOURCES;
    }
}

void btm_vsc_complete(UINT8* p, UINT16 opcode, UINT16 evt_len) {
    tBTM_CMPL_CB* p_cb = btm_cb.devcb.p_vsc_cmpl_cb;
    tBTM_VSC_CMPL vcs_cplt_params;
    UINT8* p_dest = vcs_cplt_params.param_buf;

    btm_cb.devcb.vsc_busy = FALSE;
    btm_cb.devcb.p_vsc_cmpl_cb = NULL;

    if (p_cb) {
        vcs_cplt_params.opcode = opcode;
        vcs_cplt_params.param_len = evt_len;
        memcpy(p_dest, p, evt_len);

        (*p_cb)(&vcs_cplt_params);
    }
}

tBTM_STATUS BTM_RegisterForVSEvents(tBTM_VS_EVT_CB* p_cb) {
    if (btm_cb.devcb.p_vend_spec_cb && p_cb)
        return BTM_BUSY;

    btm_cb.devcb.p_vend_spec_cb = p_cb;

    return BTM_SUCCESS;
}

void btm_vendor_specific_evt(UINT8* p, UINT8 evt_len) {
    tBTM_DEVCB* p_devcb = &btm_cb.devcb;

    if (p_devcb->local_version.manufacturer != LMP_COMPID_ZEEVO)  // ???
    {
        BTM_TRACE_EVENT0("BTM Event: Received a vendor specific event from controller");
    }

    p_devcb->p_vsc_cmpl_cb = NULL;
    p_devcb->vsc_busy = FALSE;

    if (p_devcb->p_vend_spec_cb)
        (*p_devcb->p_vend_spec_cb)(evt_len, p);
}

tBTM_STATUS BTM_WritePageTimeout(UINT16 timeout) {
    void* p_buf;

    BTM_TRACE_EVENT1("BTM: BTM_WritePageTimeout: Timeout: %d.", timeout);

    btm_cb.devcb.page_timeout = timeout * 625 / 1000;

    if ((p_buf = HCI_GET_CMD_BUF(HCIC_PARAM_SIZE_WRITE_PARAM2)) != NULL) {
        ((void (*)(void*, UINT16))btsnd_hcic_write_page_tout)(p_buf, timeout);
        return BTM_SUCCESS;
    } else {
        return BTM_NO_RESOURCES;
    }
}

tBTM_STATUS BTM_ReadStoredLinkKey(BD_ADDR bd_addr, tBTM_CMPL_CB* p_cb) {
    void* p_buf;
    BD_ADDR local_bd_addr;
    BOOLEAN read_all_flag = FALSE;

    if (btm_cb.devcb.p_stored_link_key_cmpl_cb)
        return BTM_BUSY;

    if (!bd_addr) {
        read_all_flag = TRUE;

        bd_addr = local_bd_addr;
    }

    BTM_TRACE_EVENT1("BTM: BTM_ReadStoredLinkKey: Read_All: %s", read_all_flag ? "TRUE" : "FALSE");

    if ((p_buf = HCI_GET_CMD_BUF(HCIC_PARAM_SIZE_READ_STORED_KEY)) != NULL) {
        btm_cb.devcb.p_stored_link_key_cmpl_cb = p_cb;

        ((void (*)(void*, BD_ADDR, BOOLEAN))btsnd_hcic_read_stored_key)(p_buf, bd_addr, read_all_flag);
        return BTM_SUCCESS;
    } else {
        return BTM_NO_RESOURCES;
    }
}

tBTM_STATUS BTM_WriteStoredLinkKey(UINT8 num_keys, BD_ADDR* bd_addr, LINK_KEY* link_key, tBTM_CMPL_CB* p_cb) {
    void* p_buf;

    if (btm_cb.devcb.p_stored_link_key_cmpl_cb)
        return BTM_BUSY;

    BTM_TRACE_EVENT1("BTM: BTM_WriteStoredLinkKey: num_keys: %d", num_keys);

    if (num_keys > HCI_MAX_NUM_OF_LINK_KEYS_PER_CMD)
        num_keys = HCI_MAX_NUM_OF_LINK_KEYS_PER_CMD;

    if ((p_buf = HCI_GET_CMD_BUF(1 + num_keys * (BD_ADDR_LEN + LINK_KEY_LEN))) != NULL) {
        btm_cb.devcb.p_stored_link_key_cmpl_cb = p_cb;
        ((void (*)(void*, UINT8, BD_ADDR*, LINK_KEY*))btsnd_hcic_write_stored_key)(p_buf, num_keys, bd_addr, link_key);

        return BTM_SUCCESS;
    } else {
        return BTM_NO_RESOURCES;
    }
}

tBTM_STATUS BTM_DeleteStoredLinkKey(BD_ADDR bd_addr, tBTM_CMPL_CB* p_cb) {
    BD_ADDR local_bd_addr;
    BOOLEAN delete_all_flag = FALSE;

    if (btm_cb.devcb.p_stored_link_key_cmpl_cb)
        return BTM_BUSY;

    if (!bd_addr) {
        delete_all_flag = TRUE;

        bd_addr = local_bd_addr;
    }

    BTM_TRACE_EVENT1("BTM: BTM_DeleteStoredLinkKey: delete_all_flag: %s", delete_all_flag ? "TRUE" : "FALSE");

    btm_cb.devcb.p_stored_link_key_cmpl_cb = p_cb;

    if (!btsnd_hcic_delete_stored_key(bd_addr, delete_all_flag))
        return BTM_NO_RESOURCES;
    else
        return BTM_SUCCESS;
}

void btm_read_stored_link_key_complete(UINT8* p) {
    tBTM_CMPL_CB* p_cb = btm_cb.devcb.p_stored_link_key_cmpl_cb;
    tBTM_READ_STORED_LINK_KEY_COMPLETE result;

    btm_cb.devcb.p_stored_link_key_cmpl_cb = NULL;

    if (p_cb) {
        result.event = BTM_CB_EVT_READ_STORED_LINK_KEYS;

        STREAM_TO_UINT8(result.status,p);
        STREAM_TO_UINT16(result.max_keys,p);
        STREAM_TO_UINT16(result.read_keys,p);

        (*p_cb)(&result);
    }
}

void btm_write_stored_link_key_complete(UINT8* p) {
    tBTM_CMPL_CB* p_cb = btm_cb.devcb.p_stored_link_key_cmpl_cb;
    tBTM_WRITE_STORED_LINK_KEY_COMPLETE result;

    btm_cb.devcb.p_stored_link_key_cmpl_cb = NULL;

    if (p_cb) {
        result.event = BTM_CB_EVT_WRITE_STORED_LINK_KEYS;

        STREAM_TO_UINT8(result.status,p);
        STREAM_TO_UINT8(result.num_keys,p);

        (*p_cb)(&result);
    }
}

void btm_delete_stored_link_key_complete(UINT8* p) {
    tBTM_CMPL_CB* p_cb = btm_cb.devcb.p_stored_link_key_cmpl_cb;
    tBTM_DELETE_STORED_LINK_KEY_COMPLETE result;

    btm_cb.devcb.p_stored_link_key_cmpl_cb = NULL;

    if (p_cb) {
        result.event = BTM_CB_EVT_DELETE_STORED_LINK_KEYS;

        STREAM_TO_UINT8(result.status,p);
        STREAM_TO_UINT16(result.num_keys,p);

        (*p_cb)(&result);
    }
}

void btm_return_link_keys_evt(tBTM_RETURN_LINK_KEYS_EVT* result) {
    tBTM_CMPL_CB* p_cb = btm_cb.devcb.p_stored_link_key_cmpl_cb;
    UINT8 i;
    UINT8* p;
    UINT8* p1;
    UINT8 bd_addr[BD_ADDR_LEN];
    UINT8 link_key[LINK_KEY_LEN];

    if (p_cb) {
        p = (UINT8*)(result + 1);

        for (i = 0; i < result->num_keys; ++i) {
            p1 = p;

            REVERSE_STREAM_TO_ARRAY( bd_addr,p1, BD_ADDR_LEN);
            REVERSE_STREAM_TO_ARRAY( link_key,p1, LINK_KEY_LEN);

            ARRAY_TO_STREAM(p, bd_addr, BD_ADDR_LEN);
            ARRAY_TO_STREAM(p, link_key, LINK_KEY_LEN);
        }

        (*p_cb)(result);
    }
}

void btm_report_device_status(tBTM_DEV_STATUS status) {
    tBTM_DEV_STATUS_CB* p_cb = btm_cb.devcb.p_dev_status_cb;

    if (p_cb)
        (*p_cb)(status);
}

void btm_discovery_db_init(void) {
    btm_cb.p_btm_ddb = (tBTM_DISCOVERY_DB*)btm_cb.btm_disc_vars.btm_db_area;

    memset(&btm_cb.btm_disc_vars, 0, sizeof btm_cb.btm_disc_vars);

    btm_cb.btm_disc_vars.num_uuid_filters = 1;
    btm_cb.btm_disc_vars.uuid_filters[0].len = LEN_UUID_16;
    btm_cb.btm_disc_vars.uuid_filters[0].uu.uuid16 = UUID_SERVCLASS_PUBLIC_BROWSE_GROUP;

    SDP_InitDiscoveryDb(btm_cb.p_btm_ddb, BTM_DISC_DB_SIZE, 1, btm_cb.btm_disc_vars.uuid_filters, 0, NULL);
}

void btm_discovery_db_reset(void) {
    tBTM_CMPL_CB* p_cb;

    btu_stop_timer(&btm_cb.btm_disc_vars.disc_timer_ent);

    if (btm_cb.btm_disc_vars.disc_active) {
        btm_cb.btm_disc_vars.disc_active = BTM_NON_DISCOVERABLE;

        p_cb = btm_cb.btm_disc_vars.p_disc_cmpl_cb;
        btm_cb.btm_disc_vars.p_disc_cmpl_cb = NULL;

        if (p_cb)
            (*p_cb)(NULL);
    }

    btm_discovery_db_init();
}

void btm_discovery_timeout(void) {
    /* ... */
}

tBTM_STATUS BTM_SetDiscoverability(UINT16 inq_mode, UINT16 window, UINT16 interval) {
    UINT8 scan_mode = 0;
    UINT16 service_class;
    UINT8* p_cod;
    UINT8 major;
    UINT8 minor;
    DEV_CLASS cod;
    LAP temp_lap[2];
    void* p_buf;
    BOOLEAN is_limited;
    BOOLEAN cod_limited;

    if (inq_mode != BTM_NON_DISCOVERABLE && inq_mode != BTM_LIMITED_DISCOVERABLE && inq_mode != BTM_GENERAL_DISCOVERABLE) {
        return BTM_ILLEGAL_VALUE;
    }

    if (btm_cb.devcb.state < BTM_DEV_STATE_3)
        return BTM_DEV_RESET;

    if (!window)
        window = BTM_DEFAULT_DISC_WINDOW;

    if (!interval)
        interval = BTM_DEFAULT_DISC_INTERVAL;

    BTM_TRACE_API3("BTM_SetDiscoverability: mode %d [NonDisc-0, Lim-1, Gen-2], "
              "window 0x%04x, interval 0x%04x", inq_mode, window, interval);

    if (inq_mode != BTM_NON_DISCOVERABLE) {
        if (window < HCI_MIN_INQUIRYSCAN_WINDOW || window > HCI_MAX_INQUIRYSCAN_WINDOW || interval < HCI_MIN_INQUIRYSCAN_INTERVAL ||
            interval > HCI_MAX_INQUIRYSCAN_INTERVAL || window > interval) {
            return BTM_ILLEGAL_VALUE;
        }
    }

    if (inq_mode != BTM_NON_DISCOVERABLE) {
        if ((p_buf = HCI_GET_CMD_BUF(1 + LAP_LEN * 2)) != NULL) {
            if (inq_mode & BTM_LIMITED_DISCOVERABLE) {
                memcpy(temp_lap[0], limited_inq_lap, LAP_LEN);
                memcpy(temp_lap[1], general_inq_lap, LAP_LEN);

                ((void (*)(void*, UINT8, LAP*))btsnd_hcic_write_cur_iac_lap)(p_buf, 2, temp_lap);
            } else {
                ((void (*)(void*, UINT8, LAP*))btsnd_hcic_write_cur_iac_lap)(p_buf, 1, (LAP*)&general_inq_lap);
            }

            scan_mode |= HCI_INQUIRY_SCAN_ENABLED;
        } else {
            return BTM_NO_RESOURCES;
        }
    }

    if (window != btm_cb.btm_inq_vars.inq_scan_window || interval != btm_cb.btm_inq_vars.inq_scan_period) {
        if ((p_buf = HCI_GET_CMD_BUF(HCIC_PARAM_SIZE_WRITE_INQSCAN_CFG)) != NULL) {
            btm_cb.btm_inq_vars.inq_scan_window = window;
            btm_cb.btm_inq_vars.inq_scan_period = interval;
            ((void (*)(void*, UINT16, UINT16))btsnd_hcic_write_inqscan_cfg)(p_buf, interval, window);
        } else {
            return BTM_NO_RESOURCES;
        }
    }

    if ((p_buf = HCI_GET_CMD_BUF(HCIC_PARAM_SIZE_WRITE_PARAM1)) != NULL) {
        if (btm_cb.btm_inq_vars.connectable_mode != BTM_NON_CONNECTABLE)
            scan_mode |= HCI_PAGE_SCAN_ENABLED;

        btm_cb.btm_inq_vars.discoverable_mode = inq_mode;
        ((void (*)(void*, UINT8))btsnd_hcic_write_scan_enable)(p_buf, scan_mode);
    } else {
        return BTM_NO_RESOURCES;
    }

    p_cod = BTM_ReadDeviceClass();
    BTM_COD_SERVICE_CLASS(service_class, p_cod);

    is_limited = BOOLIFY_TERNARY(inq_mode & BTM_LIMITED_DISCOVERABLE);
    cod_limited = BOOLIFY_TERNARY(service_class & BTM_COD_SERVICE_LMTD_DISCOVER);

    if (is_limited ^ cod_limited) {
        BTM_COD_MINOR_CLASS(minor, p_cod);
        BTM_COD_MAJOR_CLASS(major, p_cod);

        if (is_limited)
            service_class |= BTM_COD_SERVICE_LMTD_DISCOVER;
        else
            service_class &= ~BTM_COD_SERVICE_LMTD_DISCOVER;

        FIELDS_TO_COD(cod, minor, major, service_class);

        BTM_SetDeviceClass(cod);
    }

    return BTM_SUCCESS;
}

tBTM_STATUS BTM_SetInquiryScanType(UINT16 scan_type) {
    BT_HDR* p_buf;

    if (scan_type != BTM_SCAN_TYPE_STANDARD && scan_type != BTM_SCAN_TYPE_INTERLACED) {
        return BTM_ILLEGAL_VALUE;
    }

    if (!HCI_LMP_INTERLACED_INQ_SCAN_SUPPORTED(btm_cb.devcb.local_features))
        return BTM_MODE_UNSUPPORTED;

    if (scan_type != btm_cb.btm_inq_vars.inq_scan_type) {
        if (BTM_IsDeviceUp()) {
            if ((p_buf = HCI_GET_CMD_BUF(HCIC_PARAM_SIZE_WRITE_PARAM1)) != NULL) {
                ((void (*)(void*, UINT8))btsnd_hcic_write_inqscan_type)(p_buf, scan_type);
                btm_cb.btm_inq_vars.inq_scan_type = scan_type;
            } else {
                return BTM_NO_RESOURCES;
            }
        } else {
            return BTM_WRONG_MODE;
        }
    }

    return BTM_SUCCESS;
}

tBTM_STATUS BTM_SetPageScanType(UINT16 scan_type) {
    BT_HDR* p_buf;

    if (scan_type != BTM_SCAN_TYPE_STANDARD && scan_type != BTM_SCAN_TYPE_INTERLACED) {
        return BTM_ILLEGAL_VALUE;
    }

    if (!HCI_LMP_INTERLACED_PAGE_SCAN_SUPPORTED(btm_cb.devcb.local_features))
        return BTM_MODE_UNSUPPORTED;

    if (scan_type != btm_cb.btm_inq_vars.page_scan_type) {
        if (BTM_IsDeviceUp()) {
            if ((p_buf = HCI_GET_CMD_BUF(HCIC_PARAM_SIZE_WRITE_PARAM1)) != NULL) {
                ((void (*)(void*, UINT8))btsnd_hcic_write_pagescan_type)(p_buf, scan_type);
                btm_cb.btm_inq_vars.page_scan_type = scan_type;
            } else {
                return BTM_NO_RESOURCES;
            }
        } else {
            return BTM_WRONG_MODE;
        }
    }

    return BTM_SUCCESS;
}

tBTM_STATUS BTM_SetInquiryMode(UINT8 mode) {
    BT_HDR* p_buf;

    if (mode != BTM_INQ_RESULT_STANDARD && mode != BTM_INQ_RESULT_WITH_RSSI)
        return BTM_ILLEGAL_VALUE;

    if (!HCI_LMP_INQ_RSSI_SUPPORTED(btm_cb.devcb.local_features))
        return BTM_MODE_UNSUPPORTED;

    if (!BTM_IsDeviceUp())
        return BTM_WRONG_MODE;

    if ((p_buf = HCI_GET_CMD_BUF(HCIC_PARAM_SIZE_WRITE_PARAM1)) != NULL)
        ((void (*)(void*, UINT8))btsnd_hcic_write_inquiry_mode)(p_buf, mode);
    else
        return BTM_NO_RESOURCES;

    return BTM_SUCCESS;
}

tBTM_STATUS BTM_SetConnectability(UINT16 page_mode, UINT16 window, UINT16 interval) {
    void* p_buf;
    UINT8 scan_mode = 0;
    tBTM_INQUIRY_VAR_ST* p_inq = &btm_cb.btm_inq_vars;

    if (page_mode != BTM_NON_CONNECTABLE && page_mode != BTM_CONNECTABLE)
        return BTM_ILLEGAL_VALUE;

    if (btm_cb.devcb.state < BTM_DEV_STATE_3)
        return BTM_DEV_RESET;

    if (window == 0)
        window = BTM_DEFAULT_CONN_WINDOW;

    if (interval == 0)
        interval = BTM_DEFAULT_CONN_INTERVAL;

    BTM_TRACE_API3("BTM_SetConnectability: mode %d [NonConn-0, Conn-1], window "
              "0x%04x, interval 0x%04x", page_mode, window, interval);

    if (page_mode == BTM_CONNECTABLE) {
        if (window < HCI_MIN_PAGESCAN_WINDOW || window > HCI_MAX_PAGESCAN_WINDOW || interval < HCI_MIN_PAGESCAN_INTERVAL ||
            interval > HCI_MAX_PAGESCAN_INTERVAL || window > interval) {
            return BTM_ILLEGAL_VALUE;
        }

        scan_mode |= HCI_PAGE_SCAN_ENABLED;
    }

    if (window != p_inq->page_scan_window || interval != p_inq->page_scan_period) {
        if ((p_buf = HCI_GET_CMD_BUF(HCIC_PARAM_SIZE_WRITE_PAGESCAN_CFG)) != NULL) {
            p_inq->page_scan_window = window;
            p_inq->page_scan_period = interval;
            ((void (*)(void*, UINT16, UINT16))btsnd_hcic_write_pagescan_cfg)(p_buf, interval, window);
        } else {
            return BTM_NO_RESOURCES;
        }
    }

    if ((p_buf = HCI_GET_CMD_BUF(HCIC_PARAM_SIZE_WRITE_PARAM1)) != NULL) {
        if (p_inq->discoverable_mode != BTM_NON_DISCOVERABLE)
            scan_mode |= HCI_INQUIRY_SCAN_ENABLED;

        p_inq->connectable_mode = page_mode;
        ((void (*)(void*, UINT8))btsnd_hcic_write_scan_enable)(p_buf, scan_mode);
    } else {
        return BTM_NO_RESOURCES;
    }

    return BTM_SUCCESS;
}

UINT16 BTM_IsInquiryActive(void) {
    return btm_cb.btm_inq_vars.inq_active;
}

tBTM_STATUS BTM_CancelInquiry(void) {
    tBTM_STATUS status = BTM_SUCCESS;
    tBTM_INQUIRY_VAR_ST* p_inq = &btm_cb.btm_inq_vars;

    BTM_TRACE_API0("BTM_CancelInquiry called");

    if (!BTM_IsDeviceUp())
        return BTM_WRONG_MODE;

    if (p_inq->inq_active && !(p_inq->inq_active & BTM_PERIODIC_INQUIRY_ACTIVE)) {
        p_inq->inq_active = BTM_INQUIRY_INACTIVE;
        p_inq->state = BTM_INQ_INACTIVE_STATE;
        p_inq->p_inq_results_cb = NULL;
        p_inq->p_inq_cmpl_cb = NULL;

        if (p_inq->inqfilt_active) {
            p_inq->inqfilt_active = FALSE;
            ++p_inq->pending_filt_complete_event;
        } else {
            if (!btsnd_hcic_inq_cancel())
                status = BTM_NO_RESOURCES;
        }

        ++p_inq->inq_counter;
        btm_clr_inq_result_flt();
    }

    return status;
}

// TODO(fork): 97.39% registers: retail holds the `state = BTM_INQ_CLR_FILT_STATE` constant from the
// inquiry-parameter copy instead of rematerialising it in the case body, and its copy loop uses r5, not r4
tBTM_STATUS BTM_StartInquiry(tBTM_INQ_PARMS* p_inqparms, tBTM_INQ_RESULTS_CB* p_results_cb, tBTM_CMPL_CB* p_cmpl_cb) {
    tBTM_STATUS status;
    tBTM_INQUIRY_VAR_ST* p_inq = &btm_cb.btm_inq_vars;

    BTM_TRACE_API4("BTM_StartInquiry: mode: %d, dur: %d, rsps: %d, flt: %d", p_inqparms->mode, p_inqparms->duration, p_inqparms->max_resps, p_inqparms->filter_cond_type);

    if (p_inq->inq_active != BTM_INQUIRY_INACTIVE || p_inq->inqfilt_active)
        return BTM_BUSY;

    if (p_inqparms->mode != BTM_GENERAL_INQUIRY && p_inqparms->mode != BTM_LIMITED_INQUIRY) {
        return BTM_ILLEGAL_VALUE;
    }

    if (!BTM_IsDeviceUp())
        return BTM_WRONG_MODE;

    p_inq->inqparms = *p_inqparms;

    p_inq->state = BTM_INQ_ACTIVE_STATE;
    p_inq->p_inq_cmpl_cb = p_cmpl_cb;
    p_inq->p_inq_results_cb = p_results_cb;
    p_inq->inq_cmpl_info.num_resp = 0;
    p_inq->inq_active = p_inqparms->mode == BTM_LIMITED_INQUIRY ? BTM_LIMITED_INQUIRY_ACTIVE : BTM_GENERAL_INQUIRY_ACTIVE;

    switch (p_inqparms->filter_cond_type) {
    case BTM_CLR_INQUIRY_FILTER:
        p_inq->state = BTM_INQ_SET_FILT_STATE;
        break;

    case BTM_FILTER_COND_DEVICE_CLASS:
    case BTM_FILTER_COND_BD_ADDR:
        p_inq->state = BTM_INQ_CLR_FILT_STATE;
        p_inqparms->filter_cond_type = BTM_CLR_INQUIRY_FILTER;
        break;

    default:
        return BTM_ILLEGAL_VALUE;
    }

    if ((status = btm_set_inq_event_filter(p_inqparms->filter_cond_type, &p_inqparms->filter_cond)) != BTM_CMD_STARTED) {
        p_inq->state = BTM_INQ_INACTIVE_STATE;
    }

    return status;
}

static void btm_dev_reset(void) {
    btm_cb.devcb.state = BTM_DEV_STATE_WAIT_RESET_CMPLT;
    btm_cb.devcb.retry_count = 5;

    btu_start_timer(&btm_cb.devcb.reset_timer, BTU_TTYPE_BTM_DEV_CTL, BTM_DEV_RESET_TIMEOUT);

    ((BOOLEAN (*)(void))btsnd_hcic_reset)();
}

void btm_get_hci_buf_size(void) {
    void* p_buf;

    if (--btm_cb.devcb.retry_count == 0) {
        btm_dev_reset();
    } else {
        btu_start_timer(&btm_cb.devcb.reset_timer, BTU_TTYPE_BTM_DEV_CTL, BTM_DEV_REPLY_TIMEOUT);

        if ((p_buf = HCI_GET_CMD_BUF(HCIC_PARAM_SIZE_READ_CMD)) != NULL)
            ((void (*)(void*))btsnd_hcic_read_buffer_size)(p_buf);
    }
}

void btm_get_local_version(void) {
    if (--btm_cb.devcb.retry_count == 0) {
        btm_dev_reset();
    } else {
        btu_start_timer(&btm_cb.devcb.reset_timer, BTU_TTYPE_BTM_DEV_CTL, BTM_DEV_REPLY_TIMEOUT);

        ((BOOLEAN (*)(void))btsnd_hcic_read_local_ver)();
        btsnd_hcic_read_bd_addr();

        btm_pm_reset();
    }
}

void btm_get_local_features(void) {
    if (--btm_cb.devcb.retry_count == 0) {
        btm_dev_reset();
    } else {
        btu_start_timer(&btm_cb.devcb.reset_timer, BTU_TTYPE_BTM_DEV_CTL, BTM_DEV_REPLY_TIMEOUT);

        btsnd_hcic_read_local_features();
    }
}

static void btm_continue_reset(void) {
    btm_cb.devcb.state = BTM_DEV_STATE_2;
    btm_cb.devcb.retry_count = 5;

    btm_get_hci_buf_size();

    BTM_SetDeviceClass(btm_cb.devcb.dev_class);
    BTM_SetLocalDeviceName(btm_cb.cfg.bd_name);
    BTM_SetPinType(btm_cb.cfg.pin_type, btm_cb.cfg.pin_code, btm_cb.cfg.pin_code_len);
}

static void btm_after_reset_hold_complete(void) {
    btm_continue_reset();
}

