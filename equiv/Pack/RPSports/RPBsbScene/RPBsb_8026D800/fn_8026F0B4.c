#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/types_pack.h>

#include <nw4r/math.h>

/**
 * @brief Two-float temporary
 */
struct FVec2 {
    f32 x; // at 0x0
    f32 y; // at 0x4
};

// Data used by the scene update functions below
extern const f32 lbl_804C380C;
extern const f32 lbl_804C3824;
extern const f32 lbl_804C3828;
extern const f32 lbl_804C382C;
extern s32 lbl_804BE2F0;
extern s32 lbl_804BE2F4;

// Functions called by the action state update below
extern "C" void fn_80254AD0(void* pOut, void* pIn);
extern "C" void fn_802685A4(void* pOut, void* pIn);
extern "C" void fn_8026ECCC(Unk803C6148* pObj, void* pArg, s32 arg3);
extern "C" void fn_8027524C(void* pObj);
extern "C" void fn_80270F58(void* pObj, s32 arg);
extern "C" void fn_80273F24(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_80274A24(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_802710CC(void* pObj, s32 arg);
extern "C" void fn_80271170(void* pObj, s32 arg);

/**
 * @brief Updates the object's action state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F0B4(Unk803C6148* pObj) {
    Unk8026F128* pMotion = pObj->mpUnk128;
    Unk8026F100Effect* pEffect = *pObj->mppUnk100;
    Vec pos;

    fn_80254AD0(&pos, pMotion->mpUnk08);

    u32 flags = pObj->mpUnk118->mUnk188;

    if ((flags & 0x404) != 0) {
        if (pMotion->mpUnk08->mUnkAB != 0) {
            pObj->mUnkF8 = lbl_804C3824;
        } else {
            pObj->mUnkF8 = lbl_804C3828;
        }
        fn_8027524C(pObj->mpUnk204);
    } else if ((flags & 0x1800) != 0) {
        if ((flags & 0x1000) != 0) {
            s32 n = pObj->mUnk220;
            s32 limit = (pObj->mUnk21C == 0) ? lbl_804BE2F0 : lbl_804BE2F4;

            fn_80274A24(pObj->mpUnk20C, 1, limit - n);
            fn_80273F24(pObj->mpUnk104, 0xC, 0);
            fn_802710CC(pObj, 1);
            fn_80271170(pObj, 0x33);
        } else if ((flags & 0x800) != 0) {
            s32 n = pObj->mUnk220;
            s32 limit = (pObj->mUnk21C == 0) ? lbl_804BE2F0 : lbl_804BE2F4;

            fn_80274A24(pObj->mpUnk20C, 0, limit - n);
            fn_80273F24(pObj->mpUnk104, 0xB, 0);
            fn_802710CC(pObj, 0);
            fn_80271170(pObj, 0x33);
        }

        FVec2 dir;
        pEffect->mUnk58 = lbl_804C380C;
        pObj->mpUnk108->mUnk20D = 1;
        pObj->mUnk224 += 1;
        fn_802685A4(&dir, pObj->mpUnk118);
        fn_8026ECCC(pObj, &dir, 1);
        pObj->mUnkF8 = lbl_804C3824;
    } else if ((flags & 0x2000) != 0) {
        fn_8026ECCC(pObj, &pos, 0);
        pObj->mUnkF8 = lbl_804C382C;
    }

    if ((flags & 0x800) == 0 && (flags & 0x1000) == 0 && (flags & 0x10000) == 0) {
        fn_80270F58(pObj, 0x86);
        fn_80270F58(pObj, 0x41);
    }
}
