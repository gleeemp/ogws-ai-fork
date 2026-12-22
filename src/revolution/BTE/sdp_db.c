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

/* Local forward declarations */
BOOLEAN find_uuid_in_seq (UINT8 *p, UINT32 seq_len, UINT8 *p_uuid,
                                 UINT16 uuid_len, int nest_level);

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
