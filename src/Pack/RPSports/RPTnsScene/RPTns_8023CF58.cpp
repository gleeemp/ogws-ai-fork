#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelMaterial.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023D650.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023D650_inline.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023D998.h>

#include <nw4r/g3d/g3d_scnobj.h>
#include <nw4r/math.h>

#include <revolution/MTX.h>

// Declarations of functions defined in other units
extern "C" void fn_8023DFD4(Unk8023D650Item* pObj);
extern "C" void fn_8023E738(Unk8023D998Entry* pEntry);

/**
 * @brief Restarts the ten animations of the object, last one first
 *
 * @param pObj Object
 */
extern "C" void fn_8023D5F4(Unk803C4A4C* pObj) {
    for (s32 i = 9; i >= 0; i--) {
        fn_8023DFD4(pObj->mpManager->mpObject[i]);
    }
}

/**
 * @brief Resets the ten items and places the first one
 *
 * @param pObj Object
 */
extern "C" void fn_8023D020(Unk803C4A4C* pObj) {
    pObj->mpManager->Reset();

    s32 i = 9;
    do {
        pObj->mpManager->GetObject(i)->Reset();
    } while (--i >= 0);

    Unk8023D650Item* pItem = pObj->mpManager->Acquire();

    if (pItem == NULL) {
        return;
    }

    nw4r::math::VEC3 pos(0.0f, 17.0f, 1.0f);

    pItem->Reset();
    pItem->mPos = pos;

    Unk803C4A90* pAnim = pItem->mpAnim;

    pAnim->mPos = pItem->mPos;
    *(UnkRow*)&pAnim->mRot.m[0][0] = lbl_804A47AC[0];
    *(UnkRow*)&pAnim->mRot.m[1][0] = lbl_804A47AC[1];
    *(UnkRow*)&pAnim->mRot.m[2][0] = lbl_804A47AC[2];
    pAnim->mUnk50 = 0;

    nw4r::math::MTX34 mtx;
    fn_801BE098(&mtx, &pAnim->mPos, &pAnim->mRot);

    nw4r::g3d::ScnObj* pScnObj = pAnim->mpModel->GetScnObj();
    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }

    pAnim->mpModel->Calc();
    pAnim->mUnk50 = 1;
    pAnim->SetLightMtx();

    if (pAnim->mCount == 1) {
        pAnim->mpModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_Clr, 0, 0.0f);
    }

    pAnim->mpModel->unk4 = 8;

    pObj->mPos = pos;
    pObj->mUnk18 = 0.0f;
}

/**
 * @brief Updates the animations of every active entry of the list
 *
 * @param pObj Object
 */
extern "C" void fn_8023CF58(Unk803C4A4C* pObj) {
    Unk8023D650Item* pItem;

    pObj->mpManager->mpActiveList->Rewind();

    while ((pItem = pObj->mpManager->mpActiveList->Next()) != NULL) {
        if (pItem->mState == 2) {
            Unk803C4A90* pAnim = pItem->mpAnim;
            Unk8023D998Entry* pEntry = pAnim->mpEntries + (pAnim->mCount - 1);

            do {
                fn_8023E738(pEntry);
                pEntry--;
            } while (pEntry >= pAnim->mpEntries);
        }
    }
}
