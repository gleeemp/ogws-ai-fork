
/******************************************************************************
 *
 *  This file contains functions for managing the SCO connection.
 *
 ******************************************************************************/

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stddef.h>
#include "bt_types.h"
#include "gki.h"
#include "hcimsgs.h"
#include "btu.h"
#include "btm_api.h"
#include "btm_int.h"
#include "l2c_int.h"
#include "hcidefs.h"

enum
{
    SCO_ST_UNUSED,
    SCO_ST_LISTENING,
    SCO_ST_W4_CONN_RSP,
    SCO_ST_CONNECTING,
    SCO_ST_CONNECTED,
    SCO_ST_DISCONNECTING,
    SCO_ST_PEND_UNPARK
};

/******************************************************************************
 *
 *  Local function prototypes
 *
 ******************************************************************************/

static void btm_esco_conn_rsp (UINT16 sco_inx, UINT8 hci_status, BD_ADDR bda, tBTM_ESCO_PARAMS *p_parms);
static tBTM_STATUS btm_send_connect_request (UINT16 acl_handle, tBTM_ESCO_PARAMS *p_setup);

/******************************************************************************
 *
 *  Local variables
 *
 ******************************************************************************/

static const tBTM_ESCO_PARAMS btm_esco_defaults = {
    BTM_64KBITS_RATE,
    BTM_64KBITS_RATE,
    0x000a,
    0x0060,
    BTM_SCO_PKT_TYPES_MASK_HV1 | BTM_SCO_PKT_TYPES_MASK_HV2 | BTM_SCO_PKT_TYPES_MASK_HV3 | BTM_SCO_PKT_TYPES_MASK_EV3 |
        BTM_SCO_PKT_TYPES_MASK_EV4 | BTM_SCO_PKT_TYPES_MASK_EV5,
    BTM_ESCO_RETRANS_POWER};
void btm_chg_all_acl_pkt_types(BOOLEAN entering_sco);

static tBTM_STATUS btm_send_connect_request(UINT16 acl_handle, tBTM_ESCO_PARAMS* p_setup) {
    UINT16 temp_pkt_types;

    btm_chg_all_acl_pkt_types(TRUE);

    if (!btm_cb.sco_cb.esco_supported) {
        if (!btsnd_hcic_add_SCO_conn(acl_handle, BTM_ESCO_2_SCO(p_setup->packet_types))) {
            return BTM_NO_RESOURCES;
        }
    } else {
        temp_pkt_types = BTM_SCO_SUPPORTED_PKTS_MASK & p_setup->packet_types & btm_cb.btm_sco_pkt_types_supported;

        if (btm_cb.devcb.local_version.hci_version >= HCI_PROTO_VERSION_2_0) {
            temp_pkt_types |=
                (p_setup->packet_types & BTM_SCO_EXCEPTION_PKTS_MASK) | (btm_cb.btm_sco_pkt_types_supported & BTM_SCO_EXCEPTION_PKTS_MASK);
        }

        BTM_TRACE_API6(
                  "      txbw 0x%x, rxbw 0x%x, lat 0x%x, voice 0x%x, "
                  "retrans 0x%02x, pkt 0x%04x",
                  p_setup->tx_bw, p_setup->rx_bw, p_setup->max_latency, p_setup->voice_contfmt, p_setup->retrans_effort, temp_pkt_types);

        if (!btsnd_hcic_setup_esco_conn(acl_handle, p_setup->tx_bw, p_setup->rx_bw, p_setup->max_latency, p_setup->voice_contfmt,
                                        p_setup->retrans_effort, temp_pkt_types)) {
            return BTM_NO_RESOURCES;
        } else {
            p_setup->packet_types = temp_pkt_types;
        }
    }

    return BTM_CMD_STARTED;
}

void btm_sco_init(void) {
    btm_cb.sco_cb.sco_disc_reason = BTM_INVALID_SCO_DISC_REASON;
    btm_cb.sco_cb.def_esco_parms = btm_esco_defaults;
    btm_cb.sco_cb.desired_sco_mode = BTM_DEFAULT_SCO_MODE;
}

static void btm_esco_conn_rsp(UINT16 sco_inx, UINT8 hci_status, BD_ADDR bda, tBTM_ESCO_PARAMS* p_parms) {
    tSCO_CONN* p_sco = NULL;
    tBTM_ESCO_PARAMS* p_setup;
    BT_HDR* p_buf;
    UINT16 temp_pkt_types;

    if ((p_buf = HCI_GET_CMD_BUF(HCIC_PARAM_SIZE_REJECT_ESCO)) == NULL) {
        BTM_TRACE_ERROR0( "btm_esco_conn_rsp -> No Resources");
        return;
    }

    if (sco_inx < BTM_MAX_SCO_LINKS)
        p_sco = &btm_cb.sco_cb.sco_db[sco_inx];

    if (hci_status != HCI_SUCCESS) {
        if (p_sco) {
            p_sco->state = p_sco->state == SCO_ST_W4_CONN_RSP ? SCO_ST_LISTENING : SCO_ST_UNUSED;
        }

        if (!btm_cb.sco_cb.esco_supported)
            btsnd_hcic_reject_conn(p_buf, bda, hci_status);
        else
            btsnd_hcic_reject_esco_conn(p_buf, bda, hci_status);
    } else {
        btm_chg_all_acl_pkt_types(TRUE);

        p_sco->state = SCO_ST_CONNECTING;

        if (btm_cb.sco_cb.esco_supported && p_sco->esco.data.link_type == BTM_LINK_TYPE_ESCO) {
            p_setup = &p_sco->esco.setup;

            if (p_parms)
                *p_setup = *p_parms;

            p_setup->packet_types = btm_cb.sco_cb.def_esco_parms.packet_types;

            temp_pkt_types = BTM_SCO_SUPPORTED_PKTS_MASK & p_setup->packet_types & btm_cb.btm_sco_pkt_types_supported;

            if (!(temp_pkt_types & (HCI_ESCO_PKT_TYPES_MASK_EV3 | HCI_ESCO_PKT_TYPES_MASK_EV4 | HCI_ESCO_PKT_TYPES_MASK_EV5))) {
                temp_pkt_types |= HCI_ESCO_PKT_TYPES_MASK_EV3;
            }

            if (btm_cb.devcb.local_version.hci_version >= HCI_PROTO_VERSION_2_0) {
                temp_pkt_types |=
                    (p_setup->packet_types & BTM_SCO_EXCEPTION_PKTS_MASK) | (btm_cb.btm_sco_pkt_types_supported & BTM_SCO_EXCEPTION_PKTS_MASK);
            }

            btsnd_hcic_accept_esco_conn(p_buf, bda, p_setup->tx_bw, p_setup->rx_bw, p_setup->max_latency, p_setup->voice_contfmt,
                                        p_setup->retrans_effort, temp_pkt_types);

            p_setup->packet_types = temp_pkt_types;
        } else {
            btsnd_hcic_accept_conn(p_buf, bda, HCI_ROLE_MASTER);
        }
    }
}

void btm_accept_sco_link(UINT16 sco_inx, tBTM_ESCO_PARAMS *p_setup,
                         tBTM_SCO_CB *p_conn_cb, tBTM_SCO_CB *p_disc_cb)
{
    tSCO_CONN        *p_sco;

    /* Link role is ignored in for this message */
    p_sco = &btm_cb.sco_cb.sco_db[sco_inx];
    p_sco->p_conn_cb = p_conn_cb;
    p_sco->p_disc_cb = p_disc_cb;
    p_sco->esco.data.link_type = BTM_LINK_TYPE_ESCO; /* Accept with all supported types */

    BTM_TRACE_DEBUG1("TCS accept SCO: Packet Types 0x%04x", p_setup->packet_types);

    btm_esco_conn_rsp(sco_inx, HCI_SUCCESS, p_sco->esco.data.bd_addr, p_setup);
}

tBTM_STATUS BTM_CreateSco (BD_ADDR remote_bda, BOOLEAN is_orig, UINT16 pkt_types,
                           UINT16 *p_sco_inx, tBTM_SCO_CB *p_conn_cb,
                           tBTM_SCO_CB *p_disc_cb)
{
#if (BTM_MAX_SCO_LINKS > 0)
    tBTM_ESCO_PARAMS *p_setup;
    tSCO_CONN        *p = &btm_cb.sco_cb.sco_db[0];
    UINT16            xx;
    UINT16            acl_handle = 0;
    UINT16            temp_pkt_types;

#if (BTM_PWR_MGR_INCLUDED == TRUE) && (BTM_SCO_WAKE_PARKED_LINK == TRUE)
    tBTM_PM_MODE      md;
    tBTM_PM_PWR_MD    pm;
#else
    UINT8             mode;
#endif

    *p_sco_inx = BTM_INVALID_SCO_INDEX;

    /* If originating, ensure that there is an ACL connection to the BD Address */
    if (is_orig)
    {
        if ((!remote_bda) || ((acl_handle = BTM_GetHCIConnHandle (remote_bda)) == 0xFFFF))
            return (BTM_UNKNOWN_ADDR);
    }

    if (remote_bda)
    {
        /* If any SCO is being established to the remote BD address, refuse this */
        for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++)
        {
            if (((p->state == SCO_ST_CONNECTING) || (p->state == SCO_ST_LISTENING)
                || (p->state == SCO_ST_PEND_UNPARK))
                && (!memcmp (p->esco.data.bd_addr, remote_bda, BD_ADDR_LEN)))
            {
                return (BTM_BUSY);
            }
        }
    }
    else
    {
        /* Support only 1 wildcard BD address at a time */
        for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++)
        {
            if ((p->state == SCO_ST_LISTENING) && (!p->rem_bd_known))
                return (BTM_BUSY);
        }
    }

    /* Now, try to find an unused control block, and kick off the SCO establishment */
    for (xx = 0, p = &btm_cb.sco_cb.sco_db[0]; xx < BTM_MAX_SCO_LINKS; xx++, p++)
    {
        if (p->state == SCO_ST_UNUSED)
        {
            if (remote_bda)
            {
                if (is_orig)
                {
                    /* can not create SCO link if in park mode */
#if (BTM_PWR_MGR_INCLUDED == TRUE) && (BTM_SCO_WAKE_PARKED_LINK == TRUE)
                    if(BTM_ReadPowerMode(remote_bda, &md) == BTM_SUCCESS)
                    {
                        if (md == BTM_PM_MD_PARK || md == BTM_PM_MD_SNIFF)
                        {
/* Coverity: FALSE-POSITIVE error from Coverity tool. Please do NOT remove following comment. */
/* coverity[uninit_use_in_call] False-positive: setting the mode to BTM_PM_MD_ACTIVE only uses settings.mode
                                the other data members of tBTM_PM_PWR_MD are ignored
*/
                            pm.mode = BTM_PM_MD_ACTIVE;
                            BTM_SetPowerMode(BTM_PM_SET_ONLY_ID, remote_bda, &pm);
                            p->state = SCO_ST_PEND_UNPARK;
                        }
                    }
#elif BTM_PWR_MGR_INCLUDED == TRUE
                    if( (BTM_ReadPowerMode(remote_bda, &mode) == BTM_SUCCESS) && (mode == BTM_PM_MD_PARK) )
                        return (BTM_WRONG_MODE);
#else
                    if( (BTM_ReadAclMode(remote_bda, &mode) == BTM_SUCCESS) && (mode == BTM_ACL_MODE_PARK) )
                        return (BTM_WRONG_MODE);
#endif
                }
                memcpy (p->esco.data.bd_addr, remote_bda, BD_ADDR_LEN);
                p->rem_bd_known = TRUE;
            }
            else
                p->rem_bd_known = FALSE;

            /* Link role is ignored in for this message */
            if (pkt_types == BTM_IGNORE_SCO_PKT_TYPE)
                pkt_types = btm_cb.sco_cb.def_esco_parms.packet_types;

            p_setup = &p->esco.setup;
            *p_setup = btm_cb.sco_cb.def_esco_parms;
            p_setup->packet_types = (btm_cb.sco_cb.desired_sco_mode == BTM_LINK_TYPE_SCO)
                ? (pkt_types & BTM_SCO_LINK_ONLY_MASK) : pkt_types;

            temp_pkt_types = (p_setup->packet_types & BTM_SCO_SUPPORTED_PKTS_MASK &
                             btm_cb.btm_sco_pkt_types_supported);

            /* OR in any exception packet types if at least 2.0 version of spec */
            if (btm_cb.devcb.local_version.hci_version >= HCI_PROTO_VERSION_2_0)
            {
                if (btm_cb.sco_cb.desired_sco_mode == HCI_LINK_TYPE_ESCO)
                {
                    temp_pkt_types |= ((p_setup->packet_types & BTM_SCO_EXCEPTION_PKTS_MASK) |
                        (btm_cb.btm_sco_pkt_types_supported & BTM_SCO_EXCEPTION_PKTS_MASK));
                }
                else    /* Only using SCO packet types; turn off EDR also */
                {
                    temp_pkt_types |= BTM_SCO_EXCEPTION_PKTS_MASK;
                }
            }

            p_setup->packet_types = temp_pkt_types;
            p->p_conn_cb  = p_conn_cb;
            p->p_disc_cb  = p_disc_cb;
            p->hci_handle = BTM_INVALID_HCI_HANDLE;
            p->is_orig = is_orig;

            if (p->state != SCO_ST_PEND_UNPARK)
            {
                if (is_orig)
                {
                    BTM_TRACE_API2("BTM_CreateSco -> (e)SCO Link for ACL handle 0x%04x, Desired Type %d",
                                    acl_handle, btm_cb.sco_cb.desired_sco_mode);

                    if ((btm_send_connect_request(acl_handle, p_setup)) != BTM_CMD_STARTED)
                        return (BTM_NO_RESOURCES);

                    p->state = SCO_ST_CONNECTING;
                }
                else
                    p->state = SCO_ST_LISTENING;
            }

            *p_sco_inx = xx;

            return (BTM_CMD_STARTED);
        }
    }

#endif
    /* If here, all SCO blocks in use */
    return (BTM_NO_RESOURCES);
}

void btm_sco_chk_pend_unpark(tHCI_STATUS hci_status, tHCI_HANDLE hci_handle, UINT8 mode) {
    UINT16 xx;
    tHCI_HANDLE acl_handle;
    tSCO_CONN* p = btm_cb.sco_cb.sco_db;

    /* explicitly post-increment */
    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        if (p->state == SCO_ST_PEND_UNPARK && mode == 0 && hci_status == HCI_SUCCESS &&
            ((acl_handle = BTM_GetHCIConnHandle(p->esco.data.bd_addr)) == hci_handle)) {
            BTM_TRACE_API2(
                      "btm_sco_chk_pend_unpark -> (e)SCO Link for ACL handle "
                      "0x%04x, Desired Type %d",
                      acl_handle, btm_cb.sco_cb.desired_sco_mode);

            if (btm_send_connect_request(acl_handle, &p->esco.setup) == BTM_CMD_STARTED) {
                p->state = SCO_ST_CONNECTING;
            }
        }
    }
}

void btm_sco_conn_req(BD_ADDR bda, DEV_CLASS dev_class, UINT8 link_type) {
    tSCO_CB* p_sco = &btm_cb.sco_cb;
    tSCO_CONN* p = p_sco->sco_db;
    UINT16 xx;
    tBTM_ESCO_CONN_REQ_EVT_DATA evt_data;

    /* explicitly post-increment */
    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        if (((p->state == SCO_ST_LISTENING && p->rem_bd_known) || p->state == SCO_ST_CONNECTING) &&
            memcmp(p->esco.data.bd_addr, bda, BD_ADDR_LEN) == 0) {
            p->rem_bd_known = TRUE;
            p->esco.data.link_type = link_type;
            memcpy(p->esco.data.bd_addr, bda, BD_ADDR_LEN);

            if (!p->esco.p_esco_cback) {
                btm_esco_conn_rsp(xx, HCI_SUCCESS, bda, NULL);
            } else {
                memcpy(evt_data.bd_addr, bda, BD_ADDR_LEN);
                memcpy(evt_data.dev_class, dev_class, DEV_CLASS_LEN);
                evt_data.link_type = link_type;
                evt_data.sco_inx = xx;

                p->state = SCO_ST_W4_CONN_RSP;
                (*p->esco.p_esco_cback)(BTM_ESCO_CONN_REQ_EVT, (tBTM_ESCO_EVT_DATA*)&evt_data);
            }

            return;
        }
    }

    if (btm_cb.sco_cb.app_sco_ind_cb) {
        /* explicitly post-increment */
        for (xx = 0, p = btm_cb.sco_cb.sco_db; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
            if (p->state == SCO_ST_UNUSED) {
                p->is_orig = FALSE;
                p->state = SCO_ST_LISTENING;

                p->esco.data.link_type = link_type;
                memcpy(p->esco.data.bd_addr, bda, BD_ADDR_LEN);
                p->rem_bd_known = TRUE;
                break;
            }
        }

        if (xx < BTM_MAX_SCO_LINKS) {
            btm_cb.sco_cb.app_sco_ind_cb(xx);
            return;
        }
    }

    BTM_TRACE_WARNING0( "btm_sco_conn_req: No one wants this SCO connection; rejecting it");

    btm_esco_conn_rsp(BTM_MAX_SCO_LINKS, HCI_ERR_HOST_REJECT_RESOURCES, bda, NULL);
}

void btm_sco_connected(tHCI_STATUS hci_status, BD_ADDR bda, tHCI_HANDLE hci_handle, tBTM_ESCO_DATA* p_esco_data) {
    tSCO_CONN* p = btm_cb.sco_cb.sco_db;
    UINT16 xx;
    BOOLEAN spt = FALSE;
    tBTM_CHG_ESCO_PARAMS parms;

    btm_cb.sco_cb.sco_disc_reason = hci_status;

    /* explicitly post-increment */
    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        if ((p->state == SCO_ST_CONNECTING || p->state == SCO_ST_LISTENING || p->state == SCO_ST_W4_CONN_RSP) && p->rem_bd_known &&
            (!bda || memcmp(p->esco.data.bd_addr, bda, BD_ADDR_LEN) == 0)) {
            if (hci_status != HCI_SUCCESS) {
                if (p->state == SCO_ST_CONNECTING) {
                    if (hci_status != 35) {
                        p->state = SCO_ST_UNUSED;

                        (*p->p_disc_cb)(xx);
                    }
                } else {
                    p->state = SCO_ST_LISTENING;
                }

                return;
            }

            if (p->state == SCO_ST_LISTENING)
                spt = TRUE;

            p->state = SCO_ST_CONNECTED;
            p->hci_handle = hci_handle;

            if (!btm_cb.sco_cb.esco_supported) {
                p->esco.data.link_type = BTM_LINK_TYPE_SCO;

                if (spt) {
                    parms.packet_types = p->esco.setup.packet_types;
                    parms.max_latency = p->esco.setup.max_latency;
                    parms.retrans_effort = p->esco.setup.retrans_effort;

                    BTM_ChangeEScoLinkParms(xx, &parms);
                }
            } else {
                if (p_esco_data)
                    p->esco.data = *p_esco_data;
            }

            (*p->p_conn_cb)(xx);

            return;
        }
    }
}

tBTM_STATUS BTM_RemoveSco(UINT16 sco_inx) {
    tSCO_CONN* p = &btm_cb.sco_cb.sco_db[sco_inx];
    UINT16 tempstate;

    if (sco_inx >= BTM_MAX_SCO_LINKS || p->state == SCO_ST_UNUSED)
        return BTM_UNKNOWN_ADDR;

    if (p->hci_handle == BTM_INVALID_HCI_HANDLE || p->state == SCO_ST_PEND_UNPARK) {
        p->hci_handle = BTM_INVALID_HCI_HANDLE;
        p->state = SCO_ST_UNUSED;
        p->esco.p_esco_cback = NULL;
        return BTM_SUCCESS;
    }

    tempstate = p->state;
    p->state = SCO_ST_DISCONNECTING;

    if (!btsnd_hcic_disconnect(p->hci_handle, HCI_ERR_PEER_USER)) {
        p->state = tempstate;
        return BTM_NO_RESOURCES;
    }

    return BTM_CMD_STARTED;
}

void btm_remove_sco_links(BD_ADDR bda) {
    tSCO_CONN* p = btm_cb.sco_cb.sco_db;
    UINT16 xx;

    /* explicitly post-increment */
    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        if (!p->rem_bd_known)
            continue;

        if (memcmp(p->esco.data.bd_addr, bda, BD_ADDR_LEN) != 0)
            continue;

        BTM_RemoveSco(xx);
    }
}

void btm_sco_removed(UINT16 hci_handle, UINT8 reason) {
    tSCO_CONN* p = btm_cb.sco_cb.sco_db;
    UINT16 xx;

    btm_cb.sco_cb.sco_disc_reason = reason;

    if (btm_num_sco_links_active() <= 1)
        btm_chg_all_acl_pkt_types(FALSE);

    p = btm_cb.sco_cb.sco_db;

    /* explicitly post-increment */
    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        if (p->state == SCO_ST_UNUSED || p->state == SCO_ST_LISTENING)
            continue;

        if (p->hci_handle != hci_handle)
            continue;

        p->state = SCO_ST_UNUSED;
        p->hci_handle = BTM_INVALID_HCI_HANDLE;
        p->rem_bd_known = FALSE;
        p->esco.p_esco_cback = NULL;
        (*p->p_disc_cb)(xx);

        return;
    }
}

void btm_sco_acl_removed(BD_ADDR bda) {
    tSCO_CONN* p = btm_cb.sco_cb.sco_db;
    UINT16 xx;

    /* explicitly post-increment */
    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        if (p->state == SCO_ST_UNUSED)
            continue;

        if (bda && (memcmp(p->esco.data.bd_addr, bda, BD_ADDR_LEN) != 0 || !p->rem_bd_known)) {
            continue;
        }

        p->state = SCO_ST_UNUSED;
        p->esco.p_esco_cback = NULL;
        (*p->p_disc_cb)(xx);
    }
}

void btm_route_sco_data(BT_HDR* p_msg) {
    GKI_freebuf(p_msg);
}

tBTM_STATUS BTM_SetEScoMode (tBTM_SCO_TYPE sco_mode, tBTM_ESCO_PARAMS *p_parms)
{
    tSCO_CB          *p_esco = &btm_cb.sco_cb;
    tBTM_ESCO_PARAMS *p_def = &p_esco->def_esco_parms;

    if (p_esco->esco_supported)
    {
        if (p_parms)
        {
            if (sco_mode == BTM_LINK_TYPE_ESCO)
                *p_def = *p_parms;  /* Save as the default parameters */
            else    /* Load only the SCO packet types */
            {
                p_def->packet_types = p_parms->packet_types;
                p_def->tx_bw            = BTM_64KBITS_RATE;
                p_def->rx_bw            = BTM_64KBITS_RATE;
                p_def->max_latency      = 0x000a;
                p_def->voice_contfmt    = 0x0060;
                p_def->retrans_effort   = 0;

                /* OR in any exception packet types if at least 2.0 version of spec */
                if (btm_cb.devcb.local_version.hci_version >= HCI_PROTO_VERSION_2_0)
                {
                    p_def->packet_types |= BTM_SCO_EXCEPTION_PKTS_MASK;
                }
            }
        }
        p_esco->desired_sco_mode = sco_mode;
        BTM_TRACE_API1("BTM_SetEScoMode -> mode %d",  sco_mode);
    }
    else
    {
        p_esco->desired_sco_mode = BTM_LINK_TYPE_SCO;
        p_def->packet_types &= BTM_SCO_LINK_ONLY_MASK;
        p_def->retrans_effort = 0;
        BTM_TRACE_API0("BTM_SetEScoMode -> mode SCO (eSCO not supported)");
    }

    BTM_TRACE_DEBUG6("    txbw 0x%08x, rxbw 0x%08x, max_lat 0x%04x, voice 0x%04x, pkt 0x%04x, rtx effort 0x%02x",
                     p_def->tx_bw, p_def->rx_bw, p_def->max_latency,
                     p_def->voice_contfmt, p_def->packet_types,
                     p_def->retrans_effort);

    return (BTM_SUCCESS);
}

tBTM_STATUS BTM_ReadEScoLinkParms (UINT16 sco_inx, tBTM_ESCO_DATA *p_parms)
{
#if (BTM_MAX_SCO_LINKS>0)
    BTM_TRACE_API1("BTM_ReadEScoLinkParms -> sco_inx 0x%04x", sco_inx);

    if (sco_inx < BTM_MAX_SCO_LINKS &&
        btm_cb.sco_cb.sco_db[sco_inx].state >= SCO_ST_CONNECTED)
    {
        *p_parms = btm_cb.sco_cb.sco_db[sco_inx].esco.data;
        return (BTM_SUCCESS);
    }
#endif

    memset(p_parms, 0, sizeof(tBTM_ESCO_DATA));
    return (BTM_WRONG_MODE);
}

tBTM_STATUS BTM_ChangeEScoLinkParms(UINT16 sco_inx, tBTM_CHG_ESCO_PARAMS* p_parms) {
    tBTM_ESCO_PARAMS* p_setup;
    tSCO_CONN* p_sco;
    UINT16 temp_pkt_types;

    if (sco_inx >= BTM_MAX_SCO_LINKS || btm_cb.sco_cb.sco_db[sco_inx].state != SCO_ST_CONNECTED) {
        return BTM_WRONG_MODE;
    }

    p_sco = &btm_cb.sco_cb.sco_db[sco_inx];
    p_setup = &p_sco->esco.setup;

    if (p_sco->esco.data.link_type == BTM_LINK_TYPE_SCO || !btm_cb.sco_cb.esco_supported) {
        p_setup->packet_types = p_parms->packet_types & (btm_cb.btm_sco_pkt_types_supported & BTM_SCO_LINK_ONLY_MASK);

        BTM_TRACE_API2( "BTM_ChangeEScoLinkParms -> SCO Link for handle 0x%04x, pkt 0x%04x", p_sco->hci_handle, p_setup->packet_types);

        if (!btsnd_hcic_change_conn_type(p_sco->hci_handle, BTM_ESCO_2_SCO(p_setup->packet_types))) {
            return BTM_NO_RESOURCES;
        }
    } else {
        temp_pkt_types = BTM_SCO_SUPPORTED_PKTS_MASK & p_parms->packet_types & btm_cb.btm_sco_pkt_types_supported;

        if (btm_cb.devcb.local_version.hci_version >= HCI_PROTO_VERSION_2_0) {
            temp_pkt_types |=
                ((p_parms->packet_types & BTM_SCO_EXCEPTION_PKTS_MASK) | (btm_cb.btm_sco_pkt_types_supported & BTM_SCO_EXCEPTION_PKTS_MASK));
        }

        BTM_TRACE_API1( "BTM_ChangeEScoLinkParms -> eSCO Link for handle 0x%04x", p_sco->hci_handle);
        BTM_TRACE_API6(
                  "      txbw 0x%x, rxbw 0x%x, lat 0x%x, voice 0x%x, retrans "
                  "0x%02x, pkt 0x%04x",
                  p_setup->tx_bw, p_setup->rx_bw, p_parms->max_latency, p_setup->voice_contfmt, p_parms->retrans_effort, temp_pkt_types);

        if (!btsnd_hcic_setup_esco_conn(p_sco->hci_handle, p_setup->tx_bw, p_setup->rx_bw, p_parms->max_latency, p_setup->voice_contfmt,
                                        p_parms->retrans_effort, temp_pkt_types)) {
            return BTM_NO_RESOURCES;
        } else {
            p_parms->packet_types = temp_pkt_types;
        }
    }

    return BTM_CMD_STARTED;
}

void btm_esco_proc_conn_chg(UINT8 status, UINT16 handle, UINT8 tx_interval, UINT8 retrans_window, UINT16 rx_pkt_len, UINT16 tx_pkt_len) {
    tSCO_CONN* p = btm_cb.sco_cb.sco_db;
    tBTM_CHG_ESCO_EVT_DATA data;
    UINT16 xx;

    BTM_TRACE_EVENT2( "btm_esco_proc_conn_chg -> handle 0x%04x, status 0x%02x", handle, status);

    /* explicitly post-increment */
    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        if (p->state != SCO_ST_CONNECTED)
            continue;

        if (handle != p->hci_handle)
            continue;

        if (p->esco.p_esco_cback) {
            memcpy(data.bd_addr, p->esco.data.bd_addr, BD_ADDR_LEN);
            data.hci_status = status;
            data.sco_inx = xx;
            data.rx_pkt_len = p->esco.data.rx_pkt_len = rx_pkt_len;
            data.tx_pkt_len = p->esco.data.tx_pkt_len = tx_pkt_len;
            data.tx_interval = p->esco.data.tx_interval = tx_interval;
            data.retrans_window = p->esco.data.retrans_window = retrans_window;

            (*p->esco.p_esco_cback)(BTM_ESCO_CHG_EVT, (tBTM_ESCO_EVT_DATA*)&data);
        }

        return;
    }
}

BOOLEAN btm_is_sco_active(UINT16 handle) {
    UINT16 xx;
    tSCO_CONN* p = btm_cb.sco_cb.sco_db;

    /* explicitly post-increment */
    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++)
        if (handle == p->hci_handle && p->state == SCO_ST_CONNECTED)
            return TRUE;

    return FALSE;
}

UINT8 btm_num_sco_links_active(void) {
    tSCO_CONN* p = btm_cb.sco_cb.sco_db;
    UINT16 xx;
    UINT8 num_scos = 0;

    /* explicitly post-increment */
    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        switch (p->state) {
        case SCO_ST_W4_CONN_RSP:
        case SCO_ST_CONNECTING:
        case SCO_ST_CONNECTED:
        case SCO_ST_DISCONNECTING:
        case SCO_ST_PEND_UNPARK:
            ++num_scos;
            break;
        }
    }

    return num_scos;
}

BOOLEAN btm_is_sco_active_by_bdaddr(BD_ADDR remote_bda) {
    UINT8 xx;
    tSCO_CONN* p = btm_cb.sco_cb.sco_db;

    /* explicitly post-increment */
    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        if (memcmp(p->esco.data.bd_addr, remote_bda, BD_ADDR_LEN) != 0)
            continue;

        if (p->state != SCO_ST_CONNECTED)
            continue;

        return TRUE;
    }

    return FALSE;
}
