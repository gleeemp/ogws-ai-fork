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
 *  This file contains API of the RFCOMM Port Emulation entity
 *
 ******************************************************************************/

#include <string.h>

#define MAX_RFC_PORTS 5
#include "bt_target.h"
#include "gki.h"
#undef MAX_ACL_CONNECTIONS
#undef MAX_BD_CONNECTIONS
#define MAX_ACL_CONNECTIONS 1
#define MAX_BD_CONNECTIONS 1
#include "btm_api.h"
#include "btm_int.h"
#include "rfcdefs.h"
#include "port_api.h"
#include "port_ext.h"
#include "port_int.h"
#include "rfc_int.h"

tRFC_CB rfc_cb;

void RFCOMM_Init (void)
{
    memset (&rfc_cb, 0, sizeof (tRFC_CB));
    rfc_cb.rfc.last_mux = MAX_BD_CONNECTIONS;
    rfc_cb.trace_level = BT_TRACE_LEVEL_DEBUG;

    rfcomm_l2cap_if_init ();
}
