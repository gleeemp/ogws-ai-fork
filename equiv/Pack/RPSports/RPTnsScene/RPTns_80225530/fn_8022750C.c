// Behaviour-equivalent tier: the trial's loader. It loads the kokeshi and
// takes its three models into the scene's nodes, makes their bounding
// spheres, looks up the two joint indices, loads the trial's resource file
// and registers its 22 animations on the body model, copies the two mode
// words into the models, and builds the two trial effects.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80225530.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

extern "C" void fn_8021DAC4(u8* p, u16 frames, RPGrpModel* pModel1,
                            RPGrpModel* pModel2);
extern "C" char lbl_8038B4A0[];        // joint name table
extern "C" const char* lbl_803C4150[]; // animation name table
extern "C" const char* lbl_804BDDE0;   // trial model archive
extern "C" const char* lbl_804C26F0;   // first effect name
extern "C" const char* lbl_804C26F4;   // second effect name
extern Unk804BF768* lbl_804BF768;

/**
 * @brief Vtable view of the animation object at its vptr (0x68)
 *
 * The slot at 0x10 is RegistFromResFile, which retail calls with a fifth
 * (zero) argument; no declaration in RPGrpModelAnm takes it.
 */
class RPGrpModelAnmG3DVt {
public:
    u8 pad_00[0x68]; // at 0x0

    virtual void Configure(); // at 0x8
    virtual void Regist();    // at 0xC
    virtual void RegistFromResFile(s32 anm, u16 idx, u32 handle,
                                   const char* pName, u32 flags); // at 0x10
};

/**
 * @brief Loads the models, the animation and the effects of the trial
 *
 * @param pObj Object
 */
extern "C" void fn_8022750C(Unk803C4230* pObj) {
    RPGrpModelResManager* pModelResMgr = RPGrpModelResManager::GetCurrent();

    if (pObj->mpKokeshi != NULL) {
        pObj->mpKokeshi->LoadResource();

        pObj->mpUnk4C->mpModel = pObj->mpKokeshi->GetNigaoeModel();
        pObj->mpUnk50->mpModel = pObj->mpKokeshi->GetBodyModel();
        pObj->mpUnk54->mpModel = pObj->mpKokeshi->GetLeftHandModel();

        pObj->mpKokeshi->ApplyLightTexture(0);
    }

    pObj->mpUnk4C->mpModel->CreateBoundingInfo(RPGrpModel::BoundOption_Sphere);
    pObj->mpUnk50->mpModel->CreateBoundingInfo(RPGrpModel::BoundOption_Sphere);
    pObj->mpUnk54->mpModel->CreateBoundingInfo(RPGrpModel::BoundOption_Sphere);

    pObj->mJointIndex0 =
        pObj->mpUnk50->mpModel->GetJointIndex(lbl_8038B4A0 + 0x143);
    pObj->mJointIndex1 =
        pObj->mpUnk50->mpModel->GetJointIndex(lbl_8038B4A0 + 0x14B);

    void* pBinary = RPUtlGameResourceMgr::instance()->getFile(lbl_804BDDE0, 0);
    RPGrpHandle handle = pModelResMgr->CreateData(
        RPGrpModelResManager::Type_ResFile, pBinary, 0);

    RPGrpModelAnm* pModelAnm = pObj->mpUnk50->mpModel->GetModelAnm();
    pModelAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 0x16);

    for (s32 i = 0x16 - 1; i >= 0; i--) {
        ((RPGrpModelAnmG3DVt*)pModelAnm)
            ->RegistFromResFile(RPGrpModelAnm::Anm_Chr, i, handle,
                                lbl_803C4150[i], 0);
    }

    pModelAnm->SetEnableQuaternionBlend(true);

    void* pModeObj = lbl_804BF768->mpUnk2C;
    if (*(s32*)((u8*)pObj->mpUnk04 + 0x24) == 0) {
        fn_8021DAC4((u8*)pObj->mpUnk04, *(u16*)((u8*)pModeObj + 4),
                    pObj->mpUnk50->mpModel, pObj->mpUnk4C->mpModel);
    }

    // The two mode words of the base object, stored into the body and
    // nigaoe models at 0x38: RPGrpModel names no member there.
    *(s32*)((u8*)pObj->mpUnk50->mpModel + 0x38) =
        *(s32*)((u8*)pObj->mpUnk04 + 0x24);
    *(s32*)((u8*)pObj->mpUnk4C->mpModel + 0x38) =
        *(s32*)((u8*)pObj->mpUnk04 + 0x28);

    const char* pEffectNames[2] = {lbl_804C26F0, lbl_804C26F4};
    for (s32 i = 1; i >= 0; i--) {
        pObj->mpEffects[i] = new RPSysEffect(pEffectNames[i], 0, 0);
    }
}
