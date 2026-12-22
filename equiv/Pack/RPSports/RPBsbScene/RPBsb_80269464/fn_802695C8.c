// Behaviour-equivalent tier: starts or stops the effect depending on the object's flag.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>

extern "C" void fn_8026EA24(void* pObj, int mode, f32 f1, f32 f2);

extern f32 lbl_804BE214;

/**
 * @brief Starts or stops the effect depending on a flag
 *
 * @param pObj Object
 */
extern "C" void fn_802695C8(Unk80260314Obj* pObj) {
    pObj->mUnk484 = 1;
    pObj->mUnk11C = 0;

    if (pObj->mUnk475 != 0) {
        fn_8026EA24(pObj->mpUnk48, 1, lbl_804BE214, pObj->mUnk488);
    } else {
        fn_8026EA24(pObj->mpUnk48, 0, lbl_804BE214, pObj->mUnk488);
    }
}
