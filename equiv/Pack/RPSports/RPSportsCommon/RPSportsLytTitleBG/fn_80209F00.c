// Behaviour-equivalent tier: the title background's model resource load, as the unit's own C writes it.
#include <types.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

// Declarations of data defined in this unit
extern "C" char lbl_8038A5A8[];

// Declarations of functions defined in other units
extern "C" void fn_801BE3CC(void* pObj, u16 id, const char* pName, s32 arg3,
                            s32 arg4, s32 arg5, s32 arg6);

/**
 * @brief Title background object used by fn_80209F00
 */
struct Unk80209F00_Obj {
    u8 pad_00[0x4];       // at 0x0
    RPGrpModel* pModel;   // at 0x4
};

/**
 * @brief Loads the title background's model resources
 *
 * @param pObj Title background object
 */
extern "C" void fn_80209F00(Unk80209F00_Obj* pObj) {
    void* pFile = RPUtlGameResourceMgr::instance()->getFile(lbl_8038A5A8, 1);
    RPGrpHandle handle = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile, 0);

    fn_801BE3CC(pObj, handle, lbl_8038A5A8 + 0x18, 1, -1, 0, 0);

    RPGrpModelAnm* pAnm = pObj->pModel->GetModelAnm();

    pAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 2);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Chr, 0, handle,
                            lbl_8038A5A8 + 0x18);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Chr, 1, handle,
                            lbl_8038A5A8 + 0x26);

    pAnm->CreateBuffer(RPGrpModelAnm::Anm_Clr, 2);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Clr, 0, handle,
                            lbl_8038A5A8 + 0x18);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Clr, 1, handle,
                            lbl_8038A5A8 + 0x26);

    pAnm->CreateBuffer(RPGrpModelAnm::Anm_TexSrt, 2);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_TexSrt, 0, handle,
                            lbl_8038A5A8 + 0x18);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_TexSrt, 1, handle,
                            lbl_8038A5A8 + 0x26);

    pAnm->CreateBuffer(RPGrpModelAnm::Anm_TexPat, 2);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_TexPat, 0, handle,
                            lbl_8038A5A8 + 0x18);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_TexPat, 1, handle,
                            lbl_8038A5A8 + 0x26);
}
