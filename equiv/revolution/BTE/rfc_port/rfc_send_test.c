/* Behaviour-equivalent tier: sends an RFCOMM TEST frame carrying the caller's
 * buffer, moving it past the RFCOMM header so the two header bytes fit. */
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
