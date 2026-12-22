// Behaviour-equivalent tier: the field's per-frame flag update. The flag byte at +0x34 of the
// sub-object's child is set while the camera manager is idle and the golf state is neither 4 nor 7,
// and cleared otherwise; the sub-object is then refreshed with the field's position vector.
#include <Pack/types_pack.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>

extern "C" {
BOOL fn_8028ED9C();
void fn_801C1DCC(void* pObj, void* pArg);
}

//! The golf main state; the state word sits at 0x94
struct RPGolMainState {
    // total size: 0x98
    u8 pad_0x00[0x94];  // offset 0x0, size 0x94
    s32 mState;         // offset 0x94, size 0x4
};

extern "C" RPGolMainState* lbl_804BF8C4;

static inline BOOL IsSpecialState(s32 state) {
    return state == 4 || state == 7;
}

extern "C" void fn_80292F18(RPGolFieldManager* pObj) {
    if (fn_8028ED9C() != 0 || IsSpecialState(lbl_804BF8C4->mState)) {
        ((u8*)pObj->mpUnk58->mpUnk8)[0x34] = 0;
    } else {
        ((u8*)pObj->mpUnk58->mpUnk8)[0x34] = 1;
    }
    fn_801C1DCC(pObj->mpUnk58, &pObj->mUnk5C);
}
