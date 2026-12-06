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
 *  This file contains the SDP database, discovery and main functions that
 *  retail links into this object.
 *
 ******************************************************************************/
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/* Retail's SDP pool size, filter count and attribute length (bt_target.h has other values). */
#define SDP_MAX_ATTR_LEN 80
#define SDP_MAX_ATTR_FILTERS 12

#include "bt_target.h"
#include "gki.h"
#include "l2cdefs.h"
#include "hcidefs.h"
#include "hcimsgs.h"
#include "l2c_api.h"
#include "sdp_api.h"
#include "sdpint.h"
#include "btu.h"
#include "btm_api.h"
#include "wbt_api.h"

/* Retail's SDP pool size (bt_target.h has other values). */
#undef SDP_POOL_ID
#define SDP_POOL_ID 2

#if SDP_DYNAMIC_MEMORY == FALSE
tSDP_CB  sdp_cb;
#endif

#define MAX_NEST_LEVELS     5
#define SDP_ADDITIONAL_LIST_MASK        0x80

/* Local forward declarations */
BOOLEAN find_uuid_in_seq (UINT8 *p, UINT32 seq_len, UINT8 *p_uuid,
                                 UINT16 uuid_len, int nest_level);
static UINT8 *sdpu_build_uuid_seq (UINT8 *p_out, UINT16 num_uuids, tSDP_UUID *p_uuid_list);
static void sdp_snd_service_search_req (tCONN_CB *p_ccb, UINT8 cont_len, UINT8 *p_cont);
static void process_service_search_rsp (tCONN_CB *p_ccb, UINT8 *p_reply, UINT16 len);
static void sdp_copy_raw_data (tCONN_CB *p_ccb, UINT16 len, BOOLEAN offset);
static void process_service_attr_rsp (tCONN_CB *p_ccb, UINT8 *p_reply, UINT16 len);
static void process_service_search_attr_rsp (tCONN_CB *p_ccb, UINT8 *p_reply, UINT16 len);
static UINT8 *save_attr_seq (tCONN_CB *p_ccb, UINT8 *p, UINT8 *p_msg_end);
static tSDP_DISC_REC *add_record (tSDP_DISCOVERY_DB *p_db, BD_ADDR p_bda);
static UINT8 *add_attr (UINT8 *p, tSDP_DISCOVERY_DB *p_db, tSDP_DISC_REC *p_rec,
                       UINT16 attr_id, tSDP_DISC_ATTR *p_parent_attr, UINT8 nest_level);
static void sdp_connect_ind (BD_ADDR bd_addr, UINT16 l2cap_cid, UINT16 psm, UINT8 l2cap_id);
static void sdp_connect_cfm (UINT16 l2cap_cid, UINT16 result);
static void sdp_config_ind (UINT16 l2cap_cid, tL2CAP_CFG_INFO *p_cfg);
static void sdp_config_cfm (UINT16 l2cap_cid, tL2CAP_CFG_INFO *p_cfg);
static void sdp_disconnect_ind (UINT16 l2cap_cid, BOOLEAN ack_needed);
static void sdp_data_ind (UINT16 l2cap_cid, BT_HDR *p_msg);
/* Defined in the sdp_conn unit (retail's sdp_disconnect_cfm is global there). */
void sdp_disconnect_cfm (UINT16 l2cap_cid, UINT16 result);


BOOLEAN find_uuid_in_seq (UINT8 *p , UINT32 seq_len, UINT8 *p_uuid,
                                 UINT16 uuid_len, int nest_level)
{
    UINT8   *p_end = p + seq_len;
    UINT8   type;
    UINT32  len;

    /* A little safety check to avoid excessive recursion */
    if (nest_level > 3)
        return (FALSE);

    while (p < p_end)
    {
        type = *p++;
        p = sdpu_get_len_from_type (p, type, &len);
        type = type >> 3;
        if (type == UUID_DESC_TYPE)
        {
            if (sdpu_compare_uuid_arrays (p, len, p_uuid, uuid_len))
                return (TRUE);
        }
        else if (type == DATA_ELE_SEQ_DESC_TYPE)
        {
            if (find_uuid_in_seq (p, len, p_uuid, uuid_len, nest_level + 1))
                return (TRUE);
        }
        p = p + len;
    }

    /* If here, failed to match */
    return (FALSE);
}


tSDP_ATTRIBUTE *sdp_db_find_attr_in_rec (tSDP_RECORD *p_rec, UINT16 start_attr,
                                         UINT16 end_attr)
{
    tSDP_ATTRIBUTE  *p_at;
    UINT16          xx;

    /* Note that the attributes in a record are assumed to be in sorted order */
    for (xx = 0, p_at = &p_rec->attribute[0]; xx < p_rec->num_attributes;
         xx++, p_at++)
    {
        if ((p_at->id >= start_attr) && (p_at->id <= end_attr))
            return (p_at);
    }

    /* No matching attribute found */
    return (NULL);
}












static void sdp_copy_raw_data (tCONN_CB *p_ccb, UINT16 len, BOOLEAN offset)
{
    unsigned int    cpy_len;
    UINT32          list_len;
    UINT8           *p;
    UINT8           * p_temp;
    UINT8           type;
    UINT32          delta_len = 0;

#if (SDP_DEBUG_RAW == TRUE)
    UINT8 num_array[SDP_MAX_LIST_BYTE_COUNT];
    UINT32 i;

    for (i = 0; i < p_ccb->list_len; i++)
    {
        sprintf((char *)&num_array[i*2],"%02X",(UINT8)(p_ccb->rsp_list[i]));
    }
    SDP_TRACE_WARNING1("result :%s",num_array);
#endif

    if(p_ccb->p_db->raw_data)
    {
        cpy_len = p_ccb->p_db->raw_size - p_ccb->p_db->raw_used;
        list_len = p_ccb->list_len;
        p_temp = p = &p_ccb->rsp_list[0];

        if(offset)
        {
            type = *p++;
            p = sdpu_get_len_from_type (p, type, &list_len);
        }
        if(list_len && list_len < cpy_len )
        {
            cpy_len = list_len;
        }
#if (SDP_DEBUG_RAW == TRUE)
        SDP_TRACE_WARNING4("list_len :%d cpy_len:%d raw_size:%d raw_used:%d",
            list_len, cpy_len, p_ccb->p_db->raw_size, p_ccb->p_db->raw_used);
#endif
        memcpy (&p_ccb->p_db->raw_data[p_ccb->p_db->raw_used], p, cpy_len);
        p_ccb->p_db->raw_used += cpy_len;
    }
}














/* ---- sdp_db_service_search (from petari sdp_db.c) ---- */
tSDP_RECORD* sdp_db_service_search(tSDP_RECORD* p_rec, tSDP_UUID_SEQ* p_seq) {
    UINT16 xx;
    UINT16 yy;
    tSDP_ATTRIBUTE* p_attr;
    tSDP_RECORD* p_end = sdp_cb.server_db.record + sdp_cb.server_db.num_records;

    if (!p_rec)
        p_rec = sdp_cb.server_db.record;
    else
        ++p_rec;

    for (; p_rec < p_end; ++p_rec) {
        for (yy = 0; yy < p_seq->num_uids; ++yy) {
            p_attr = p_rec->attribute;

            /* explicitly post-increment */
            for (xx = 0; xx < p_rec->num_attributes; xx++, p_attr++) {
                if (p_attr->type == UUID_DESC_TYPE) {
                    if (sdpu_compare_uuid_arrays(p_attr->value_ptr, p_attr->len, &p_seq->uuid_entry[yy].value[0], p_seq->uuid_entry[yy].len))
                        break;
                } else if (p_attr->type == DATA_ELE_SEQ_DESC_TYPE) {
                    if (find_uuid_in_seq(p_attr->value_ptr, p_attr->len, p_seq->uuid_entry[yy].value, p_seq->uuid_entry[yy].len, 0))
                        break;
                }
            }

            if (xx == p_rec->num_attributes)
                break;
        }

        if (yy == p_seq->num_uids)
            return p_rec;
    }

    return NULL;
}

/* ---- sdp_db_find_record (from petari sdp_db.c) ---- */
tSDP_RECORD* sdp_db_find_record(UINT32 handle) {
    tSDP_RECORD* p_rec;
    tSDP_RECORD* p_end = sdp_cb.server_db.record + sdp_cb.server_db.num_records;

    for (p_rec = sdp_cb.server_db.record; p_rec < p_end; ++p_rec) {
        if (p_rec->record_handle == handle)
            return p_rec;
    }

    return NULL;
}

/* ---- SDP_CreateRecord (from petari sdp_db.c) ---- */
UINT32 SDP_CreateRecord(void) {
    UINT32 handle;
    UINT8 buf[4];
    tSDP_DB* p_db = &sdp_cb.server_db;

    if (p_db->num_records < SDP_MAX_RECORDS) {
        memset(&p_db->record[p_db->num_records], 0, sizeof p_db->record[p_db->num_records]);

        if (p_db->num_records)
            handle = p_db->record[p_db->num_records - 1].record_handle + 1;
        else
            handle = 0x10000;

        p_db->record[p_db->num_records].record_handle = handle;

        ++p_db->num_records;

        UINT32_TO_BE_FIELD(buf, handle);
        SDP_AddAttribute(handle, ATTR_ID_SERVICE_RECORD_HDL, UINT_DESC_TYPE, 4, buf);

        return p_db->record[p_db->num_records - 1].record_handle;
    }

    return 0;
}

/* ---- SDP_DeleteRecord (from petari sdp_db.c) ---- */
BOOLEAN SDP_DeleteRecord(UINT32 handle) {
    UINT16 xx;
    UINT16 yy;
    UINT16 zz;
    tSDP_RECORD* p_rec = sdp_cb.server_db.record;

    if (handle == 0 || sdp_cb.server_db.num_records == 0) {
        sdp_cb.server_db.num_records = 0;
        sdp_cb.server_db.di_primary_handle = 0;
        sdp_cb.server_db.brcm_di_registered = 0;

        return TRUE;
    }

    /* explicitly post-increment */
    for (xx = 0; xx < sdp_cb.server_db.num_records; xx++, p_rec++) {
        if (p_rec->record_handle == handle) {
            /* explicitly post-increment */
            for (yy = xx; yy < sdp_cb.server_db.num_records; yy++, p_rec++) {
                *p_rec = *(p_rec + 1);

                for (zz = 0; zz < p_rec->num_attributes; ++zz)
                    p_rec->attribute[zz].value_ptr -= sizeof *p_rec;
            }

            --sdp_cb.server_db.num_records;

            if (sdp_cb.server_db.di_primary_handle == handle) {
                sdp_cb.server_db.di_primary_handle = 0;
                sdp_cb.server_db.brcm_di_registered = 0;
            }

            return TRUE;
        }
    }

    return FALSE;
}

/* ---- SDP_AddAttribute (from petari sdp_db.c) ---- */
BOOLEAN SDP_AddAttribute(UINT32 handle, UINT16 attr_id, UINT8 attr_type, UINT32 attr_len, UINT8* p_val) {
    UINT16 xx;
    UINT16 yy;
    UINT16 zz;
    tSDP_RECORD* p_rec = sdp_cb.server_db.record;

    /* explicitly post-increment */
    for (zz = 0; zz < sdp_cb.server_db.num_records; zz++, p_rec++) {
        if (p_rec->record_handle == handle) {
            tSDP_ATTRIBUTE* p_attr = p_rec->attribute;

            /* explicitly post-increment */
            for (xx = 0; xx < p_rec->num_attributes; xx++, p_attr++) {
                if (p_attr->id == attr_id) {
                    SDP_DeleteAttribute(handle, attr_id);
                    break;
                }

                if (p_attr->id > attr_id)
                    break;
            }

            if (p_rec->num_attributes == SDP_MAX_REC_ATTR)
                return FALSE;

            if (xx == p_rec->num_attributes) {
                p_attr = &p_rec->attribute[p_rec->num_attributes];
            } else {
                for (yy = p_rec->num_attributes; yy > xx; --yy)
                    p_rec->attribute[yy] = p_rec->attribute[yy - 1];
            }

            ++p_rec->num_attributes;

            p_attr->id = attr_id;
            p_attr->len = attr_len;
            p_attr->type = attr_type;

            if (p_rec->free_pad_ptr + attr_len >= SDP_MAX_PAD_LEN) {
                SDP_TRACE_WARNING2( "SDP_AddAttribute: attr_len:%d too long. truncate to (%d)", attr_len, SDP_MAX_PAD_LEN - p_rec->free_pad_ptr);

                attr_len = SDP_MAX_PAD_LEN - p_rec->free_pad_ptr;
                p_val[SDP_MAX_PAD_LEN - p_rec->free_pad_ptr] = '\0';
                p_val[SDP_MAX_PAD_LEN - p_rec->free_pad_ptr + 1] = '\0';
            }

            if (attr_len > 0 && p_val) {
                memcpy(&p_rec->attr_pad[p_rec->free_pad_ptr], p_val, attr_len);

                p_attr->value_ptr = &p_rec->attr_pad[p_rec->free_pad_ptr];
                p_rec->free_pad_ptr += attr_len;
            }

            if (handle == sdp_cb.server_db.di_primary_handle && attr_id == ATTR_ID_EXT_BRCM_VERSION) {
                sdp_cb.server_db.brcm_di_registered = TRUE;
            }

            return TRUE;
        }
    }

    return FALSE;
}

/* ---- SDP_AddUuidSequence (from petari sdp_db.c) ---- */
BOOLEAN SDP_AddUuidSequence(UINT32 handle, UINT16 attr_id, UINT16 num_uuids, UINT16* p_uuids) {
    UINT16 xx;
    UINT8 buff[SDP_MAX_ATTR_LEN * 2];
    UINT8* p = buff;
    INT32 max_len = SDP_MAX_ATTR_LEN - 3;

    /* explicitly post-increment */
    for (xx = 0; xx < num_uuids; xx++, p_uuids++) {
        UINT8_TO_BE_STREAM(p, UUID_DESC_TYPE << 3 | SIZE_TWO_BYTES);
        UINT16_TO_BE_STREAM(p, *p_uuids);

        if (p - buff > max_len) {
            SDP_TRACE_WARNING2( "SDP_AddUuidSequence - too long, add %d uuids of %d", xx, num_uuids);

            break;
        }
    }

    return SDP_AddAttribute(handle, attr_id, DATA_ELE_SEQ_DESC_TYPE, p - buff, buff);
}

/* ---- SDP_AddServiceClassIdList (from petari sdp_db.c) ---- */
BOOLEAN SDP_AddServiceClassIdList(UINT32 handle, UINT16 num_services, UINT16* p_service_uuids) {
    UINT16 xx;
    UINT8 buff[SDP_MAX_ATTR_LEN * 2];
    UINT8* p = buff;

    /* explicitly post-increment */
    for (xx = 0; xx < num_services; xx++, p_service_uuids++) {
        UINT8_TO_BE_STREAM(p, UUID_DESC_TYPE << 3 | SIZE_TWO_BYTES);
        UINT16_TO_BE_STREAM(p, *p_service_uuids);
    }

    return SDP_AddAttribute(handle, ATTR_ID_SERVICE_CLASS_ID_LIST, DATA_ELE_SEQ_DESC_TYPE, p - buff, buff);
}

/* ---- SDP_DeleteAttribute (from petari sdp_db.c) ---- */
BOOLEAN SDP_DeleteAttribute(UINT32 handle, UINT16 attr_id) {
    UINT16 xx;
    UINT16 yy;
    tSDP_RECORD* p_rec = sdp_cb.server_db.record;
    UINT8* pad_ptr;
    UINT32 len;

    /* explicitly post-increment */
    for (xx = 0; xx < sdp_cb.server_db.num_records; xx++, p_rec++) {
        if (p_rec->record_handle == handle) {
            tSDP_ATTRIBUTE* p_attr = p_rec->attribute;

            SDP_TRACE_API2( "Deleting attr_id 0x%04x for handle 0x%x", attr_id, handle);

            /* explicitly post-increment */
            for (xx = 0; xx < p_rec->num_attributes; xx++, p_attr++) {
                if (p_attr->id == attr_id) {
                    pad_ptr = p_attr->value_ptr;
                    len = p_attr->len;

                    if (len) {
                        for (yy = 0; yy < p_rec->num_attributes; ++yy) {
                            if (p_rec->attribute[yy].value_ptr > pad_ptr)
                                p_rec->attribute[yy].value_ptr -= len;
                        }
                    }

                    p_rec->num_attributes--;

                    /* explicitly post-increment */
                    for (yy = xx; yy < p_rec->num_attributes; yy++, p_attr++)
                        *p_attr = *(p_attr + 1);

                    if (len) {
                        xx = p_rec->free_pad_ptr - (pad_ptr + len - p_rec->attr_pad);

                        /* explicitly post-increment */
                        for (yy = 0; yy < xx; yy++, pad_ptr++)
                            *pad_ptr = *(pad_ptr + len);

                        p_rec->free_pad_ptr -= len;
                    }

                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}

/* ---- sdpu_build_uuid_seq (from petari sdp_discovery.c) ---- */
static UINT8* sdpu_build_uuid_seq(UINT8* p_out, UINT16 num_uuids, tSDP_UUID* p_uuid_list) {
    UINT16 xx;
    UINT8* p_len;

    UINT8_TO_BE_STREAM(p_out, DATA_ELE_SEQ_DESC_TYPE << 3 | SIZE_IN_NEXT_BYTE);

    p_len = p_out;
    p_out += 1;

    /* explicitly post-increment */
    for (xx = 0; xx < num_uuids; xx++, p_uuid_list++) {
        if (p_uuid_list->len == 2) {
            UINT8_TO_BE_STREAM(p_out, UUID_DESC_TYPE << 3 | SIZE_TWO_BYTES);
            UINT16_TO_BE_STREAM(p_out, p_uuid_list->uu.uuid16);
        } else if (p_uuid_list->len == 4) {
            UINT8_TO_BE_STREAM(p_out, UUID_DESC_TYPE << 3 | SIZE_FOUR_BYTES);
            UINT32_TO_BE_STREAM(p_out, p_uuid_list->uu.uuid32);
        } else {
            UINT8_TO_BE_STREAM(p_out, UUID_DESC_TYPE << 3 | SIZE_SIXTEEN_BYTES);
            ARRAY_TO_BE_STREAM(p_out, p_uuid_list->uu.uuid128, p_uuid_list->len);
        }
    }

    xx = p_out - p_len - 1;
    UINT8_TO_BE_STREAM(p_len, xx);

    return p_out;
}

/* ---- sdp_snd_service_search_req (from petari sdp_discovery.c) ---- */
static void sdp_snd_service_search_req(tCONN_CB* p_ccb, UINT8 cont_len, UINT8* p_cont) {
    UINT8* p;
    UINT8* p_start;
    UINT8* p_param_len;
    BT_HDR* p_cmd;
    UINT16 param_len;

    if ((p_cmd = GKI_getpoolbuf(SDP_POOL_ID)) == NULL) {
        sdp_disconnect(p_ccb, SDP_NO_RESOURCES);
        return;
    }

    p_cmd->offset = L2CAP_MIN_OFFSET;
    p = p_start = (UINT8*)(p_cmd + 1) + L2CAP_MIN_OFFSET;

    UINT8_TO_BE_STREAM(p, SDP_PDU_SERVICE_SEARCH_REQ);
    UINT16_TO_BE_STREAM(p, p_ccb->transaction_id);
    ++p_ccb->transaction_id;

    p_param_len = p;
    p += 2;
    p = sdpu_build_uuid_seq(p, p_ccb->p_db->num_uuid_filters, p_ccb->p_db->uuid_filters);

    UINT16_TO_BE_STREAM(p, sdp_cb.max_recs_per_search);
    UINT8_TO_BE_STREAM(p, cont_len);

    if (cont_len && p_cont) {
        memcpy(p, p_cont, cont_len);
        p += cont_len;
    }

    param_len = p - p_param_len - 2;
    UINT16_TO_BE_STREAM(p_param_len, param_len);

    p_ccb->disc_state = SDP_DISC_WAIT_HANDLES;
    p_cmd->len = p - p_start;

    L2CA_DataWrite(p_ccb->connection_id, p_cmd);

    btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_SDP, SDP_INACT_TIMEOUT);
}

/* ---- sdp_disc_connected (from petari sdp_discovery.c) ---- */
void sdp_disc_connected(tCONN_CB* p_ccb) {
    if (p_ccb->is_attr_search) {
        p_ccb->disc_state = SDP_DISC_WAIT_SEARCH_ATTR;

        process_service_search_attr_rsp(p_ccb, NULL, 0);
    } else {
        p_ccb->num_handles = 0;
        sdp_snd_service_search_req(p_ccb, 0, NULL);
    }
}

/* ---- sdp_disc_server_rsp (from petari sdp_discovery.c) ---- */
void sdp_disc_server_rsp(tCONN_CB* p_ccb, BT_HDR* p_msg) {
    UINT8* p;
    UINT8 rsp_pdu;
    BOOLEAN invalid_pdu = TRUE;

    btu_stop_timer(&p_ccb->timer_entry);

    p = (UINT8*)(p_msg + 1) + p_msg->offset;

    BE_STREAM_TO_UINT8(rsp_pdu, p);

    --p_msg->len;

    switch (rsp_pdu) {
    case SDP_PDU_SERVICE_SEARCH_RSP:
        if (p_ccb->disc_state == SDP_DISC_WAIT_HANDLES) {
            process_service_search_rsp(p_ccb, p, p_msg->len);
            invalid_pdu = FALSE;
        }
        break;

    case SDP_PDU_SERVICE_ATTR_RSP:
        if (p_ccb->disc_state == SDP_DISC_WAIT_ATTR) {
            process_service_attr_rsp(p_ccb, p, p_msg->len);
            invalid_pdu = FALSE;
        }
        break;

    case SDP_PDU_SERVICE_SEARCH_ATTR_RSP:
        if (p_ccb->disc_state == SDP_DISC_WAIT_SEARCH_ATTR) {
            process_service_search_attr_rsp(p_ccb, p, p_msg->len);
            invalid_pdu = FALSE;
        }
        break;
    }

    if (invalid_pdu) {
        SDP_TRACE_WARNING2( "SDP - Unexp. PDU: %d in state: %d", rsp_pdu, p_ccb->disc_state);
        sdp_disconnect(p_ccb, SDP_GENERIC_ERROR);
    }
}

/* ---- process_service_search_rsp (from petari sdp_discovery.c) ---- */
static void process_service_search_rsp(tCONN_CB* p_ccb, UINT8* p_reply, UINT16 len) {
    UINT16 xx;
    UINT16 total;
    UINT16 cur_handles;
    UINT16 orig;
    UINT8 cont_len;

    p_reply += 4;
    BE_STREAM_TO_UINT16(total, p_reply);
    BE_STREAM_TO_UINT16(cur_handles, p_reply);

    orig = p_ccb->num_handles;
    p_ccb->num_handles += cur_handles;

    if (p_ccb->num_handles == 0) {
        SDP_TRACE_WARNING0( "SDP - Rcvd ServiceSearchRsp, no matches");
        sdp_disconnect(p_ccb, SDP_NO_RECS_MATCH);
        return;
    }

    if (total > sdp_cb.max_recs_per_search)
        total = sdp_cb.max_recs_per_search;

    if (p_ccb->num_handles > sdp_cb.max_recs_per_search)
        p_ccb->num_handles = sdp_cb.max_recs_per_search;

    for (xx = orig; xx < p_ccb->num_handles; ++xx)
        BE_STREAM_TO_UINT32(p_ccb->handles[xx], p_reply);

    BE_STREAM_TO_UINT8(cont_len, p_reply);

    if (cont_len != 0) {
        if (cont_len > SDP_MAX_CONTINUATION_LEN) {
            sdp_disconnect(p_ccb, SDP_INVALID_CONT_STATE);
            return;
        }

        sdp_snd_service_search_req(p_ccb, cont_len, p_reply);
    } else {
        p_ccb->disc_state = SDP_DISC_WAIT_ATTR;

        process_service_attr_rsp(p_ccb, NULL, 0);
    }
}

/* ---- process_service_attr_rsp (from petari sdp_discovery.c) ---- */
static void process_service_attr_rsp(tCONN_CB* p_ccb, UINT8* p_reply, UINT16 len) {
    UINT8* p_start;
    UINT8* p_param_len;
    UINT16 param_len;
    UINT16 list_byte_count;
    BOOLEAN cont_request_needed = FALSE;

    if (p_reply) {
        p_reply += 4;

        BE_STREAM_TO_UINT16(list_byte_count, p_reply);

        if (p_ccb->list_len + list_byte_count > SDP_MAX_LIST_BYTE_COUNT) {
            sdp_disconnect(p_ccb, SDP_INVALID_PDU_SIZE);
            return;
        }

        memcpy(&p_ccb->rsp_list[p_ccb->list_len], p_reply, list_byte_count);
        p_ccb->list_len += list_byte_count;
        p_reply += list_byte_count;

        if (*p_reply) {
            if (*p_reply > SDP_MAX_CONTINUATION_LEN) {
                sdp_disconnect(p_ccb, SDP_INVALID_CONT_STATE);
                return;
            }
            cont_request_needed = TRUE;
        } else {
            if (!save_attr_seq(p_ccb, p_ccb->rsp_list, p_ccb->rsp_list + p_ccb->list_len)) {
                sdp_disconnect(p_ccb, SDP_DB_FULL);
                return;
            }
            p_ccb->list_len = 0;
            p_ccb->cur_handle++;
        }
    }

    if (p_ccb->cur_handle < p_ccb->num_handles) {
        BT_HDR* p_msg = GKI_getpoolbuf(SDP_POOL_ID);
        UINT8* p;

        if (!p_msg) {
            sdp_disconnect(p_ccb, SDP_NO_RESOURCES);
            return;
        }

        p_msg->offset = L2CAP_MIN_OFFSET;
        p = p_start = (UINT8*)(p_msg + 1) + L2CAP_MIN_OFFSET;

        UINT8_TO_BE_STREAM(p, SDP_PDU_SERVICE_ATTR_REQ);
        UINT16_TO_BE_STREAM(p, p_ccb->transaction_id);
        p_ccb->transaction_id++;

        p_param_len = p;
        p += 2;

        UINT32_TO_BE_STREAM(p, p_ccb->handles[p_ccb->cur_handle]);
        UINT16_TO_BE_STREAM(p, sdp_cb.max_attr_list_size);

        if (p_ccb->p_db->num_attr_filters)
            p = sdpu_build_attrib_seq(p, p_ccb->p_db->attr_filters, p_ccb->p_db->num_attr_filters);
        else
            p = sdpu_build_attrib_seq(p, NULL, 0);

        if (cont_request_needed) {
            memcpy(p, p_reply, *p_reply + 1);
            p += *p_reply + 1;
        } else {
            UINT8_TO_BE_STREAM(p, 0);
        }

        param_len = p - p_param_len - 2;
        UINT16_TO_BE_STREAM(p_param_len, param_len);

        p_msg->len = p - p_start;

        L2CA_DataWrite(p_ccb->connection_id, p_msg);

        btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_SDP, SDP_INACT_TIMEOUT);
    } else {
        sdp_disconnect(p_ccb, SDP_SUCCESS);
        return;
    }
}

/* ---- process_service_search_attr_rsp (from petari sdp_discovery.c) ---- */
static void process_service_search_attr_rsp(tCONN_CB* p_ccb, UINT8* p_reply, UINT16 len) {
    UINT8* p;
    UINT8* p_start;
    UINT8* p_end;
    UINT8* p_param_len;
    UINT8 type;
    UINT32 seq_len;
    UINT16 param_len;
    UINT16 lists_byte_count = 0;
    BOOLEAN cont_request_needed = FALSE;

    if (p_reply) {
        p_reply += 4;

        BE_STREAM_TO_UINT16(lists_byte_count, p_reply);

        if ((p_ccb->list_len + lists_byte_count) > SDP_MAX_LIST_BYTE_COUNT) {
            sdp_disconnect(p_ccb, SDP_INVALID_PDU_SIZE);
            return;
        }

        memcpy(&p_ccb->rsp_list[p_ccb->list_len], p_reply, lists_byte_count);
        p_ccb->list_len += lists_byte_count;
        p_reply += lists_byte_count;

        if (*p_reply) {
            if (*p_reply > SDP_MAX_CONTINUATION_LEN) {
                sdp_disconnect(p_ccb, SDP_INVALID_CONT_STATE);
                return;
            }

            cont_request_needed = TRUE;
        }
    }

    if (cont_request_needed || !p_reply) {
        BT_HDR* p_msg = GKI_getpoolbuf(SDP_POOL_ID);
        UINT8* p;

        if (!p_msg) {
            sdp_disconnect(p_ccb, SDP_NO_RESOURCES);
            return;
        }

        p_msg->offset = L2CAP_MIN_OFFSET;
        p = p_start = (UINT8*)(p_msg + 1) + L2CAP_MIN_OFFSET;

        UINT8_TO_BE_STREAM(p, SDP_PDU_SERVICE_SEARCH_ATTR_REQ);
        UINT16_TO_BE_STREAM(p, p_ccb->transaction_id);
        ++p_ccb->transaction_id;

        p_param_len = p;
        p += 2;

        p = sdpu_build_uuid_seq(p, p_ccb->p_db->num_uuid_filters, p_ccb->p_db->uuid_filters);

        UINT16_TO_BE_STREAM(p, sdp_cb.max_attr_list_size);

        if (p_ccb->p_db->num_attr_filters) {
            p = sdpu_build_attrib_seq(p, p_ccb->p_db->attr_filters, p_ccb->p_db->num_attr_filters);
        } else {
            p = sdpu_build_attrib_seq(p, NULL, 0);
        }

        if (p_reply) {
            memcpy(p, p_reply, *p_reply + 1);
            p += *p_reply + 1;
        } else {
            UINT8_TO_BE_STREAM(p, 0);
        }

        param_len = p - p_param_len - 2;
        UINT16_TO_BE_STREAM(p_param_len, param_len);

        p_msg->len = p - p_start;

        L2CA_DataWrite(p_ccb->connection_id, p_msg);

        btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_SDP, SDP_INACT_TIMEOUT);

        return;
    }

    p = p_ccb->rsp_list;

    type = *p++;

    if (type >> 3 != DATA_ELE_SEQ_DESC_TYPE) {
        SDP_TRACE_WARNING1( "SDP - Wrong type: 0x%02x in attr_rsp", type);
        return;
    }

    p = sdpu_get_len_from_type(p, type, &seq_len);
    p_end = &p_ccb->rsp_list[p_ccb->list_len];

    if (p + seq_len != p_end) {
        sdp_disconnect(p_ccb, SDP_INVALID_CONT_STATE);
        return;
    }

    while (p < p_end) {
        p = save_attr_seq(p_ccb, p, &p_ccb->rsp_list[p_ccb->list_len]);
        if (!p) {
            sdp_disconnect(p_ccb, SDP_DB_FULL);
            return;
        }
    }

    sdp_disconnect(p_ccb, SDP_SUCCESS);
}

/* ---- save_attr_seq (from petari sdp_discovery.c) ---- */
static UINT8* save_attr_seq(tCONN_CB* p_ccb, UINT8* p, UINT8* p_msg_end) {
    UINT32 seq_len;
    UINT32 attr_len;
    UINT16 attr_id;
    UINT8 type;
    UINT8* p_seq_end;
    tSDP_DISC_REC* p_rec;

    type = *p++;

    if (type >> 3 != DATA_ELE_SEQ_DESC_TYPE) {
        SDP_TRACE_WARNING1( "SDP - Wrong type: 0x%02x in attr_rsp", type);
        return NULL;
    }

    p = sdpu_get_len_from_type(p, type, &seq_len);
    if (p + seq_len > p_msg_end) {
        SDP_TRACE_WARNING1( "SDP - Bad len in attr_rsp %d", seq_len);
        return NULL;
    }

    p_rec = (void*)add_record(p_ccb->p_db, p_ccb->device_address);
    if (!p_rec) {
        SDP_TRACE_WARNING0( "SDP - DB full");
        return NULL;
    }

    p_seq_end = p + seq_len;

    while (p < p_seq_end) {
        type = *p++;
        p = sdpu_get_len_from_type(p, type, &attr_len);

        if (type >> 3 != UINT_DESC_TYPE || attr_len != 2) {
            SDP_TRACE_WARNING2( "SDP - Bad type: 0x%02x or len: %d in attr_rsp", type, attr_len);
            return NULL;
        }

        BE_STREAM_TO_UINT16(attr_id, p);

        p = (void*)add_attr(p, p_ccb->p_db, p_rec, attr_id, NULL, 0);
        if (!p) {
            SDP_TRACE_WARNING0( "SDP - DB full");
            return NULL;
        }
    }

    return p;
}

/* ---- add_record (from petari sdp_discovery.c) ---- */
static tSDP_DISC_REC* add_record(tSDP_DISCOVERY_DB* p_db, BD_ADDR p_bda) {
    tSDP_DISC_REC* p_rec;

    if (p_db->mem_free < sizeof *p_rec)
        return NULL;

    p_rec = (tSDP_DISC_REC*)p_db->p_free_mem;
    p_db->p_free_mem += sizeof *p_rec;
    p_db->mem_free -= sizeof *p_rec;

    p_rec->p_first_attr = NULL;
    p_rec->p_next_rec = NULL;

    memcpy(p_rec->remote_bd_addr, p_bda, BD_ADDR_LEN);

    if (!p_db->p_first_rec) {
        p_db->p_first_rec = p_rec;
    } else {
        tSDP_DISC_REC* p_rec1 = p_db->p_first_rec;

        while (p_rec1->p_next_rec)
            p_rec1 = p_rec1->p_next_rec;

        p_rec1->p_next_rec = p_rec;
    }

    return p_rec;
}

/* ---- add_attr (from petari sdp_discovery.c) ---- */
static UINT8* add_attr(UINT8* p, tSDP_DISCOVERY_DB* p_db, tSDP_DISC_REC* p_rec, UINT16 attr_id, tSDP_DISC_ATTR* p_parent_attr, UINT8 nest_level) {
    tSDP_DISC_ATTR* p_attr;
    UINT32 attr_len;
    UINT32 total_len;
    UINT16 attr_type;
    UINT16 id;
    UINT8 type;
    UINT8* p_end;
    UINT8 is_additional_list = nest_level & SDP_ADDITIONAL_LIST_MASK;

    nest_level &= ~SDP_ADDITIONAL_LIST_MASK;

    type = *p++;
    p = sdpu_get_len_from_type(p, type, &attr_len);

    attr_len &= SDP_DISC_ATTR_LEN_MASK;
    attr_type = type >> 3 & 0x0f;

    if (attr_len > 4)
        total_len = attr_len - 4 + sizeof *p_attr;
    else
        total_len = sizeof *p_attr;

    total_len = (total_len + 3) & ~3;

    if (p_db->mem_free < total_len)
        return NULL;

    p_attr = (tSDP_DISC_ATTR*)p_db->p_free_mem;
    p_attr->attr_id = attr_id;
    p_attr->attr_len_type = (UINT16)attr_len | attr_type << 12;
    p_attr->p_next_attr = NULL;

    switch (attr_type) {
    case UINT_DESC_TYPE:
        if (is_additional_list && attr_len == 2) {
            BE_STREAM_TO_UINT16(id, p);

            if (id != ATTR_ID_PROTOCOL_DESC_LIST) {
                p -= 2;
            } else {
                p_db->p_free_mem += sizeof *p_attr;
                p_db->mem_free -= sizeof *p_attr;
                p_end = p + attr_len;

                total_len = 0;

                if (nest_level >= MAX_NEST_LEVELS) {
                    SDP_TRACE_ERROR0( "SDP - attr nesting too deep");
                    return (p_end);
                }

                p = add_attr(p, p_db, p_rec, ATTR_ID_PROTOCOL_DESC_LIST, p_attr, nest_level + 1);

                break;
            }
        }

    case TWO_COMP_INT_DESC_TYPE:
        switch (attr_len) {
        case 1:
            p_attr->attr_value.v.u8 = *p++;
            break;

        case 2:
            BE_STREAM_TO_UINT16(p_attr->attr_value.v.u16, p);
            break;

        case 4:
            BE_STREAM_TO_UINT32(p_attr->attr_value.v.u32, p);
            break;

        default:
            BE_STREAM_TO_ARRAY(p, p_attr->attr_value.v.array, (INT32)attr_len);
            break;
        }
        break;

    case UUID_DESC_TYPE:
        switch (attr_len) {
        case 2:
            BE_STREAM_TO_UINT16(p_attr->attr_value.v.u16, p);
            break;

        case 4:
            BE_STREAM_TO_UINT32(p_attr->attr_value.v.u32, p);

            if (p_attr->attr_value.v.u32 < 0x10000) {
                attr_len = 2;
                p_attr->attr_len_type = (UINT16)attr_len | attr_type << 12;
                p_attr->attr_value.v.u16 = p_attr->attr_value.v.u32;
            }

            break;

        case 16:
            if (sdpu_is_base_uuid(p)) {
                if (p[0] == 0 && p[1] == 0) {
                    p_attr->attr_len_type = (p_attr->attr_len_type & ~SDP_DISC_ATTR_LEN_MASK) | 2;
                    p += 2;

                    BE_STREAM_TO_UINT16(p_attr->attr_value.v.u16, p);
                    p += MAX_UUID_SIZE - 4;
                } else {
                    p_attr->attr_len_type = (p_attr->attr_len_type & ~SDP_DISC_ATTR_LEN_MASK) | 4;

                    BE_STREAM_TO_UINT32(p_attr->attr_value.v.u32, p);
                    p += MAX_UUID_SIZE - 4;
                }
            } else {
                BE_STREAM_TO_ARRAY(p, p_attr->attr_value.v.array, (INT32)attr_len);
            }
            break;

        default:
            SDP_TRACE_WARNING1( "SDP - bad len in UUID attr: %d", attr_len);
            return p + attr_len;
        }
        break;

    case DATA_ELE_SEQ_DESC_TYPE:
    case DATA_ELE_ALT_DESC_TYPE:

        p_db->p_free_mem += sizeof(tSDP_DISC_ATTR);
        p_db->mem_free -= sizeof(tSDP_DISC_ATTR);
        p_end = p + attr_len;
        total_len = 0;

        if (nest_level >= MAX_NEST_LEVELS) {
            SDP_TRACE_ERROR0( "SDP - attr nesting too deep");
            return p_end;
        }

        if (is_additional_list != 0 || attr_id == ATTR_ID_ADDITION_PROTO_DESC_LISTS) {
            nest_level |= SDP_ADDITIONAL_LIST_MASK;
        }

        while (p < p_end) {
            p = add_attr(p, p_db, p_rec, 0, p_attr, nest_level + 1);
            if (!p)
                return NULL;
        }

        break;

    case TEXT_STR_DESC_TYPE:
    case URL_DESC_TYPE:
        BE_STREAM_TO_ARRAY(p, p_attr->attr_value.v.array, (INT32)attr_len);
        break;

    case BOOLEAN_DESC_TYPE:
        switch (attr_len) {
        case 1:
            p_attr->attr_value.v.u8 = *p++;
            break;

        default:
            SDP_TRACE_WARNING1( "SDP - bad len in boolean attr: %d", attr_len);
            return p + attr_len;
        }

        break;

    default:
        break;
    }

    p_db->p_free_mem += total_len;
    p_db->mem_free -= total_len;

    if (!p_parent_attr) {
        if (!p_rec->p_first_attr)
            p_rec->p_first_attr = p_attr;
        else {
            tSDP_DISC_ATTR* p_attr1 = p_rec->p_first_attr;

            while (p_attr1->p_next_attr)
                p_attr1 = p_attr1->p_next_attr;

            p_attr1->p_next_attr = p_attr;
        }
    } else if (!p_parent_attr->attr_value.v.p_sub_attr) {
        p_parent_attr->attr_value.v.p_sub_attr = p_attr;
    } else {
        tSDP_DISC_ATTR* p_attr1 = p_parent_attr->attr_value.v.p_sub_attr;

        while (p_attr1->p_next_attr)
            p_attr1 = p_attr1->p_next_attr;

        p_attr1->p_next_attr = p_attr;
    }

    return p;
}

/* ---- sdp_init (from petari sdp_main.c) ---- */
void sdp_init(void) {
    memset(&sdp_cb, 0, sizeof sdp_cb);

    sdp_cb.l2cap_my_cfg.mtu_present = TRUE;
    sdp_cb.l2cap_my_cfg.mtu = SDP_MTU_SIZE;
    sdp_cb.l2cap_my_cfg.flush_to_present = TRUE;
    sdp_cb.l2cap_my_cfg.flush_to = SDP_FLUSH_TO;

    sdp_cb.max_attr_list_size = SDP_MTU_SIZE - 16;
    sdp_cb.max_recs_per_search = SDP_MAX_DISC_SERVER_RECS;

    if (!BTM_SetSecurityLevel(FALSE, SDP_SERVICE_NAME, BTM_SEC_SERVICE_SDP_SERVER, SDP_SECURITY_LEVEL, SDP_PSM, 0, 0)) {
        SDP_TRACE_ERROR0( "Security Registration Server failed");
        return;
    }

    if (!BTM_SetSecurityLevel(TRUE, SDP_SERVICE_NAME, BTM_SEC_SERVICE_SDP_SERVER, SDP_SECURITY_LEVEL, SDP_PSM, 0, 0)) {
        SDP_TRACE_ERROR0( "Security Registration for Client failed");
        return;
    }

    sdp_cb.trace_level = BT_TRACE_LEVEL_NONE;

    sdp_cb.reg_info.pL2CA_ConnectInd_Cb = &sdp_connect_ind;
    sdp_cb.reg_info.pL2CA_ConnectCfm_Cb = &sdp_connect_cfm;
    sdp_cb.reg_info.pL2CA_ConnectPnd_Cb = NULL;
    sdp_cb.reg_info.pL2CA_ConfigInd_Cb = &sdp_config_ind;
    sdp_cb.reg_info.pL2CA_ConfigCfm_Cb = &sdp_config_cfm;
    sdp_cb.reg_info.pL2CA_DisconnectInd_Cb = &sdp_disconnect_ind;
    sdp_cb.reg_info.pL2CA_DisconnectCfm_Cb = &sdp_disconnect_cfm;
    sdp_cb.reg_info.pL2CA_QoSViolationInd_Cb = NULL;
    sdp_cb.reg_info.pL2CA_DataInd_Cb = &sdp_data_ind;
    sdp_cb.reg_info.pL2CA_CongestionStatus_Cb = NULL;

    if (!L2CA_Register(SDP_PSM, &sdp_cb.reg_info))
        SDP_TRACE_ERROR0( "SDP Registration failed");
}

/* ---- sdp_connect_ind (from petari sdp_main.c) ---- */
static void sdp_connect_ind(BD_ADDR bd_addr, UINT16 l2cap_cid, UINT16 psm, UINT8 l2cap_id) {
    tCONN_CB* p_ccb;

    if ((p_ccb = sdpu_allocate_ccb()) == NULL)
        return;

    p_ccb->con_state = SDP_STATE_CFG_SETUP;

    memcpy(&p_ccb->device_address[0], bd_addr, BD_ADDR_LEN);
    p_ccb->connection_id = l2cap_cid;

    L2CA_ConnectRsp(bd_addr, l2cap_id, l2cap_cid, L2CAP_CONN_OK, L2CAP_CONN_OK);
    L2CA_ConfigReq(l2cap_cid, &sdp_cb.l2cap_my_cfg);

    SDP_TRACE_EVENT1( "SDP - Rcvd L2CAP conn ind, sent config req, CID 0x%x", p_ccb->connection_id);
}

/* ---- sdp_connect_cfm (from petari sdp_main.c) ---- */
static void sdp_connect_cfm(UINT16 l2cap_cid, UINT16 result) {
    tCONN_CB* p_ccb;

    if ((p_ccb = sdpu_find_ccb_by_cid(l2cap_cid)) == NULL) {
        SDP_TRACE_WARNING1( "SDP - Rcvd conn cnf for unknown CID 0x%x", l2cap_cid);
        return;
    }

    if (result == L2CAP_CONN_OK && p_ccb->con_state == SDP_STATE_CONN_SETUP) {
        p_ccb->con_state = 2;
        L2CA_ConfigReq(l2cap_cid, &sdp_cb.l2cap_my_cfg);

        SDP_TRACE_EVENT1( "SDP - got conn cnf, sent cfg req, CID: 0x%x", p_ccb->connection_id);
    } else {
        SDP_TRACE_WARNING2( "SDP - Rcvd conn cnf with error: 0x%x  CID 0x%x", result, p_ccb->connection_id);

        if (p_ccb->p_cb) {
            if (result == HCI_ERR_HOST_REJECT_SECURITY || result == HCI_ERR_AUTH_FAILURE || result == HCI_ERR_PAIRING_NOT_ALLOWED ||
                result == HCI_ERR_PAIRING_WITH_UNIT_KEY_NOT_SUPPORTED || result == HCI_ERR_KEY_MISSING) {
                (*p_ccb->p_cb)(SDP_SECURITY_ERR);
            } else if (result == HCI_ERR_HOST_REJECT_DEVICE) {
                (*p_ccb->p_cb)(SDP_CONN_REJECTED);
            } else {
                (*p_ccb->p_cb)(SDP_CONN_FAILED);
            }
        }

        sdpu_release_ccb(p_ccb);
    }
}

/* ---- sdp_config_ind (from petari sdp_main.c) ---- */
static void sdp_config_ind(UINT16 l2cap_cid, tL2CAP_CFG_INFO* p_cfg) {
    tCONN_CB* p_ccb;

    if ((p_ccb = sdpu_find_ccb_by_cid(l2cap_cid)) == NULL) {
        SDP_TRACE_WARNING1( "SDP - Rcvd L2CAP cfg ind, unknown CID: 0x%x", l2cap_cid);
        return;
    }

    if (!p_cfg->mtu_present) {
        p_ccb->rem_mtu_size = L2CAP_DEFAULT_MTU > SDP_MTU_SIZE ? SDP_MTU_SIZE : L2CAP_DEFAULT_MTU;
    } else {
        if (p_cfg->mtu > SDP_MTU_SIZE)
            p_ccb->rem_mtu_size = SDP_MTU_SIZE;
        else
            p_ccb->rem_mtu_size = p_cfg->mtu;
    }

    p_cfg->flush_to_present = FALSE;
    p_cfg->mtu_present = FALSE;
    p_cfg->result = L2CAP_CFG_OK;

    L2CA_ConfigRsp(l2cap_cid, p_cfg);

    SDP_TRACE_EVENT1( "SDP - Rcvd cfg ind, sent cfg cfm, CID: 0x%x", l2cap_cid);

    p_ccb->con_flags |= SDP_FLAGS_HIS_CFG_DONE;

    if (p_ccb->con_flags & SDP_FLAGS_MY_CFG_DONE) {
        p_ccb->con_state = SDP_STATE_CONNECTED;

        if (p_ccb->con_flags & SDP_FLAGS_IS_ORIG) {
            sdp_disc_connected(p_ccb);
        } else {
            btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_SDP, SDP_INACT_TIMEOUT);
        }
    }
}

/* ---- sdp_config_cfm (from petari sdp_main.c) ---- */
static void sdp_config_cfm(UINT16 l2cap_cid, tL2CAP_CFG_INFO* p_cfg) {
    tCONN_CB* p_ccb;

    SDP_TRACE_EVENT2( "SDP - Rcvd cfg cfm, CID: 0x%x  Result: %d", l2cap_cid, p_cfg->result);

    if ((p_ccb = sdpu_find_ccb_by_cid(l2cap_cid)) == NULL) {
        SDP_TRACE_WARNING1( "SDP - Rcvd L2CAP cfg ind, unknown CID: 0x%x", l2cap_cid);
        return;
    }

    if (p_cfg->result == L2CAP_CFG_OK) {
        p_ccb->con_flags |= SDP_FLAGS_MY_CFG_DONE;

        if (p_ccb->con_flags & SDP_FLAGS_HIS_CFG_DONE) {
            p_ccb->con_state = SDP_STATE_CONNECTED;

            if (p_ccb->con_flags & SDP_FLAGS_IS_ORIG) {
                sdp_disc_connected(p_ccb);
            } else {
                btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_SDP, SDP_INACT_TIMEOUT);
            }
        }
    } else {
        sdp_disconnect(p_ccb, SDP_CFG_FAILED);
    }
}

/* ---- sdp_disconnect_ind (from petari sdp_main.c) ---- */
static void sdp_disconnect_ind(UINT16 l2cap_cid, BOOLEAN ack_needed) {
    tCONN_CB* p_ccb;

    if ((p_ccb = sdpu_find_ccb_by_cid(l2cap_cid)) == NULL) {
        SDP_TRACE_WARNING1( "SDP - Rcvd L2CAP disc, unknown CID: 0x%x", l2cap_cid);
        return;
    }

    if (ack_needed)
        L2CA_DisconnectRsp(l2cap_cid);

    SDP_TRACE_EVENT1( "SDP - Rcvd L2CAP disc, CID: 0x%x", l2cap_cid);

    if (p_ccb->p_cb) {
        (*p_ccb->p_cb)(p_ccb->con_state == SDP_STATE_CONNECTED ? SDP_SUCCESS : SDP_CONN_FAILED);
    }

    sdpu_release_ccb(p_ccb);
}

/* ---- sdp_data_ind (from petari sdp_main.c) ---- */
static void sdp_data_ind(UINT16 l2cap_cid, BT_HDR* p_msg) {
    tCONN_CB* p_ccb;

    if ((p_ccb = sdpu_find_ccb_by_cid(l2cap_cid)) != NULL) {
        if (p_ccb->con_state == SDP_STATE_CONNECTED) {
            if (p_ccb->con_flags & SDP_FLAGS_IS_ORIG)
                sdp_disc_server_rsp(p_ccb, p_msg);
            else
                sdp_server_handle_client_req(p_ccb, p_msg);
        } else {
            SDP_TRACE_WARNING2( "SDP - Ignored L2CAP data while in state: %d, CID: 0x%x", p_ccb->con_state, l2cap_cid);
        }
    } else {
        SDP_TRACE_WARNING1( "SDP - Rcvd L2CAP data, unknown CID: 0x%x", l2cap_cid);
    }

    GKI_freebuf(p_msg);
}
