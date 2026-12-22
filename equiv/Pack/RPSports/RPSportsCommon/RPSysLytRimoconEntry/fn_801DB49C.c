#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPSports/RPSportsCommon/RPSysLytRimoconEntry.h>

/**
 * @brief Gets whether the animation object of this entry that drives the Rimocon is enabled
 *
 * @param pEntry Entry
 */
extern "C" int fn_801DB49C(RPSysLytRimoconEntry* pEntry) {
    RPSysLytAnmObj* pAnmObj = pEntry->mpAnmObjs[22];

    return pAnmObj->mFrameCtrl.mIsEnabled == 1;
}
