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
 *  This file contains functions that interface with the HCI transport.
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
#include "sdp_api.h"
#include "sdpdefs.h"
#include "wbt_api.h"

/* RSPE01_01 keeps the DI record fields at 80 bytes: SDP_MAX_ATTR_LEN (400) in this tree's
 * bt_target.h is the later bluedroid value, and the DI record is laid out with the 80 of that time. */
typedef struct {
    UINT16 vendor;
    UINT16 vendor_id_source;
    UINT16 product;
    UINT16 version;
    BOOLEAN primary_record;
    char client_executable_url[80];
    char service_description[80];
    char documentation_url[80];
} tBTU_DI_RECORD;

typedef struct {
    UINT16 spec_id;
    tBTU_DI_RECORD rec;
} tBTU_DI_GET_RECORD;

BOOLEAN WBT_ExtCreateRecord(void)
{
    tBTU_DI_GET_RECORD get_device_info;
    UINT32 sdp_record_handle = 0;
    tBTU_DI_RECORD* p_set_info;
    UINT8 temp_u16[2];
    UINT16 list = UUID_SERVCLASS_PUBLIC_BROWSE_GROUP;

    if (SDP_GetLocalDiRecord((tSDP_DI_GET_RECORD*)&get_device_info, &sdp_record_handle) != SDP_SUCCESS)
    {
        p_set_info = &get_device_info.rec;

        memset(p_set_info, 0, sizeof(*p_set_info));
        p_set_info->vendor = LMP_COMPID_BROADCOM;
        p_set_info->vendor_id_source = DI_VENDOR_ID_SOURCE_BTSIG;
        p_set_info->primary_record = TRUE;

        if (SDP_SetLocalDiRecord((tSDP_DI_RECORD*)p_set_info, &sdp_record_handle) != SDP_SUCCESS)
        {
            sdp_record_handle = 0;
            return FALSE;
        }
    }

    SDP_AddUuidSequence(sdp_record_handle, ATTR_ID_BROWSE_GROUP_LIST, 1, &list);

    temp_u16[0] = 0;
    temp_u16[1] = 1;
    SDP_AddAttribute(sdp_record_handle, ATTR_ID_EXT_BRCM_VERSION, UINT_DESC_TYPE, 2, temp_u16);

    return TRUE;
}
