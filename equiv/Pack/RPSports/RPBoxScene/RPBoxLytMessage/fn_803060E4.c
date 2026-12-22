// Behaviour-equivalent tier: the message ramp's stop check of one box state. When the
// state's two flags both hold, or the state is off, or the scene's message has already
// reached its value of one, the ramp is started again towards one and the state's
// counter is cleared.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802F5A68.h>

extern RPBoxScene* lbl_804BF958;
extern const f32 lbl_804C584C;

extern "C" void fn_802F57A0(void* pArg, int id, f32 value, int arg5, int arg6);

//! Box state; only the fields this body touches
struct Unk80305E5C {
    u8 pad00[0x8];  // at 0x0
    s32 m08;        // at 0x8
    u8 pad0C[0x29 - 0xC]; // at 0xC
    u8 m29;         // at 0x29
    u8 pad2A[0x31 - 0x2A]; // at 0x2A
    u8 m31;         // at 0x31
};

extern "C" void fn_803060E4(Unk80305E5C* pObj) {
    if ((pObj->m29 & pObj->m31) || pObj->m29 == 0 ||
        lbl_804C584C == lbl_804BF958->mpA8->mUnk00) {
        fn_802F57A0(lbl_804BF958->mpA8, 0x1E, lbl_804C584C, 0, 0);
        pObj->m08 = 0;
    }
}
