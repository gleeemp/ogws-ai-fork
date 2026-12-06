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
 *  This file contains the state machine and action routines of the RFCOMM
 *  port entity
 *
 ******************************************************************************/

#include <stddef.h>
#include <string.h>

/* Retail's pool sizes (bt_target.h has other values); same overrides as rfc_mx.c. */
#define MAX_RFC_PORTS 5
#include "bt_types.h"
#include "data_types.h"
#include "gki.h"
#undef MAX_ACL_CONNECTIONS
#undef MAX_BD_CONNECTIONS
#define MAX_ACL_CONNECTIONS 1
#define MAX_BD_CONNECTIONS 1
#include "l2c_api.h"
#include "port_api.h"
#include "port_int.h"
#include "rfc_int.h"
#include "btm_int.h"

/* local function declarations */
static void rfc_port_sm_state_closed(tPORT* p_port, UINT16 event, void* p_data);
static void rfc_port_sm_sabme_wait_ua(tPORT* p_port, UINT16 event, void* p_data);
static void rfc_port_sm_term_wait_sec_check(tPORT* p_port, UINT16 event, void* p_data);
static void rfc_port_sm_orig_wait_sec_check(tPORT* p_port, UINT16 event, void* p_data);
static void rfc_port_sm_opened(tPORT* p_port, UINT16 event, void* p_data);
static void rfc_port_sm_disc_wait_ua(tPORT* p_port, UINT16 event, void* p_data);
static void rfc_set_port_state(tPORT_STATE* port_pars, MX_FRAME* p_frame);

/*
 * rfc_port_sm_execute
 */
void rfc_port_sm_execute(tPORT* p_port, UINT16 event, void* p_data) {
    if (!p_port) {
        RFCOMM_TRACE_WARNING1("NULL port event %d", event);
        return;
    }

    switch (p_port->rfc.state) {
    case RFC_STATE_CLOSED:
        rfc_port_sm_state_closed(p_port, event, p_data);
        break;

    case RFC_STATE_SABME_WAIT_UA:
        rfc_port_sm_sabme_wait_ua(p_port, event, p_data);
        break;

    case RFC_STATE_ORIG_WAIT_SEC_CHECK:
        rfc_port_sm_orig_wait_sec_check(p_port, event, p_data);
        break;

    case RFC_STATE_TERM_WAIT_SEC_CHECK:
        rfc_port_sm_term_wait_sec_check(p_port, event, p_data);
        break;

    case RFC_STATE_OPENED:
        rfc_port_sm_opened(p_port, event, p_data);
        break;

    case RFC_STATE_DISC_WAIT_UA:
        rfc_port_sm_disc_wait_ua(p_port, event, p_data);
        break;
    }
}

/*
 * rfc_port_sm_state_closed
 */
static void rfc_port_sm_state_closed(tPORT* p_port, UINT16 event, void* p_data) {
    switch (event) {
    case RFC_EVENT_OPEN:
        p_port->rfc.state = RFC_STATE_ORIG_WAIT_SEC_CHECK;
        btm_sec_mx_access_request(p_port->rfc.p_mcb->bd_addr, BT_PSM_RFCOMM, TRUE, BTM_SEC_PROTO_RFCOMM, p_port->dlci / 2, &rfc_sec_check_complete,
                                  p_port);
        return;

    case RFC_EVENT_CLOSE:
        break;

    case RFC_EVENT_CLEAR:
        return;

    case RFC_EVENT_DATA:
        GKI_freebuf(p_data);
        break;

    case RFC_EVENT_SABME:
        p_port->rfc.state = RFC_STATE_TERM_WAIT_SEC_CHECK;
        btm_sec_mx_access_request(p_port->rfc.p_mcb->bd_addr, BT_PSM_RFCOMM, FALSE, BTM_SEC_PROTO_RFCOMM, p_port->dlci / 2, &rfc_sec_check_complete,
                                  p_port);
        return;

    case RFC_EVENT_UA:
        return;

    case RFC_EVENT_DM:
        rfc_port_closed(p_port);
        return;

    case RFC_EVENT_UIH:
        GKI_freebuf(p_data);
        rfc_send_dm(p_port->rfc.p_mcb, p_port->dlci, FALSE);
        return;

    case RFC_EVENT_DISC:
        rfc_send_dm(p_port->rfc.p_mcb, p_port->dlci, FALSE);
        return;

    case RFC_EVENT_TIMEOUT:
        Port_TimeOutCloseMux(p_port->rfc.p_mcb);
        RFCOMM_TRACE_ERROR2("Port error state %d event %d", p_port->rfc.state, event);
        return;
    }

    RFCOMM_TRACE_WARNING1("Port state closed Event ignored %d", event);
    return;
}

/*
 * rfc_port_sm_sabme_wait_ua
 */
static void rfc_port_sm_sabme_wait_ua(tPORT* p_port, UINT16 event, void* p_data) {
    switch (event) {
    case RFC_EVENT_OPEN:
    case RFC_EVENT_ESTABLISH_RSP:
        RFCOMM_TRACE_ERROR2("Port error state %d event %d", p_port->rfc.state, event);
        return;

    case RFC_EVENT_CLOSE:
        rfc_port_timer_start(p_port, RFC_DISC_TIMEOUT);
        rfc_send_disc(p_port->rfc.p_mcb, p_port->dlci);
        p_port->rfc.expected_rsp = 0;
        p_port->rfc.state = RFC_STATE_DISC_WAIT_UA;
        return;

    case RFC_EVENT_CLEAR:
        rfc_port_closed(p_port);
        return;

    case RFC_EVENT_DATA:
        GKI_freebuf(p_data);
        break;

    case RFC_EVENT_UA:
        rfc_port_timer_stop(p_port);
        p_port->rfc.state = RFC_STATE_OPENED;
        PORT_DlcEstablishCnf(p_port->rfc.p_mcb, p_port->dlci, p_port->rfc.p_mcb->peer_l2cap_mtu, RFCOMM_SUCCESS);
        return;

    case RFC_EVENT_DM:
        PORT_DlcEstablishCnf(p_port->rfc.p_mcb, p_port->dlci, p_port->rfc.p_mcb->peer_l2cap_mtu, RFCOMM_ERROR);
        rfc_port_closed(p_port);
        return;

    case RFC_EVENT_DISC:
        rfc_send_ua(p_port->rfc.p_mcb, p_port->dlci);
        PORT_DlcEstablishCnf(p_port->rfc.p_mcb, p_port->dlci, p_port->rfc.p_mcb->peer_l2cap_mtu, RFCOMM_ERROR);
        rfc_port_closed(p_port);
        return;

    case RFC_EVENT_SABME:
        rfc_send_ua(p_port->rfc.p_mcb, p_port->dlci);
        return;

    case RFC_EVENT_UIH:
        GKI_freebuf(p_data);
        return;

    case RFC_EVENT_TIMEOUT:
        p_port->rfc.state = RFC_STATE_CLOSED;
        PORT_DlcEstablishCnf(p_port->rfc.p_mcb, p_port->dlci, p_port->rfc.p_mcb->peer_l2cap_mtu, RFCOMM_ERROR);
        return;
    }

    RFCOMM_TRACE_WARNING1("Port state sabme_wait_ua Event ignored %d", event);
}

/*
 * rfc_port_sm_term_wait_sec_check
 */
static void rfc_port_sm_term_wait_sec_check(tPORT* p_port, UINT16 event, void* p_data) {
    switch (event) {
    case RFC_EVENT_SEC_COMPLETE:
        if (*(UINT8*)p_data != BTM_SUCCESS) {
            if (p_port->rfc.p_mcb) {
                rfc_send_dm(p_port->rfc.p_mcb, p_port->dlci, TRUE);
                port_rfc_closed(p_port, PORT_SEC_FAILED);
            }
        } else {
            PORT_DlcEstablishInd(p_port->rfc.p_mcb, p_port->dlci, p_port->rfc.p_mcb->peer_l2cap_mtu);
        }

        return;

    case RFC_EVENT_OPEN:
    case RFC_EVENT_CLOSE:
        RFCOMM_TRACE_ERROR2("Port error state %d event %d", p_port->rfc.state, event);
        return;

    case RFC_EVENT_CLEAR:
        btm_sec_abort_access_req(p_port->rfc.p_mcb->bd_addr);
        rfc_port_closed(p_port);
        return;

    case RFC_EVENT_DATA:
        RFCOMM_TRACE_ERROR0("Port error state Term Wait Sec event Data");
        GKI_freebuf(p_data);
        return;

    case RFC_EVENT_SABME:
        /* muff1n - I was going to remove this comment as I usually do, since
         * it's not useful at this stage (I plan to put them back in a cleanup
         * pass!), but the use of "dares" here was quite funny so I've left
         * this one in. I have no idea as to whether it is warranted or not, but
         * it made me laugh so I'm keeping it here.
         */
        /* Ignore SABME retransmission if client dares to do so */
        return;

    case RFC_EVENT_DISC:
        btm_sec_abort_access_req(p_port->rfc.p_mcb->bd_addr);
        p_port->rfc.state = RFC_STATE_CLOSED;
        rfc_send_ua(p_port->rfc.p_mcb, p_port->dlci);

        PORT_DlcReleaseInd(p_port->rfc.p_mcb, p_port->dlci);
        return;

    case RFC_EVENT_UIH:
        GKI_freebuf(p_data);
        return;

    case RFC_EVENT_ESTABLISH_RSP:
        if (*(UINT8*)p_data != RFCOMM_SUCCESS) {
            if (p_port->rfc.p_mcb)
                rfc_send_dm(p_port->rfc.p_mcb, p_port->dlci, TRUE);
        } else {
            rfc_send_ua(p_port->rfc.p_mcb, p_port->dlci);
            p_port->rfc.state = RFC_STATE_OPENED;
        }
        return;
    }

    RFCOMM_TRACE_WARNING1("Port state term_wait_sec_check Event ignored %d", event);
}

/*
 * rfc_port_sm_orig_wait_sec_check
 */
static void rfc_port_sm_orig_wait_sec_check(tPORT* p_port, UINT16 event, void* p_data) {
    switch (event) {
    case RFC_EVENT_SEC_COMPLETE:
        if (*(UINT8*)p_data != BTM_SUCCESS) {
            PORT_DlcEstablishCnf(p_port->rfc.p_mcb, p_port->dlci, 0, RFCOMM_SECURITY_ERR);
            rfc_port_closed(p_port);
            return;
        }

        rfc_send_sabme(p_port->rfc.p_mcb, p_port->dlci);
        rfc_port_timer_start(p_port, RFC_PORT_T1_TIMEOUT);
        p_port->rfc.state = RFC_STATE_SABME_WAIT_UA;
        return;

    case RFC_EVENT_OPEN:
    case RFC_EVENT_SABME:
        RFCOMM_TRACE_ERROR2("Port error state %d event %d", p_port->rfc.state, event);
        return;

    case RFC_EVENT_CLOSE:
        btm_sec_abort_access_req(p_port->rfc.p_mcb->bd_addr);
        rfc_port_closed(p_port);
        return;

    case RFC_EVENT_DATA:
        RFCOMM_TRACE_ERROR0("Port error state Orig Wait Sec event Data");
        GKI_freebuf(p_data);
        return;

    case RFC_EVENT_UIH:
        GKI_freebuf(p_data);
        return;
    }

    RFCOMM_TRACE_WARNING1("Port state orig_wait_sec_check Event ignored %d", event);
}

/*
 * rfc_port_sm_opened
 */
static void rfc_port_sm_opened(tPORT* p_port, UINT16 event, void* p_data) {
    switch (event) {
    case RFC_EVENT_OPEN:
        RFCOMM_TRACE_ERROR2("Port error state %d event %d", p_port->rfc.state, event);
        return;

    case RFC_EVENT_CLOSE:
        rfc_port_timer_start(p_port, RFC_DISC_TIMEOUT);
        rfc_send_disc(p_port->rfc.p_mcb, p_port->dlci);
        p_port->rfc.expected_rsp = 0;
        p_port->rfc.state = RFC_STATE_DISC_WAIT_UA;
        return;

    case RFC_EVENT_CLEAR:
        rfc_port_closed(p_port);
        return;

    case RFC_EVENT_DATA:
        if (p_port->rfc.p_mcb->flow == PORT_FC_CREDIT && ((BT_HDR*)p_data)->len < p_port->peer_mtu && !p_port->rx.user_fc &&
            p_port->credit_rx_max > p_port->credit_rx) {
            ((BT_HDR*)p_data)->layer_specific = (UINT8)(p_port->credit_rx_max - p_port->credit_rx);
            p_port->credit_rx = p_port->credit_rx_max;
        } else {
            ((BT_HDR*)p_data)->layer_specific = 0;
        }

        rfc_send_buf_uih(p_port->rfc.p_mcb, p_port->dlci, p_data);
        rfc_dec_credit(p_port);
        return;

    case RFC_EVENT_UA:
        return;

    case RFC_EVENT_SABME:
        rfc_send_ua(p_port->rfc.p_mcb, p_port->dlci);
        return;

    case RFC_EVENT_DM:
        PORT_DlcReleaseInd(p_port->rfc.p_mcb, p_port->dlci);
        rfc_port_closed(p_port);
        return;

    case RFC_EVENT_DISC:
        p_port->rfc.state = RFC_STATE_CLOSED;
        rfc_send_ua(p_port->rfc.p_mcb, p_port->dlci);

        PORT_DlcReleaseInd(p_port->rfc.p_mcb, p_port->dlci);

        return;

    case RFC_EVENT_UIH:
        PORT_DataInd(p_port->rfc.p_mcb, p_port->dlci, p_data);
        return;

    case RFC_EVENT_TIMEOUT:
        Port_TimeOutCloseMux(p_port->rfc.p_mcb);
        RFCOMM_TRACE_ERROR2("Port error state %d event %d", p_port->rfc.state, event);
        return;
    }

    RFCOMM_TRACE_WARNING1("Port state opened Event ignored %d", event);
}

/*
 * rfc_port_sm_disc_wait_ua
 */
static void rfc_port_sm_disc_wait_ua(tPORT* p_port, UINT16 event, void* p_data) {
    switch (event) {
    case RFC_EVENT_OPEN:
    case RFC_EVENT_ESTABLISH_RSP:
        RFCOMM_TRACE_ERROR2("Port error state %d event %d", p_port->rfc.state, event);
        return;

    case RFC_EVENT_CLEAR:
        rfc_port_closed(p_port);
        return;

    case RFC_EVENT_DATA:
        GKI_freebuf(p_data);
        return;

    case RFC_EVENT_UA:
        p_port->rfc.p_mcb->is_disc_initiator = TRUE;
        /* fallthrough */

    case RFC_EVENT_DM:
        rfc_port_closed(p_port);
        return;

    case RFC_EVENT_SABME:
        rfc_send_dm(p_port->rfc.p_mcb, p_port->dlci, TRUE);
        return;

    case RFC_EVENT_DISC:
        rfc_send_dm(p_port->rfc.p_mcb, p_port->dlci, TRUE);
        return;

    case RFC_EVENT_UIH:
        GKI_freebuf(p_data);
        rfc_send_dm(p_port->rfc.p_mcb, p_port->dlci, FALSE);
        return;

    case RFC_EVENT_TIMEOUT:
        rfc_port_closed(p_port);
        return;
    }

    RFCOMM_TRACE_WARNING1("Port state disc_wait_ua Event ignored %d", event);
}

/*
 * rfc_process_pn
 */
void rfc_process_pn(tRFC_MCB* p_mcb, BOOLEAN is_command, MX_FRAME* p_frame) {
    tPORT* p_port;
    UINT8 dlci = p_frame->dlci;

    if (is_command) {
        if (p_mcb->state != RFC_MX_STATE_DISC_WAIT_UA) {
            PORT_ParNegInd(p_mcb, dlci, p_frame->u.pn.mtu, p_frame->u.pn.conv_layer, p_frame->u.pn.k);
        } else {
            rfc_send_dm(p_mcb, dlci, FALSE);
            RFCOMM_TRACE_WARNING0("***** MX PN while disconnecting *****");
        }

        return;
    }

    p_port = port_find_mcb_dlci_port(p_mcb, dlci);
    if (!p_port || !(p_port->rfc.expected_rsp & RFC_RSP_PN))
        return;

    p_port->rfc.expected_rsp &= ~RFC_RSP_PN;

    rfc_port_timer_stop(p_port);

    PORT_ParNegCnf(p_mcb, dlci, p_frame->u.pn.mtu, p_frame->u.pn.conv_layer, p_frame->u.pn.k);
}

/*
 * rfc_process_rpn
 */
void rfc_process_rpn(tRFC_MCB* p_mcb, BOOLEAN is_command, BOOLEAN is_request, MX_FRAME* p_frame) {
    tPORT_STATE port_pars;
    tPORT* p_port;

    if ((p_port = port_find_mcb_dlci_port(p_mcb, p_frame->dlci)) == NULL) {
        if (is_command) {
            memset(&port_pars, 0, sizeof(tPORT_STATE));
            rfc_set_port_state(&port_pars, p_frame);

            PORT_PortNegInd(p_mcb, p_frame->dlci, &port_pars, p_frame->u.rpn.param_mask);
        }
        return;
    }

    if (is_command && is_request) {
        port_pars = p_port->peer_port_pars;
        rfc_send_rpn(p_mcb, p_frame->dlci, FALSE, &p_port->peer_port_pars, 0);
        return;
    }

    port_pars = p_port->peer_port_pars;

    rfc_set_port_state(&port_pars, p_frame);

    if (is_command) {
        PORT_PortNegInd(p_mcb, p_frame->dlci, &port_pars, p_frame->u.rpn.param_mask);
        return;
    }

    p_port = port_find_mcb_dlci_port(p_mcb, p_frame->dlci);
    if (!p_port || !(p_port->rfc.expected_rsp & (RFC_RSP_RPN | RFC_RSP_RPN_REPLY)))
        return;

    rfc_port_timer_stop(p_port);

    if (p_port->rfc.expected_rsp & RFC_RSP_RPN_REPLY) {
        p_port->rfc.expected_rsp &= ~RFC_RSP_RPN_REPLY;

        p_port->peer_port_pars = port_pars;

        if (port_pars.fc_type == (RFCOMM_FC_RTR_ON_INPUT | RFCOMM_FC_RTR_ON_OUTPUT) ||
            port_pars.fc_type == (RFCOMM_FC_RTC_ON_INPUT | RFCOMM_FC_RTC_ON_OUTPUT)) {
            p_frame->u.rpn.param_mask = RFCOMM_RPN_PM_MASK;
        } else {
            p_port->peer_port_pars.fc_type = (RFCOMM_FC_RTR_ON_INPUT | RFCOMM_FC_RTR_ON_OUTPUT);

            p_port->rfc.expected_rsp |= RFC_RSP_RPN;
            rfc_send_rpn(p_mcb, p_frame->dlci, TRUE, &p_port->peer_port_pars, RFCOMM_RPN_PM_RTR_ON_INPUT | RFCOMM_RPN_PM_RTR_ON_OUTPUT);
            rfc_port_timer_start(p_port, RFC_PORT_T1_TIMEOUT);
            return;
        }
    } else
        p_port->rfc.expected_rsp &= ~RFC_RSP_RPN;

    if ((p_frame->u.rpn.param_mask & (RFCOMM_RPN_PM_RTR_ON_INPUT | RFCOMM_RPN_PM_RTR_ON_OUTPUT)) ==
            (RFCOMM_RPN_PM_RTR_ON_INPUT | RFCOMM_RPN_PM_RTR_ON_OUTPUT) ||
        (p_frame->u.rpn.param_mask & (RFCOMM_RPN_PM_RTC_ON_INPUT | RFCOMM_RPN_PM_RTC_ON_OUTPUT)) ==
            (RFCOMM_RPN_PM_RTC_ON_INPUT | RFCOMM_RPN_PM_RTC_ON_OUTPUT)) {
        PORT_PortNegCnf(p_mcb, p_port->dlci, &port_pars, RFCOMM_SUCCESS);
        return;
    }

    if (p_port->peer_port_pars.fc_type == (RFCOMM_FC_RTR_ON_INPUT | RFCOMM_FC_RTR_ON_OUTPUT)) {
        p_port->peer_port_pars.fc_type = (RFCOMM_FC_RTC_ON_INPUT | RFCOMM_FC_RTC_ON_OUTPUT);

        p_port->rfc.expected_rsp |= RFC_RSP_RPN;

        rfc_send_rpn(p_mcb, p_frame->dlci, TRUE, &p_port->peer_port_pars, RFCOMM_RPN_PM_RTC_ON_INPUT | RFCOMM_RPN_PM_RTC_ON_OUTPUT);
        rfc_port_timer_start(p_port, RFC_PORT_T1_TIMEOUT);
        return;
    }

    if (p_port->peer_port_pars.fc_type == (RFCOMM_FC_RTC_ON_INPUT | RFCOMM_FC_RTC_ON_OUTPUT)) {
        p_port->peer_port_pars.fc_type = RFCOMM_FC_OFF;
        PORT_PortNegCnf(p_mcb, p_port->dlci, &port_pars, RFCOMM_SUCCESS);
    }
}

/*
 * rfc_process_msc
 */
void rfc_process_msc(tRFC_MCB* p_mcb, BOOLEAN is_command, MX_FRAME* p_frame) {
    tPORT_CTRL pars;
    tPORT* p_port;
    UINT8 modem_signals = p_frame->u.msc.signals;
    BOOLEAN new_peer_fc = FALSE;

    p_port = port_find_mcb_dlci_port(p_mcb, p_frame->dlci);
    if (!p_port)
        return;

    pars.modem_signal = 0;

    if (modem_signals & RFCOMM_MSC_RTC)
        pars.modem_signal |= MODEM_SIGNAL_DTRDSR;

    if (modem_signals & RFCOMM_MSC_RTR)
        pars.modem_signal |= MODEM_SIGNAL_RTSCTS;

    if (modem_signals & RFCOMM_MSC_IC)
        pars.modem_signal |= MODEM_SIGNAL_RI;

    if (modem_signals & RFCOMM_MSC_DV)
        pars.modem_signal |= MODEM_SIGNAL_DCD;

    pars.fc = (modem_signals & RFCOMM_MSC_FC) == RFCOMM_MSC_FC;

    pars.break_signal = p_frame->u.msc.break_present ? p_frame->u.msc.break_duration : 0;
    pars.discard_buffers = 0;
    pars.break_signal_seq = RFCOMM_CTRL_BREAK_IN_SEQ;

    if (is_command) {
        rfc_send_msc(p_mcb, p_frame->dlci, FALSE, &pars);

        if (p_port->rfc.p_mcb->flow != PORT_FC_CREDIT) {
            p_port->peer_ctrl.fc = new_peer_fc = pars.fc;

            if (new_peer_fc != p_port->tx.peer_fc)
                PORT_FlowInd(p_mcb, p_frame->dlci, !new_peer_fc);
        }

        PORT_ControlInd(p_mcb, p_frame->dlci, &pars);

        return;
    }

    if (!(p_port->rfc.expected_rsp & RFC_RSP_MSC))
        return;

    p_port->rfc.expected_rsp &= ~RFC_RSP_MSC;

    rfc_port_timer_stop(p_port);

    PORT_ControlCnf(p_port->rfc.p_mcb, p_port->dlci, &pars);
}

/*
 * rfc_process_rls
 */
void rfc_process_rls(tRFC_MCB* p_mcb, BOOLEAN is_command, MX_FRAME* p_frame) {
    tPORT* p_port;

    if (is_command) {
        PORT_LineStatusInd(p_mcb, p_frame->dlci, p_frame->u.rls.line_status);
        rfc_send_rls(p_mcb, p_frame->dlci, FALSE, p_frame->u.rls.line_status);
    } else {
        p_port = port_find_mcb_dlci_port(p_mcb, p_frame->dlci);

        if (!p_port || !(p_port->rfc.expected_rsp & RFC_RSP_RLS))
            return;

        p_port->rfc.expected_rsp &= ~RFC_RSP_RLS;

        rfc_port_timer_stop(p_port);
    }
}

/*
 * rfc_process_nsc
 */
void rfc_process_nsc(tRFC_MCB* p_mcb, MX_FRAME* p_frame) {
    /* ... */
}

/*
 * rfc_process_test_rsp
 */
void rfc_process_test_rsp(tRFC_MCB* p_mcb, BT_HDR* p_buf) {
    GKI_freebuf(p_buf);
}

/*
 * rfc_process_fcon
 */
void rfc_process_fcon(tRFC_MCB* p_mcb, BOOLEAN is_command) {
    if (is_command) {
        rfc_cb.rfc.peer_rx_disabled = FALSE;

        rfc_send_fcon(p_mcb, FALSE);

        if (!p_mcb->l2cap_congested)
            PORT_FlowInd(p_mcb, 0, TRUE);
    }
}

/*
 * rfc_process_fcoff
 */
void rfc_process_fcoff(tRFC_MCB* p_mcb, BOOLEAN is_command) {
    if (is_command) {
        rfc_cb.rfc.peer_rx_disabled = TRUE;

        if (!p_mcb->l2cap_congested)
            PORT_FlowInd(p_mcb, 0, FALSE);

        rfc_send_fcoff(p_mcb, FALSE);
    }
}

/*
 * rfc_process_l2cap_congestion
 */
void rfc_process_l2cap_congestion(tRFC_MCB* p_mcb, BOOLEAN is_congested) {
    p_mcb->l2cap_congested = is_congested;

    if (!is_congested)
        rfc_check_send_cmd(p_mcb, NULL);

    if (!rfc_cb.rfc.peer_rx_disabled) {
        if (!is_congested)
            PORT_FlowInd(p_mcb, 0, TRUE);
        else
            PORT_FlowInd(p_mcb, 0, FALSE);
    }
}

/*
 * rfc_set_port_state
 */
static void rfc_set_port_state(tPORT_STATE* port_pars, MX_FRAME* p_frame) {
    if (p_frame->u.rpn.param_mask & RFCOMM_RPN_PM_BIT_RATE)
        port_pars->baud_rate = p_frame->u.rpn.baud_rate;

    if (p_frame->u.rpn.param_mask & RFCOMM_RPN_PM_DATA_BITS)
        port_pars->byte_size = p_frame->u.rpn.byte_size;

    if (p_frame->u.rpn.param_mask & RFCOMM_RPN_PM_STOP_BITS)
        port_pars->stop_bits = p_frame->u.rpn.stop_bits;

    if (p_frame->u.rpn.param_mask & RFCOMM_RPN_PM_PARITY)
        port_pars->parity = p_frame->u.rpn.parity;

    if (p_frame->u.rpn.param_mask & RFCOMM_RPN_PM_PARITY_TYPE)
        port_pars->parity_type = p_frame->u.rpn.parity_type;

    if (p_frame->u.rpn.param_mask & (RFCOMM_RPN_PM_XONXOFF_ON_INPUT | RFCOMM_RPN_PM_XONXOFF_ON_OUTPUT | RFCOMM_RPN_PM_RTR_ON_INPUT |
                                     RFCOMM_RPN_PM_RTR_ON_OUTPUT | RFCOMM_RPN_PM_RTC_ON_INPUT | RFCOMM_RPN_PM_RTC_ON_OUTPUT)) {
        port_pars->fc_type = p_frame->u.rpn.fc_type;
    }

    if (p_frame->u.rpn.param_mask & RFCOMM_RPN_PM_XON_CHAR)
        port_pars->xon_char = p_frame->u.rpn.xon_char;

    if (p_frame->u.rpn.param_mask & RFCOMM_RPN_PM_XOFF_CHAR)
        port_pars->xoff_char = p_frame->u.rpn.xoff_char;
}

/*
 * RFCOMM_StartRsp
 */
void RFCOMM_StartRsp(tRFC_MCB *p_mcb, UINT16 result)
{
	rfc_mx_sm_execute(p_mcb, RFC_MX_EVENT_START_RSP, &result);
}

/*
 * RFCOMM_DlcEstablishReq
 */
void RFCOMM_DlcEstablishReq(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu)
{
	tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);

	if (p_mcb->state != RFC_MX_STATE_CONNECTED)
	{
		PORT_DlcEstablishCnf(p_mcb, dlci, 0, RFCOMM_ERROR);
		return;
	}

	rfc_port_sm_execute(p_port, RFC_EVENT_OPEN, NULL);
}

/*
 * RFCOMM_DlcEstablishRsp
 */
void RFCOMM_DlcEstablishRsp(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu,
                            UINT16 result)
{
	tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);

	if (p_mcb->state != RFC_MX_STATE_CONNECTED && result == RFCOMM_SUCCESS)
	{
		PORT_DlcReleaseInd(p_mcb, dlci);
		return;
	}

	rfc_port_sm_execute(p_port, RFC_EVENT_ESTABLISH_RSP, &result);
}

/*
 * RFCOMM_ParNegReq
 */
void RFCOMM_ParNegReq(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu)
{
	tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);
	UINT8 flow;
	UINT8 cl;
	UINT8 k;

	if (p_mcb->state != RFC_MX_STATE_CONNECTED)
	{
		p_port->error = PORT_PAR_NEG_FAILED;
		return;
	}

	flow = p_mcb->flow == PORT_FC_UNDEFINED ? PORT_FC_DEFAULT : p_mcb->flow;

	if (flow == PORT_FC_CREDIT)
	{
		cl = RFCOMM_PN_CONV_LAYER_CBFC_I;
		k = p_port->credit_rx_max < RFCOMM_K_MAX ? p_port->credit_rx_max
		                                         : RFCOMM_K_MAX;
		p_port->credit_rx = k;
	}
	else
	{
		cl = RFCOMM_PN_CONV_LAYER_TYPE_1;
		k = 0;
	}

	p_port->rfc.expected_rsp |= RFC_RSP_PN;

	rfc_send_pn(p_mcb, dlci, TRUE, mtu, cl, k);

	rfc_port_timer_start(p_port, RFC_PORT_T1_TIMEOUT);
}

/*
 * RFCOMM_ParNegRsp
 */
void RFCOMM_ParNegRsp(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu, UINT8 cl,
                      UINT8 k)
{
	if (p_mcb->state != RFC_MX_STATE_CONNECTED)
		return;

	rfc_send_pn(p_mcb, dlci, FALSE, mtu, cl, k);
}

/*
 * RFCOMM_PortNegReq
 */
void RFCOMM_PortNegReq(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_STATE *p_pars)
{
	tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);

	if (p_mcb->state != RFC_MX_STATE_CONNECTED)
	{
		PORT_PortNegCnf(p_mcb, dlci, NULL, RFCOMM_ERROR);
		return;
	}

	if (!p_pars)
		p_port->rfc.expected_rsp |= RFC_RSP_RPN_REPLY;
	else
		p_port->rfc.expected_rsp |= RFC_RSP_RPN;

	rfc_send_rpn(p_mcb, dlci, TRUE, p_pars, RFCOMM_RPN_PM_MASK);
	rfc_port_timer_start(p_port, RFC_PORT_T1_TIMEOUT);
}

/*
 * RFCOMM_PortNegRsp
 */
void RFCOMM_PortNegRsp(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_STATE *p_pars,
                       UINT16 param_mask)
{
	if (p_mcb->state != RFC_MX_STATE_CONNECTED)
		return;

	rfc_send_rpn(p_mcb, dlci, FALSE, p_pars, param_mask);
}

/*
 * RFCOMM_ControlReq
 */
void RFCOMM_ControlReq(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_CTRL *p_pars)
{
	tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);

	if (p_port->state != PORT_STATE_OPENED
	    || p_port->rfc.state != RFC_STATE_OPENED)
	{
		return;
	}

	p_port->port_ctrl |= PORT_CTRL_REQ_SENT;

	p_port->rfc.expected_rsp |= RFC_RSP_MSC;

	rfc_send_msc(p_mcb, dlci, TRUE, p_pars);
	rfc_port_timer_start(p_port, RFC_PORT_T1_TIMEOUT);
}

/*
 * RFCOMM_FlowReq
 */
void RFCOMM_FlowReq(tRFC_MCB *p_mcb, UINT8 dlci, UINT8 enable)
{
	tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);

	if (p_port->state != PORT_STATE_OPENED
	    || p_port->rfc.state != RFC_STATE_OPENED)
	{
		return;
	}

	p_port->local_ctrl.fc = !enable;

	p_port->rfc.expected_rsp |= RFC_RSP_MSC;

	rfc_send_msc(p_mcb, dlci, TRUE, &p_port->local_ctrl);
	rfc_port_timer_start(p_port, RFC_PORT_T1_TIMEOUT);
}

/*
 * RFCOMM_LineStatusReq
 */
void RFCOMM_LineStatusReq(tRFC_MCB *p_mcb, UINT8 dlci, UINT8 status)
{
	tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);

	if (p_port->state != PORT_STATE_OPENED
	    || p_port->rfc.state != RFC_STATE_OPENED)
	{
		return;
	}

	p_port->rfc.expected_rsp |= RFC_RSP_RLS;

	rfc_send_rls(p_mcb, dlci, TRUE, status);
	rfc_port_timer_start(p_port, RFC_PORT_T1_TIMEOUT);
}

/*
 * RFCOMM_DlcReleaseReq
 */
void RFCOMM_DlcReleaseReq(tRFC_MCB *p_mcb, UINT8 dlci)
{
	rfc_port_sm_execute(port_find_mcb_dlci_port(p_mcb, dlci), RFC_EVENT_CLOSE,
	                    NULL);
}

/*
 * RFCOMM_DataReq
 */
void RFCOMM_DataReq(tRFC_MCB *p_mcb, UINT8 dlci, BT_HDR *p_buf)
{
	rfc_port_sm_execute(port_find_mcb_dlci_port(p_mcb, dlci), RFC_EVENT_DATA,
	                    p_buf);
}

/*
 * rfc_send_sabme
 */
void rfc_send_sabme(tRFC_MCB *p_mcb, UINT8 dlci)
{
	BT_HDR *p_buf;
	UINT8 *p_data;
	UINT8 cr = RFCOMM_CR(p_mcb->is_initiator, TRUE);

	if ((p_buf = GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == NULL)
		return;

	p_buf->offset = L2CAP_MIN_OFFSET;
	p_data = (UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET;

	*p_data++ = RFCOMM_EA | cr | dlci << RFCOMM_SHIFT_DLCI;
	*p_data++ = RFCOMM_SABME | RFCOMM_PF;
	*p_data++ = RFCOMM_EA | 0;

	*p_data =
		RFCOMM_SABME_FCS((UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET, cr, dlci);

	p_buf->len = 4;

	rfc_check_send_cmd(p_mcb, p_buf);
}

/*
 * rfc_send_ua
 */
void rfc_send_ua(tRFC_MCB *p_mcb, UINT8 dlci)
{
	BT_HDR *p_buf;
	UINT8 *p_data;
	UINT8 cr = RFCOMM_CR(p_mcb->is_initiator, FALSE);

	if ((p_buf = GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == NULL)
		return;

	p_buf->offset = L2CAP_MIN_OFFSET;
	p_data = (UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET;

	*p_data++ = RFCOMM_EA | cr | dlci << RFCOMM_SHIFT_DLCI;
	*p_data++ = RFCOMM_UA | RFCOMM_PF;
	*p_data++ = RFCOMM_EA | 0;

	*p_data = RFCOMM_UA_FCS((UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET, cr, dlci);

	p_buf->len = 4;

	rfc_check_send_cmd(p_mcb, p_buf);
}

/*
 * rfc_send_dm
 */
void rfc_send_dm(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN pf)
{
	BT_HDR *p_buf;
	UINT8 *p_data;
	UINT8 cr = RFCOMM_CR(p_mcb->is_initiator, FALSE);

	if ((p_buf = GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == NULL)
		return;

	p_buf->offset = L2CAP_MIN_OFFSET;
	p_data = (UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET;

	*p_data++ = RFCOMM_EA | cr | dlci << RFCOMM_SHIFT_DLCI;
	*p_data++ = RFCOMM_DM | (pf ? RFCOMM_PF : 0);
	*p_data++ = RFCOMM_EA | 0;

	*p_data = RFCOMM_DM_FCS((UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET, cr, dlci);

	p_buf->len = 4;

	rfc_check_send_cmd(p_mcb, p_buf);
}

/*
 * rfc_send_disc
 */
void rfc_send_disc(tRFC_MCB *p_mcb, UINT8 dlci)
{
	BT_HDR *p_buf;
	UINT8 *p_data;
	UINT8 cr = RFCOMM_CR(p_mcb->is_initiator, TRUE);

	if ((p_buf = GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == NULL)
		return;

	p_buf->offset = L2CAP_MIN_OFFSET;
	p_data = (UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET;

	*p_data++ = RFCOMM_EA | cr | dlci << RFCOMM_SHIFT_DLCI;
	*p_data++ = RFCOMM_DISC | RFCOMM_PF;
	*p_data++ = RFCOMM_EA | 0;

	*p_data =
		RFCOMM_DISC_FCS((UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET, cr, dlci);

	p_buf->len = 4;

	rfc_check_send_cmd(p_mcb, p_buf);
}

/*
 * rfc_send_buf_uih
 */
void rfc_send_buf_uih(tRFC_MCB *p_mcb, UINT8 dlci, BT_HDR *p_buf)
{
	UINT8 *p_data;
	UINT8 cr = RFCOMM_CR(p_mcb->is_initiator, TRUE);
	UINT8 credits;

	p_buf->offset -= RFCOMM_CTRL_FRAME_LEN;

	if (p_buf->len > 127)
		--p_buf->offset;

	if (dlci)
		credits = p_buf->layer_specific;
	else
		credits = 0;

	if (credits)
		--p_buf->offset;

	p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

	*p_data++ = RFCOMM_EA | cr | dlci << RFCOMM_SHIFT_DLCI;
	*p_data++ = RFCOMM_UIH | (credits ? RFCOMM_PF : 0);

	if (p_buf->len <= 127)
	{
		*p_data++ = RFCOMM_EA | p_buf->len << 1;
		p_buf->len += 3;
	}
	else
	{
		*p_data++ = (p_buf->len & 0x7f) << 1;
		*p_data++ = p_buf->len >> RFCOMM_SHIFT_LENGTH2;
		p_buf->len += 4;
	}

	if (credits)
	{
		*p_data++ = credits;
		p_buf->len++;
	}

	p_data = (UINT8 *)(p_buf + 1) + p_buf->offset + p_buf->len++;

	*p_data = RFCOMM_UIH_FCS((UINT8 *)(p_buf + 1) + p_buf->offset, dlci);

	if (dlci == RFCOMM_MX_DLCI)
		rfc_check_send_cmd(p_mcb, p_buf);
	else
		L2CA_DataWrite(p_mcb->lcid, p_buf);
}

/*
 * rfc_send_pn
 */
void rfc_send_pn(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command, UINT16 mtu,
                 UINT8 cl, UINT8 k)
{
	BT_HDR *p_buf;
	UINT8 *p_data;

	if ((p_buf = GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == NULL)
		return;

	p_buf->offset = L2CAP_MIN_OFFSET + RFCOMM_CTRL_FRAME_LEN;
	p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

	*p_data++ = RFCOMM_EA | RFCOMM_I_CR(is_command) | RFCOMM_MX_PN;
	*p_data++ = RFCOMM_EA | RFCOMM_MX_PN_LEN << 1;

	*p_data++ = dlci;
	*p_data++ = RFCOMM_PN_FRAM_TYPE_UIH | cl;

	if (is_command)
		*p_data++ = RFCOMM_PN_PRIORITY_0;
	else
		*p_data++ = rfc_cb.rfc.rx_frame.u.pn.priority;

	*p_data++ = RFCOMM_T1_DSEC;
	*p_data++ = mtu & 0xff;
	*p_data++ = mtu >> 8;
	*p_data++ = RFCOMM_N2;
	*p_data = k;

	p_buf->len = RFCOMM_MX_PN_LEN + 2;

	rfc_send_buf_uih(p_mcb, RFCOMM_MX_DLCI, p_buf);
}

/*
 * rfc_send_fcon
 */
void rfc_send_fcon(tRFC_MCB *p_mcb, BOOLEAN is_command)
{
	BT_HDR *p_buf;
	UINT8 *p_data;

	if ((p_buf = GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == NULL)
		return;

	p_buf->offset = L2CAP_MIN_OFFSET + RFCOMM_CTRL_FRAME_LEN;
	p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

	*p_data++ = RFCOMM_EA | RFCOMM_I_CR(is_command) | RFCOMM_MX_FCON;
	*p_data++ = RFCOMM_EA | RFCOMM_MX_FCON_LEN << 1;

	p_buf->len = RFCOMM_MX_FCON_LEN + 2;

	rfc_send_buf_uih(p_mcb, RFCOMM_MX_DLCI, p_buf);
}

/*
 * rfc_send_fcoff
 */
void rfc_send_fcoff(tRFC_MCB *p_mcb, BOOLEAN is_command)
{
	BT_HDR *p_buf;
	UINT8 *p_data;

	if ((p_buf = GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == NULL)
		return;

	p_buf->offset = L2CAP_MIN_OFFSET + RFCOMM_CTRL_FRAME_LEN;
	p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

	*p_data++ = RFCOMM_EA | RFCOMM_I_CR(is_command) | RFCOMM_MX_FCOFF;
	*p_data++ = RFCOMM_EA | RFCOMM_MX_FCOFF_LEN << 1;

	p_buf->len = RFCOMM_MX_FCOFF_LEN + 2;

	rfc_send_buf_uih(p_mcb, RFCOMM_MX_DLCI, p_buf);
}

/*
 * rfc_send_msc
 */
void rfc_send_msc(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command,
                  tPORT_CTRL *p_pars)
{
	BT_HDR *p_buf;
	UINT8 *p_data;
	UINT8 signals = p_pars->modem_signal;
	UINT8 break_duration = p_pars->break_signal;
	UINT8 len;

	if ((p_buf = GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == NULL)
		return;

	p_buf->offset = L2CAP_MIN_OFFSET + RFCOMM_CTRL_FRAME_LEN;
	p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

	if (break_duration)
		len = RFCOMM_MX_MSC_LEN_WITH_BREAK;
	else
		len = RFCOMM_MX_MSC_LEN_NO_BREAK;

	*p_data++ = RFCOMM_EA | RFCOMM_I_CR(is_command) | RFCOMM_MX_MSC;
	*p_data++ = RFCOMM_EA | len << 1;

	*p_data++ = RFCOMM_EA | RFCOMM_CR_MASK | (dlci << RFCOMM_SHIFT_DLCI);
	*p_data++ = RFCOMM_EA | (p_pars->fc ? RFCOMM_MSC_FC : 0)
	          | (signals & MODEM_SIGNAL_DTRDSR ? RFCOMM_MSC_RTC : 0)
	          | (signals & MODEM_SIGNAL_RTSCTS ? RFCOMM_MSC_RTR : 0)
	          | (signals & MODEM_SIGNAL_RI ? RFCOMM_MSC_IC : 0)
	          | (signals & MODEM_SIGNAL_DCD ? RFCOMM_MSC_DV : 0);

	if (break_duration)
	{
		*p_data++ = RFCOMM_EA | RFCOMM_MSC_BREAK_PRESENT_MASK
		          | break_duration << RFCOMM_MSC_SHIFT_BREAK;
	}

	p_buf->len = len + 2;

	rfc_send_buf_uih(p_mcb, RFCOMM_MX_DLCI, p_buf);
}

/*
 * rfc_send_rls
 */
void rfc_send_rls(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command, UINT8 status)
{
	BT_HDR *p_buf;
	UINT8 *p_data;

	if ((p_buf = GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == NULL)
		return;

	p_buf->offset = L2CAP_MIN_OFFSET + RFCOMM_CTRL_FRAME_LEN;
	p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

	*p_data++ = RFCOMM_EA | RFCOMM_I_CR(is_command) | RFCOMM_MX_RLS;
	*p_data++ = RFCOMM_EA | RFCOMM_MX_RLS_LEN << 1;

	*p_data++ = RFCOMM_EA | RFCOMM_CR_MASK | dlci << RFCOMM_SHIFT_DLCI;
	*p_data++ = RFCOMM_RLS_ERROR | status;

	p_buf->len = RFCOMM_MX_RLS_LEN + 2;

	rfc_send_buf_uih(p_mcb, RFCOMM_MX_DLCI, p_buf);
}

/*
 * rfc_send_rpn
 */
void rfc_send_rpn(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command,
                  tPORT_STATE *p_pars, UINT16 mask)
{
	BT_HDR *p_buf;
	UINT8 *p_data;

	if ((p_buf = GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == NULL)
		return;

	p_buf->offset = L2CAP_MIN_OFFSET + RFCOMM_CTRL_FRAME_LEN;
	p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

	*p_data++ = RFCOMM_EA | RFCOMM_I_CR(is_command) | RFCOMM_MX_RPN;

	if (!p_pars)
	{
		*p_data++ = RFCOMM_EA | RFCOMM_MX_RPN_REQ_LEN << 1;
		*p_data++ = RFCOMM_EA | RFCOMM_CR_MASK | dlci << RFCOMM_SHIFT_DLCI;

		p_buf->len = RFCOMM_MX_RPN_REQ_LEN + 2;
	}
	else
	{
		*p_data++ = RFCOMM_EA | RFCOMM_MX_RPN_LEN << 1;
		*p_data++ = RFCOMM_EA | RFCOMM_CR_MASK | dlci << RFCOMM_SHIFT_DLCI;
		*p_data++ = p_pars->baud_rate;
		*p_data++ = p_pars->byte_size << RFCOMM_RPN_BITS_SHIFT
		          | p_pars->stop_bits << RFCOMM_RPN_STOP_BITS_SHIFT
		          | p_pars->parity << RFCOMM_RPN_PARITY_SHIFT
		          | p_pars->parity_type << RFCOMM_RPN_PARITY_TYPE_SHIFT;
		*p_data++ = p_pars->fc_type;
		*p_data++ = p_pars->xon_char;
		*p_data++ = p_pars->xoff_char;
		*p_data++ = mask & 0xff;
		*p_data++ = mask >> 8;

		p_buf->len = RFCOMM_MX_RPN_LEN + 2;
	}

	rfc_send_buf_uih(p_mcb, RFCOMM_MX_DLCI, p_buf);
}

/*
 * rfc_send_test
 */
void rfc_send_test(tRFC_MCB *p_mcb, BOOLEAN is_command, BT_HDR *p_buf)
{
	UINT8 *p_data;
	UINT16 xx;
	UINT8 *p_src;
	UINT8 *p_dest;

	if (p_buf->offset < L2CAP_MIN_OFFSET + RFCOMM_MIN_OFFSET + 2)
	{
		p_src = (UINT8 *)(p_buf + 1) + p_buf->offset + p_buf->len - 1;
		p_dest = (UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET + RFCOMM_MIN_OFFSET + 2
		       + p_buf->len - 1;

		for (xx = 0; xx < p_buf->len; ++xx)
			*p_dest-- = *p_src--;

		p_buf->offset = L2CAP_MIN_OFFSET + RFCOMM_MIN_OFFSET + 2;
	}

	p_buf->offset -= 2;
	p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

	*p_data++ = RFCOMM_EA | RFCOMM_I_CR(is_command) | RFCOMM_MX_TEST;
	*p_data++ = RFCOMM_EA | p_buf->len << 1;

	p_buf->len += 2;

	rfc_send_buf_uih(p_mcb, RFCOMM_MX_DLCI, p_buf);
}

/*
 * rfc_send_credit
 */
void rfc_send_credit(tRFC_MCB *p_mcb, UINT8 dlci, UINT8 credit)
{
	BT_HDR *p_buf;
	UINT8 *p_data;
	UINT8 cr = RFCOMM_CR(p_mcb->is_initiator, TRUE);

	if ((p_buf = GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == NULL)
		return;

	p_buf->offset = L2CAP_MIN_OFFSET;
	p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

	*p_data++ = RFCOMM_EA | cr | dlci << RFCOMM_SHIFT_DLCI;
	*p_data++ = RFCOMM_UIH | RFCOMM_PF;
	*p_data++ = RFCOMM_EA | 0;
	*p_data++ = credit;
	*p_data = RFCOMM_UIH_FCS((UINT8 *)(p_buf + 1) + p_buf->offset, dlci);

	p_buf->len = 5;

	rfc_check_send_cmd(p_mcb, p_buf);
}

/*
 * rfc_parse_data
 */
UINT8 rfc_parse_data(tRFC_MCB *p_mcb, MX_FRAME *p_frame, BT_HDR *p_buf)
{
	UINT8 ead;
	UINT8 eal;
	UINT8 fcs;
	UINT8 *p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;
	UINT8 *p_start = p_data;
	UINT16 len;

	if (p_buf->len < RFCOMM_CTRL_FRAME_LEN)
	{
		RFCOMM_TRACE_ERROR1("Bad Length1: %d", p_buf->len);
		return RFC_EVENT_BAD_FRAME;
	}

	RFCOMM_PARSE_CTRL_FIELD(ead, p_frame->cr, p_frame->dlci, p_data);
	RFCOMM_PARSE_TYPE_FIELD(p_frame->type, p_frame->pf, p_data);
	RFCOMM_PARSE_LEN_FIELD(eal, len, p_data);

	p_buf->len -= 3 + !ead + !eal + 1;
	p_buf->offset += 3 + !ead + !eal;

	if (p_mcb->flow == PORT_FC_CREDIT && p_frame->type == RFCOMM_UIH
	    && p_frame->dlci != RFCOMM_MX_DLCI && p_frame->pf == 1)
	{
		p_frame->credit = *p_data++;
		--p_buf->len;
		++p_buf->offset;
	}
	else
	{
		p_frame->credit = 0;
	}

	if (p_buf->len != len)
	{
		RFCOMM_TRACE_ERROR2("Bad Length2 %d %d", p_buf->len, len);
		return RFC_EVENT_BAD_FRAME;
	}

	fcs = p_data[len];

	switch (p_frame->type)
	{
	case RFCOMM_SABME:
		if (RFCOMM_FRAME_IS_RSP(p_mcb->is_initiator, p_frame->cr)
		    || !p_frame->pf || len || !RFCOMM_VALID_DLCI(p_frame->dlci)
		    || !rfc_check_fcs(RFCOMM_CTRL_FRAME_LEN, p_start, fcs))
		{
			RFCOMM_TRACE_ERROR0("Bad SABME");
			return RFC_EVENT_BAD_FRAME;
		}
		else
		{
			return RFC_EVENT_SABME;
		}

	case RFCOMM_UA:
		if (RFCOMM_FRAME_IS_CMD(p_mcb->is_initiator, p_frame->cr)
		    || !p_frame->pf || len || !RFCOMM_VALID_DLCI(p_frame->dlci)
		    || !rfc_check_fcs(RFCOMM_CTRL_FRAME_LEN, p_start, fcs))
		{
			RFCOMM_TRACE_ERROR0("Bad UA");
			return RFC_EVENT_BAD_FRAME;
		}
		else
		{
			return RFC_EVENT_UA;
		}

	case RFCOMM_DM:
		if (RFCOMM_FRAME_IS_CMD(p_mcb->is_initiator, p_frame->cr) || len
		    || !RFCOMM_VALID_DLCI(p_frame->dlci)
		    || !rfc_check_fcs(RFCOMM_CTRL_FRAME_LEN, p_start, fcs))
		{
			RFCOMM_TRACE_ERROR0("Bad DM");
			return RFC_EVENT_BAD_FRAME;
		}
		else
		{
			return RFC_EVENT_DM;
		}

	case RFCOMM_DISC:
		if (RFCOMM_FRAME_IS_RSP(p_mcb->is_initiator, p_frame->cr)
		    || !p_frame->pf || len || !RFCOMM_VALID_DLCI(p_frame->dlci)
		    || !rfc_check_fcs(RFCOMM_CTRL_FRAME_LEN, p_start, fcs))
		{
			RFCOMM_TRACE_ERROR0("Bad DISC");
			return RFC_EVENT_BAD_FRAME;
		}
		else
		{
			return RFC_EVENT_DISC;
		}

	case RFCOMM_UIH:
		if (!RFCOMM_VALID_DLCI(p_frame->dlci))
		{
			RFCOMM_TRACE_ERROR0("Bad UIH - invalid DLCI");
			return RFC_EVENT_BAD_FRAME;
		}
		else if (!rfc_check_fcs(2, p_start, fcs))
		{
			RFCOMM_TRACE_ERROR0("Bad UIH - FCS");
			return RFC_EVENT_BAD_FRAME;
		}
		else if (RFCOMM_FRAME_IS_RSP(p_mcb->is_initiator, p_frame->cr))
		{
			RFCOMM_TRACE_ERROR0("Bad UIH - response");
			return RFC_EVENT_UIH;
		}
		else
		{
			return RFC_EVENT_UIH;
		}
	}

	return RFC_EVENT_BAD_FRAME;
}

