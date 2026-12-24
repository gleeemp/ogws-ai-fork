#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerModel.h>

// Declarations of functions defined in other units
extern "C" void fn_8028F9FC(RPGolMapObjBase* pObj, int flag);

// Declarations of data defined in other units
extern "C" RPGolClub* lbl_804BF900;

// sdata2 constants of this unit (also read by RPGolAvatar.cpp). They are
// declared here and defined at the end of the file, as retail's pool holds
// them: the 1.0f the cross-fade inverts with, then the 0.0f it tests against.
extern "C" const f32 lbl_804C4618;
extern "C" const f32 lbl_804C461C;

/**
 * @brief Sets the frame of the three character animations of the club in hand
 *
 * @param pObj Mii golfer
 * @param frame Frame to play from
 */
extern "C" void fn_802B0DD0(RPGolPlayerModel* pObj, f32 frame) {
    RPGrpModelAnm* pAnm = pObj->mpUnkBC->mpModel->GetModelAnm();
    u16 base = (lbl_804BF900->mIndex == 3) ? 6 : 0;

    pAnm->SetFrame(RPGrpModelAnm::Anm_Chr, base, frame);
    pAnm->SetFrame(RPGrpModelAnm::Anm_Chr, base + 1, frame);
    pAnm->SetFrame(RPGrpModelAnm::Anm_Chr, base + 2, frame);
}

/**
 * @brief Cross-fades the two animation sets of the golfer
 *
 * @details The weights of the first three animations are scaled by
 * 1.0f - mUnkCC and those of the last three by mUnkCC.
 *
 * @param pObj Mii golfer
 * @param a Weight of the first animation of each set
 * @param b Weight of the second animation of each set
 * @param c Weight of the third animation of each set
 */
extern "C" void fn_802B0950(RPGolPlayerModel* pObj, f32 a, f32 b, f32 c) {
    f32 blend = pObj->mUnkCC;
    f32 invBlend = lbl_804C4618 - blend;

    {
        u16 base = (lbl_804BF900->mIndex == 3) ? 6 : 0;
        RPGrpModelAnm* pAnm = pObj->mpUnkBC->mpModel->GetModelAnm();

        if (a * invBlend <= lbl_804C461C) {
            pAnm->RemoveBlendAnm(RPGrpModelAnm::Anm_Chr, 0, 0);
        } else {
            pAnm->SetBlendAnm(RPGrpModelAnm::Anm_Chr, 0, base);
            pAnm->SetBlendWeight(RPGrpModelAnm::Anm_Chr, 0, a * invBlend, 0);
        }
    }

    {
        u16 base = (lbl_804BF900->mIndex == 3) ? 6 : 0;
        RPGrpModelAnm* pAnm = pObj->mpUnkBC->mpModel->GetModelAnm();

        if (b * invBlend <= lbl_804C461C) {
            pAnm->RemoveBlendAnm(RPGrpModelAnm::Anm_Chr, 1, 0);
        } else {
            pAnm->SetBlendAnm(RPGrpModelAnm::Anm_Chr, 1, base + 1);
            pAnm->SetBlendWeight(RPGrpModelAnm::Anm_Chr, 1, b * invBlend, 0);
        }
    }

    {
        u16 base = (lbl_804BF900->mIndex == 3) ? 6 : 0;
        RPGrpModelAnm* pAnm = pObj->mpUnkBC->mpModel->GetModelAnm();

        if (c * invBlend <= lbl_804C461C) {
            pAnm->RemoveBlendAnm(RPGrpModelAnm::Anm_Chr, 2, 0);
        } else {
            pAnm->SetBlendAnm(RPGrpModelAnm::Anm_Chr, 2, base + 2);
            pAnm->SetBlendWeight(RPGrpModelAnm::Anm_Chr, 2, c * invBlend, 0);
        }
    }

    {
        u16 base = (lbl_804BF900->mIndex == 3) ? 6 : 0;
        RPGrpModelAnm* pAnm = pObj->mpUnkBC->mpModel->GetModelAnm();

        if (a * blend <= lbl_804C461C) {
            pAnm->RemoveBlendAnm(RPGrpModelAnm::Anm_Chr, 3, 0);
        } else {
            pAnm->SetBlendAnm(RPGrpModelAnm::Anm_Chr, 3, base + 3);
            pAnm->SetBlendWeight(RPGrpModelAnm::Anm_Chr, 3, a * blend, 0);
        }
    }

    {
        u16 base = (lbl_804BF900->mIndex == 3) ? 6 : 0;
        RPGrpModelAnm* pAnm = pObj->mpUnkBC->mpModel->GetModelAnm();

        if (b * blend <= lbl_804C461C) {
            pAnm->RemoveBlendAnm(RPGrpModelAnm::Anm_Chr, 4, 0);
        } else {
            pAnm->SetBlendAnm(RPGrpModelAnm::Anm_Chr, 4, base + 4);
            pAnm->SetBlendWeight(RPGrpModelAnm::Anm_Chr, 4, b * blend, 0);
        }
    }

    {
        u16 base = (lbl_804BF900->mIndex == 3) ? 6 : 0;
        RPGrpModelAnm* pAnm = pObj->mpUnkBC->mpModel->GetModelAnm();

        if (c * blend <= lbl_804C461C) {
            pAnm->RemoveBlendAnm(RPGrpModelAnm::Anm_Chr, 5, 0);
        } else {
            pAnm->SetBlendAnm(RPGrpModelAnm::Anm_Chr, 5, base + 5);
            pAnm->SetBlendWeight(RPGrpModelAnm::Anm_Chr, 5, c * blend, 0);
        }
    }
}

/**
 * @brief Removes the six blended character animations of the golfer
 *
 * @param pObj Mii golfer
 */
extern "C" void fn_802B08E8(RPGolPlayerModel* pObj) {
    RPGrpModelAnm* pAnm = pObj->mpUnkBC->mpModel->GetModelAnm();

    for (u32 i = 0; i < 6; i++) {
        pAnm->RemoveBlendAnm(RPGrpModelAnm::Anm_Chr, i, 0);
    }
}

/**
 * @brief Sets the reverse culling of two of the golfer's part models
 *
 * @param pObj Mii golfer
 * @param flag Whether the models are drawn with reverse culling
 */
extern "C" void fn_802B08A0(RPGolPlayerModel* pObj, int flag) {
    fn_8028F9FC(pObj->mpUnkBC, flag);
    fn_8028F9FC(pObj->mpUnkC4, flag);
}

// sdata2 constants of this unit
extern "C" const f32 lbl_804C4618 = 1.0f;
extern "C" const f32 lbl_804C461C = 0.0f;
