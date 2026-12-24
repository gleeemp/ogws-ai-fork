#include <decomp/decomp.h>
#include <types.h>

#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

// sdata2 constants of this unit
extern "C" const f32 lbl_804C1F50;
extern "C" const f32 lbl_804C1F54;
extern "C" const f32 lbl_804C1F58;
extern "C" const f32 lbl_804C1F5C;

// Extern Functions
extern "C" void fn_801EA6AC(RPSportsLogoModelCallback* pThis) DECOMP_DONT_INLINE;
extern "C" void fn_801EA70C(RPSportsLogoModelCallback* pThis) DECOMP_DONT_INLINE;
extern "C" void fn_801EA76C(RPSportsLogoModelCallback* pThis) DECOMP_DONT_INLINE;

/**
 * @brief Creates the logo model from its resource archive
 *
 * @param pThis Object holding the model
 * @param pArchive Resource archive, or NULL for the common one
 */
static inline RPGrpHandle CreateLogoPart(RPGrpModelResManager* pManager,
                                         RPGrpHandle file,
                                         RPGrpModelResManager::Type type) {
    const char* pName = "logo_model";
    void* pData = pManager->GetPtr(type, file, pName);
    return pManager->CreateData(type, pData, 0);
}

extern "C" void fn_801EA90C(Unk801E7EB4Model* pThis, EGG::Archive* pArchive) {
    if (pArchive == NULL) {
        pArchive = RPSysResourceManager::LoadGameCommonArchive(-1, NULL);
    }

    RPGrpModelResManager* pResMgr = RPGrpModelResManager::GetCurrent();

    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, "G3D/logo_model.brres", NULL);
    RPGrpHandle fileHandle =
        pResMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFile, 0);

    RPGrpHandle mdlHandle =
        CreateLogoPart(pResMgr, fileHandle, RPGrpModelResManager::Type_ResMdl);

    RPGrpHandle chrHandle = CreateLogoPart(
        pResMgr, fileHandle, RPGrpModelResManager::Type_ResAnmChr);

    pThis->mpModel = RPGrpModel::Construct(mdlHandle, 1, 0, 0);

    pThis->mpModel->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Chr, 1);
    pThis->mpModel->GetModelAnm()->Regist(RPGrpModelAnm::Anm_Chr, 0, chrHandle);

    pThis->mpModel->SetDrawScene(pThis->mDrawScene);
}

/**
 * @brief Resets the camera position and the model transform
 */
extern "C" void fn_801EA890(Unk801E7EB4Model* pThis) {
    f32 a = lbl_804C1F50;
    f32 c = lbl_804C1F58;
    f32 b = lbl_804C1F54;

    nw4r::math::VEC3 v(a, a, b);
    pThis->mpCamera->mPosition = v;

    pThis->mOffset.x = a;
    pThis->mOffset.y = a;
    pThis->mOffset.z = a;
    pThis->mScale.x = c;
    pThis->mScale.y = c;
    pThis->mScale.z = c;

    pThis->mpModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_Chr, 0, a);
}

/**
 * @brief Applies the model's transform to its scene object and draws it
 */
extern "C" void fn_801EA7EC(Unk801E7EB4Model* pThis) {
    pThis->mpCamera->CalcMatrix();

    EGG::Matrix34f mtx;
    mtx.makeIdentity();
    mtx._03 = pThis->mOffset.x;
    mtx._13 = pThis->mOffset.y;
    mtx._23 = pThis->mOffset.z;

    nw4r::g3d::ScnObj* pScnObj = pThis->mpModel->GetScnObj();

    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }

    nw4r::math::VEC3& rScale =
        const_cast<nw4r::math::VEC3&>(pThis->mpModel->GetBaseScale());
    rScale.x = pThis->mScale.x;
    rScale.y = pThis->mScale.y;
    rScale.z = pThis->mScale.z;

    pThis->mpModel->UpdateFrame();
    pThis->mpModel->Calc();
    pThis->mpModel->Entry();
}

/**
 * @brief Converts a screen position to world space through the model's view
 *
 * @param rScreenPos Position in screen-space
 */
extern "C" void fn_801EA7CC(Unk801E7EB4Model* pThis, const nw4r::math::VEC2& rScreenPos) {
    RPGrpRenderer::GetCurrent()->GetView(pThis->mViewNo)->GetScreenToWorld(&pThis->mOffset, rScreenPos);
}

/**
 * @brief Runs the third callback of the current entry
 */
extern "C" void fn_801EA76C(RPSportsLogoModelCallback* pThis) DECOMP_DONT_INLINE {
    if (pThis->m20[pThis->m0] != NULL) {
        (pThis->m14->*pThis->m20[pThis->m0])();
    }
}

/**
 * @brief Runs the second callback of the current entry
 */
extern "C" void fn_801EA70C(RPSportsLogoModelCallback* pThis) DECOMP_DONT_INLINE {
    if (pThis->m1C[pThis->m0] != NULL) {
        (pThis->m14->*pThis->m1C[pThis->m0])();
    }
}

/**
 * @brief Runs the first callback of the current entry
 */
extern "C" void fn_801EA6AC(RPSportsLogoModelCallback* pThis) DECOMP_DONT_INLINE {
    if (pThis->m18[pThis->m0] != NULL) {
        (pThis->m14->*pThis->m18[pThis->m0])();
    }
}

/**
 * @brief Tests whether the given entry is the active one
 */
extern "C" bool fn_801EA678(RPSportsLogoModelCallback* pThis, s32 entry) {
    bool result = false;

    if (entry == pThis->m0) {
        if (entry == pThis->m8 || pThis->m10 == 0) {
            result = true;
        }
    }

    return result;
}

/**
 * @brief Initializes the callback lists
 *
 * @param pThis Object
 * @param pTarget Member function target
 * @param count Number of entries
 */
extern "C" RPSportsLogoModelCallback* fn_801EA598(RPSportsLogoModelCallback* pThis,
                                                  RPSportsLogoModelCallback* pTarget, u32 count) {
    pThis->m24 = count;
    pThis->m14 = pTarget;
    pThis->m18 = new Callback[pThis->m24];
    pThis->m1C = new Callback[pThis->m24];
    pThis->m20 = new Callback[pThis->m24];

    for (s32 i = 0; i < pThis->m24; i++) {
        pThis->m18[i] = NULL;
        pThis->m1C[i] = NULL;
        pThis->m20[i] = NULL;
    }

    return pThis;
}

/**
 * @brief Stores a pair of entries at the given index
 */
extern "C" void fn_801EA554(RPSportsLogoModelCallback* pThis, const Callback& rA, const Callback& rB, u32 index) {
    pThis->m18[index] = rA;
    pThis->m1C[index] = rB;
}

/**
 * @brief Resets the list to a single entry
 *
 * @param entry Index of the entry to play
 */
extern "C" void fn_801EA530(RPSportsLogoModelCallback* pThis, s32 entry) {
    pThis->m4 = entry;
    pThis->m0 = entry;
    pThis->m8 = entry;
    pThis->m10 = 1;
    pThis->m11 = 0;
    pThis->mC = 0;
}

/**
 * @brief Sets the current entry and flags the lists dirty
 *
 * @param entry Index of the entry to play
 */
extern "C" void fn_801EA51C(RPSportsLogoModelCallback* pThis, s32 entry) {
    pThis->m8 = entry;
    pThis->m10 = 1;
    pThis->m11 = 1;
}

/**
 * @brief Advances the list state and runs the current callback
 */
extern "C" void fn_801EA490(RPSportsLogoModelCallback* pThis) {
    if (pThis->m10 != 0) {
        if (pThis->m11 != 0) {
            fn_801EA76C(pThis);
        }

        pThis->m4 = pThis->m0;
        pThis->m0 = pThis->m8;
        pThis->m10 = 0;
        pThis->mC = 0;
        fn_801EA6AC(pThis);
    }

    fn_801EA70C(pThis);

    if (pThis->mC < 0x7FFFFFFF) {
        pThis->mC++;
    }
}

/**
 * @brief Resets a player-select record to the defaults fn_801E9658 copies
 */
extern "C" Unk801D46A0Info* fn_801EA458(Unk801D46A0Info* pInfo) {
    pInfo->mPlayerNum = 0;
    for (s32 i = 0; i < 4; i++) {
        pInfo->mEntries[i] = 0;
        pInfo->mChannels[i] = -1;
    }
    pInfo->mUnk24 = -1;
    pInfo->mUnk28 = 0;
    return pInfo;
}

extern "C" const f32 lbl_804C1F50 = 0.0f;
extern "C" const f32 lbl_804C1F54 = 65.0f;
extern "C" const f32 lbl_804C1F58 = 13.0f;
// Read by the neighbouring unit (RPSportsLytPlayAdvice), which the split gives this file's pool
extern "C" const f32 lbl_804C1F5C = 100000.0f;
