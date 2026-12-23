#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayer.h>
#include <Pack/RPSports/RPGolScene/RPGolRemap.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_802904BC(RPGolMapObjBase* pMember);
extern "C" void fn_802902CC(RPGolMapObjBase* pMember);
extern "C" void fn_80290580(RPGolMapObjBase* pMember);
extern "C" void fn_802908E8(RPGolMapObjBase* pMember, RPGrpHandle model,
                            const char* pName, u32 a, u32 b, u32 c, u32 d,
                            u32 e, u32 f);
extern "C" void fn_80290588(RPGolMapObjBase* pMember, RPGrpHandle model,
                            u32 a, const char* pName, u32 b);
extern "C" void fn_802956EC(f32* pMtx, f32 angle);
extern "C" void fn_8029BD28(RPGolCamera* pThis, nw4r::math::VEC3* pVec);
extern "C" f32 fn_802A3864(const nw4r::math::VEC2* pVec);
extern "C" void fn_802B7DF8(u8* pObj, s8 arg2, s8 arg3);

// Extern Data
extern "C" RPGolField8D0* lbl_804BF8D0;
extern "C" RPGolCameraManager* lbl_804BF860;
extern char* lbl_804BE8B8;
extern char* lbl_804BE8BC;
extern char* lbl_804BE8C0;

/**
 * @brief Points the object's sound actor at the current remote player and asks
 * it to update
 *
 * @param pObj Object
 */
extern "C" void fn_802B8568(RPGolWindStubObj* pObj) {
    pObj->mpAction->mRemoteFlag = 1 << lbl_804BF8D0->mpUnk334->mUnk84;

    pObj->mpAction->unk4C(0x41);
}

/**
 * @brief Creates the object's models and configures them
 *
 * @param pObj Object
 */
extern "C" void fn_802B8CCC(RPGolWindStubObj* pObj) {
    RPGrpHandle model = RPGolResourceManager::createModel(
        lbl_804BE8B8, RPGolResourceManager::EArchive_GameCommon);

    fn_802908E8(&pObj->m14, model, lbl_804BE8BC, 1, 3, 1, 0, 0, 1);
    fn_802908E8(&pObj->m64, model, lbl_804BE8C0, 1, 3, 1, 0, 0, 1);
    fn_80290588(&pObj->m64, model, 3, lbl_804BE8C0, 1);
    fn_80290588(&pObj->m64, model, 1, lbl_804BE8C0, 0);
}

/**
 * @brief Tears down the object's sub-objects unless the scene is in a special
 * state
 *
 * @param pObj Object
 */
extern "C" void fn_802B888C(RPGolWindStubObj* pObj) {
    u16 state = lbl_804BF8D0->mpUnk334->mUnk6C;
    BOOL skip = state == 6 || state == 10 || state == 11;

    if (!skip) {
        if (pObj->mUnk10 != 0) {
            fn_802904BC(&pObj->m64);
            fn_802902CC(&pObj->m64);
        }
        fn_802904BC(&pObj->m14);
        fn_802902CC(&pObj->m14);
    }
}

/**
 * @brief Generates a random index in the range [11, 15]
 */
extern "C" u32 fn_802B859C() {
    return (u32)(5.0f * RPUtlRandom::getF32()) + 11;
}

/**
 * @brief Generates a random index in the range [6, 10]
 */
extern "C" u32 fn_802B8620() {
    return (u32)(5.0f * RPUtlRandom::getF32()) + 6;
}

/**
 * @brief Generates a random index in the range [1, 5]
 */
extern "C" u32 fn_802B86A4() {
    return (u32)(5.0f * RPUtlRandom::getF32()) + 1;
}

// Extern Functions
extern "C" f32 fn_802A3CF4(f32 base, f32 value);
extern "C" f32 fn_8029683C(f32 value, f32 min, f32 max);
extern "C" void fn_802A3894(nw4r::math::VEC2* pOut, f32 rad);

// Extern Data
extern "C" const f32 lbl_804C499C;
extern "C" const f32 lbl_804C49A0;
extern "C" const f32 lbl_804C49A4;
extern "C" const f32 lbl_804C49A8;
extern "C" const f32 lbl_804C49AC;
extern "C" const f32 lbl_804C49B0;
extern "C" const f32 lbl_804C49B4;

// TODO(fork): 95.39% registers: retail keeps the scaled vec.y in f1 for pOut->z (no stack reload) and
// sets the hidden flag with `li r4, 1` where we move through r3; both are allocation, not source shape.
/**
 * @brief Computes a player-relative vector on the ground plane
 *
 * @param pObj Object
 * @param pOut Destination vector
 * @param pos Position along the player's axis
 */
extern "C" void fn_802B8728(RPGolWindStubObj* pObj, nw4r::math::VEC3* pOut,
                            f32 pos) {
    f32 v = fn_802A3CF4(
        lbl_804C49A4,
        ((f32)pObj->mUnk10 - lbl_804C499C) / lbl_804C49A0);
    f32 scale = lbl_804C49A0 * v + lbl_804C499C;

    f32 range = lbl_804C49A8 - lbl_804C499C;
    pos -= lbl_804BF8D0->mpUnk334->mUnk58;

    f32 t;
    if (lbl_804C499C == range) {
        t = lbl_804C49AC;
    } else {
        t = lbl_804C49AC + lbl_804C49B0 * (pos - lbl_804C499C) / range;
    }

    scale *= fn_8029683C(t, lbl_804C49AC, lbl_804C49B4);

    s32 mode = lbl_804BF8D0->mpUnk334->mUnk6C + 0xFFFA;
    BOOL bHidden = (u16)mode <= 5 && ((1 << mode) & 0x31) != 0;
    if (bHidden) {
        scale = 0.0f;
    }

    nw4r::math::VEC2 vec;
    fn_802A3894(&vec, pObj->mUnk08);
    vec.x *= scale;
    vec.y *= scale;

    pOut->x = vec.x;
    pOut->y = 0.0f;
    pOut->z = vec.y;
}

// TODO(fork): 99.32% registers: the literal -200.0f folds constant-first in fmadds, one
// dead skip initialization and the Remap FPR pair differ.
/**
 * @brief Updates the wind arrow's animation and effect
 *
 * @param pObj Object
 */
extern "C" void fn_802B8920(RPGolWindStubObj* pObj) {
    pObj->m64.mpModel->GetModelAnm()->SetFrame(
        RPGrpModelAnm::Anm_Clr, 0, (f32)(pObj->mUnk10 * 2));
    f32 rate = LimitedRemap(0.7f, 2.0f, 0.0f, 15.0f, (f32)pObj->mUnk10);
    pObj->m64.mpModel->GetModelAnm()->SetUpdateRate(
        RPGrpModelAnm::Anm_TexSrt, 0, rate);

    fn_80290580(&pObj->m64);

    nw4r::math::MTX33 rot;
    f32 heading = pObj->mUnk08;
    f32 wind = lbl_804BF8D0->mpUnk334->mUnk3C;
    fn_802956EC(rot.a, 3.1415927f + (heading - wind));
    f32* pDst = pObj->m64.mpUnk48;
    for (s32 i = 0; i < 9; i++) {
        pDst[i] = rot.a[i];
    }

    BOOL skip = true;
    if (pObj->mUnk10 > 0) {
        u16 state = lbl_804BF8D0->mpUnk334->mUnk6C;
        skip = state == 6 || state == 10 || state == 11;
    }

    if (!skip) {
        pObj->mpEffect->create();

        RPGolCamera* pCamera = (RPGolCamera*)lbl_804BF860->mp0C;
        f32 mtx[12];
        mtx[9] = pCamera->mMtx[3].x;
        mtx[10] = pCamera->mMtx[3].y;
        mtx[11] = pCamera->mMtx[3].z;
        mtx[9] += pCamera->mMtx[2].x * -200.0f;
        mtx[10] += pCamera->mMtx[2].y * -200.0f;
        mtx[11] += pCamera->mMtx[2].z * -200.0f;
        fn_802956EC(mtx, 3.1415927f + pObj->mUnk08);

        nw4r::math::MTX34 mtx34(mtx[0], mtx[3], mtx[6], mtx[9],
                                mtx[1], mtx[4], mtx[7], mtx[10],
                                mtx[2], mtx[5], mtx[8], mtx[11]);
        pObj->mpEffect->setMtx(mtx34);
        f32 ratio = Remap(0.5f, 2.0f, 1.0f, 15.0f, pObj->mUnk0C);
        pObj->mpEffect->setEmitRatio(ratio);
        pObj->mpEffect->update();
    } else {
        pObj->mpEffect->forceKill();
    }

    if (pObj->mUnk0C > 0.0f) {
        nw4r::math::VEC2 vec;
        fn_8029BD28((RPGolCamera*)lbl_804BF860->mp0C,
                    reinterpret_cast<nw4r::math::VEC3*>(&vec));
        f32 angle = fn_802A3864(&vec);
        f32 offset = 8.5f * (pObj->mUnk08 - angle) / 6.2831855f;
        pObj->mpAction->mRemoteFlag = 1 << lbl_804BF8D0->mpUnk334->mUnk84;
        fn_802B7DF8((u8*)pObj->mpAction, (s8)pObj->mUnk10,
                    (s8)((s32)offset & 7));
    }
}
