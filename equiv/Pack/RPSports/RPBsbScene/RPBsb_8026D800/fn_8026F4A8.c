#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/types_pack.h>

#include <nw4r/math.h>

// Data used by the scene update functions below
extern s32 lbl_804BE2F0;
extern s32 lbl_804BE2F4;

// Functions called by the counter update below
extern "C" void fn_80274A58(void* pObj, s32 arg);
extern "C" s32 fn_80271C58(void* pObj);
extern "C" void fn_80270A70(void* p1, void* p2, void* p3, void* p4);

/**
 * @brief Advances the object's counter and updates its state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F4A8(Unk803C6148* pObj) {
    pObj->mUnk220 += 1;
    s32 limit = (pObj->mUnk21C == 0) ? lbl_804BE2F0 : lbl_804BE2F4;

    fn_80274A58(pObj->mpUnk20C, limit - pObj->mUnk220);
    if (fn_80271C58(pObj) != 0) {
        fn_80270A70(pObj->mpUnkEC, pObj->mpUnk120, pObj->mpUnk128, pObj->mpUnk130);
    }
}
