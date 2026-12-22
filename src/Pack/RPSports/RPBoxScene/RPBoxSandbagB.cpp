#include <Pack/RPSports/RPBoxScene.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPGraphics/RPGrpShadowTexture.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>
#include <Pack/RPSports/RPBoxScene/RPBoxGlovePriv.h>

extern "C" {
// Data left in the retail binary, not yet reproduced from source
extern char lbl_80390F48[];
extern const char* lbl_803C98A0[2][3];
extern const char* lbl_803C98B8[6];
extern u16 lbl_804A9948[8];

extern f32 lbl_804BDC30; // step of the frame counters

extern RPBoxBallModelList* lbl_804BF6B8;

// Extern Functions
extern void* fn_802CA8D0(const char* pName);
extern void fn_801C116C(void* pObj, nw4r::math::MTX34* pMtx);
extern void fn_802ED6C0(void* pObj, s32 arg1, s32 arg2);
}

/**
 * @brief Rigid body manager at 0x88 of the sandbag object
 *
 * TODO(fork): placeholder name; the same interface is the one of
 * Unk801C0D90Cam in RPBox_803001EC.h (vtable pointer at 0xE4).
 */
class Unk802F85E8RigidMgr {
public:
    f32 m0;                 // at 0x0
    u8 unk04[0x90 - 0x4];    // at 0x4
    f32 m90;                // at 0x90
    u8 unk94[0xE4 - 0x94];   // at 0x94

    virtual void vf00();                          // at 0x8
    virtual void vf01();                          // at 0xC
    virtual void vf02();                          // at 0x10
    virtual void vf03();                          // at 0x14
    virtual void GetBodyMtx(nw4r::math::MTX34* pMtx); // at 0x18
};

/**
 * @brief Sandbag object driven by this unit
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt yet.
 */
struct Unk802F85E8 : public IRPGrpModelCallback {
    u8 unk04[4];                  // at 0x4
    u8 mUnk08;                    // at 0x8
    u8 unk09[0x10 - 0x9];          // at 0x9
    RPGrpModel* mppModels[3][2];   // at 0x10
    RPGrpShadowTexture* mpShadow; // at 0x28
    RPBoxBallStateBase mState;    // at 0x2C
    u8 unk48[0x88 - 0x48];         // at 0x48
    struct Unk802F85E8RigidMgr* mpUnk88; // at 0x88
    u16 mUnk8C;                   // at 0x8C
    u16 mUnk8E;                   // at 0x8E
    u8 unk90[0x94 - 0x90];         // at 0x90
    s32 mUnk94;                   // at 0x94
    s32 mUnk98;                   // at 0x98
    f32 mUnk9C;                   // at 0x9C
    f32 mUnkA0;                   // at 0xA0
    f32 mUnkA4;                   // at 0xA4
    f32 mUnkA8;                   // at 0xA8
    u8 unkAC[0xB8 - 0xAC];         // at 0xAC
    f32 mUnkB8;                   // at 0xB8
};

/**
 * @brief Creates the sandbag models of the object
 *
 * @param pObj Sandbag object
 */
extern "C" void fn_802F8A30(Unk802F85E8* pObj) {
    RPGrpModelResManager* pResMgr = RPGrpModelResManager::GetCurrent();
    RPGrpHandle handle = pResMgr->CreateData(
        RPGrpModelResManager::Type_ResFile,
        fn_802CA8D0(lbl_80390F48 + 0x84), 0);

    for (s32 i = 0; i < 3; i++) {
        for (s32 j = 0; j < 2; j++) {
            pObj->mppModels[i][j] = RPGrpModel::Construct(
                handle, lbl_803C98A0[j][i], 3, 0, 0x100);
            pObj->mppModels[i][j]->mDrawGroup = 0;
            pObj->mppModels[i][j]->SetCallback(pObj);
            pObj->mppModels[i][j]->CreateBoundingInfo(
                RPGrpModel::BoundOption_Sphere);
            pObj->mppModels[i][j]->unk4 = 0xD;

            if (pObj->mUnk08 == 0 && j == 0) {
                for (s32 k = 0; k < 6; k++) {
                    lbl_804A9948[k] =
                        pObj->mppModels[i][j]->GetJointIndex(lbl_803C98B8[k]);
                }
            }
        }
    }
}

/**
 * @brief Runs the sandbag state machine for one frame
 *
 * @param pObj Sandbag object
 */
extern "C" void fn_802F87DC(Unk802F85E8* pObj) {
    pObj->mState.Calc(lbl_804BDC30);

    f32 timer = pObj->mState.mTimer;
    switch (pObj->mState.mState) {
    case 0:
        if (timer == 0.0f) {
            pObj->mpShadow->SHORT_0x70 &= ~0x10;
        }
        break;
    case 1:
        if (timer != 0.0f &&
            timer >= (f32)pObj->mUnk8C) {
            fn_802ED6C0(static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound, 10,
                        -1);
            pObj->mState.mNextState = 2;
        }
        break;
    case 2:
        if (timer == 0.0f) {
            pObj->mpShadow->SHORT_0x70 |= 0x10;
        } else if (timer <= (f32)pObj->mUnk8E) {
            pObj->mUnkA8 -= 0.02f * lbl_804BDC30;
            if (pObj->mUnkA8 < 0.0f) {
                pObj->mUnkA8 = 0.0f;
            }
            if (pObj->mUnkA4 < 0.0f) {
                pObj->mUnkA4 = 0.0f;
            }
        }
        break;
    case 4:
        if (timer >= 8.0f) {
            pObj->mState.mNextState = 3;
        }
        break;
    case 3:
        if (timer == 0.0f) {
            pObj->mUnk98 = 1;
        }

        f32 rate = 0.0f;
        if (timer <= 0.0f) {
            rate = 0.0f;
        } else if (timer >= 120.0f) {
            rate = 1.0f;
        } else {
            rate = (timer - rate) / 120.0f;
        }

        pObj->mUnkB8 = 1.0f - rate;
        if (pObj->mUnkB8 <= 0.0f) {
            pObj->mState.mNextState = 0;
        }
        break;
    }

    pObj->mUnkA0 = pObj->mUnk9C;
}

/**
 * @brief Calcs the sandbag models of the object and gathers them for drawing
 *
 * @param pObj Sandbag object
 */
extern "C" void fn_802F85E8(Unk802F85E8* pObj) {
    nw4r::math::MTX34 mtx;

    pObj->mpUnk88->GetBodyMtx(&mtx);
    fn_801C116C(pObj->mpUnk88, &mtx);

    if (pObj->mppModels[pObj->mUnk94][0]->GetScnObj() != NULL) {
        pObj->mppModels[pObj->mUnk94][0]->GetScnObj()->SetMtx(
            nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }
    if (pObj->mppModels[pObj->mUnk94][1]->GetScnObj() != NULL) {
        pObj->mppModels[pObj->mUnk94][1]->GetScnObj()->SetMtx(
            nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }

    if (pObj->mUnk98 == 0) {
        pObj->mppModels[pObj->mUnk94][0]->Calc();
        pObj->mppModels[pObj->mUnk94][1]->Calc();
    } else {
        RPGrpModel* pModel = pObj->mppModels[pObj->mUnk94][1];
        for (s32 i = 0; i < pModel->GetMaterialNum(); i++) {
            pModel->GetMaterial(i)->mTevColors[0].a =
                (u8)(255.0f * pObj->mUnkB8);
            pModel->GetMaterial(i)->SetSyncFlags(
                RPGrpModelMaterial::ESyncFlag_ResMatTev);
            pModel->Calc();
        }
    }

    RPBoxBallModelList* pList = lbl_804BF6B8;
    pList->mpModels[pList->mNum] =
        pObj->mppModels[pObj->mUnk94][pObj->mUnk98];
    pList->mNum++;

    pObj->mpShadow->ResetList();
    pObj->mpShadow->AddModel(
        pObj->mppModels[pObj->mUnk94][pObj->mUnk98], 1.0f);
}
