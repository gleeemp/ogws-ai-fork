#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsKokeshiLyt.h>

/**
 * @brief Attaches a pane to this layout and restarts its animation
 *
 * @param pThis Debug layout
 * @param pPane Pane to attach, or NULL to keep the current one
 * @param x Horizontal translation
 * @param y Vertical translation
 */
extern "C" void fn_801CFD64(UnkButtonA* pThis, nw4r::lyt::Pane* pPane, f32 x,
                            f32 y) {
    if (pPane != NULL) {
        nw4r::lyt::Pane* pParent = pThis->unk10->GetParent();

        if (pParent != NULL) {
            pParent->RemoveChild(pThis->unk10);
        }

        pThis->unk14 = pPane;
        pPane->AppendChild(pThis->unk10);
    }

    pThis->unk10->SetTranslate(nw4r::math::VEC2(x, y));
    pThis->unk10->SetLocationAdjust(true);

    pThis->unk00->reset();
    pThis->unk00->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pThis->unk04, pThis->unk18, true);

    pThis->unk04->restart();

    pThis->unk1C = 1;
    pThis->unk21 = 1;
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

/**
 * @brief Tests whether this layout has finished its animation
 *
 * @param pThis Debug layout
 */
extern "C" bool fn_801CFCD4(UnkButtonA* pThis) {
    return pThis->unk1C == 2;
}

/**
 * @brief Tests whether this layout is in its idle state
 *
 * @param pThis Debug layout
 */
extern "C" bool fn_801CFCC4(UnkButtonA* pThis) {
    return pThis->unk1C == 0;
}

// The deleting destructor of RPSportsKokeshiLyt and its adjustor thunk for
// the IRPSysHostIOSocket base at 0xC are generated from this definition:
// the base's destructor is non-virtual here, so it is called directly with
// freeFlag 0 exactly as retail does.
RPSportsKokeshiLyt::~RPSportsKokeshiLyt() {}
