#include <types.h>

#include <Pack/RPGraphics/RPGrpCamera.h>

#include <Pack/RPGraphics/RPGrpModel.h>

#include <Pack/RPGraphics/RPGrpModelAnm.h>

#include <Pack/RPGraphics/RPGrpModelManager.h>

#include <Pack/RPGraphics/RPGrpRenderer.h>

#include <Pack/RPGraphics/RPGrpScreen.h>

#include <Pack/RPGraphics/RPGrpView.h>

#include <Pack/RPSystem.h>

#include <Pack/RPKernel.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

#include <Pack/RPUtility/RPUtlRandom.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsPackTitleScene/RPSportsPackTitleScene.h>

#include <Pack/RPSports/RPSportsCommon/Unk8020A110.h>

//! Resource file of the title background and the name of its two animations
extern "C" const char lbl_8038A5A8[0x38] = "G3D/sp_titleBG_00.brres\0"
                                            "sp_titleBG_00\0"
                                            "sp_titleBG_01";

extern "C" void fn_801BE3CC(void* pObj, u16 id, const char* pName, s32 arg3,
                            s32 arg4, s32 arg5, s32 arg6);

/**
 * @brief Middle object for fn_80209A58
 */
struct Unk80209A58_Mid {
    u8 pad_00[0x2C];              // at 0x0
    RPGrpModelAnm* pInner;        // at 0x2C
};

/**
 * @brief Object tested by fn_80209A58
 */
struct Unk80209A58_Outer {
    u8 pad_00[0x4];   // at 0x0
    Unk80209A58_Mid* pMid; // at 0x4
    u8 pad_08[0x3C];  // at 0x8
    u32 field_0x44;   // at 0x44
};

/**
 * @brief Animation interface reached through the title background
 * @details Its virtual slots are the model animation operations observed at
 * the call sites; the vptr sits after the unknown 0x68-byte prefix.
 */
class Unk80209ABC_Inner {
public:
    u8 pad_00[0x68]; // at 0x0

    virtual void Configure(); // at 0x8
    virtual void Regist(s32 anm, u16 idx, u32 handle); // at 0xC
    virtual void RegistFromResFile(s32 anm, u16 idx, u32 handle,
                                   const char* pName); // at 0x10
    virtual void RegistFromResFile(s32 anm, u16 idx, u32 handle,
                                   u32 id); // at 0x14
    virtual s16 SetBlendAnm(s32 anm, u8 arg, u16 idx); // at 0x18
    virtual s16 RemoveBlendAnm(s32 anm, u8, u8); // at 0x1C
    virtual void SetBlendWeight(s32 anm, u8, f32 weight, u8); // at 0x20
    virtual s16 GetBlendAnm(s32, u8, u8); // at 0x24
    virtual f32 GetBlendWeight(s32, u8, u8); // at 0x28
    virtual void ReBindChrAnmNode(u16, u16, s32); // at 0x2C
    virtual void ReleaseChrAnmNode(u16, u16, s32); // at 0x30
    virtual bool StartNoBlend(s32 anm, u16 idx, f32 frame = 0.0f); // at 0x34
    virtual bool StartBlend(s32 anm, u16 idx, f32 weight = 0.0f,
                            f32 frame = 0.0f); // at 0x38
    virtual bool Cancel(s32 anm, u16 idx); // at 0x3C
    virtual bool Start(s32 anm, u16 idx, f32 frame = 0.0f); // at 0x40
    virtual f32 VF_0x44(); // at 0x44
    virtual f32 VF_0x48(); // at 0x48
    virtual s32 GetNumFrame(s32 anm, u16 idx) const; // at 0x4C
    virtual s32 GetAnmPlayPolicy(s32 anm, u16 idx) const; // at 0x50
    virtual void SetFrame(s32 anm, u16 idx, f32 frame); // at 0x54
    virtual f32 GetFrame(s32 anm, u16 idx) const; // at 0x58
    virtual void SetUpdateRate(s32 anm, u16 idx, f32 rate); // at 0x5C
};

/**
 * @brief Middle object of the title background
 */
struct Unk80209ABC_Mid {
    u8 pad_00[0x2C];               // at 0x0
    Unk80209ABC_Inner* pInner;     // at 0x2C
};

/**
 * @brief Title background object
 */
struct Unk80209ABC_Obj {
    u8 pad_00[0x4];                // at 0x0
    Unk80209ABC_Mid* pMid;         // at 0x4
    u8 pad_08[0x3C];               // at 0x8
    s32 field_0x44;                // at 0x44
};

//! Small-data constants

// Declarations of functions defined in other units
extern "C" void fn_801BE340(void* pObj);
extern "C" void fn_801BE348(void* pObj);

/**
 * @brief Title background object used by fn_80209F00
 */
struct Unk80209F00_Obj {
    char unk0[0x4 - 0x0]; // at 0x0
    RPGrpModel* pModel;   // at 0x4
};

/**
 * @brief Destructor
 */
Unk8020A110::~Unk8020A110() {}

/**
 * @brief Constructor
 */
Unk8020A110::Unk8020A110() {}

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

/**
 * @brief Resets the title background's animations
 *
 * @param pObj Title background object
 */
extern "C" void fn_80209D50(Unk80209ABC_Obj* pObj) {
    Unk80209ABC_Inner* pInner = pObj->pMid->pInner;

    pInner->Cancel(0, 1);
    pInner->Cancel(1, 1);
    pInner->Cancel(3, 1);
    pInner->Cancel(2, 1);

    pInner->Start(0, 0, 0.0f);
    pInner->Start(1, 0, 0.0f);
    pInner->Start(3, 0, 0.0f);
    pInner->Start(2, 0, 0.0f);

    pInner->SetUpdateRate(0, 0, 0.0f);
    pInner->SetUpdateRate(1, 0, 0.0f);
    pInner->SetUpdateRate(3, 0, 0.0f);
    pInner->SetUpdateRate(2, 0, 0.0f);

    pObj->field_0x44 = 0;
}

/**
 * @brief Updates the title background's animation state
 *
 * @param pObj Title background object
 */
extern "C" void fn_80209BE8(Unk80209ABC_Obj* pObj) {
    switch (pObj->field_0x44) {
    case 0: {
        Unk80209ABC_Inner* pInner = pObj->pMid->pInner;
        f32 frame = pInner->GetFrame(0, 0);
        if (frame >= (f32)pInner->GetNumFrame(0, 0)) {
            pObj->field_0x44 = 1;

            Unk80209ABC_Inner* pStart = pObj->pMid->pInner;
            pStart->Start(0, 1, 0.0f);
            pStart->Start(1, 1, 0.0f);
            pStart->Start(3, 1, 0.0f);
            pStart->Start(2, 1, 0.0f);
        }
        break;
    }
    case 1:
    default:
        break;
    }

    fn_801BE348(pObj);
    fn_801BE340(pObj);
}

/**
 * @brief Starts the title background's animations
 *
 * @param pObj Title background object
 */
extern "C" void fn_80209ABC(Unk80209ABC_Obj* pObj) {
    Unk80209ABC_Inner* pInner = pObj->pMid->pInner;

    pInner->Start(0, 0, 0.0f);
    pInner->Start(1, 0, 0.0f);
    pInner->Start(3, 0, 0.0f);
    pInner->Start(2, 0, 0.0f);

    pInner->SetUpdateRate(0, 0, 1.0f);
    pInner->SetUpdateRate(1, 0, 1.0f);
    pInner->SetUpdateRate(3, 0, 1.0f);
    pInner->SetUpdateRate(2, 0, 1.0f);
}

/**
 * @brief Tests the callback result against a threshold
 */
extern "C" bool fn_80209A58(Unk80209A58_Outer* pObj) {
    if (pObj->field_0x44 != 0) {
        return true;
    }

    return pObj->pMid->pInner->GetFrame(RPGrpModelAnm::Anm_Chr, 0) >= 49.0f;
}
