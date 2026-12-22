// Behaviour-equivalent tier: advances the area hit's speed and caps it at the global maximum.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>

extern "C" f32 lbl_804BE340;
extern "C" f32 lbl_804C3838;

/**
 * @brief Advances the object's speed and caps it at lbl_804C3838
 *
 * @param pObj Object
 * @param value Speed delta for this frame
 */
extern "C" void fn_802718C8(RPBsbAreaHit* pObj, f32 value) {
    f32 speed = pObj->mUnkF4 + value;

    pObj->mUnkF4 = speed;

    if (speed > lbl_804BE340) {
        pObj->mUnkF4 = lbl_804C3838;
    }
}
