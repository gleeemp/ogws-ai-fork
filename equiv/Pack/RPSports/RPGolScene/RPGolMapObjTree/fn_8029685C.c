#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjTree.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>
#include <Pack/RPUtility/RPUtlMapData.h>

#include <nw4r/g3d.h>
#include <nw4r/math.h>

extern "C" void* lbl_804BF918;
extern "C" const u8 lbl_804C3F75;
extern "C" const f32 lbl_804C400C;

extern "C" char* fn_802AAD34(void* pManager, int index, const char* pFormat,
                            ...);
extern "C" void fn_80290588(RPGolMapObjBase* pObj, u16 model, u32 anm,
                           const char* pName, u32 flag);
extern "C" void fn_80290778(RPGolMapObjBase* pObj, void* pArg1, u32 arg2,
                           u16 model, const char* pName, int mode, u32 arg7,
                           u32 arg8, u32 arg9, u32 arg10);

/**
 * @brief Builds the object's three models and applies its placement data
 *
 * @param pObj Tree object
 * @param pData Map data entry
 * @param arg2 Index of the entry
 * @param arg3 Tree model kind
 */
extern "C" void fn_8029685C(RPGolMapObjTree* pObj, RPUtlMapDataEntry* pData,
                           u32 arg2, s32 arg3) {
    const char* pModelName =
        fn_802AAD34(lbl_804BF918, 0, "G3D/glf_tree%d.brres", arg3);
    const char* pAnmName = fn_802AAD34(lbl_804BF918, 1, "glf_tree%d", arg3);

    RPGolMapObjBase* pModel1 = new RPGolMapObjBase();
    RPGrpHandle model1 = RPGolResourceManager::createModel(
        pModelName, RPGolResourceManager::EArchive_GameCommon);

    fn_80290778(pModel1, pData, arg2, model1, pAnmName, 0, 0, 1, 0x204, 0);
    pModel1->mpModel->unk3 = lbl_804C3F75;

    if (RPGrpModelResManager::GetCurrent()
            ->GetData<RPGrpModelResManager::Type_ResAnmChr>(model1, pAnmName)
            .IsValid()) {
        fn_80290588(pModel1, model1, 0, pAnmName, 1);
    }

    if (RPGrpModelResManager::GetCurrent()
            ->GetData<RPGrpModelResManager::Type_ResAnmTexSrt>(model1,
                                                               pAnmName)
            .IsValid()) {
        fn_80290588(pModel1, model1, 3, pAnmName, 1);
    }

    pObj->mpUnk1C = pModel1;

    const char* pAnmName2 =
        fn_802AAD34(lbl_804BF918, 1, "glf_tree%d_LOD", arg3);

    RPGolMapObjBase* pModel2 = new RPGolMapObjBase();
    RPGrpHandle model2 = RPGolResourceManager::createModel(
        pModelName, RPGolResourceManager::EArchive_GameCommon);

    fn_80290778(pModel2, pData, arg2, model2, pAnmName2, 0, 0, 1, 0, 0);
    pModel2->mpModel->unk3 = lbl_804C3F75;
    pObj->mpUnk20 = pModel2;
    pObj->mUnk18 = arg3;

    RPGrpHandle model3 = RPGolResourceManager::createModel(
        pModelName, RPGolResourceManager::EArchive_GameCommon);
    const char* pName3 = fn_802AAD34(lbl_804BF918, 1, "glf_tree%d_sh", arg3);

    nw4r::g3d::ResMdl mdl =
        RPGrpModelResManager::GetCurrent()
            ->GetData<RPGrpModelResManager::Type_ResMdl>(model3, pName3);
    nw4r::g3d::ResTev tev = mdl.GetResMat(0).GetResTev();

    if (arg3 == 1) {
        tev.GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXA, GX_CC_ONE,
                            GX_CC_ZERO);
    } else {
        tev.GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXA, GX_CC_A0,
                            GX_CC_ZERO);
    }
    tev.DCStore(false);

    const char* pName4 = fn_802AAD34(lbl_804BF918, 1, "glf_tree%d_sh", arg3);

    RPGolMapObjBase* pModel3 = new RPGolMapObjBase();
    fn_80290778(pModel3, pData, arg2,
                RPGolResourceManager::createModel(
                    pModelName, RPGolResourceManager::EArchive_GameCommon),
                pName4, 0, 0, 1, 0, 0);
    pModel3->mpModel->unk3 = lbl_804C3F75;
    pObj->mpUnk28 = pModel3;
    pModel3->mpModel->CreateBoundingInfo(1);

    nw4r::math::VEC3 pos = pData->mPos;
    pObj->mPos = pos;

    nw4r::math::VEC3 scale = pData->mScale;
    pObj->mUnk3C = scale;

    if (pObj->mUnk18 == 1) {
        pObj->mUnk04 = 6.0f;
        pObj->mUnk08 = 60.0f;
        pObj->mUnk0C = lbl_804C400C;
        pObj->mUnk10 = 48.0f;
        pObj->mUnk14 = 48.0f;
    } else {
        pObj->mUnk04 = 4.4f;
        pObj->mUnk08 = 70.0f;
        pObj->mUnk0C = 40.0f;
        pObj->mUnk10 = 30.0f;
        pObj->mUnk14 = 130.0f;
    }
}
