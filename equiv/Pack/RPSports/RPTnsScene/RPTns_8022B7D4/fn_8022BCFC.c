#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023A7D4.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

// Behaviour-equivalent tier: the middle-database node binds its avatar's
// face and body models, registers both character animations and starts one
// at a random frame.

extern "C" char lbl_8038B5F8[];
extern "C" const char* lbl_804C2878;
extern "C" const char* lbl_804C287C;
extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;

extern "C" void fn_8022BCFC(Unk803C4358* pObj) {
    pObj->mpKokeshi->LoadResource();

    pObj->mpUnk08->mpModel = pObj->mpKokeshi->GetNigaoeModel();
    pObj->mpUnk0C->mpModel = pObj->mpKokeshi->GetBodyModel();

    pObj->mpKokeshi->ApplyLightTexture(0);

    const char* names[2] = {lbl_804C2878, lbl_804C287C};

    RPGrpModelResManager* pModelResMgr = RPGrpModelResManager::GetCurrent();
    void* pFile =
        RPUtlGameResourceMgr::instance()->getFile(lbl_8038B5F8 + 0x1A, 0);
    RPGrpHandle handle = pModelResMgr->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile);

    RPGrpModelAnm* pAnm = pObj->mpUnk0C->mpModel->GetModelAnm();
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 2);
    for (s32 i = 1; i >= 0; i--) {
        pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Chr, i, handle, names[i]);
    }

    pAnm = pObj->mpUnk0C->mpModel->GetModelAnm();
    s32 numFrame = pAnm->GetNumFrame(RPGrpModelAnm::Anm_Chr, 0);

    // LCG for the starting frame, in the unit's shared state
    lbl_804BF678 = lbl_804BF678 * 0x41C64E6D + 0x3039;
    if (lbl_804BF67C & 1) {
        lbl_804BF67C ^= 0x11020;
    }
    lbl_804BF67C >>= 1;

    u32 bits = lbl_804BF678 ^ lbl_804BF67C;
    f32 t = (f32)((bits >> 1) & 0x7FFF) / 32767.0f;

    pAnm->Start(RPGrpModelAnm::Anm_Chr, 0, (f32)numFrame * t);
}
