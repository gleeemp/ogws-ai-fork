/* Behaviour-equivalent tier (plan 96, milestone 2): checks and splits one RFCOMM
 * frame, returning the event its type and flags make. */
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

