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
 *  This file contains the SDP connection and server state machine and the
 *  SDP utilities the server shares with the rest of the stack.
 *
 ******************************************************************************/

#include "bt_target.h"
#include "bt_trace.h"
#include "bt_types.h"
#include "data_types.h"

#include "btm_api.h"
#include "btu.h"
#include "gki.h"
#include "hcidefs.h"
#include "hcimsgs.h"
#include "l2cdefs.h"
#include "l2c_api.h"
#include "sdp_api.h"
#include "sdpint.h"

#include <stddef.h>
#include <string.h>

/* Retail's SDP pool id (bt_target.h has another value). */
#undef SDP_POOL_ID
#define SDP_POOL_ID 2

/* base UUID used to expand 16/32 bit UUIDs to 128 bits */
static UINT8 const sdp_base_uuid[LEN_UUID_128] =
{
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x80, 0x00, 0x00, 0x80, 0x5f, 0x9b, 0x34, 0xfb
};

#define SDP_MAX_SERVICE_RSPHDR_LEN 12
#define SDP_MAX_ATTR_RSPHDR_LEN 10
#define SDP_MAX_SERVATTR_RSPHDR_LEN 10

#ifndef SDP_TEXT_BAD_HEADER
#define SDP_TEXT_BAD_HEADER NULL
#endif

#ifndef SDP_TEXT_BAD_PDU
#define SDP_TEXT_BAD_PDU NULL
#endif

#ifndef SDP_TEXT_BAD_UUID_LIST
#define SDP_TEXT_BAD_UUID_LIST NULL
#endif

#ifndef SDP_TEXT_BAD_CONT_LEN
#define SDP_TEXT_BAD_CONT_LEN NULL
#endif

#ifndef SDP_TEXT_BAD_CONT_INX
#define SDP_TEXT_BAD_CONT_INX NULL
#endif

#ifndef SDP_TEXT_BAD_HANDLE
#define SDP_TEXT_BAD_HANDLE NULL
#endif

#ifndef SDP_TEXT_BAD_ATTR_LIST
#define SDP_TEXT_BAD_ATTR_LIST NULL
#endif

/*******************************************************************************
 * local function declarations
 */

static void process_service_search(tCONN_CB *p_ccb, UINT16 trans_num, UINT16 param_len, UINT8 *p_req,
                                   UINT8 *p_req_end);
static void process_service_attr_req(tCONN_CB *p_ccb, UINT16 trans_num, UINT16 param_len, UINT8 *p_req,
                                     UINT8 *p_req_end);
static void process_service_search_attr_req(tCONN_CB *p_ccb, UINT16 trans_num, UINT16 param_len, UINT8 *p_req,
                                            UINT8 *p_req_end);

/*******************************************************************************
 * sdp connection state machine
 */

tCONN_CB* sdp_conn_originate(UINT8* p_bd_addr) {
    tCONN_CB* p_ccb;
    UINT16 cid;

    if ((p_ccb = sdpu_allocate_ccb()) == NULL) {
        SDP_TRACE_WARNING0("SDP - no spare CCB for orig");
        return (NULL);
    }

    SDP_TRACE_EVENT0("SDP - Originate started");

    p_ccb->con_flags |= SDP_FLAGS_IS_ORIG;

    memcpy(p_ccb->device_address, p_bd_addr, BD_ADDR_LEN);

    p_ccb->con_state = SDP_STATE_CONN_SETUP;

    cid = L2CA_ConnectReq(SDP_PSM, p_bd_addr);

    if (cid != 0) {
        p_ccb->connection_id = cid;

        return (p_ccb);
    } else {
        SDP_TRACE_WARNING0("SDP - Originate failed");
        sdpu_release_ccb(p_ccb);
        return NULL;
    }
}

void sdp_disconnect(tCONN_CB* p_ccb, UINT16 reason) {
    SDP_TRACE_EVENT1("SDP - disconnect  CID: 0x%x", p_ccb->connection_id);

    if (p_ccb->con_state != SDP_STATE_CONN_SETUP) {
        L2CA_DisconnectReq(p_ccb->connection_id);
        p_ccb->disconnect_reason = reason;
    } else {
        if (p_ccb->p_cb)
            (*p_ccb->p_cb)(reason);

        sdpu_release_ccb(p_ccb);
    }
}

void sdp_disconnect_cfm(UINT16 l2cap_cid, UINT16 result) {
    tCONN_CB* p_ccb;

    if ((p_ccb = sdpu_find_ccb_by_cid(l2cap_cid)) == NULL) {
        SDP_TRACE_WARNING1("SDP - Rcvd L2CAP disc cfm, unknown CID: 0x%x", l2cap_cid);
        return;
    }

    SDP_TRACE_EVENT1("SDP - Rcvd L2CAP disc cfm, CID: 0x%x", l2cap_cid);

    if (p_ccb->p_cb)
        (*p_ccb->p_cb)(p_ccb->disconnect_reason);

    sdpu_release_ccb(p_ccb);
}

void sdp_conn_timeout(tCONN_CB* p_ccb) {
    SDP_TRACE_EVENT2("SDP - CCB timeout in state: %d  CID: 0x%x", p_ccb->con_state, p_ccb->connection_id);

    L2CA_DisconnectReq(p_ccb->connection_id);

    if (p_ccb->p_cb)
        (*p_ccb->p_cb)(SDP_CONN_FAILED);

    sdpu_release_ccb(p_ccb);
}

/*******************************************************************************
 * SDP server
 */

void sdp_server_handle_client_req(tCONN_CB* p_ccb, BT_HDR* p_msg) {
    UINT8* p_req = (UINT8*)(p_msg + 1) + p_msg->offset;
    UINT8* p_req_end = p_req + p_msg->len;
    UINT8 pdu_id;
    UINT16 trans_num;
    UINT16 param_len;

    btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_SDP, SDP_INACT_TIMEOUT);

    pdu_id = *p_req++;

    BE_STREAM_TO_UINT16(trans_num, p_req);
    BE_STREAM_TO_UINT16(param_len, p_req);

    if (p_req + param_len > p_req_end) {
        sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_PDU_SIZE, SDP_TEXT_BAD_HEADER);
        return;
    }

    switch (pdu_id) {
    case SDP_PDU_SERVICE_SEARCH_REQ:
        process_service_search(p_ccb, trans_num, param_len, p_req, p_req_end);
        break;

    case SDP_PDU_SERVICE_ATTR_REQ:
        process_service_attr_req(p_ccb, trans_num, param_len, p_req, p_req_end);
        break;

    case SDP_PDU_SERVICE_SEARCH_ATTR_REQ:
        process_service_search_attr_req(p_ccb, trans_num, param_len, p_req, p_req_end);
        break;

    default:
        sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_REQ_SYNTAX, SDP_TEXT_BAD_PDU);
        SDP_TRACE_WARNING1("SDP - server got unknown PDU: 0x%x", pdu_id);
        break;
    }
}

static void process_service_search(tCONN_CB* p_ccb, UINT16 trans_num, UINT16 param_len, UINT8* p_req, UINT8* p_req_end) {
    UINT16 max_replies;
    UINT16 cur_handles;
    UINT16 rem_handles;
    UINT16 cont_offset;
    tSDP_UUID_SEQ uid_seq;
    UINT8* p_rsp;
    UINT8* p_rsp_start;
    UINT8* p_rsp_param_len;
    UINT16 rsp_param_len;
    UINT16 num_rsp_handles;
    UINT16 xx;
    UINT32 rsp_handles[SDP_MAX_RECORDS];
    tSDP_RECORD* p_rec = NULL;
    BT_HDR* p_buf;
    BOOLEAN is_cont = FALSE;

    p_req = sdpu_extract_uid_seq(p_req, param_len, &uid_seq);

    if ((!p_req) || (!uid_seq.num_uids)) {
        sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_REQ_SYNTAX, SDP_TEXT_BAD_UUID_LIST);
        return;
    }

    BE_STREAM_TO_UINT16(max_replies, p_req);

    if (max_replies > SDP_MAX_RECORDS)
        max_replies = SDP_MAX_RECORDS;

    num_rsp_handles = 0;
    while (num_rsp_handles < max_replies) {
        p_rec = sdp_db_service_search(p_rec, &uid_seq);

        if (p_rec)
            rsp_handles[num_rsp_handles++] = p_rec->record_handle;
        else
            break;
    }

    if (*p_req) {
        if (*p_req++ != SDP_CONTINUATION_LEN) {
            sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_CONT_STATE, SDP_TEXT_BAD_CONT_LEN);
            return;
        }

        BE_STREAM_TO_UINT16(cont_offset, p_req);

        if (cont_offset != p_ccb->cont_offset) {
            sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_CONT_STATE, SDP_TEXT_BAD_CONT_INX);
            return;
        }

        rem_handles = num_rsp_handles - cont_offset;
    } else {
        rem_handles = num_rsp_handles;
        cont_offset = 0;
    }

    cur_handles = (p_ccb->rem_mtu_size - SDP_MAX_SERVICE_RSPHDR_LEN) / 4;

    if (rem_handles <= cur_handles) {
        cur_handles = rem_handles;
    } else {
        p_ccb->cont_offset += cur_handles;
        is_cont = TRUE;
    }

    if ((p_buf = GKI_getpoolbuf(SDP_POOL_ID)) == NULL) {
        SDP_TRACE_ERROR0("SDP - no buf for search rsp");
        return;
    }

    p_buf->offset = L2CAP_MIN_OFFSET;
    p_rsp = p_rsp_start = (UINT8*)(p_buf + 1) + L2CAP_MIN_OFFSET;

    UINT8_TO_BE_STREAM(p_rsp, SDP_PDU_SERVICE_SEARCH_RSP);
    UINT16_TO_BE_STREAM(p_rsp, trans_num);

    p_rsp_param_len = p_rsp;
    p_rsp += 2;

    UINT16_TO_BE_STREAM(p_rsp, num_rsp_handles);
    UINT16_TO_BE_STREAM(p_rsp, cur_handles);

    for (xx = cont_offset; xx < cont_offset + cur_handles; ++xx)
        UINT32_TO_BE_STREAM(p_rsp, rsp_handles[xx]);

    if (is_cont) {
        UINT8_TO_BE_STREAM(p_rsp, SDP_CONTINUATION_LEN);
        UINT16_TO_BE_STREAM(p_rsp, p_ccb->cont_offset);
    } else {
        UINT8_TO_BE_STREAM(p_rsp, 0);
    }

    rsp_param_len = p_rsp - p_rsp_param_len - 2;
    UINT16_TO_BE_STREAM(p_rsp_param_len, rsp_param_len);

    p_buf->len = p_rsp - p_rsp_start;

    L2CA_DataWrite(p_ccb->connection_id, p_buf);
}

static void process_service_attr_req(tCONN_CB* p_ccb, UINT16 trans_num, UINT16 param_len, UINT8* p_req, UINT8* p_req_end) {
    UINT16 max_list_len;
    UINT16 rem_len;
    UINT16 len_to_send;
    UINT16 cont_offset;
    tSDP_ATTR_SEQ attr_seq;
    UINT8* p_rsp;
    UINT8* p_rsp_start;
    UINT8* p_rsp_param_len;
    UINT16 rsp_param_len;
    UINT16 xx;
    UINT32 rec_handle;
    tSDP_RECORD* p_rec;
    tSDP_ATTRIBUTE* p_attr;
    BT_HDR* p_buf;
    BOOLEAN is_cont = FALSE;

    BE_STREAM_TO_UINT32(rec_handle, p_req);

    if (p_req > p_req_end) {
        sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_SERV_REC_HDL, SDP_TEXT_BAD_HANDLE);
        return;
    }

    BE_STREAM_TO_UINT16(max_list_len, p_req);

    if (max_list_len > p_ccb->rem_mtu_size - SDP_MAX_ATTR_RSPHDR_LEN)
        max_list_len = p_ccb->rem_mtu_size - SDP_MAX_ATTR_RSPHDR_LEN;

    p_req = sdpu_extract_attr_seq(p_req, param_len, &attr_seq);

    if (!p_req || !attr_seq.num_attr || p_req > p_req_end) {
        sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_REQ_SYNTAX, SDP_TEXT_BAD_ATTR_LIST);
        return;
    }

    p_rec = sdp_db_find_record(rec_handle);
    if (!p_rec) {
        sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_SERV_REC_HDL, SDP_TEXT_BAD_HANDLE);
        return;
    }

    if (*p_req) {
        if (*p_req++ != SDP_CONTINUATION_LEN) {
            sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_CONT_STATE, SDP_TEXT_BAD_CONT_LEN);
            return;
        }

        BE_STREAM_TO_UINT16(cont_offset, p_req);

        if (cont_offset != p_ccb->cont_offset) {
            sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_CONT_STATE, SDP_TEXT_BAD_CONT_INX);
            return;
        }

        is_cont = TRUE;
    } else {
        p_ccb->cont_offset = 0;
        p_rsp = p_ccb->rsp_list + 3;

        for (xx = 0; xx < attr_seq.num_attr; ++xx) {
            p_attr = sdp_db_find_attr_in_rec(p_rec, attr_seq.attr_entry[xx].start, attr_seq.attr_entry[xx].end);

            if (!p_attr)
                continue;

            rem_len = 1000 - (UINT16)(p_rsp - p_ccb->rsp_list);

            if (p_attr->len > rem_len - 6)
                break;

            p_rsp = sdpu_build_attrib_entry(p_rsp, p_attr);

            if (attr_seq.attr_entry[xx].start != attr_seq.attr_entry[xx].end) {
                attr_seq.attr_entry[xx].start = p_attr->id + 1;
                --xx;
            }
        }

        p_ccb->list_len = p_rsp - p_ccb->rsp_list;

        if (p_ccb->list_len > 255) {
            p_ccb->rsp_list[0] = DATA_ELE_SEQ_DESC_TYPE << 3 | SIZE_IN_NEXT_WORD;
            p_ccb->rsp_list[1] = (p_ccb->list_len - 3) >> 8;
            p_ccb->rsp_list[2] = p_ccb->list_len - 3;
        } else {
            p_ccb->cont_offset = 1;

            p_ccb->rsp_list[1] = DATA_ELE_SEQ_DESC_TYPE << 3 | SIZE_IN_NEXT_BYTE;
            p_ccb->rsp_list[2] = p_ccb->list_len - 3;

            --p_ccb->list_len;
        }
    }

    if ((p_buf = GKI_getpoolbuf(SDP_POOL_ID)) == NULL) {
        SDP_TRACE_ERROR0("SDP - no buf for search rsp");
        return;
    }

    p_buf->offset = L2CAP_MIN_OFFSET;
    p_rsp = p_rsp_start = (UINT8*)(p_buf + 1) + L2CAP_MIN_OFFSET;

    UINT8_TO_BE_STREAM(p_rsp, SDP_PDU_SERVICE_ATTR_RSP);
    UINT16_TO_BE_STREAM(p_rsp, trans_num);

    p_rsp_param_len = p_rsp;
    p_rsp += 2;

    if (p_ccb->list_len <= max_list_len)
        len_to_send = p_ccb->list_len;
    else
        len_to_send = max_list_len;

    UINT16_TO_BE_STREAM(p_rsp, len_to_send);

    memcpy(p_rsp, &p_ccb->rsp_list[p_ccb->cont_offset], len_to_send);
    p_rsp += len_to_send;

    p_ccb->cont_offset += len_to_send;
    p_ccb->list_len -= len_to_send;

    if (p_ccb->list_len) {
        is_cont = TRUE;

        UINT8_TO_BE_STREAM(p_rsp, SDP_CONTINUATION_LEN);
        UINT16_TO_BE_STREAM(p_rsp, p_ccb->cont_offset);
    } else {
        UINT8_TO_BE_STREAM(p_rsp, 0);
    }

    rsp_param_len = p_rsp - p_rsp_param_len - 2;
    UINT16_TO_BE_STREAM(p_rsp_param_len, rsp_param_len);

    p_buf->len = p_rsp - p_rsp_start;

    L2CA_DataWrite(p_ccb->connection_id, p_buf);
}

static void process_service_search_attr_req(tCONN_CB* p_ccb, UINT16 trans_num, UINT16 param_len, UINT8* p_req, UINT8* p_req_end) {
    UINT16 max_list_len;
    UINT16 rem_len;
    UINT16 len_to_send;
    UINT16 cont_offset;
    tSDP_UUID_SEQ uid_seq;
    UINT8* p_rsp;
    UINT8* p_rsp_start;
    UINT8* p_rsp_param_len;
    UINT16 rsp_param_len;
    UINT16 xx;
    tSDP_RECORD* p_rec;
    tSDP_ATTR_SEQ attr_seq;
    tSDP_ATTR_SEQ attr_seq_sav;
    tSDP_ATTRIBUTE* p_attr;
    BT_HDR* p_buf;
    BOOLEAN maxxed_out = FALSE;
    BOOLEAN is_cont = FALSE;
    UINT8* p_seq_start;
    UINT16 seq_len;

    p_req = sdpu_extract_uid_seq(p_req, param_len, &uid_seq);

    if (!p_req || !uid_seq.num_uids) {
        sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_REQ_SYNTAX, SDP_TEXT_BAD_UUID_LIST);
        return;
    }

    BE_STREAM_TO_UINT16(max_list_len, p_req);

    if (max_list_len > p_ccb->rem_mtu_size - SDP_MAX_SERVATTR_RSPHDR_LEN)
        max_list_len = p_ccb->rem_mtu_size - SDP_MAX_SERVATTR_RSPHDR_LEN;

    p_req = sdpu_extract_attr_seq(p_req, param_len, &attr_seq);
    if (!p_req || !attr_seq.num_attr) {
        sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_REQ_SYNTAX, SDP_TEXT_BAD_ATTR_LIST);
        return;
    }

    __memcpy(&attr_seq_sav, &attr_seq, sizeof attr_seq_sav);

    if (*p_req) {
        if (*p_req++ != SDP_CONTINUATION_LEN) {
            sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_CONT_STATE, SDP_TEXT_BAD_CONT_LEN);
            return;
        }

        BE_STREAM_TO_UINT16(cont_offset, p_req);

        if (cont_offset != p_ccb->cont_offset) {
            sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_CONT_STATE, SDP_TEXT_BAD_CONT_INX);
            return;
        }

        is_cont = TRUE;
    } else {
        p_ccb->cont_offset = 0;
        p_rsp = p_ccb->rsp_list + 3;

        for (p_rec = sdp_db_service_search(NULL, &uid_seq); p_rec; p_rec = sdp_db_service_search(p_rec, &uid_seq)) {
            __memcpy(&attr_seq, &attr_seq_sav, sizeof attr_seq);

            p_seq_start = p_rsp;
            p_rsp += 3;

            for (xx = 0; xx < attr_seq.num_attr; ++xx) {
                p_attr = sdp_db_find_attr_in_rec(p_rec, attr_seq.attr_entry[xx].start, attr_seq.attr_entry[xx].end);

                if (!p_attr)
                    continue;

                rem_len = 1000 - (UINT16)(p_rsp - p_ccb->rsp_list);

                if (p_attr->len > rem_len - 6) {
                    maxxed_out = TRUE;
                    break;
                }

                p_rsp = sdpu_build_attrib_entry(p_rsp, p_attr);

                if (attr_seq.attr_entry[xx].start != attr_seq.attr_entry[xx].end) {
                    attr_seq.attr_entry[xx].start = p_attr->id + 1;
                    --xx;
                }
            }

            if (maxxed_out)
                break;

            seq_len = p_rsp - p_seq_start - 3;

            if (seq_len) {
                UINT8_TO_BE_STREAM(p_seq_start, 54);  // TODO
                UINT16_TO_BE_STREAM(p_seq_start, seq_len);
            } else {
                p_rsp = p_seq_start;
            }
        }

        p_ccb->list_len = p_rsp - p_ccb->rsp_list;

        if (p_ccb->list_len > 255) {
            p_ccb->rsp_list[0] = DATA_ELE_SEQ_DESC_TYPE << 3 | SIZE_IN_NEXT_WORD;
            p_ccb->rsp_list[1] = (p_ccb->list_len - 3) >> 8;
            p_ccb->rsp_list[2] = p_ccb->list_len - 3;
        } else {
            p_ccb->cont_offset = 1;

            p_ccb->rsp_list[1] = DATA_ELE_SEQ_DESC_TYPE << 3 | SIZE_IN_NEXT_BYTE;
            p_ccb->rsp_list[2] = p_ccb->list_len - 3;

            --p_ccb->list_len;
        }
    }

    if ((p_buf = GKI_getpoolbuf(SDP_POOL_ID)) == NULL) {
        SDP_TRACE_ERROR0("SDP - no buf for search rsp");
        return;
    }

    p_buf->offset = L2CAP_MIN_OFFSET;
    p_rsp = p_rsp_start = (UINT8*)(p_buf + 1) + L2CAP_MIN_OFFSET;

    UINT8_TO_BE_STREAM(p_rsp, SDP_PDU_SERVICE_SEARCH_ATTR_RSP);
    UINT16_TO_BE_STREAM(p_rsp, trans_num);

    p_rsp_param_len = p_rsp;
    p_rsp += 2;

    if (p_ccb->list_len <= max_list_len)
        len_to_send = p_ccb->list_len;
    else
        len_to_send = max_list_len;

    UINT16_TO_BE_STREAM(p_rsp, len_to_send);

    memcpy(p_rsp, &p_ccb->rsp_list[p_ccb->cont_offset], len_to_send);
    p_rsp += len_to_send;

    p_ccb->cont_offset += len_to_send;
    p_ccb->list_len -= len_to_send;

    if (p_ccb->list_len) {
        is_cont = TRUE;

        UINT8_TO_BE_STREAM(p_rsp, SDP_CONTINUATION_LEN);
        UINT16_TO_BE_STREAM(p_rsp, p_ccb->cont_offset);
    } else {
        UINT8_TO_BE_STREAM(p_rsp, 0);
    }

    rsp_param_len = p_rsp - p_rsp_param_len - 2;
    UINT16_TO_BE_STREAM(p_rsp_param_len, rsp_param_len);

    p_buf->len = p_rsp - p_rsp_start;

    L2CA_DataWrite(p_ccb->connection_id, p_buf);

    (void)&len_to_send;
    (void)&p_buf;
}

/*******************************************************************************
 * SDP utilities
 */

tCONN_CB* sdpu_find_ccb_by_cid(UINT16 cid) {
    UINT16 xx;
    tCONN_CB* p_ccb;

    /* explicitly post-increment */
    for (xx = 0, p_ccb = sdp_cb.ccb; xx < SDP_MAX_CONNECTIONS; xx++, p_ccb++) {
        if (p_ccb->con_state != SDP_STATE_IDLE && p_ccb->connection_id == cid)
            return p_ccb;
    }

    return NULL;
}

tCONN_CB* sdpu_allocate_ccb(void) {
    UINT16 xx;
    tCONN_CB* p_ccb;

    /* explicitly post-increment */
    for (xx = 0, p_ccb = sdp_cb.ccb; xx < SDP_MAX_CONNECTIONS; xx++, p_ccb++) {
        if (p_ccb->con_state == SDP_STATE_IDLE) {
            memset(p_ccb, 0, sizeof *p_ccb);

            p_ccb->timer_entry.param = (TIMER_PARAM_TYPE)p_ccb;

            return p_ccb;
        }
    }

    return NULL;
}

void sdpu_release_ccb(tCONN_CB* p_ccb) {
    btu_stop_timer(&p_ccb->timer_entry);

    p_ccb->con_state = SDP_STATE_IDLE;
}

UINT8* sdpu_build_attrib_seq(UINT8* p_out, UINT16* p_attr, UINT16 num_attrs) {
    UINT16 xx;

    if (!p_attr)
        xx = 5;
    else
        xx = num_attrs * 3;

    if (xx > 255) {
        UINT8_TO_BE_STREAM(p_out, DATA_ELE_SEQ_DESC_TYPE << 3 | SIZE_IN_NEXT_WORD);
        UINT16_TO_BE_STREAM(p_out, xx);
    } else {
        UINT8_TO_BE_STREAM(p_out, DATA_ELE_SEQ_DESC_TYPE << 3 | SIZE_IN_NEXT_BYTE);
        UINT8_TO_BE_STREAM(p_out, xx);
    }

    if (!p_attr) {
        UINT8_TO_BE_STREAM(p_out, UINT_DESC_TYPE << 3 | SIZE_FOUR_BYTES);
        UINT16_TO_BE_STREAM(p_out, 0);
        UINT16_TO_BE_STREAM(p_out, 0xffff);
    } else {
        /* explicitly post-increment */
        for (xx = 0; xx < num_attrs; xx++, p_attr++) {
            UINT8_TO_BE_STREAM(p_out, UINT_DESC_TYPE << 3 | SIZE_TWO_BYTES);
            UINT16_TO_BE_STREAM(p_out, *p_attr);
        }
    }

    return p_out;
}

UINT8* sdpu_build_attrib_entry(UINT8* p_out, tSDP_ATTRIBUTE* p_attr) {
    UINT8_TO_BE_STREAM(p_out, UINT_DESC_TYPE << 3 | SIZE_TWO_BYTES);
    UINT16_TO_BE_STREAM(p_out, p_attr->id);

    switch (p_attr->type) {
    case TEXT_STR_DESC_TYPE:
    case DATA_ELE_SEQ_DESC_TYPE:
    case DATA_ELE_ALT_DESC_TYPE:
    case URL_DESC_TYPE:
        UINT8_TO_BE_STREAM(p_out, p_attr->type << 3 | SIZE_IN_NEXT_BYTE);
        UINT8_TO_BE_STREAM(p_out, p_attr->len);

        ARRAY_TO_BE_STREAM(p_out, p_attr->value_ptr, (int)p_attr->len);

        return p_out;
    }

    switch (p_attr->len) {
    case 1:
        UINT8_TO_BE_STREAM(p_out, p_attr->type << 3 | SIZE_ONE_BYTE);
        break;

    case 2:
        UINT8_TO_BE_STREAM(p_out, p_attr->type << 3 | SIZE_TWO_BYTES);
        break;

    case 4:
        UINT8_TO_BE_STREAM(p_out, p_attr->type << 3 | SIZE_FOUR_BYTES);
        break;

    case 8:
        UINT8_TO_BE_STREAM(p_out, p_attr->type << 3 | SIZE_EIGHT_BYTES);
        break;

    case 16:
        UINT8_TO_BE_STREAM(p_out, p_attr->type << 3 | SIZE_SIXTEEN_BYTES);
        break;

    default:
        UINT8_TO_BE_STREAM(p_out, p_attr->type << 3 | SIZE_IN_NEXT_BYTE);
        UINT8_TO_BE_STREAM(p_out, p_attr->len);
        break;
    }

    ARRAY_TO_BE_STREAM(p_out, p_attr->value_ptr, (int)p_attr->len);

    return p_out;
}

void sdpu_build_n_send_error(tCONN_CB* p_ccb, UINT16 trans_num, UINT16 error_code, char* p_error_text) {
    UINT8* p_rsp;
    UINT8* p_rsp_start;
    UINT8* p_rsp_param_len;
    UINT16 rsp_param_len;
    BT_HDR* p_buf;

    SDP_TRACE_WARNING2("SDP - sdpu_build_n_send_error  code: 0x%x  CID: 0x%x", error_code, p_ccb->connection_id);

    if ((p_buf = GKI_getpoolbuf(SDP_POOL_ID)) == NULL) {
        SDP_TRACE_ERROR0("SDP - no buf for err msg");
        return;
    }

    p_buf->offset = L2CAP_MIN_OFFSET;
    p_rsp = p_rsp_start = (UINT8*)(p_buf + 1) + L2CAP_MIN_OFFSET;

    UINT8_TO_BE_STREAM(p_rsp, SDP_PDU_ERROR_RESPONSE);
    UINT16_TO_BE_STREAM(p_rsp, trans_num);

    p_rsp_param_len = p_rsp;
    p_rsp += 2;

    UINT16_TO_BE_STREAM(p_rsp, error_code);

    if (p_error_text)
        ARRAY_TO_BE_STREAM(p_rsp, p_error_text, (int)strlen(p_error_text));

    rsp_param_len = p_rsp - p_rsp_param_len - 2;
    UINT16_TO_BE_STREAM(p_rsp_param_len, rsp_param_len);

    p_buf->len = p_rsp - p_rsp_start;

    L2CA_DataWrite(p_ccb->connection_id, p_buf);
}

UINT8* sdpu_extract_uid_seq(UINT8* p, UINT16 param_len, tSDP_UUID_SEQ* p_seq) {
    UINT8* p_seq_end;
    UINT8 descr;
    UINT8 type;
    UINT8 size;
    UINT32 seq_len;
    UINT32 uuid_len;

    p_seq->num_uids = 0;

    BE_STREAM_TO_UINT8(descr, p);
    type = descr >> 3;
    size = descr & 0x07;

    if (type != DATA_ELE_SEQ_DESC_TYPE)
        return NULL;

    switch (size) {
    case SIZE_TWO_BYTES:
        seq_len = 2;
        break;

    case SIZE_FOUR_BYTES:
        seq_len = 4;
        break;

    case SIZE_SIXTEEN_BYTES:
        seq_len = 16;
        break;

    case SIZE_IN_NEXT_BYTE:
        BE_STREAM_TO_UINT8(seq_len, p);
        break;

    case SIZE_IN_NEXT_WORD:
        BE_STREAM_TO_UINT16(seq_len, p);
        break;

    case SIZE_IN_NEXT_LONG:
        BE_STREAM_TO_UINT32(seq_len, p);
        break;

    default:
        return NULL;
    }

    if (seq_len >= param_len)
        return NULL;

    p_seq_end = p + seq_len;

    while (p < p_seq_end) {
        BE_STREAM_TO_UINT8(descr, p);
        type = descr >> 3;
        size = descr & 0x07;

        if (type != UUID_DESC_TYPE)
            return NULL;

        switch (size) {
        case SIZE_TWO_BYTES:
            uuid_len = 2;
            break;

        case SIZE_FOUR_BYTES:
            uuid_len = 4;
            break;

        case SIZE_SIXTEEN_BYTES:
            uuid_len = 16;
            break;

        case SIZE_IN_NEXT_BYTE:
            BE_STREAM_TO_UINT8(uuid_len, p);
            break;

        case SIZE_IN_NEXT_WORD:
            BE_STREAM_TO_UINT16(uuid_len, p);
            break;

        case SIZE_IN_NEXT_LONG:
            BE_STREAM_TO_UINT32(uuid_len, p);
            break;

        default:
            return NULL;
        }

        if (uuid_len == 2 || uuid_len == 4 || uuid_len == 16) {
            p_seq->uuid_entry[p_seq->num_uids].len = uuid_len;
            BE_STREAM_TO_ARRAY(p, p_seq->uuid_entry[p_seq->num_uids].value, (int)uuid_len);

            ++p_seq->num_uids;
        } else {
            return NULL;
        }

        if (p_seq->num_uids >= MAX_UUIDS_PER_SEQ)
            return NULL;
    }

    if (p != p_seq_end)
        return NULL;

    return p;
}

UINT8* sdpu_extract_attr_seq(UINT8* p, UINT16 param_len, tSDP_ATTR_SEQ* p_seq) {
    UINT8* p_end_list;
    UINT8 descr;
    UINT8 type;
    UINT8 size;
    UINT32 list_len;
    UINT32 attr_len;

    p_seq->num_attr = 0;

    BE_STREAM_TO_UINT8(descr, p);
    type = descr >> 3;
    size = descr & 0x07;

    if (type != DATA_ELE_SEQ_DESC_TYPE)
        return p;

    switch (size) {
    case SIZE_IN_NEXT_BYTE:
        BE_STREAM_TO_UINT8(list_len, p);
        break;

    case SIZE_IN_NEXT_WORD:
        BE_STREAM_TO_UINT16(list_len, p);
        break;

    case SIZE_IN_NEXT_LONG:
        BE_STREAM_TO_UINT32(list_len, p);
        break;

    default:
        return p;
    }

    if (list_len > param_len)
        return p;

    p_end_list = p + list_len;

    while (p < p_end_list) {
        BE_STREAM_TO_UINT8(descr, p);
        type = descr >> 3;
        size = descr & 0x07;

        if (type != UINT_DESC_TYPE)
            return p;

        switch (size) {
        case SIZE_TWO_BYTES:
            attr_len = 2;
            break;

        case SIZE_FOUR_BYTES:
            attr_len = 4;
            break;

        case SIZE_IN_NEXT_BYTE:
            BE_STREAM_TO_UINT8(attr_len, p);
            break;

        case SIZE_IN_NEXT_WORD:
            BE_STREAM_TO_UINT16(attr_len, p);
            break;

        case SIZE_IN_NEXT_LONG:
            BE_STREAM_TO_UINT32(attr_len, p);
            break;

        default:
            return NULL;
        }

        if (attr_len == 2) {
            BE_STREAM_TO_UINT16(p_seq->attr_entry[p_seq->num_attr].start, p);
            p_seq->attr_entry[p_seq->num_attr].end = p_seq->attr_entry[p_seq->num_attr].start;
        } else if (attr_len == 4) {
            BE_STREAM_TO_UINT16(p_seq->attr_entry[p_seq->num_attr].start, p);
            BE_STREAM_TO_UINT16(p_seq->attr_entry[p_seq->num_attr].end, p);
        } else {
            return NULL;
        }

        if (++p_seq->num_attr >= MAX_ATTR_PER_SEQ)
            return NULL;
    }

    return p;
}

UINT8* sdpu_get_len_from_type(UINT8* p, UINT8 type, UINT32* p_len) {
    UINT8 u8;
    UINT16 u16;
    UINT32 u32;

    switch (type & 0x07) {
    case SIZE_ONE_BYTE:
        *p_len = 1;
        break;

    case SIZE_TWO_BYTES:
        *p_len = 2;
        break;

    case SIZE_FOUR_BYTES:
        *p_len = 4;
        break;

    case SIZE_EIGHT_BYTES:
        *p_len = 8;
        break;

    case SIZE_SIXTEEN_BYTES:
        *p_len = 16;
        break;

    case SIZE_IN_NEXT_BYTE:
        BE_STREAM_TO_UINT8(u8, p);
        *p_len = u8;
        break;

    case SIZE_IN_NEXT_WORD:
        BE_STREAM_TO_UINT16(u16, p);
        *p_len = u16;
        break;

    case SIZE_IN_NEXT_LONG:
        BE_STREAM_TO_UINT32(u32, p);
        *p_len = (UINT16)u32;  // ?
        break;
    }

    return p;
}

BOOLEAN sdpu_is_base_uuid(UINT8* p_uuid) {
    UINT16 xx;

    for (xx = 4; xx < MAX_UUID_SIZE; ++xx) {
        if (p_uuid[xx] != sdp_base_uuid[xx])
            return FALSE;
    }

    return TRUE;
}

BOOLEAN sdpu_compare_uuid_arrays(UINT8* p_uuid1, UINT32 len1, UINT8* p_uuid2, UINT16 len2) {
    UINT8 nu1[MAX_UUID_SIZE];
    UINT8 nu2[MAX_UUID_SIZE];

    if (len1 == len2) {
        if (len1 == 2) {
            return p_uuid1[0] == p_uuid2[0] && p_uuid1[1] == p_uuid2[1];
        } else if (len1 == 4) {
            return p_uuid1[0] == p_uuid2[0] && p_uuid1[1] == p_uuid2[1] && p_uuid1[2] == p_uuid2[2] && p_uuid1[3] == p_uuid2[3];
        } else {
            return memcmp(p_uuid1, p_uuid2, len1) == 0;
        }
    } else if (len1 > len2) {
        if (len1 == 4) {
            return p_uuid1[0] == 0x00 && p_uuid1[1] == 0x00 && p_uuid1[2] == p_uuid2[0] && p_uuid1[3] == p_uuid2[1];
        } else {
            memcpy(nu1, p_uuid1, MAX_UUID_SIZE);
            memcpy(nu2, sdp_base_uuid, MAX_UUID_SIZE);

            if (len2 == 4)
                memcpy(nu2, p_uuid2, len2);
            else
                memcpy(nu2 + 2, p_uuid2, len2);

            return memcmp(nu1, nu2, MAX_UUID_SIZE) == 0;
        }
    } else {
        if (len2 == 4) {
            return p_uuid2[0] == 0x00 && p_uuid2[1] == 0x00 && p_uuid2[2] == p_uuid1[0] && p_uuid2[3] == p_uuid1[1];
        } else {
            memcpy(nu2, p_uuid2, MAX_UUID_SIZE);
            memcpy(nu1, sdp_base_uuid, MAX_UUID_SIZE);

            if (len1 == 4)
                memcpy(nu1, p_uuid1, len1);
            else
                memcpy(nu1 + 2, p_uuid1, len1);

            return memcmp(nu1, nu2, MAX_UUID_SIZE) == 0;
        }
    }
}

BOOLEAN sdpu_compare_uuid_with_attr(tBT_UUID* p_btuuid, tSDP_DISC_ATTR* p_attr) {
    UINT16 attr_len = SDP_DISC_ATTR_LEN(p_attr->attr_len_type);

    if (p_btuuid->len != attr_len)
        return FALSE;

    if (p_btuuid->len == 2) {
        return p_btuuid->uu.uuid16 == p_attr->attr_value.v.u16;
    } else if (p_btuuid->len == 4) {
        return p_btuuid->uu.uuid32 == p_attr->attr_value.v.u32;
    } else {
        return memcmp(p_btuuid->uu.uuid128, p_attr->attr_value.v.array, 16) == 0;
    }
}

void sdpu_sort_attr_list(UINT16 num_attr, tSDP_DISCOVERY_DB* p_db) {
    UINT16 i;
    UINT16 x;

    if (num_attr <= 1)
        return;

    for (i = 0; i < num_attr - 1; ++i) {
        if (p_db->attr_filters[i] > p_db->attr_filters[i + 1]) {
            x = p_db->attr_filters[i];
            p_db->attr_filters[i] = p_db->attr_filters[i + 1];
            p_db->attr_filters[i + 1] = x;

            i = 0xffff;
        }
    }
}

