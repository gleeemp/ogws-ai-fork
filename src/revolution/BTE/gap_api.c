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

tGAP_CB gap_cb;

void gap_conn_init(void);
void btm_cback(UINT16 index, void* p_data);
void gap_btm_cback0(void* p_data);
void gap_btm_cback1(void* p_data);

void GAP_Init(void) {
    memset(&gap_cb, 0, sizeof(gap_cb));

    gap_cb.btm_cback[0] = gap_btm_cback0;
    gap_cb.btm_cback[1] = gap_btm_cback1;

    gap_cb.trace_level = BT_TRACE_LEVEL_DEBUG;

    gap_conn_init();
}
