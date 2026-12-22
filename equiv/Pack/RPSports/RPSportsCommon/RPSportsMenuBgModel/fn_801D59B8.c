#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsMenuBgModel.h>

#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>

#include <egg/gfxe.h>

// Declarations of data defined in this unit
extern "C" char lbl_803847A0[];

/**
 * @brief Signature of RPGrpModelAnm's Regist slot, with the fourth argument
 * retail passes (r7 = 0) that the declaration in RPGrpModelAnm.h does not name
 */
typedef void (*RegistFn)(RPGrpModelAnm* pThis, RPGrpModelAnm::Anm anm, u16 idx,
                         RPGrpHandle handle, u32 unk);

extern "C" void fn_801D59B8(RPSportsMenuBgModel* pObj, EGG::Archive* pArchive) {
    if (pArchive == NULL) {
        pArchive = RPSysResourceManager::LoadGameCommonArchive(-1, NULL);
    }

    RPGrpModelResManager* pMgr = RPGrpModelResManager::GetCurrent();
    void* pFile = RPSysResourceManager::GetFileFromArchive(pArchive, lbl_803847A0,
                                                           NULL);
    RPGrpHandle resFile =
        pMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFile, 0);

    void* pData = pMgr->GetPtr(RPGrpModelResManager::Type_ResMdl, resFile,
                               lbl_803847A0 + 0x18);
    RPGrpHandle resMdl =
        pMgr->CreateData(RPGrpModelResManager::Type_ResMdl, pData, 0);

    pData = pMgr->GetPtr(RPGrpModelResManager::Type_ResAnmChr, resFile,
                         lbl_803847A0 + 0x18);
    RPGrpHandle resAnmChr =
        pMgr->CreateData(RPGrpModelResManager::Type_ResAnmChr, pData, 0);

    pData = pMgr->GetPtr(RPGrpModelResManager::Type_ResAnmTexSrt, resFile,
                         lbl_803847A0 + 0x18);
    RPGrpHandle resAnmTexSrt =
        pMgr->CreateData(RPGrpModelResManager::Type_ResAnmTexSrt, pData, 0);

    pData = pMgr->GetPtr(RPGrpModelResManager::Type_ResAnmClr, resFile,
                         lbl_803847A0 + 0x18);
    RPGrpHandle resAnmClr =
        pMgr->CreateData(RPGrpModelResManager::Type_ResAnmClr, pData, 0);

    pObj->mpModel = RPGrpModel::Construct(resMdl, 1, 0, 0);

    pObj->mpModel->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Chr, 1);
    pObj->mpModel->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_TexSrt, 1);
    pObj->mpModel->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Clr, 1);

    // Regist is dispatched through the vtable pointer at 0x68 of the animation
    // object, slot 0xC, with the object itself as `this`.
    RPGrpModelAnm* pAnm = pObj->mpModel->GetModelAnm();
    void** pVtbl = *(void***)((u8*)pAnm + 0x68);
    RegistFn regist = (RegistFn)pVtbl[3];

    regist(pAnm, RPGrpModelAnm::Anm_Chr, 0, resAnmChr, 0);
    regist(pAnm, RPGrpModelAnm::Anm_TexSrt, 0, resAnmTexSrt, 0);
    regist(pAnm, RPGrpModelAnm::Anm_Clr, 0, resAnmClr, 0);

    pObj->mpModel->SetDrawScene(pObj->mScene);
}
