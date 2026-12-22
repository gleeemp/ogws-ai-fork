/******************************************************************************
 *
 *  NOTICE OF CHANGES
 *  2024/03/26:
 *      - Add #defines to change configurations for RVL target
 * 
 *  Compile with REVOLUTION defined to include these changes.
 * 
 ******************************************************************************/

/******************************************************************************
 *
 *  This file contains compile-time configurable constants for the device
 *  manager.
 *
 ******************************************************************************/

#include "gki.h"
#include "bt_types.h"

#include "bd.h"
#include "bta_api.h"
#include "bta_sys.h"
#include "bta_dm_int.h"
#include "btm_api.h"
#include "hcidefs.h"

#define BTA_DM_LINK_TIMEOUT    5000

#ifndef BTA_DM_LINK_POLICY_SETTINGS
#define BTA_DM_LINK_POLICY_SETTINGS    (HCI_ENABLE_MASTER_SLAVE_SWITCH | HCI_ENABLE_HOLD_MODE | HCI_ENABLE_SNIFF_MODE | HCI_ENABLE_PARK_MODE)
#endif

/* page timeout in 625uS */
#ifndef BTA_DM_PAGE_TIMEOUT
#define BTA_DM_PAGE_TIMEOUT    8192
#endif

/* link supervision timeout in 625uS (5 secs) */
#ifndef BTA_DM_LINK_TIMEOUT
#define BTA_DM_LINK_TIMEOUT    8000
#endif

const tBTA_DM_CFG bta_dm_cfg =
{
    /* mobile phone COD */
    BTA_DM_COD,
    /* link policy settings */
    BTA_DM_LINK_POLICY_SETTINGS,
    /* page timeout in 625uS */
    BTA_DM_PAGE_TIMEOUT,
    /* link supervision timeout in 625uS*/
    BTA_DM_LINK_TIMEOUT,
#ifdef REVOLUTION
    /* FALSE to not avoid scatternet when av is streaming */
    FALSE
#endif
};

#define BTA_DM_NUM_RM_ENTRY 2

#ifndef BTA_DM_SCATTERNET
#define BTA_DM_SCATTERNET BTA_DM_PARTIAL_SCATTERNET
#endif

tBTA_DM_RM const bta_dm_rm_cfg[] =
{
    {BTA_ID_SYS, BTA_DM_NUM_RM_ENTRY, BTA_DM_SCATTERNET},
    {BTA_ID_PAN, 1, BTA_MASTER_ROLE_ONLY},
    {BTA_ID_PAN, 2, BTA_MASTER_ROLE_ONLY},
    {BTA_ID_AV,  BTA_ALL_APP_ID, BTA_MASTER_ROLE_PREF},
};

tBTA_DM_COMPRESS_CFG const bta_dm_compress_cfg[] =
{
    {0, 5, 0},
    {10, 255, 1},
    {8, 255, 1},
    {6, 255, 1},
    {7, 255, 1},
    {18, 255, 2},
};

/* no service has power management settings */
tBTA_DM_PM_CFG const bta_dm_pm_cfg[] =
{
    {BTA_ID_SYS, 0, 0},
};

tBTA_DM_PM_SPEC const bta_dm_pm_spec[] =
{
 {
  (BTA_DM_PM_SNIFF | BTA_DM_PM_PARK),                              /* allow park & sniff */
  {
      {{BTA_DM_PM_SNIFF_RVL, 5000},   {BTA_DM_PM_NO_ACTION, 0}},   /* conn open sniff  */
      {{BTA_DM_PM_NO_PREF,      0},   {BTA_DM_PM_NO_ACTION, 0}},   /* conn close  */
      {{BTA_DM_PM_NO_ACTION,    0},   {BTA_DM_PM_NO_ACTION, 0}},   /* app open */
      {{BTA_DM_PM_NO_ACTION,    0},   {BTA_DM_PM_NO_ACTION, 0}},   /* app close */
      {{BTA_DM_PM_NO_ACTION,    0},   {BTA_DM_PM_NO_ACTION, 0}},   /* sco open, active */
      {{BTA_DM_PM_SNIFF_RVL, 5000},   {BTA_DM_PM_NO_ACTION, 0}},   /* sco close sniff  */
      {{BTA_DM_PM_NO_ACTION, 0},      {BTA_DM_PM_NO_ACTION, 0}},   /* idle */
      {{BTA_DM_PM_NO_ACTION, 0},      {BTA_DM_PM_NO_ACTION, 0}},   /* busy */
      {{BTA_DM_PM_RETRY_RVL, 5000},   {BTA_DM_PM_NO_ACTION, 0}}    /* mode change retry */
  }
 }
};

tBTM_PM_PWR_MD const bta_dm_pm_md[] =
{
    /* max, min, attempt, timeout, mode */
    {400, 200, 4, 4, BTM_PM_MD_SNIFF},
    {800, 400, 0, 0, BTM_PM_MD_PARK},
};

tBTA_DM_RM *p_bta_dm_rm_cfg = (tBTA_DM_RM *)bta_dm_rm_cfg;
tBTA_DM_COMPRESS_CFG *p_bta_dm_compress_cfg = (tBTA_DM_COMPRESS_CFG *)bta_dm_compress_cfg;
tBTA_DM_PM_CFG *p_bta_dm_pm_cfg = (tBTA_DM_PM_CFG *)bta_dm_pm_cfg;
tBTA_DM_PM_SPEC *p_bta_dm_pm_spec = (tBTA_DM_PM_SPEC *)bta_dm_pm_spec;
tBTM_PM_PWR_MD *p_bta_dm_pm_md = (tBTM_PM_PWR_MD *)bta_dm_pm_md;
