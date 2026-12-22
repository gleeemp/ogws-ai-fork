/* Behaviour-equivalent tier: finishes the port negotiation of an RFCOMM port,
 * closing the DLCI when it failed and starting flow control when it succeeded.
 *
 * NOT CERTIFIED, so it has no row in equiv/equiv.tsv. Retail reads its trace level
 * from an undefined extern at 0x80470A68 (port.o's `lbl_80470A68` symbol is a
 * `.bss` symbol of size 0x418 that symbols.txt locates), which the harness seeds
 * as a 16-byte slot next to the strings of the function above it, so a trial
 * reaching the trace guard puts a byte of those strings into the guard and the
 * two sides read different objects. The bodies otherwise agree, including over
 * the guard's other arm.
 */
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

UINT32 port_rfc_send_tx_data (tPORT *p_port);
void   port_rfc_closed (tPORT *p_port, UINT8 res);

/* PORT_PortNegCnf */
void PORT_PortNegCnf (tRFC_MCB *p_mcb, UINT8 dlci, tPORT_STATE *p_pars, UINT16 result)
{
	tPORT *p_port = port_find_mcb_dlci_port (p_mcb, dlci);

	(void)p_pars;

	RFCOMM_TRACE_EVENT0 ("PORT_PortNegCnf");

	if (!p_port)
	{
		RFCOMM_TRACE_WARNING0 ("PORT_PortNegCnf no port");
		return;
	}
	/* Port negotiation failed. Drop the connection */
	if (result != RFCOMM_SUCCESS)
	{
		p_port->error = PORT_PORT_NEG_FAILED;

		RFCOMM_DlcReleaseReq (p_mcb, p_port->dlci);

		port_rfc_closed (p_port, PORT_PORT_NEG_FAILED);
		return;
	}

	if (!(p_port->port_ctrl & PORT_CTRL_REQ_SENT))
	{
		RFCOMM_ControlReq (p_port->rfc.p_mcb, p_port->dlci, &p_port->local_ctrl);
	}
	else
	{
		RFCOMM_TRACE_WARNING0 ("PORT_PortNegCnf Control Already sent");
	}
}
