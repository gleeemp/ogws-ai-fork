#include <string.h>

#include "bt_target.h"
#include "bt_types.h"
#include "bt_trace.h"
#include "btm_api.h"
#include "l2c_api.h"

extern void btm_cback(UINT8 opcode, void* p_data);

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
    UINT8 pad0[0x20];
    void (*btm_cback[2])(void* p_data); // at 0x20
    UINT8 trace_level;                 // at 0x28
    UINT8 pad1[0x84 - 0x29];
    tGAP_REG_INFO reg_info; // at 0x84
    UINT8 pad2[0x3ac - 0xac];
} tGAP_CB;

static tGAP_CB gap_cb;

void gap_conn_init(void);

void gap_connect_ind(BD_ADDR bd_addr, UINT16 l2cap_cid, UINT16 psm, UINT8 l2cap_id);
void gap_connect_cfm(UINT16 l2cap_cid, UINT16 result);
void gap_config_ind(UINT16 l2cap_cid, tL2CAP_CFG_INFO* p_cfg);
void gap_config_cfm(UINT16 l2cap_cid, tL2CAP_CFG_INFO* p_cfg);
void gap_disconnect_ind(UINT16 l2cap_cid, BOOLEAN ack);
void gap_data_ind(UINT16 l2cap_cid, BT_HDR* p_msg);
void gap_congestion_ind(UINT16 l2cap_cid, BOOLEAN congested);

void gap_btm_cback0(void* p_data) {
    btm_cback(0, p_data);
}

void gap_btm_cback1(void* p_data) {
    btm_cback(1, p_data);
}

void GAP_Init(void) {
    memset(&gap_cb, 0, sizeof(gap_cb));

    gap_cb.btm_cback[0] = gap_btm_cback0;
    gap_cb.btm_cback[1] = gap_btm_cback1;

    gap_cb.trace_level = BT_TRACE_LEVEL_DEBUG;

    gap_conn_init();
}

void gap_conn_init(void) {
    gap_cb.reg_info.pL2CA_ConnectInd_Cb = gap_connect_ind;
    gap_cb.reg_info.pL2CA_ConnectCfm_Cb = gap_connect_cfm;
    gap_cb.reg_info.pL2CA_ConnectPnd_Cb = NULL;
    gap_cb.reg_info.pL2CA_ConfigInd_Cb = gap_config_ind;
    gap_cb.reg_info.pL2CA_ConfigCfm_Cb = gap_config_cfm;
    gap_cb.reg_info.pL2CA_DisconnectInd_Cb = gap_disconnect_ind;
    gap_cb.reg_info.pL2CA_DisconnectCfm_Cb = NULL;
    gap_cb.reg_info.pL2CA_QoSViolationInd_Cb = NULL;
    gap_cb.reg_info.pL2CA_DataInd_Cb = gap_data_ind;
    gap_cb.reg_info.pL2CA_CongestionStatus_Cb = gap_congestion_ind;
}

UINT16 gap_convert_btm_status(UINT8 btm_status) {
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
