#include <string.h>

#include "bt_target.h"
#include "bt_types.h"
#include "bt_trace.h"
#include "btm_api.h"
#include "gap_api.h"
#include "gki.h"
#include "l2c_api.h"

#define GAP_MAX_CCBS   8
#define GAP_MAX_BLOCKS 2

#define GAP_CCB_FLAGS_THEIR_CFG_DONE 0x02
#define GAP_CCB_FLAGS_OUR_CFG_DONE   0x04

#define GAP_CCB_STATE_IDLE      0
#define GAP_CCB_STATE_LISTENING 1
#define GAP_CCB_STATE_CONN_SETUP 2
#define GAP_CCB_STATE_CFG_SETUP 3
#define GAP_CCB_STATE_CONNECTED 4

typedef struct {
    UINT8 pad0[4];
    tGAP_CALLBACK* gap_cback; // at 0x4
    UINT8 pad1[4];
    UINT16 event; // at 0xc
    UINT8 pad2;
    UINT8 in_use; // at 0xf
} tGAP_INFO;

typedef struct {
    tGAP_CALLBACK* p_cback;        // at 0x0
    tBTM_INQ_INFO* p_cur_inq;      // at 0x4
    tGAP_FINDADDR_RESULTS results; // at 0x8
    BOOLEAN in_use;               // at 0x52
    UINT8 pad0;
} tGAP_FINDADDR_CB;

typedef struct {
    UINT8 con_state; // at 0x0
    UINT8 con_flags; // at 0x1
    UINT8 pad0[2];
    UINT16 gap_handle; // at 0x4
    UINT16 l2cap_cid;  // at 0x6
    UINT8 rem_addr_specified; // at 0x8
    BD_ADDR bd_addr;     // at 0x9
    UINT8 pad2;
    UINT16 psm;          // at 0x10
    UINT16 rem_mtu_size; // at 0x12
    BUFFER_Q tx_queue;   // at 0x14
    tGAP_CONN_CALLBACK* p_callback; // at 0x20
    tL2CAP_CFG_INFO cfg; // at 0x24
    UINT8 pad3[0x60 - 0x24 - sizeof(tL2CAP_CFG_INFO)];
} tGAP_CCB;

typedef struct {
    tL2CA_CONNECT_IND_CB* pL2CA_ConnectInd_Cb;
    tL2CA_CONNECT_CFM_CB* pL2CA_ConnectCfm_Cb;
    tL2CA_CONNECT_PND_CB* pL2CA_ConnectPnd_Cb;
    tL2CA_CONFIG_IND_CB* pL2CA_ConfigInd_Cb;
    tL2CA_CONFIG_CFM_CB* pL2CA_ConfigCfm_Cb;
    tL2CA_DISCONNECT_IND_CB* pL2CA_DisconnectInd_Cb;
    tL2CA_DISCONNECT_CFM_CB* pL2CA_DisconnectCfm_Cb;
    tL2CA_QOS_VIOLATION_IND_CB* pL2CA_QoSViolationInd_Cb;
    tL2CA_DATA_IND_CB* pL2CA_DataInd_Cb;
    tL2CA_CONGESTION_STATUS_CB* pL2CA_CongestionStatus_Cb;
} tGAP_REG_INFO;

typedef struct {
    tGAP_INFO blk[GAP_MAX_BLOCKS];      // at 0x0
    void (*btm_cback[2])(void* p_data); // at 0x20
    UINT8 trace_level;                 // at 0x28
    UINT8 pad1[3];
    tGAP_FINDADDR_CB findaddr_cb; // at 0x2c
    tBTM_INQ_INFO* cur_inqptr;    // at 0x80
    tGAP_REG_INFO reg_info;       // at 0x84
    tGAP_CCB ccb[GAP_MAX_CCBS];         // at 0xac
} tGAP_CB;
void btm_cback(UINT16 index, void* p_data);
void gap_find_addr_name_cb(tBTM_REMOTE_DEV_NAME* p);
void gap_find_addr_inq_cb(tBTM_INQUIRY_CMPL* p);
static inline UINT16 gap_convert_btm_status_inline(UINT8 btm_status);
UINT16 gap_convert_btm_status(UINT8 btm_status);

extern tGAP_CB gap_cb;

static inline UINT16 gap_convert_btm_status_inline(UINT8 btm_status) {
    switch (btm_status) {
    case BTM_SUCCESS:
        return 0;
    case BTM_CMD_STARTED:
        return 0x10b; // GAP_CMD_INITIATED
    case BTM_BUSY:
        return 0x103; // GAP_ERR_BUSY
    case BTM_MODE_UNSUPPORTED:
    case BTM_ILLEGAL_VALUE:
        return 0x109; // GAP_ERR_ILL_PARM
    case BTM_WRONG_MODE:
        return 0x10c; // GAP_DEVICE_NOT_UP
    case BTM_UNKNOWN_ADDR:
        return 0x10d; // GAP_BAD_BD_ADDR
    case BTM_DEVICE_TIMEOUT:
        return 0x115; // GAP_ERR_TIMEOUT
    default:
        return 0x114; // GAP_ERR_PROCESSING
    }
}

void btm_cback(UINT16 index, void* p_data) {
    tGAP_INFO* p_cb;
    tGAP_INQ_CMPL inq_cmpl;
    UINT16 status;
    UINT8 btm_status;

    if (index >= GAP_MAX_BLOCKS)
        return;

    p_cb = &gap_cb.blk[index];

    if (!p_cb->in_use)
        return;

    switch (p_cb->event) {
    case GAP_EVT_INQUIRY_COMPLETE:
        inq_cmpl.num_results = ((tBTM_INQUIRY_CMPL*)p_data)->num_resp;
        inq_cmpl.status = (((tBTM_INQUIRY_CMPL*)p_data)->status == BTM_SUCCESS) ? BT_PASS : GAP_ERR_PROCESSING;
        p_data = &inq_cmpl;

        GAP_TRACE_EVENT2("   GAP Inquiry Complete Event (Status 0x%04x, Result(s) %d)", inq_cmpl.status,
                         inq_cmpl.num_results);
        break;

    case GAP_EVT_DISCOVERY_COMPLETE:
        if (*(UINT16*)p_data) {
            GAP_TRACE_EVENT1("   GAP Discovery Complete Event(SDP Result: 0x%04x)", *(UINT16*)p_data);
        } else {
            GAP_TRACE_EVENT0("   GAP Discovery Successfully Completed");
        }

        break;

    case GAP_EVT_REM_NAME_COMPLETE:
        btm_status = ((tBTM_REMOTE_DEV_NAME*)p_data)->status;

        switch (btm_status) {
        case BTM_SUCCESS:
            status = 0;
            break;
        case BTM_CMD_STARTED:
            status = 0x10b; // GAP_CMD_INITIATED
            break;
        case BTM_BUSY:
            status = 0x103; // GAP_ERR_BUSY
            break;
        case BTM_MODE_UNSUPPORTED:
        case BTM_ILLEGAL_VALUE:
            status = 0x109; // GAP_ERR_ILL_PARM
            break;
        case BTM_WRONG_MODE:
            status = 0x10c; // GAP_DEVICE_NOT_UP
            break;
        case BTM_UNKNOWN_ADDR:
            status = 0x10d; // GAP_BAD_BD_ADDR
            break;
        case BTM_DEVICE_TIMEOUT:
            status = 0x115; // GAP_ERR_TIMEOUT
            break;
        default:
            status = 0x114; // GAP_ERR_PROCESSING
            break;
        }

        ((tGAP_REMOTE_DEV_NAME*)p_data)->status = status;

        GAP_TRACE_EVENT1("   GAP Remote Name Complete Event (status 0x%04x)", status);

        break;
    };

    if (p_cb->gap_cback)
        (*p_cb->gap_cback)(p_cb->event, p_data);

    if (p_cb) {
        p_cb->gap_cback = NULL;
        p_cb->in_use = FALSE;
    }
}

void gap_btm_cback0(void* p_data) {
    btm_cback(0, p_data);
}

void gap_btm_cback1(void* p_data) {
    btm_cback(1, p_data);
}

void gap_inquiry_results_cb(tBTM_INQ_RESULTS* p_inq_results) {
    GAP_TRACE_EVENT6("GAP Inquiry Results Callback (bdaddr [%02x%02x%02x%02x%02x%02x])", p_inq_results->remote_bd_addr[0],
                     p_inq_results->remote_bd_addr[1], p_inq_results->remote_bd_addr[2],
                     p_inq_results->remote_bd_addr[3], p_inq_results->remote_bd_addr[4],
                     p_inq_results->remote_bd_addr[5]);
    GAP_TRACE_EVENT4("                             (COD [%02x%02x%02x], clkoff 0x%04x)", p_inq_results->dev_class[0],
                     p_inq_results->dev_class[1], p_inq_results->dev_class[2], p_inq_results->clock_offset);
}

void gap_find_addr_name_cb(tBTM_REMOTE_DEV_NAME* p) {
    tGAP_FINDADDR_CB* p_cb = &gap_cb.findaddr_cb;
    tGAP_FINDADDR_RESULTS* p_result = &p_cb->results;

    if (!p_cb->in_use)
        return;

    if (p->status == BTM_SUCCESS) {
        GAP_TRACE_EVENT2("   GAP: FindAddrByName Rem Name Cmpl Evt (Status 0x%04x, Name [%s])", p->status,
                         p->remote_bd_name);

        if (!strncmp((char*)p_result->devname, (char*)p->remote_bd_name, strlen((char*)p_result->devname))) {
            memcpy(p_result->bd_addr, p_cb->p_cur_inq->results.remote_bd_addr, BD_ADDR_LEN);

            p_result->status = 0;
        } else {
            if ((p_cb->p_cur_inq = BTM_InqDbNext(p_cb->p_cur_inq)) != NULL) {
                if (BTM_ReadRemoteDeviceName(p_cb->p_cur_inq->results.remote_bd_addr,
                                             (tBTM_CMPL_CB*)&gap_find_addr_name_cb) == BTM_CMD_STARTED) {
                    return;
                } else {
                    p_result->status = gap_convert_btm_status_inline(p->status);
                }
            } else {
                p_result->status = GAP_EOINQDB;
            }
        }
    } else {
        GAP_TRACE_EVENT1("   GAP: FindAddrByName Rem Name Cmpl Evt (Status 0x%04x)", p->status);
        p_result->status = gap_convert_btm_status_inline(p->status);
    }

    if (p_cb->p_cback)
        (*p_cb->p_cback)(GAP_EVT_FIND_ADDR_COMPLETE, p_result);

    p_cb->in_use = FALSE;
    p_cb->p_cback = NULL;
}

void gap_find_addr_inq_cb(tBTM_INQUIRY_CMPL* p) {
    tGAP_FINDADDR_CB* p_cb = &gap_cb.findaddr_cb;
    tGAP_FINDADDR_RESULTS* p_result = &p_cb->results;

    if (!p_cb->in_use)
        return;

    GAP_TRACE_EVENT2("   GAP: FindAddrByName Inq Cmpl Evt (Status 0x%04x, Result(s) %d)", p->status, p->num_resp);

    if (p->status == BTM_SUCCESS) {
        p_result->status = GAP_NO_DATA_AVAIL;

        if ((p_cb->p_cur_inq = BTM_InqDbFirst()) != NULL) {
            if (BTM_ReadRemoteDeviceName(p_cb->p_cur_inq->results.remote_bd_addr,
                                         (tBTM_CMPL_CB*)&gap_find_addr_name_cb) == BTM_CMD_STARTED) {
                return;
            } else {
                p_result->status = gap_convert_btm_status_inline(p->status);
            }
        } else {
            p_result->status = GAP_EOINQDB;
        }
    } else {
        p_result->status = gap_convert_btm_status_inline(p->status);
    }

    if (p_cb->p_cback)
        (*p_cb->p_cback)(GAP_EVT_FIND_ADDR_COMPLETE, p_result);

    p_cb->in_use = FALSE;
    p_cb->p_cback = NULL;
}

UINT16 gap_convert_btm_status(UINT8 btm_status) {
    return gap_convert_btm_status_inline(btm_status);
}
