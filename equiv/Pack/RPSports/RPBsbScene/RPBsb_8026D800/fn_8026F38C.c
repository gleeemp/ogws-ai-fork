#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/types_pack.h>

// Data used by the shot reset below
extern const f32 lbl_804C3808;

// Functions called by the shot reset below
extern "C" void fn_80278AF4(void* pObj, s32 arg);

/**
 * @brief Resets the shot state and starts the object's action sequence
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F38C(Unk803C6148* pObj) {
    Unk8026F100Effect* pEffect = *pObj->mppUnk100;
    Unk8026F108* pAction = pObj->mpUnk108;

    pObj->mUnkF8 = lbl_804C3808;
    pEffect->mUnk58 = 0.75f;
    pAction->mpUnk270 = NULL;

    fn_80278AF4(pAction, 5);
}
