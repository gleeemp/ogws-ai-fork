/******************************************************************************
 *
 *  Copyright (C) 2003-2012 Broadcom Corporation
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
 *  BD address services.
 *
 ******************************************************************************/

#include "data_types.h"
#include "bd.h"

/* global constant for "null" bd addr */
const BD_ADDR bd_addr_null = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

void bdcpy(BD_ADDR a, BD_ADDR const b)
{
	int i;

	for (i = BD_ADDR_LEN; i != 0; --i)
		*a++ = *b++;
}

int bdcmp(BD_ADDR const a, BD_ADDR const b)
{
	int i;

	for (i = BD_ADDR_LEN; i != 0; i--)
	{
		if (*a++ != *b++)
			return -1;
	}

	return 0;
}
