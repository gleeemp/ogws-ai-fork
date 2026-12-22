// Behaviour-equivalent tier: advances the glove's three unk1B4..1BC values by the per-axis rates at
// 0xA4..0xAC and clamps each at lbl_804C507C, then updates the pose (fn_802E7CCC) of the same object.
#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>

// Extern Functions
extern "C" void fn_802E7CCC(Unk802E7F04Obj* pObj);

// Extern Data
extern f32 lbl_804C507C;

extern "C" void fn_802E809C(Unk802E7F04Obj* pObj) {
    u8* p = (u8*)pObj;
    f32 max = lbl_804C507C;

    pObj->mUnk1B4 += *(f32*)(p + 0xA4);
    if (pObj->mUnk1B4 >= max) {
        pObj->mUnk1B4 = max;
    }

    pObj->mUnk1B8 += *(f32*)(p + 0xA8);
    if (pObj->mUnk1B8 >= max) {
        pObj->mUnk1B8 = max;
    }

    pObj->mUnk1BC += *(f32*)(p + 0xAC);
    if (pObj->mUnk1BC >= max) {
        pObj->mUnk1BC = max;
    }

    fn_802E7CCC(pObj);
}
