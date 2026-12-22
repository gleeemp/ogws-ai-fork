// Behaviour-equivalent tier: the scene object's reset of its swing state, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8026C834.h>

extern f32 lbl_804C3724;

/**
 * @brief Clears the swing state of the object: two flags, the blend value and the mode word
 *
 * @param pObj Object
 */
extern "C" void fn_8026CD88(Unk803C5F58* pObj) {
    pObj->mUnk3C = 0;
    pObj->mUnk40 = lbl_804C3724;
    pObj->mUnk30 = 1;
    pObj->mUnk3D = 0;
}
