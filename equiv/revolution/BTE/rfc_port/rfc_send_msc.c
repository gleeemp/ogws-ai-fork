/* Behaviour-equivalent tier: sends an RFCOMM Modem Status Command frame that
 * mirrors the caller's modem signals, flow-control flag and, when present, the
 * break signal, over the multiplexer's UIH channel. */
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

void rfc_send_msc(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command, tPORT_CTRL *p_pars)
{
	BT_HDR *p_buf;
	UINT8 *p_data;
	UINT8 signals;
	UINT8 break_duration;
	UINT8 len;

	signals = p_pars->modem_signal;
	break_duration = p_pars->break_signal;

	if ((p_buf = (BT_HDR *)GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == NULL)
		return;

	p_buf->offset = L2CAP_MIN_OFFSET + RFCOMM_CTRL_FRAME_LEN;
	p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

	if (break_duration)
		len = RFCOMM_MX_MSC_LEN_WITH_BREAK;
	else
		len = RFCOMM_MX_MSC_LEN_NO_BREAK;

	*p_data++ = RFCOMM_EA | RFCOMM_I_CR(is_command) | RFCOMM_MX_MSC;
	*p_data++ = RFCOMM_EA | (len << 1);

	*p_data++ = RFCOMM_EA | RFCOMM_CR_MASK | (dlci << RFCOMM_SHIFT_DLCI);
	*p_data++ = RFCOMM_EA |
	            ((p_pars->fc)                    ? RFCOMM_MSC_FC : 0)  |
	            ((signals & MODEM_SIGNAL_DTRDSR) ? RFCOMM_MSC_RTC : 0) |
	            ((signals & MODEM_SIGNAL_RTSCTS) ? RFCOMM_MSC_RTR : 0) |
	            ((signals & MODEM_SIGNAL_RI)     ? RFCOMM_MSC_IC : 0)  |
	            ((signals & MODEM_SIGNAL_DCD)    ? RFCOMM_MSC_DV : 0);

	if (break_duration)
	{
		*p_data++ = RFCOMM_EA | RFCOMM_MSC_BREAK_PRESENT_MASK |
		            (break_duration << RFCOMM_MSC_SHIFT_BREAK);
	}

	/* Total length is sizeof MSC data + mx header 2 */
	p_buf->len = len + 2;

	rfc_send_buf_uih(p_mcb, RFCOMM_MX_DLCI, p_buf);
}
