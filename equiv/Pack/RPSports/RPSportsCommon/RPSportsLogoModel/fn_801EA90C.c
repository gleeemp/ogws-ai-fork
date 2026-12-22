// Behaviour-equivalent tier: loads the logo's model and its character animation from the common archive and
// builds them into the object's model. The object has no unit header, so it is laid out here at the offsets the
// original stores to and reads.
#include <types.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

//! The unit's resource name table: the archive subfile, then the subfile names
extern "C" char lbl_80387438[];

//! Signature of RPGrpModelAnm's Regist slot, with the fourth argument retail
//! passes (r7 = 0) that the declaration in RPGrpModelAnm.h does not name
typedef void (*RegistFn)(RPGrpModelAnm* pThis, RPGrpModelAnm::Anm anm, u16 idx,
                         RPGrpHandle handle, u32 unk);

/**
 * @brief Logo model object with the view, the model and the flag it passes to it
 * @details The unit keeps this object as raw offsets only; the members are what the unit's other functions use.
 */
typedef struct LogoModel {
    u8 pad0[0x5];         // at 0x0
    u8 mScene;            // at 0x5
    u8 pad6[0x2];         // at 0x6
    RPGrpModel* pModel;   // at 0x8
    RPGrpCamera* pCamera; // at 0xC
} LogoModel;

/**
 * @brief Creates the object's model and its character animation
 */
extern "C" void fn_801EA90C(LogoModel* pThis, EGG::Archive* pArchive) {
    if (pArchive == NULL) {
        pArchive = RPSysResourceManager::LoadGameCommonArchive(-1, NULL);
    }

    RPGrpModelResManager* pMgr = RPGrpModelResManager::GetCurrent();
    void* pFile =
        RPSysResourceManager::GetFileFromArchive(pArchive, lbl_80387438, NULL);
    RPGrpHandle resFile =
        pMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFile, 0);

    void* pData = pMgr->GetPtr(RPGrpModelResManager::Type_ResMdl, resFile,
                               lbl_80387438 + 0x15);
    RPGrpHandle resMdl =
        pMgr->CreateData(RPGrpModelResManager::Type_ResMdl, pData, 0);

    pData = pMgr->GetPtr(RPGrpModelResManager::Type_ResAnmChr, resFile,
                         lbl_80387438 + 0x15);
    RPGrpHandle resAnmChr =
        pMgr->CreateData(RPGrpModelResManager::Type_ResAnmChr, pData, 0);

    pThis->pModel = RPGrpModel::Construct(resMdl, 1, 0, 0);

    RPGrpModelAnm* pAnm = pThis->pModel->GetModelAnm();
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 1);
    // Retail registers through the animation object's vtable, slot 0xC.
    void** pVtbl = *(void***)((u8*)pAnm + 0x68);
    RegistFn regist = (RegistFn)pVtbl[3];

    regist(pAnm, RPGrpModelAnm::Anm_Chr, 0, resAnmChr, 0);

    pThis->pModel->SetDrawScene(pThis->mScene);
}
