#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8024846C.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

//! Child widget at +0x44 and +0x48 of the scene object, as fn_80249740 reads it
//!
//! fabricated: name and body; the fields are the ones the function reads.
struct Unk80249740Child {
    u8 pad00[0x4];         // at 0x0
    RPGrpModel* mpModel;   // at 0x4
};

//! The animation slot retail passes as 2 (RPGrpModelAnm's Anm_TexPat in the header enum)
static const RPGrpModelAnm::Anm kAnmSlot = (RPGrpModelAnm::Anm)2;

extern "C" char lbl_8038C608[];
extern "C" const f32 lbl_804C30D8;
extern "C" const f32 lbl_804C30DC;

extern "C" void fn_801BE3CC(void* pObj, u32 handle, const char* pName, u32 viewNo,
                            s32 typeOption, u32 bufferOption, u32 arg7);

/**
 * @brief Creates the scene's three models and starts the first one's animation
 */
extern "C" void fn_80249740(Unk803C4E7C* pObj) {
    RPUtlGameResourceMgr* pRes = RPUtlGameResourceMgr::instance();
    RPGrpModelResManager* pMgr = RPGrpModelResManager::GetCurrent();

    void* pFile = pRes->getFile(lbl_8038C608, 0);
    u16 handle = (u16)pMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFile, 0);

    fn_801BE3CC(pObj, handle, lbl_8038C608 + 0x15, 2, -1, 0, 3);

    RPGrpModel* pModel = *reinterpret_cast<RPGrpModel**>(pObj->unk04);
    RPGrpModelAnm* pAnm = pModel->GetModelAnm();
    pAnm->CreateBuffer(kAnmSlot, 1);
    pAnm->RegistFromResFile(kAnmSlot, 0, handle, lbl_8038C608 + 0x15);
    pAnm->Start(kAnmSlot, 0, lbl_804C30D8);
    pAnm->SetUpdateRate(kAnmSlot, 0, lbl_804C30D8);
    pAnm->SetFrame(kAnmSlot, 0, lbl_804C30DC);

    pFile = pRes->getFile(lbl_8038C608 + 0x20, 0);
    handle = (u16)pMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFile, 0);

    Unk80249740Child* pChild = reinterpret_cast<Unk80249740Child*>(pObj->mpPane44);
    fn_801BE3CC(pChild, handle, lbl_8038C608 + 0x37, 2, -1, 0, 0);
    pChild->mpModel->CreateBoundingInfo(1);

    pFile = pRes->getFile(lbl_8038C608 + 0x44, 0);
    handle = (u16)pMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFile, 0);

    pChild = reinterpret_cast<Unk80249740Child*>(pObj->mpText48);
    fn_801BE3CC(pChild, handle, lbl_8038C608 + 0x5A, 2, -1, 0, 0x100);
}
