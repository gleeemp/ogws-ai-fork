// Behaviour-equivalent tier: the object's reset of its whole state, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8026C834.h>

extern f32 lbl_804C3724;
extern f32 lbl_804C3768;

/**
 * @brief Resets the object: zeroes the blend value and the counters, re-arms two mode words and its flags
 *
 * @param pObj Object
 */
extern "C" void fn_8026CDA8(Unk803C5F58* pObj) {
    pObj->mUnk18 = lbl_804C3724;
    pObj->mUnk1C = 0;
    pObj->mUnk20 = 1;
    pObj->mUnk40 = lbl_804C3724;
    pObj->mUnk2C = 1;
    pObj->mUnk3C = 0;
    pObj->mUnk3D = 0;
    pObj->mUnk7C = lbl_804C3768;
    pObj->mUnk80 = lbl_804C3724;
}
