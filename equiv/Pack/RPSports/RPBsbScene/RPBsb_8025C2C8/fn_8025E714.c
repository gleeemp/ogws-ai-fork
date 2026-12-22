// Behaviour-equivalent tier: the batting-range target's reset. It sets the
// target's three direction vectors to straight down, poses the shared
// avatar matrices from the static block, clears the state, timer and
// flag bytes, copies the first vector fn_8025ABEC yields into its two
// vector slots, and resets the pose matrices.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

#include <nw4r/math.h>

extern "C" void fn_80259688(Unk803C591C* pObj);
extern "C" void fn_801C4914(Unk803C591C* pObj);
extern "C" void fn_801BEB18(nw4r::math::MTX34* pMtx);
extern "C" void fn_801BEB00(nw4r::math::MTX34* pMtx, f32 x, f32 y, f32 z);
extern "C" void fn_8025ABEC(nw4r::math::VEC3* pOut, Unk803C591C* pObj);

extern f32 lbl_804BDF50;
extern f32 lbl_804BDF54;
extern f32 lbl_804C349C;
extern f32 lbl_804BE01C;
extern f32 lbl_804BE020;

/**
 * @brief View of the shared static block based at lbl_804A69A8
 *
 * TODO(fork): placeholder name, as in RPBsb_8025C2C8.cpp.
 */
struct Unk804A69A8 {
    u8 pad_00[0xC];                     // at 0x0
    f32 vec0C[3];                       // at 0xC
    u8 pad_18[0x24 - 0x18];             // at 0x18
    f32 vec24[3];                       // at 0x24
    u8 pad_30[0x138 - 0x30];            // at 0x30
    nw4r::math::MTX34 mtx138;           // at 0x138
    nw4r::math::MTX34 mtx168;           // at 0x168
};
extern "C" Unk804A69A8 lbl_804A69A8;

extern "C" void fn_8025E714(Unk803C591C* pObj) {
    nw4r::math::VEC3 v;

    fn_80259688(pObj);

    // Each of the three direction vectors points straight down.
    pObj->mVec2B8.x = 0.0f;
    pObj->mVec2B8.y = -1.0f;
    pObj->mVec2B8.z = 0.0f;
    pObj->mVec2C4.x = 0.0f;
    pObj->mVec2C4.y = -1.0f;
    pObj->mVec2C4.z = 0.0f;
    pObj->mVec2D0.x = 0.0f;
    pObj->mVec2D0.y = -1.0f;
    pObj->mVec2D0.z = 0.0f;

    // The shared pose: identity, with the translation taken from vec24, then
    // rotated about y.
    fn_801BEB18(&lbl_804A69A8.mtx138);
    lbl_804A69A8.mtx138.m[0][3] = lbl_804A69A8.vec24[0];
    lbl_804A69A8.mtx138.m[1][3] = lbl_804A69A8.vec24[1];
    lbl_804A69A8.mtx138.m[2][3] = lbl_804A69A8.vec24[2];
    fn_801BEB18(&lbl_804A69A8.mtx168);
    fn_801BEB00(&lbl_804A69A8.mtx168, 0.0f, lbl_804BDF50, 0.0f);

    // The target's own pose, turned by a different angle when mUnkF5 is set.
    fn_801BEB18(&pObj->mMtx370);
    if (pObj->mUnkF5 != 0) {
        fn_801BEB00(&pObj->mMtx370, 0.0f, lbl_804BDF54 - lbl_804C349C, 0.0f);
    } else {
        fn_801BEB00(&pObj->mMtx370, 0.0f, lbl_804BDF54, 0.0f);
    }

    pObj->mpDraw2A8->unk14();
    fn_801C4914(pObj);

    pObj->mUnk268 = 0.0f;
    pObj->mUnk26C = 0.0f;
    pObj->mUnk278 = 0.0f;
    pObj->mUnk27C = 0.0f;
    pObj->mUnk280 = 0;
    pObj->mUnk281 = 0;
    pObj->mUnk283 = 0;
    pObj->mUnk285 = 0;
    pObj->mUnk287 = 1;
    pObj->mUnk288 = 0;
    pObj->mUnk4EC = 0;
    pObj->mUnk4E8 = 0.0f;
    pObj->mUnk4E4 = 0.0f;
    pObj->mUnk4E0 = 0.0f;
    pObj->mUnk464 = -1.0f;
    pObj->mUnk468 = 0.0f;
    pObj->mUnk46C = 0.0f;
    pObj->mUnk470 = 0.0f;

    // Both vector slots start from the static block's first vector.
    pObj->mUnk478 = lbl_804A69A8.vec0C[0];
    pObj->mUnk47C = lbl_804A69A8.vec0C[1];
    pObj->mUnk480 = lbl_804A69A8.vec0C[2];
    pObj->mUnk484 = lbl_804A69A8.vec0C[0];
    pObj->mUnk488 = lbl_804A69A8.vec0C[1];
    pObj->mUnk48C = lbl_804A69A8.vec0C[2];
    pObj->mUnk490 = 0.0f;
    pObj->mUnk494 = 0.0f;

    fn_8025ABEC(&v, pObj);
    pObj->mUnk49C = v.x;
    pObj->mUnk4A0 = v.y;
    pObj->mUnk4A4 = v.z;
    pObj->mUnk4A8 = v.x;
    pObj->mUnk4AC = v.y;
    pObj->mUnk4B0 = v.z;
    pObj->mUnk4B4 = 0.0f;
    pObj->mUnk4B8 = 0.0f;
    pObj->mUnk4C0 = lbl_804BE01C;
    pObj->mUnk4C4 = lbl_804BE020;
    pObj->mUnk4C8 = 1.0f;
    pObj->mUnk4CC = 0.0f;

    fn_801BEB18(&pObj->mMtx430);
    pObj->mUnk460 = 0.0f;
    fn_801BEB18(&pObj->mMtx2DC);
    pObj->mUnk30C = 0.0f;
}
