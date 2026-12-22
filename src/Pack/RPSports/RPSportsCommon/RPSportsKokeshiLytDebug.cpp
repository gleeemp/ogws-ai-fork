#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsKokeshiLyt.h>

// The deleting destructor of RPSportsKokeshiLyt and its adjustor thunk for
// the IRPSysHostIOSocket base at 0xC are generated from this definition:
// the base's destructor is non-virtual here, so it is called directly with
// freeFlag 0 exactly as retail does.
RPSportsKokeshiLyt::~RPSportsKokeshiLyt() {}

/**
 * @brief Tests whether this layout is in its idle state
 *
 * @param pThis Debug layout
 */
extern "C" bool fn_801CFCC4(UnkButtonA* pThis) {
    return pThis->unk1C == 0;
}

/**
 * @brief Tests whether this layout has finished its animation
 *
 * @param pThis Debug layout
 */
extern "C" bool fn_801CFCD4(UnkButtonA* pThis) {
    return pThis->unk1C == 2;
}

/**
 * @brief Restarts the animation bound to this layout
 *
 * @param pThis Debug layout
 */
extern "C" void fn_801CFCE8(UnkButtonA* pThis) {
    pThis->unk00->unbindAllAnmObj();
    pThis->unk00->bindAnmObj(pThis->unk08);

    RPSysLytAnmObj* pAnmObj = pThis->unk08;

    pAnmObj->mFrameCtrl.mFrame = (f32)pAnmObj->mFrameCtrl.mStartFrame;
    pAnmObj->mFrameCtrl.mFlags = 0;
    pAnmObj->mFrameCtrl.mIsEnabled = 1;

    pThis->unk1C = 3;
}
