/* Behaviour-equivalent tier (plan 96, milestone 2): re-parametrises a connected SCO
 * or eSCO link, sending the HCI change or setup command for it. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

#include "bt_types.h"
#include "gki.h"
#include "hcimsgs.h"
#include "btu.h"
#include "btm_api.h"
#include "btm_int.h"
#include "l2c_int.h"
#include "hcidefs.h"

/* the unit's own SCO connection states (local to btm_sco.c) */
enum {
    SCO_ST_UNUSED,
    SCO_ST_LISTENING,
    SCO_ST_W4_CONN_RSP,
    SCO_ST_CONNECTING,
    SCO_ST_CONNECTED,
    SCO_ST_DISCONNECTING,
    SCO_ST_PEND_UNPARK
};

/* Retail's object reaches the BTM control block through one data blob, so this
 * view keeps the same object the trial seeds. */
typedef struct BTMDataArea {
    tBTM_CB btm_cb;
} BTMDataArea;

extern BTMDataArea lbl_8046D1B8;

#define btm_cb (lbl_8046D1B8.btm_cb)

tBTM_STATUS BTM_ChangeEScoLinkParms(UINT16 sco_inx,
                                    tBTM_CHG_ESCO_PARAMS* p_parms) {
    tBTM_ESCO_PARAMS* p_setup;
    tSCO_CONN* p_sco;
    UINT16 temp_pkt_types;

    if (sco_inx >= BTM_MAX_SCO_LINKS ||
        btm_cb.sco_cb.sco_db[sco_inx].state != SCO_ST_CONNECTED) {
        return BTM_WRONG_MODE;
    }

    p_sco = &btm_cb.sco_cb.sco_db[sco_inx];
    p_setup = &p_sco->esco.setup;

    if (p_sco->esco.data.link_type == BTM_LINK_TYPE_SCO ||
        !btm_cb.sco_cb.esco_supported) {
        p_setup->packet_types =
            p_parms->packet_types &
            (btm_cb.btm_sco_pkt_types_supported & BTM_SCO_LINK_ONLY_MASK);

        BTM_TRACE_API2("BTM_ChangeEScoLinkParms -> SCO Link for handle 0x%04x, "
                       "pkt 0x%04x",
                       p_sco->hci_handle, p_setup->packet_types);

        if (!btsnd_hcic_change_conn_type(
                p_sco->hci_handle, BTM_ESCO_2_SCO(p_setup->packet_types))) {
            return BTM_NO_RESOURCES;
        }
    } else {
        temp_pkt_types = BTM_SCO_SUPPORTED_PKTS_MASK & p_parms->packet_types &
                         btm_cb.btm_sco_pkt_types_supported;

        if (btm_cb.devcb.local_version.hci_version >=
            HCI_PROTO_VERSION_2_0) {
            temp_pkt_types |= ((p_parms->packet_types &
                                BTM_SCO_EXCEPTION_PKTS_MASK) |
                               (btm_cb.btm_sco_pkt_types_supported &
                                BTM_SCO_EXCEPTION_PKTS_MASK));
        }

        BTM_TRACE_API1("BTM_ChangeEScoLinkParms -> eSCO Link for handle 0x%04x",
                       p_sco->hci_handle);
        BTM_TRACE_API6("      txbw 0x%x, rxbw 0x%x, lat 0x%x, voice 0x%x, "
                       "retrans 0x%02x, pkt 0x%04x",
                       p_setup->tx_bw, p_setup->rx_bw, p_parms->max_latency,
                       p_setup->voice_contfmt, p_parms->retrans_effort,
                       temp_pkt_types);

        if (!btsnd_hcic_setup_esco_conn(p_sco->hci_handle, p_setup->tx_bw,
                                        p_setup->rx_bw, p_parms->max_latency,
                                        p_setup->voice_contfmt,
                                        p_parms->retrans_effort,
                                        temp_pkt_types)) {
            return BTM_NO_RESOURCES;
        } else {
            p_parms->packet_types = temp_pkt_types;
        }
    }

    return BTM_CMD_STARTED;
}
