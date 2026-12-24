// Behaviour-equivalent tier: the wind arrow's per-frame animation, effect and
// sound update, written from the disassembly; certified by equiv_test, not by
// bytes.
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayer.h>
#include <Pack/RPSports/RPGolScene/RPGolRemap.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

// Extern Functions
extern "C" void fn_80290580(RPGolMapObjBase* pMember);
extern "C" void fn_802956EC(f32* pMtx, f32 angle);
extern "C" void fn_8029BD28(RPGolCamera* pThis, nw4r::math::VEC3* pVec);
extern "C" f32 fn_802A3864(const nw4r::math::VEC2* pVec);
extern "C" void fn_802B7DF8(u8* pObj, s8 arg2, s8 arg3);

// Extern Data
extern "C" RPGolField8D0* lbl_804BF8D0;
extern "C" RPGolCameraManager* lbl_804BF860;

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
