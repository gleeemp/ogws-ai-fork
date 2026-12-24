// Behaviour-equivalent tier: creates the pin's two models and animation
// buffers, registers the joint callback and stores the animation length,
// written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjPin.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>

// Declarations of functions defined in other units
extern "C" void fn_80290778(RPGolMapObjBase* pObj, void* pArg1, void* pArg2,
                            u16 model, const char* pName, int mode, u32 arg7,
                            u32 arg8, u32 arg9, u32 arg10);
extern "C" void fn_80290588(RPGolMapObjBase* pObj, u16 model, u32 anm,
                            const char* pName, u32 flag);

// Model and joint resources of the pin
extern "C" const char* lbl_804BE860;
extern "C" const char* lbl_804BE864;
extern "C" const char* lbl_804BE868;
extern "C" const char* lbl_803C7F50[];
extern "C" char lbl_8038EA80[];

/**
 * @brief Sets up the pin's models, callback joints and animations
 *
 * @param pObj Pin object
 * @param pArg1 First registration parameter
 * @param pArg2 Second registration parameter
 */
extern "C" void fn_802AE6C0(RPGolMapObjPin* pObj, void* pArg1, void* pArg2) {
    RPGrpHandle model = RPGolResourceManager::createModel(
        lbl_804BE860, RPGolResourceManager::EArchive_GameCommon);

    fn_80290778(pObj, pArg1, pArg2, model, lbl_804BE864, 0, 0, 1, 0x7000, 0);
    fn_80290588(pObj, model, RPGrpModelAnm::Anm_Clr, lbl_804BE864, 1);
    fn_80290588(pObj, model, RPGrpModelAnm::Anm_Shp, lbl_804BE864, 1);

    pObj->mpModel->unkC |= 0x10;

    RPGrpModel* pModel = pObj->mpModel;
    pModel->CreateBoundingInfo(1);
    pModel->SetCallback(pObj);

    pObj->mUnk5E = pModel->GetJointIndex(lbl_8038EA80 + 0x47);
    u16 joint = pModel->GetJointIndex(lbl_8038EA80 + 0x51);
    pObj->mUnk60 = joint;
    if (joint < pObj->mUnk5E) {
        u16 oldJoint = pObj->mUnk5E;
        pObj->mUnk5E = joint;
        pObj->mUnk60 = oldJoint;
    }

    RPGrpModelAnm* pAnm = pObj->mpModel->GetModelAnm();
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 3);
    for (u8 i = 0; i < 3; i++) {
        pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Chr, i, model,
                                lbl_803C7F50[i]);
        pAnm->Start(RPGrpModelAnm::Anm_Chr, i, 0.0f);
        pAnm->SetBlendAnm(RPGrpModelAnm::Anm_Chr, i, i);
        pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, i, 1.0f);
        pAnm->SetBlendWeight(RPGrpModelAnm::Anm_Chr, i, 1.0f, 0);
    }

    fn_80290778(&pObj->mNode, pArg1, pArg2, model, lbl_804BE868, 0, 0, 1, 0, 0);
    fn_80290588(&pObj->mNode, model, RPGrpModelAnm::Anm_Clr, lbl_804BE868, 1);

    pObj->mNode.mpModel->unkC |= 0x10;

    pObj->mUnk58 =
        (f32)pObj->mpModel->GetModelAnm()->GetNumFrame(RPGrpModelAnm::Anm_Clr, 0) -
        1.0f;
}
