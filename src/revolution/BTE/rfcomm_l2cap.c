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
 *  RFCOMM layer for L2CAP
 *
 ******************************************************************************/

#include "gki.h"
#include "bt_types.h"
#include "bt_trace.h"
#include "l2c_api.h"
#include "rfc_int.h"
#include "port_int.h"

extern UINT8 lbl_80470A68[];
#define RFC_CB ((tRFC_CB*)lbl_80470A68)

#define RFC_FIND_LCID_MCB(p_mcb, lcid)                                              \
    do {                                                                            \
        s32 inx = (lcid) - L2CAP_BASE_APPL_CID;                                      \
        if (inx >= MAX_L2CAP_CHANNELS) {                                             \
            if (lbl_80470A68[0x414] >= 1)                                            \
                LogMsg_1(0x90000, "rfc_find_lcid_mcb LCID:0x%x", (lcid));             \
            (p_mcb) = NULL;                                                         \
        } else {                                                                    \
            (p_mcb) = ((tRFC_MCB**)(lbl_80470A68 + 0x3C))[inx];                      \
            if ((p_mcb) != NULL && (p_mcb)->lcid != (lcid)) {                        \
                if (lbl_80470A68[0x414] >= 2)                                        \
                    LogMsg_2(0x90001, "rfc_find_lcid_mcb LCID reused LCID:0x%x current:0x%x", \
                             (lcid), (p_mcb)->lcid);                                     \
                (p_mcb) = NULL;                                                     \
            }                                                                       \
        }                                                                           \
    } while (0)

extern void RFCOMM_ConnectInd(BD_ADDR, UINT16, UINT16, UINT8);
extern void RFCOMM_ConnectCnf(UINT16, UINT16);
extern void RFCOMM_ConfigInd(UINT16, tL2CAP_CFG_INFO*);
extern void RFCOMM_ConfigCnf(UINT16, tL2CAP_CFG_INFO*);
extern void RFCOMM_DisconnectInd(UINT16, BOOLEAN);
extern void RFCOMM_QoSViolationInd(void);
extern void RFCOMM_BufDataInd(UINT16, BT_HDR*);
extern void RFCOMM_CongestionStatusInd(UINT16, BOOLEAN);

void rfcomm_l2cap_if_init(void)
{
    tL2CAP_APPL_INFO* p_reg_info = (tL2CAP_APPL_INFO*)(lbl_80470A68 + 0x14);

    p_reg_info->pL2CA_ConnectInd_Cb = (tL2CA_CONNECT_IND_CB*)RFCOMM_ConnectInd;
    p_reg_info->pL2CA_ConnectCfm_Cb = (tL2CA_CONNECT_CFM_CB*)RFCOMM_ConnectCnf;
    p_reg_info->pL2CA_ConnectPnd_Cb = NULL;
    p_reg_info->pL2CA_ConfigInd_Cb = (tL2CA_CONFIG_IND_CB*)RFCOMM_ConfigInd;
    p_reg_info->pL2CA_ConfigCfm_Cb = (tL2CA_CONFIG_CFM_CB*)RFCOMM_ConfigCnf;
    p_reg_info->pL2CA_DisconnectInd_Cb = (tL2CA_DISCONNECT_IND_CB*)RFCOMM_DisconnectInd;
    p_reg_info->pL2CA_DisconnectCfm_Cb = NULL;
    p_reg_info->pL2CA_QoSViolationInd_Cb = (tL2CA_QOS_VIOLATION_IND_CB*)RFCOMM_QoSViolationInd;
    p_reg_info->pL2CA_DataInd_Cb = (tL2CA_DATA_IND_CB*)RFCOMM_BufDataInd;
    p_reg_info->pL2CA_CongestionStatus_Cb = (tL2CA_CONGESTION_STATUS_CB*)RFCOMM_CongestionStatusInd;

    L2CA_Register(3, p_reg_info);
}

void RFCOMM_ConnectInd(BD_ADDR bd_addr, UINT16 lcid, UINT16 psm, UINT8 id)
{
    tRFC_MCB* p_mcb = rfc_alloc_multiplexer_channel(bd_addr, FALSE);

    ((tRFC_MCB**)(lbl_80470A68 + 0x3C))[lcid - L2CAP_BASE_APPL_CID] = p_mcb;

    if (p_mcb == NULL)
    {
        L2CA_ConnectRsp(bd_addr, id, lcid, L2CAP_CONN_NO_RESOURCES, 0);
        return;
    }

    p_mcb->lcid = lcid;
    rfc_mx_sm_execute(p_mcb, RFC_MX_EVENT_CONN_IND, &id);
}

void RFCOMM_ConnectCnf(UINT16 lcid, UINT16 result)
{
    tRFC_MCB* p_mcb;

    RFC_FIND_LCID_MCB(p_mcb, lcid);

    if (p_mcb == NULL)
    {
        if (lbl_80470A68[0x414] >= 1)
        {
            LogMsg_1(0x90000, "RFCOMM_ConnectCnf LCID:0x%x", lcid);
        }
    }
    else
    {
        p_mcb->lcid = lcid;
        rfc_mx_sm_execute(p_mcb, RFC_MX_EVENT_CONN_CNF, &result);
    }
}

void RFCOMM_ConfigInd(UINT16 lcid, tL2CAP_CFG_INFO* p_cfg)
{
    tRFC_MCB* p_mcb;

    RFC_FIND_LCID_MCB(p_mcb, lcid);

    if (p_mcb == NULL)
    {
        if (lbl_80470A68[0x414] >= 1)
        {
            LogMsg_1(0x90000, "RFCOMM_ConfigInd LCID:0x%x", lcid);
        }
    }
    else
    {
        rfc_mx_sm_execute(p_mcb, RFC_MX_EVENT_CONF_IND, p_cfg);
    }
}

void RFCOMM_ConfigCnf(UINT16 lcid, tL2CAP_CFG_INFO* p_cfg)
{
    tRFC_MCB* p_mcb;

    RFC_FIND_LCID_MCB(p_mcb, lcid);

    if (p_mcb == NULL)
    {
        if (lbl_80470A68[0x414] >= 1)
        {
            LogMsg_1(0x90000, "RFCOMM_ConfigCnf LCID:0x%x", lcid);
        }
    }
    else
    {
        rfc_mx_sm_execute(p_mcb, RFC_MX_EVENT_CONF_CNF, p_cfg);
    }
}

void RFCOMM_QoSViolationInd(void)
{
}

void RFCOMM_DisconnectInd(UINT16 lcid, BOOLEAN is_conf)
{
    tRFC_MCB* p_mcb;

    RFC_FIND_LCID_MCB(p_mcb, lcid);

    if (is_conf)
    {
        L2CA_DisconnectRsp(lcid);
    }

    if (p_mcb == NULL)
    {
        if (lbl_80470A68[0x414] >= 2)
        {
            LogMsg_1(0x90001, "RFCOMM_DisconnectInd LCID:0x%x", lcid);
        }
    }
    else
    {
        rfc_mx_sm_execute(p_mcb, RFC_MX_EVENT_DISC_IND, NULL);
    }
}

void RFCOMM_BufDataInd(UINT16 lcid, BT_HDR* p_buf)
{
    UINT8 result;
        tPORT* p_port;
        tRFC_MCB* p_mcb;

    RFC_FIND_LCID_MCB(p_mcb, lcid);

    if (p_mcb == NULL)
    {
        if (lbl_80470A68[0x414] >= 2)
        {
            LogMsg_1(0x90001, "RFCOMM_BufDataInd LCID:0x%x", lcid);
        }
        GKI_freebuf(p_buf);
        return;
    }

    result = rfc_parse_data(p_mcb, &RFC_CB->rfc.rx_frame, p_buf);

    if (result == RFC_EVENT_BAD_FRAME)
    {
        GKI_freebuf(p_buf);
        return;
    }

    if (RFC_CB->rfc.rx_frame.dlci == 0)
    {
        if (result == RFC_EVENT_UIH)
        {
            rfc_process_mx_message(p_mcb, p_buf);
            return;
        }
        rfc_mx_sm_execute(p_mcb, result, NULL);
        GKI_freebuf(p_buf);
        return;
    }

    p_port = port_find_mcb_dlci_port(p_mcb, RFC_CB->rfc.rx_frame.dlci);

    if (p_port == NULL || p_port->rfc.p_mcb == NULL)
    {
        if (result != 0)
        {
            if (p_mcb->port_inx[RFC_CB->rfc.rx_frame.dlci] != 0)
            {
                if (RFC_CB->rfc.rx_frame.cr != 0)
                {
                    rfc_send_dm(p_mcb, RFC_CB->rfc.rx_frame.dlci, RFC_CB->rfc.rx_frame.pf);
                }
            }
            else if (RFC_CB->rfc.rx_frame.cr == 0)
            {
                rfc_send_dm(p_mcb, RFC_CB->rfc.rx_frame.dlci, RFC_CB->rfc.rx_frame.pf);
            }
            GKI_freebuf(p_buf);
            return;
        }

        p_port = port_find_dlci_port(RFC_CB->rfc.rx_frame.dlci);

        if (p_port == NULL)
        {
            rfc_send_dm(p_mcb, RFC_CB->rfc.rx_frame.dlci, TRUE);
            GKI_freebuf(p_buf);
            return;
        }

        p_mcb->port_inx[RFC_CB->rfc.rx_frame.dlci] = p_port->inx;
        p_port->rfc.p_mcb = p_mcb;
    }

    if (result == RFC_EVENT_UIH)
    {
        if (p_buf->len != 0)
        {
            rfc_port_sm_execute(p_port, RFC_EVENT_UIH, p_buf);
        }
        else
        {
            GKI_freebuf(p_buf);
        }

        if (RFC_CB->rfc.rx_frame.credit != 0)
        {
            rfc_inc_credit(p_port, RFC_CB->rfc.rx_frame.credit);
        }
    }
    else
    {
        rfc_port_sm_execute(p_port, result, NULL);
        GKI_freebuf(p_buf);
    }
}

void RFCOMM_CongestionStatusInd(UINT16 lcid, BOOLEAN is_congested)
{
    tRFC_MCB* p_mcb;

    RFC_FIND_LCID_MCB(p_mcb, lcid);

    if (p_mcb == NULL)
    {
        if (lbl_80470A68[0x414] >= 1)
        {
            LogMsg_1(0x90000, "RFCOMM_CongestionStatusInd dropped LCID:0x%x", lcid);
        }
    }
    else
    {
        if (lbl_80470A68[0x414] >= 4)
        {
            LogMsg_1(0x90003, "RFCOMM_CongestionStatusInd LCID:0x%x", lcid);
        }
        rfc_process_l2cap_congestion(p_mcb, is_congested);
    }
}

void rfc_save_lcid_mcb(tRFC_MCB* p_mcb, UINT16 lcid)
{
    ((void**)(lbl_80470A68 + 0x3C))[lcid - 0x40] = p_mcb;
}
