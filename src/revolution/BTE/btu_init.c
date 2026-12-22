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
 *  This file contains functions that interface with the HCI transport.
 *
 ******************************************************************************/

#include <string.h>

#include "bt_target.h"
#include "bt_types.h"
#include "btu.h"
#include "btm_api.h"
#include "btm_int.h"
#include "gki.h"
#include "hcidefs.h"
#include "hcimsgs.h"
#include "l2c_int.h"
#include "sdp_api.h"
#include "sdpdefs.h"
#include "wbt_api.h"

const BD_ADDR   BT_BD_ANY = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

void btu_init_core(void)
{
    btm_init();
    l2c_init();
    sdp_init();

    btm_discovery_db_init();
}

void BTE_Init(void)
{
    memset(&btu_cb, 0, sizeof btu_cb);

    btu_cb.hcit_acl_pkt_size = BTU_DEFAULT_DATA_SIZE + HCI_DATA_PREAMBLE_SIZE;
    btu_cb.controller_cmd_window = 1;
}

/* RSPE01_01 keeps the DI record fields at 80 bytes: SDP_MAX_ATTR_LEN (400) in this tree's
 * bt_target.h is the later bluedroid value, and the DI record is laid out with the 80 of that time. */
typedef struct {
    UINT16 vendor;
    UINT16 vendor_id_source;
    UINT16 product;
    UINT16 version;
    BOOLEAN primary_record;
    char client_executable_url[80];
    char service_description[80];
    char documentation_url[80];
} tBTU_DI_RECORD;

typedef struct {
    UINT16 spec_id;
    tBTU_DI_RECORD rec;
} tBTU_DI_GET_RECORD;
