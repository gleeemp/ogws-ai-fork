// Behaviour-equivalent tier: the local SDP device identification record is created when it
// does not exist yet, then the public browse group and the Broadcom version attribute are
// added to it.
#include <string.h>

#include "bt_target.h"
#include "bt_types.h"
#include "hcidefs.h"
#include "sdp_api.h"
#include "sdpdefs.h"
#include "wbt_api.h"

/* RSPE01_01 keeps the DI record fields at 80 bytes: SDP_MAX_ATTR_LEN (400) in this tree's
 * bt_target.h is the later bluedroid value, and retail's DI record is laid out with the 80
 * of that time. */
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

BOOLEAN WBT_ExtCreateRecord(void) {
    tBTU_DI_GET_RECORD get_device_info;
    UINT32 sdp_record_handle = 0;
    tBTU_DI_RECORD* p_set_info;
    UINT8 temp_u16[2];
    UINT16 list = UUID_SERVCLASS_PUBLIC_BROWSE_GROUP;

    if (SDP_GetLocalDiRecord((tSDP_DI_GET_RECORD*)&get_device_info, &sdp_record_handle) != SDP_SUCCESS) {
        p_set_info = &get_device_info.rec;

        memset(p_set_info, 0, sizeof(*p_set_info));
        p_set_info->vendor = 0x000F;
        p_set_info->vendor_id_source = DI_VENDOR_ID_SOURCE_BTSIG;
        p_set_info->primary_record = TRUE;

        if (SDP_SetLocalDiRecord((tSDP_DI_RECORD*)p_set_info, &sdp_record_handle) != SDP_SUCCESS) {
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
