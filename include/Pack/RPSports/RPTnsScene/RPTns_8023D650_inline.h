#ifndef RP_TNS_SCENE_8023D650_INLINE_H
#define RP_TNS_SCENE_8023D650_INLINE_H
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelMaterial.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023D650.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023D998.h>

#include <nw4r/math.h>

#include <revolution/MTX.h>

//! @addtogroup rp_tns_scene
//! @{

extern "C" nw4r::math::VEC3 lbl_804A4770; // Zero vector
extern "C" UnkRow lbl_804A47AC[3];        // Identity matrix
extern "C" char lbl_8038BA80[];           // Material name
extern "C" char lbl_804A610C[];           // Effect light position

extern "C" void fn_801BE098(nw4r::math::MTX34* pMtx,
                            const nw4r::math::VEC3* pPos,
                            const nw4r::math::MTX33* pRot);
extern "C" void fn_801BDF7C(nw4r::math::MTX34* pDst,
                            const nw4r::math::MTX34* pSrc);

/**
 * @brief Puts every entry of the animation at the origin
 */
// fabricated
inline void Unk803C4A90::ResetEntries() {
    Unk8023D998Entry* pEntry = mpEntries + (mCount - 1);

    do {
        pEntry->pos = lbl_804A4770;
        pEntry->dir = lbl_804A4770;
        *(UnkRow*)&pEntry->rot.m[0][0] = lbl_804A47AC[0];
        *(UnkRow*)&pEntry->rot.m[1][0] = lbl_804A47AC[1];
        *(UnkRow*)&pEntry->rot.m[2][0] = lbl_804A47AC[2];
        pEntry--;
    } while (pEntry >= mpEntries);
}

/**
 * @brief Points the light of the model's material at the animation
 */
// fabricated
inline void Unk803C4A90::SetLightMtx() {
    RPGrpModelMaterial* pMat = mpModel->GetMaterial(lbl_8038BA80);
    nw4r::math::MTX34* pEffectMtx = pMat->mpEffectMtx[1];

    nw4r::math::MTX34 lightMtx;
    nw4r::math::MTX34 viewMtx;
    nw4r::math::MTX34 invMtx;

    C_MTXLightOrtho(lightMtx, 0.9f, -0.9f, -0.9f, 0.9f, 1.0f, 1.0f, 0.5f, 0.5f);
    fn_801BE098(&viewMtx, (nw4r::math::VEC3*)lbl_804A610C, &mRot);
    fn_801BDF7C(&invMtx, &viewMtx);
    PSMTXConcat(lightMtx, invMtx, *pEffectMtx);
    pMat->SetSyncFlags(RPGrpModelMaterial::ESyncFlag_EffectMtx);
}

/**
 * @brief Puts the item and its three animations back at the start
 */
// fabricated
inline void Unk8023D650Item::Reset() {
    mPos = lbl_804A4770;
    mState = 0;
    mUnk04 = 1.0f;

    Unk803C4A90* pAnim = mpAnimArray + 2;
    do {
        pAnim->ResetEntries();
        pAnim->mUnk50 = 0;
        pAnim--;
    } while (pAnim >= mpAnimArray);

    mpAnim = mpAnimArray;
}

//! @}

#endif
