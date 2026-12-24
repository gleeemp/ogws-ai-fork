#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpCaptureTexture.h>
#include <Pack/RPGraphics/RPGrpDrawPathBloom.h>
#include <Pack/RPGraphics/RPGrpDrawPathLightMap.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpFogManager.h>
#include <Pack/RPGraphics/RPGrpLightManager.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPGraphics/RPGrpModelScene.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <Pack/RPSports/RPBoxScene/RPBox_80306A8C.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>
#include <Pack/RPSports/RPBoxScene/RPBoxCurve.h>
#include <Pack/RPSports/RPBoxScene/RPBoxPunch.h>
#include <Pack/RPSports/RPBoxScene/RPBoxGlovePriv.h>
#include <Pack/RPSports/RPBoxScene/RPBoxMainGame.h>
#include <Pack/RPSports/RPBoxScene/RPBoxStage.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802DAA84.h>
#include <Pack/types_pack.h>
#include <egg/gfx.h>
#include <nw4r/ut.h>

// Extern Functions
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);
extern "C" s32 fn_801C0FF4(void* pArg, void* pData, f32 value);
extern "C" void fn_801C01C8(void* pArg, void* pData, f32 value);
extern "C" void fn_802DF174(Unk802E0C58Obj* pObj);
extern "C" f32 fn_802CACB8(void* pObj);
extern "C" void fn_801C2A20(void* p);
extern "C" void fn_802ECAC8(void* p);

// Extern Data
extern u8 lbl_803C9100[];
extern u8 lbl_803C9168[];

/**
 * @brief Object of the functions of this unit
 */
struct Unk802DD558 {
    u8 pad00[0x18];  // at 0x00
    f32 unk18;       // at 0x18
    f32 unk1C;       // at 0x1C
    union {
        u32 unk20; // at 0x20
        f32 flt20; // at 0x20
    };
    f32 unk24;       // at 0x24
    f32 unk28;       // at 0x28
    f32 unk2C;       // at 0x2C
    f32 unk30;       // at 0x30
    f32 unk34;       // at 0x34
    f32 unk38;       // at 0x38
    u8 pad3C[0x4];   // at 0x3C
    void* unk40;     // at 0x40
    u8 pad44[0x1C];  // at 0x44
    u32 unk60;       // at 0x60
    u8 unk64;        // at 0x64
    u8 pad65[0x23];  // at 0x65
    u32 unk88;       // at 0x88
    void* unk8C;     // at 0x8C
    void* arr90[5];  // at 0x90
    u8 padA4[0x4];   // at 0xA4
    u8 unkA8;        // at 0xA8
};

/**
 * @brief Object built by fn_802E0C58
 */
struct Unk802E0C58 {
    void* vtable;    // at 0x0
    u8 pad04[0x14];  // at 0x4
    u32 unk18;       // at 0x18
    u32 unk1C;       // at 0x1c
    u32 unk20;       // at 0x20
    u32 unk24;       // at 0x24
    u32 unk28;       // at 0x28
    u32 unk2C;       // at 0x2c
    u32 unk30;       // at 0x30
    u32 unk34;       // at 0x34
    u8 pad38[0x70];  // at 0x38
    u8 unkA8;        // at 0xa8
    u32 unkAC;       // at 0xac
    u32 unkB0;       // at 0xb0
    u32 unkB4;       // at 0xb4
    u32 unkB8;       // at 0xb8
    f32 unkBC;       // at 0xbc
    f32 unkC0;       // at 0xc0
    u32 unkC4;       // at 0xc4
    void* unkC8;     // at 0xc8
};

/**
 * @brief Chain of globals read by fn_802E0364
 */
struct Unk802E0364_Src {
    u8 pad00[0x138]; // at 0x00
    f32 unk138;      // at 0x138
};

struct Unk802E0364_State {
    s32 unk0;               // at 0x0
    char unk4[0x1C - 0x4];  // at 0x4
    s32 unk1C;              // at 0x1C
};

struct Unk802E0364_Mid {
    u8 pad00[0x414];              // at 0x00
    Unk802E0364_Src* unkSlots[2]; // at 0x414
};

struct Unk802E0364_Glb {
    u8 pad00[0x9C];           // at 0x00
    Unk802E0364_Mid* unk9C;   // at 0x9C
    char unkA0[0xAC - 0xA0];  // at 0xA0
    Unk802E0364_State* unkAC; // at 0xAC
    Unk802E0364_State* unkB0; // at 0xB0
    char unkB4[0xDC - 0xB4];  // at 0xB4
    RPGrpScreen* mpScreen;    // at 0xDC
    char unkE0[0xFC - 0xE0];  // at 0xE0
    s32 unkFC;                // at 0xFC
};

/**
 * @brief Entry allocated by fn_802DF11C
 */
struct Unk802DF11C_Entry {
    u32 unk0;   // at 0x0
    u16 unk4;   // at 0x4
    u8 unk6;    // at 0x6
    u8 pad7[1]; // at 0x7
    u16 unk8;   // at 0x8
    u8 padA[2]; // at 0xA
    u32 unkC;   // at 0xC
};

/**
 * @brief Deleting destructor stub
 */
/**
 * @brief Rebuilds the nine matrices of a pair's model from its control points
 */
// TODO(fork): 96.69% registers: the FPR map around the two virtual calls and
// the k multiply still differs
void RPBoxStagePair::EditWorldMtx(RPGrpModel* pModel) {
    if (pModel == mpModels[0]) {
        f32 scale = -1.0f;
        nw4r::math::VEC3 axisZ;

        f32 z = scale * mAxisZ.z;
        f32 y = scale * mAxisZ.y;
        f32 x = scale * mAxisZ.x;
        axisZ.x = x;
        axisZ.y = y;
        axisZ.z = z;

        for (u16 i = 0; i < 9; i++) {
            nw4r::math::MTX34* pMtx = pModel->ReferWorldMtx(i);

            if (i < 8) {
                nw4r::math::VEC3 diff;
                nw4r::math::VEC3* pDiff = nw4r::math::VEC3Sub(
                    &diff, &mEntries[i + 1].mPos,
                    &mEntries[i].mPos);

                pDiff = nw4r::math::VEC3Normalize(pDiff, pDiff);
                if (pDiff != NULL) {
                    pMtx->m[0][0] = pDiff->x;
                    pMtx->m[1][0] = pDiff->y;
                    pMtx->m[2][0] = pDiff->z;
                }
                if (&axisZ != NULL) {
                    pMtx->m[0][2] = axisZ.x;
                    pMtx->m[1][2] = axisZ.y;
                    pMtx->m[2][2] = axisZ.z;
                }
                RPUtlDohMath::MTX34Normalize(pMtx, pMtx, RPUtlDohMath::AxisOrder_XZ);
            }

            pMtx->m[0][3] = mEntries[i].mPos.x;
            pMtx->m[1][3] = mEntries[i].mPos.y;
            pMtx->m[2][3] = mEntries[i].mPos.z;
        }
        return;
    }

    if (pModel == mpModels[1]) {
        f32 one = 8.5f;

        for (u16 i = 0; i < 9; i++) {
            nw4r::math::MTX34* pDst = pModel->ReferWorldMtx(i);
            const nw4r::math::MTX34* pSrc = mpModels[0]->GetWorldMtx(i);

            if (i != 0 && i < 8) {
                PSMTXCopy(pSrc->m, pDst->m);
                if (&RPUtlDohMath::AXIS_YP != NULL) {
                    pDst->m[0][1] = RPUtlDohMath::AXIS_YP.x;
                    pDst->m[1][1] = RPUtlDohMath::AXIS_YP.y;
                    pDst->m[2][1] = RPUtlDohMath::AXIS_YP.z;
                }
                RPUtlDohMath::MTX34Normalize(pDst, pDst, RPUtlDohMath::AxisOrder_YX);
            } else {
                pDst->m[0][3] = pSrc->m[0][3];
                pDst->m[2][3] = pSrc->m[2][3];
            }
            pDst->m[1][3] = one;
        }
    }
}

extern "C" void* fn_802CA910(const char* pName);

//! Resource names; the string pool order depends on these coming first
static const char* sModelNames[] = {
    "box_ring",     "box_hall",     "box_light",     "box_corner_B",
    "box_corner_R", "box_corner_W1", "box_corner_W2"};
static const char* sGymNames[] = {"box_gym"};
static const char* sLightNames[] = {
    "EnvMain/scene_Light_MainGame.plight",
    "EnvMiniGame/scene_Light_MiniGame03.plight",
    "EnvMiniGame/scene_Light_MiniGame02.plight",
    "EnvMiniGame/scene_Light_MiniGame01.plight"};
static const char* sResNames[] = {"box_ring", "box_gym"};
static const char* sLightMapNames[] = {
    "EnvMain/scene_Lm_MainGame.plmap", "EnvMiniGame/scene_Lm_MiniGame.plmap"};
static const char* sBloomNames[] = {"EnvMain/box_ring.pblm",
                                    "EnvMiniGame/box_gym.pblm"};
extern const u16 lbl_804C53D0;

extern const u8 lbl_8038FF00[];
extern const u8 lbl_8038FF10[];

extern f32 lbl_804BDC2C;
extern f32 lbl_804BDC30;
extern const u8 lbl_8038FE88[];
extern const u8 lbl_8038FE94[];

/**
 * @brief Rebuilds the control points and matrix rows of the stage
 *
 * @param p Stage object
 */
extern "C" void fn_802DEB34(RPBoxStagePair* pPair) {
    nw4r::math::VEC3 vecs[9];
    int i;

    for (i = 0; i < 9; i++) {
        vecs[i] = RPUtlDohMath::VEC3_ZERO;
    }

    for (i = 0; i < 8; i++) {
        nw4r::math::VEC3 diff;

        pPair->mEntries[i].mMax.z = 0.0f;
        pPair->mEntries[i].mMax.y = 0.0f;
        pPair->mEntries[i].mMax.x = 0.0f;
        pPair->mEntries[i].mMin.z = 0.0f;
        pPair->mEntries[i].mMin.y = 0.0f;
        pPair->mEntries[i].mMin.x = 0.0f;

        nw4r::math::VEC3Sub(&diff, &pPair->mEntries[i].mPos,
                            &pPair->mEntries[i + 1].mPos);

        if (pPair->mIndex == 0 || pPair->mIndex == 2) {
            diff.x = 0.0f;
        } else {
            diff.z = 0.0f;
        }

        nw4r::math::VEC3 norm;
        norm.x = diff.x * ((f32*)lbl_8038FE88)[0];
        norm.y = diff.y * ((f32*)lbl_8038FE88)[1];
        norm.z = diff.z * ((f32*)lbl_8038FE88)[2];

        nw4r::math::VEC3 scaled;
        for (int j = 0; j < 2; j++) {
            nw4r::math::VEC3Scale(&scaled, &norm,
                                  j == 0 ? -1.0f : 1.0f);
            nw4r::math::VEC3Add(&vecs[i + j], &vecs[i + j], &scaled);
        }
    }

    for (i = 1; i < 8; i++) {
        pPair->mEntries[i].mUnk0C.x *= ((f32*)lbl_8038FE94)[0];
        pPair->mEntries[i].mUnk0C.y *= ((f32*)lbl_8038FE94)[1];
        pPair->mEntries[i].mUnk0C.z *= ((f32*)lbl_8038FE94)[2];

        pPair->mEntries[i].Accelerate(vecs[i], lbl_804BDC2C * lbl_804BDC30);
        pPair->mEntries[i].Move(lbl_804BDC2C * lbl_804BDC30);
    }
}

/**
 * @brief Entry written by fn_802DEDDC
 */
struct Unk802DEDDC_Entry {
    f32 unk00; // at 0x0
    f32 unk04; // at 0x4
    f32 unk08; // at 0x8
    f32 unk0C; // at 0xC
    f32 unk10; // at 0x10
    f32 unk14; // at 0x14
    f32 unk18; // at 0x18
    f32 unk1C; // at 0x1C
    f32 unk20; // at 0x20
    f32 unk24; // at 0x24
    f32 unk28; // at 0x28
    f32 unk2C; // at 0x2C
};

/**
 * @brief Model seen through fn_802DEDDC
 */
struct Unk802DEDDC_Model {
    u8 pad00[2];   // at 0x00
    u8 unk2;       // at 0x2
    u8 pad3[0x3D]; // at 0x3
    void* unk40;   // at 0x40
    void* unk44;   // at 0x44
};

/**
 * @brief Object updated by fn_802DEDDC
 */
struct Unk802DEDDC_Obj {
    u8 pad0[4];                   // at 0x0
    u8 unk4;                      // at 0x4
    u8 pad5[3];                   // at 0x5
    Unk802DEDDC_Model* models[2]; // at 0x8
    Unk802DEDDC_Entry entries[9]; // at 0x10
    f32 unk1C0;                   // at 0x1C0
    f32 unk1C4;                   // at 0x1C4
    f32 unk1C8;                   // at 0x1C8
    nw4r::math::VEC3 unk1CC;       // at 0x1CC
};

/**
 * @brief Updates the object's matrix and entries from the models
 */
extern "C" void fn_802DEDDC(Unk802DEDDC_Obj* pObj) {
    Mtx mtx;
    PSMTXRotRad(mtx, 0x79, 0.017453292f * ((f32*)lbl_8038FF00)[pObj->unk4]);

    s32 idx = pObj->unk4;
    nw4r::math::VEC3* pBase = (nw4r::math::VEC3*)lbl_8038FF10;
    PSMTXTransApply(mtx, mtx, pBase[idx].x, pBase[idx].y, pBase[idx].z);

    pObj->unk1C0 = mtx[0][0];
    pObj->unk1C4 = mtx[1][0];
    pObj->unk1C8 = mtx[2][0];
    pObj->unk1CC.x = mtx[0][2];
    pObj->unk1CC.y = mtx[1][2];
    pObj->unk1CC.z = mtx[2][2];
    pObj->unk1CC *= -1.0f;

    for (int i = 0; i < 2; i++) {
        pObj->models[i]->unk2 = 0;

        nw4r::g3d::ScnObj* pScnObj =
            (nw4r::g3d::ScnObj*) * (void**)((u8*)pObj->models[i]->unk40 + 0x8);

        if (pScnObj != NULL) {
            pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL,
                            (nw4r::math::MTX34*)mtx);
        }

        ((RPGrpModel*)pObj->models[i])->SetCallback(NULL);
        ((RPGrpModel*)pObj->models[i])->Calc();
        ((RPGrpModel*)pObj->models[i])->SetCallback((IRPGrpModelCallback*)pObj);
    }

    f32 value = 0.0f;

    for (int i = 0; i < 9; i++) {
        const nw4r::math::MTX34* pMtx =
            ((RPGrpModel*)pObj->models[0])->GetWorldMtx((u8)i);

        pObj->entries[i].unk00 = pMtx->m[0][3];
        pObj->entries[i].unk04 = pMtx->m[1][3];
        pObj->entries[i].unk08 = pMtx->m[2][3];
        pObj->entries[i].unk0C = RPUtlDohMath::VEC3_ZERO.x;
        pObj->entries[i].unk10 = RPUtlDohMath::VEC3_ZERO.y;
        pObj->entries[i].unk14 = RPUtlDohMath::VEC3_ZERO.z;
        pObj->entries[i].unk2C = value;
        pObj->entries[i].unk28 = value;
        pObj->entries[i].unk24 = value;
        pObj->entries[i].unk20 = value;
        pObj->entries[i].unk1C = value;
        pObj->entries[i].unk18 = value;
    }
}

/**
 * @brief Destructor
 */
RPBoxStageEntry::~RPBoxStageEntry() {}

/**
 * @brief Clears the floating-point fields of the object
 */
RPBoxStageEntry::RPBoxStageEntry() {
    f32 value = 0.0f;

    mMax.z = value;
    mMax.y = value;
    mMax.x = value;
    mMin.z = value;
    mMin.y = value;
    mMin.x = value;
}

/**
 * @brief Empty function
 */
extern "C" void fn_802DF0F0() {}

/**
 * @brief Resets the object
 */
extern "C" void fn_802DF0F4(Unk802DD558* pObj) {
    f32 value = 0.0f;

    pObj->unk20 = 0;
    pObj->unk38 = value;
    pObj->unk34 = value;
    pObj->unk30 = value;
    pObj->unk2C = value;
    pObj->unk28 = value;
    pObj->unk24 = value;
}

/**
 * @brief Allocates and fills the entry held by the object
 */
extern "C" void fn_802DF11C(Unk802DD558* pObj) {
    Unk802DF11C_Entry* pEntry = (Unk802DF11C_Entry*)::operator new(0x10);

    pEntry->unk0 = 1;
    pEntry->unk4 = 0;
    pEntry->unk6 = pObj->unk64;
    pEntry->unk8 = 0;
    pEntry->unkC = pObj->unk60;
    pObj->unk40 = pEntry;
}

extern u8 lbl_804BF615;
extern s32 lbl_804BDC0C;
extern RPGrpCamera* lbl_804BF620;
extern "C" s32 fn_802D9830(void* pObj);

/**
 * @brief Updates the stage parts and hides those facing away from the camera
 */
extern "C" void fn_802DF590(RPBoxStage* pObj) {
    RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);
    RPGrpCamera* pCamera = lbl_804BF620;

    pObj->mpModels[1]->mFlags |= 1;

    Mtx mtx;
    PSMTXTrans(mtx, 0.0f, 55.0f, 0.0f);

    bool clipped = RPGrpRenderer::GetCurrentView()->Clip(nw4r::math::VEC3(mtx[0][3], mtx[1][3], mtx[2][3]), 35.0f);
    RPGrpModel* pPart = pObj->mpModels[2];
    if (!clipped) {
        pPart->mFlags |= 1;
    } else {
        pPart->mFlags &= 0xFFFE;
    }

    RPBoxStagePair* pPair;
    pPair = pObj->mpPair[0];
    pPair->mpModels[0]->mFlags |= 1;
    pPair->mpModels[1]->mFlags |= 1;
    pPair = pObj->mpPair[1];
    pPair->mpModels[0]->mFlags |= 1;
    pPair->mpModels[1]->mFlags |= 1;
    pPair = pObj->mpPair[2];
    pPair->mpModels[0]->mFlags |= 1;
    pPair->mpModels[1]->mFlags |= 1;
    pPair = pObj->mpPair[3];
    pPair->mpModels[0]->mFlags |= 1;
    pPair->mpModels[1]->mFlags |= 1;
    pObj->mpModels[3]->mFlags |= 1;
    pObj->mpModels[4]->mFlags |= 1;
    pObj->mpModels[5]->mFlags |= 1;
    pObj->mpModels[6]->mFlags |= 1;

    for (int i = 0; i < 2; i++) {
        if ((fn_802D9830(static_cast<Unk802E0364_Glb*>(lbl_804BF958)->unk9C->unkSlots[(u8)i]) != 0 &&
             static_cast<Unk802E0364_Glb*>(lbl_804BF958)->unkFC == 1) ||
            (i == 0 && static_cast<Unk802E0364_Glb*>(lbl_804BF958)->unkB0->unk1C == 1)) {
            if (pObj->mMode == 0) {
                for (int j = 0; j < 4; j++) {
                    pPair = pObj->mpPair[j];
                    if (nw4r::math::VEC3Dot(&pPair->mAxisZ,
                                            &pCamera->mForward) >= 0.5f) {
                        pPair->mpModels[0]->mFlags &= 0xFFFE;
                        pPair->mpModels[1]->mFlags &= 0xFFFE;
                    }
                }
                for (int j = 3; j <= 6; j++) {
                    nw4r::math::VEC3 dir = pObj->mCorners[j - 3];
                    dir.y = 0.0f;
                    nw4r::math::VEC3Normalize(&dir, &dir);
                    if (nw4r::math::VEC3Dot(&dir, &pCamera->mForward) >=
                        0.5f) {
                        pObj->mpModels[j]->mFlags &= 0xFFFE;
                    }
                }
            }
        }
    }
}

/**
 * @brief Updates the parts' flags and captures the texture when needed
 */
extern "C" void fn_802DF8D8(RPBoxStage* pObj) {
    if (!(pObj->mFlags & 1)) {
        return;
    }

    switch (lbl_804BF615) {
    case 1:
        if (lbl_804BDC0C == 2 && pObj->mMode == 0) {
            RPBoxStagePair* pPair;

            pObj->mpModels[1]->mFlags &= 0xFFFE;
            pObj->mpModels[2]->mFlags &= 0xFFFE;

            pPair = pObj->mpPair[0];
            pPair->mpModels[0]->mFlags |= 1;
            pPair->mpModels[1]->mFlags |= 1;
            pPair = pObj->mpPair[1];
            pPair->mpModels[0]->mFlags |= 1;
            pPair->mpModels[1]->mFlags |= 1;
            pPair = pObj->mpPair[2];
            pPair->mpModels[0]->mFlags |= 1;
            pPair->mpModels[1]->mFlags |= 1;
            pPair = pObj->mpPair[3];
            pPair->mpModels[0]->mFlags |= 1;
            pPair->mpModels[1]->mFlags |= 1;

            pObj->mpModels[3]->mFlags |= 1;
            pObj->mpModels[4]->mFlags |= 1;
            pObj->mpModels[5]->mFlags |= 1;
            pObj->mpModels[6]->mFlags |= 1;
        }

        if (lbl_804BDC0C == 3) {
            pObj->mpCaptureTexture->Capture();
        }
        break;
    case 2:
    case 3:
    case 4:
        if (lbl_804BDC0C == 2 && pObj->mMode == 0) {
            fn_802DF590(pObj);
        }
        break;
    }
}

/**
 * @brief Tests bit 2 of field 0xA8
 */
extern "C" u32 fn_802DFA40(RPBoxStage* pObj) {
    return (pObj->mUnkA8 >> 2) & 1;
}

/**
 * @brief Empty function
 */
extern "C" void fn_802DFA4C() {}

/**
 * @brief Sets the flags and value of the four pairs' parts
 */
extern "C" RPBoxStage* fn_802DFA50(RPBoxStage* pObj, f32 value) {
    if (pObj->mMode != 0) {
        return pObj;
    }

    RPBoxStagePair* pPair = pObj->mpPair[0];
    pPair->mpModels[0]->mpRecord->SetFrame(value);
    pPair->mpModels[1]->mpRecord->SetFrame(value);

    pPair = pObj->mpPair[1];
    pPair->mpModels[0]->mpRecord->SetFrame(value);
    pPair->mpModels[1]->mpRecord->SetFrame(value);

    pPair = pObj->mpPair[2];
    pPair->mpModels[0]->mpRecord->SetFrame(value);
    pPair->mpModels[1]->mpRecord->SetFrame(value);

    pPair = pObj->mpPair[3];
    pPair->mpModels[0]->mpRecord->SetFrame(value);
    pPair->mpModels[1]->mpRecord->SetFrame(value);

    return pObj;
}

/**
 * @brief Sets the flags and id of the four pairs' parts
 */
extern "C" RPBoxStage* fn_802DFB30(RPBoxStage* pObj, u16 id) {
    if (pObj->mMode != 0) {
        return pObj;
    }

    RPBoxStagePair* pPair = pObj->mpPair[0];
    pPair->mpModels[0]->mpRecord->SetIndex(id);
    pPair->mpModels[1]->mpRecord->SetIndex(id);

    pPair = pObj->mpPair[1];
    pPair->mpModels[0]->mpRecord->SetIndex(id);
    pPair->mpModels[1]->mpRecord->SetIndex(id);

    pPair = pObj->mpPair[2];
    pPair->mpModels[0]->mpRecord->SetIndex(id);
    pPair->mpModels[1]->mpRecord->SetIndex(id);

    pPair = pObj->mpPair[3];
    pPair->mpModels[0]->mpRecord->SetIndex(id);
    pPair->mpModels[1]->mpRecord->SetIndex(id);

    return pObj;
}

/**
 * @brief Appends the stage's models to the global model list
 */
extern "C" void fn_802DFC10(RPBoxStage* pObj) {
    int i;
    int j;
    switch (pObj->mMode) {
    case 0: {
        for (i = 0; i < 7; i++) {
            if (i <= 2) {
                pObj->mpModels[i]->UpdateFrame();
                pObj->mpModels[i]->Calc();
            }

            lbl_804BF6B8->Append(pObj->mpModels[i]);
        }

        for (j = 0; j < 4; j++) {
            pObj->mpPair[j]->AppendModels();
        }
        break;
    }
    case 1: {
        for (i = 7; i < 8; i++) {
            pObj->mpModels[i]->Calc();
            lbl_804BF6B8->Append(pObj->mpModels[i]);
        }

        fn_802ECAC8(*(void**)((u8*)lbl_804BF958 + 0xA4));
        break;
    }
    }
}

extern f32 lbl_804BDC30;

/**
 * @brief Applies the cross product and magnitude of the entries' vectors
 */
extern "C" void fn_802DFD4C(RPBoxStage* pObj) {
    int i;
    switch (pObj->mMode) {
    case 0: {
        for (i = 0; i < 4; i++) {
            pObj->mpPair[i]->UpdateEntries(-0.004f, 5.0f);
        }
        break;
    }
    }
}

extern "C" void fn_802DFEDC(RPBoxStage* pObj, void* pArg) {
    fn_801C0FF4(pArg, pObj->mpObject, 1.0f);

    switch (pObj->mMode) {
    case 0:
        break;
    case 1:
        for (int i = 0; i < 5; i++) {
            fn_801C0FF4(pArg, pObj->mpObjects[i], 1.0f);
        }
        break;
    }
}

/**
 * @brief Sets the value of the object's ground and of its five entries
 */
extern "C" void fn_802DFF60(RPBoxStage* pObj, void* pArg) {
    fn_801C01C8(pArg, pObj->mpObject, 1.0f);

    switch (pObj->mMode) {
    case 0:
        break;
    case 1:
        for (int i = 0; i < 5; i++) {
            fn_801C01C8(pArg, pObj->mpObjects[i], 1.0f);
        }
        break;
    }
}

/**
 * @brief Resets the parts and notifies the object at 0x8C
 */
extern "C" void fn_802DEB34(RPBoxStagePair* pPair);

extern "C" void fn_802E02E8(RPBoxStage* pObj) {
    switch (pObj->mMode) {
    case 0:
        for (int i = 0; i < 4; i++) {
            fn_802DEB34(pObj->mpPair[i]);
        }
        break;
    }

    pObj->mpObject->VF_0x10();
}

extern "C" void* fn_802CA8D0(const char* pName);

//! Horizontal direction of a ring corner
struct Unk802E071C_Dir {
    f32 x; // at 0x0
    f32 z; // at 0x4
};
extern const Unk802E071C_Dir lbl_8038FEA0[4];

/**
 * @brief Stage models, seen through fn_802E071C
 */
struct Unk802E071C {
    u8 pad00[0x18];               // at 0x0
    RPGrpModel* mpModels[8];      // at 0x18
    RPBoxStagePair* mpRopes[4];  // at 0x38
    RPGrpHandle mHandle;          // at 0x48
    RPGrpHandle mExtraHandle;     // at 0x4A
    nw4r::math::VEC3 mCorners[4]; // at 0x4C
};

/**
 * @brief Builds the stage models and the ropes
 *
 * @param pObj Stage
 */
extern "C" void fn_802E071C(Unk802E071C* pObj) {
    RPGrpModelResManager* pResMgr = RPGrpModelResManager::GetCurrent();
    RPGrpHandle handle = pResMgr->CreateData(
        RPGrpModelResManager::Type_ResFile,
        fn_802CA910("G3D/box_ring.brres"), 0);
    pObj->mHandle = handle;

    for (int i = 0; i < 7; i++) {
        pObj->mpModels[i] =
            RPGrpModel::Construct(handle, sModelNames[i], 3, 0, 0);

        if (i != 0 && i >= 3) {
            int j = i - 3;

            f32 x = 35.0f * lbl_8038FEA0[j].x;
            f32 z = 35.0f * lbl_8038FEA0[j].z;

            pObj->mCorners[j].x = x;
            pObj->mCorners[j].z = z;
            pObj->mCorners[j].y = 8.5f;
        }

        pObj->mpModels[i]->mDrawGroup = 0;
    }

    pObj->mpModels[1]->unk3 = 0xE;
    pObj->mpModels[1]->unk4 = 0xE;
    pObj->mpModels[1]->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_TexSrt,
                                                   2);
    pObj->mpModels[1]->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_TexPat,
                                                   1);
    pObj->mpModels[1]->GetModelAnm()->RegistFromResFile(
        RPGrpModelAnm::Anm_TexSrt, 0, handle, "box_hall");
    pObj->mpModels[1]->GetModelAnm()->RegistFromResFile(
        RPGrpModelAnm::Anm_TexSrt, 1, handle,
        "box_hall2");
    pObj->mpModels[1]->GetModelAnm()->RegistFromResFile(
        RPGrpModelAnm::Anm_TexPat, 0, handle, "box_hall");

    pObj->mpModels[2]->unk3 = 1;
    pObj->mpModels[2]->unk4 = 1;
    pObj->mpModels[2]->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_TexSrt,
                                                   1);
    pObj->mpModels[2]->GetModelAnm()->RegistFromResFile(
        RPGrpModelAnm::Anm_TexSrt, 0, handle,
        "box_light");
    pObj->mpModels[2]->GetModelAnm()->Start(RPGrpModelAnm::Anm_TexSrt, 0,
                                            0.0f);

    for (int i = 0; i < 4; i++) {
        pObj->mpRopes[i] = new RPBoxStagePair(i);
    }

    handle = pResMgr->CreateData(
        RPGrpModelResManager::Type_ResFile,
        fn_802CA8D0("G3D/box_gym.brres"), 0);
    pObj->mExtraHandle = handle;

    for (int i = 7; i < 8; i++) {
        pObj->mpModels[i] = RPGrpModel::Construct(handle, sGymNames[i - 7], 3, 0, 0);
        pObj->mpModels[i]->unk3 = 0xE;
        pObj->mpModels[i]->unk4 = 2;
    }
}

/**
 * @brief Tests the pair's control points against the hit sphere
 *
 * Projects the hit position and the entries onto the pair's local X and Z
 * axes, finds where the polyline crosses the hit's X plane, and grows the
 * hit's box and the two entries' boxes with the intersection point.
 *
 * @param pPair Stage pair
 * @param pHit Hit sphere
 */
extern "C" void fn_802DE868(RPBoxStagePair* pPair, Unk803C9080* pHit) {
    nw4r::math::VEC3 point;
    nw4r::math::VEC2 hit;
    nw4r::math::VEC2 prev;
    nw4r::math::VEC2 cur;

    hit.x = nw4r::math::VEC3Dot(&pPair->mAxisX, &pHit->mPos);
    hit.y = nw4r::math::VEC3Dot(&pPair->mAxisZ, &pHit->mPos);
    f32 radius = pHit->unk44;

    for (int i = 0; i < 9; i++) {
        cur.x = nw4r::math::VEC3Dot(&pPair->mAxisX, &pPair->mEntries[i].mPos);
        cur.y = nw4r::math::VEC3Dot(&pPair->mAxisZ, &pPair->mEntries[i].mPos);

        if (i > 0 && prev.x <= hit.x && hit.x < cur.x) {
            f32 t = (prev.y - cur.y) / (prev.x - cur.x);
            f32 zAt = t * (hit.x - cur.x) + cur.y;
            f32 depth = zAt - (hit.y + radius);

            if (depth < 0.0f) {
                nw4r::math::VEC3Scale(&point, &pPair->mAxisZ, depth);

                pHit->unk20 = 1;

                pHit->AddPush(point, 0.5f);

                nw4r::math::VEC3Scale(&point, &point, -0.5f);

                pPair->mEntries[i].Add(point);
                pPair->mEntries[i - 1].Add(point);
            }
        }

        prev.x = cur.x;
        prev.y = cur.y;
    }
}
extern "C" void fn_80302A48(void* pArg, void* pScene, Vec* pPos);

//! Bounds grown by the stage's hit test (the object at 0x4F4 of a player)
struct Unk802DFFE4_Bounds {
    char unk00[0xF0];      // at 0x0
    nw4r::math::VEC3 mMin; // at 0xF0
    nw4r::math::VEC3 mMax; // at 0xFC
    u8 mValid;             // at 0x108

    void Add(const nw4r::math::VEC3& rPos) {
        mValid = 1;

        f32 z = rPos.z;
        f32 y = rPos.y;
        f32 x = rPos.x;

        if (x < mMin.x) {
            mMin.x = x;
        } else if (x > mMax.x) {
            mMax.x = x;
        }

        if (y < mMin.y) {
            mMin.y = y;
        } else if (y > mMax.y) {
            mMax.y = y;
        }

        if (z < mMin.z) {
            mMin.z = z;
        } else if (z > mMax.z) {
            mMax.z = z;
        }
    }
}; // fabricated

//! The boxing scene, seen through fn_802DFFE4
struct Unk802DFFE4_Scene {
    char unk00[0xC4];           // at 0x0
    void* mpUnkC4;              // at 0xC4
    char unkC8[0xE0 - 0xC8];    // at 0xC8
    Unk802DAA84Obj* mpUnkE0;    // at 0xE0
    Unk802DAA84Obj* mpUnkE4;    // at 0xE4
    Unk802DAA84Obj* mpUnkE8[2]; // at 0xE8
    Unk802DAA84Obj* mpUnkF0[2]; // at 0xF0
};

//! Tests the element against the ropes
static inline void HitPairs(RPBoxStage* pStage, Unk803C9080* pHit) { // fabricated
    switch (pStage->mMode) {
    case 0:
        for (int i = 0; i < 4; i++) {
            fn_802DE868(pStage->mpPair[i], pHit);
        }
        break;
    }
}

//! Tests the remaining bodies against the stage's object
static inline void UpdateOthers(RPBoxStage* pStage, Unk802DFFE4_Scene* pScene) { // fabricated
    for (int i = 0; i < 2; i++) {
        fn_801C01C8(pScene->mpUnkE8[i]->mpUnk154, pStage->mpObject, 1.0f);
    }

    for (int i = 0; i < 2; i++) {
        if (fn_801C0FF4(pScene->mpUnkF0[i]->mpUnk17C, pStage->mpObject,
                        1.0f) != 0) {
            pScene->mpUnkF0[i]->vf12(0x1000);
        }
    }
}

/**
 * @brief Tests the players against the stage and the ropes
 *
 * @param pStage Stage
 * @param pScene Boxing scene
 */
extern "C" void fn_802DFFE4(RPBoxStage* pStage, Unk802DFFE4_Scene* pScene) {
    fn_801C01C8(pScene->mpUnkE0->mpUnk270, pStage->mpObject, 1.0f);
    fn_801C0FF4(pScene->mpUnkE4->mpUnk4F4, pStage->mpObject, 1.0f);

    UpdateOthers(pStage, pScene);

    if (pStage->mMode != 0) {
        return;
    }

    Unk803C9080 hit;
    hit.ResetPush();

    Unk802DAA84Mtx* pMtx = pScene->mpUnkE4->mpUnk140;
    hit.mPos.x = pMtx->mPos.x;
    hit.mPos.y = pMtx->mPos.y;
    hit.mPos.z = pMtx->mPos.z;
    hit.SetRadius(3.0f);

    HitPairs(pStage, &hit);

    pMtx = pScene->mpUnkE0->mpUnk140;
    hit.mPos.x = pMtx->mPos.x;
    hit.mPos.y = pMtx->mPos.y;
    hit.mPos.z = pMtx->mPos.z;
    hit.SetRadius(2.0f);

    HitPairs(pStage, &hit);

    if (hit.unk20 == 1) {
        nw4r::math::VEC3 point;
        point.x = hit.unk24 + hit.unk30;
        point.y = hit.unk28 + hit.unk34;
        point.z = hit.unk2C + hit.unk38;

        static_cast<Unk802DFFE4_Bounds*>(pScene->mpUnkE4->mpUnk4F4)
            ->Add(point);
        fn_80302A48(pScene->mpUnkC4, pScene, reinterpret_cast<Vec*>(&point));
    }
}

/**
 * @brief Collision element of the stage (vtable lbl_803C9148)
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class RPBoxStageHit : public Unk803C9080 {
public:
    RPBoxStageHit(void* pOwner, u8 kind) : mpOwner(pOwner), mKind(kind) {}

    virtual ~RPBoxStageHit() {} // at 0x8
    virtual void unk0C();       // at 0xC
    virtual void unk10();       // at 0x10
    virtual void unk1C();       // at 0x1C

    void* mpOwner; // at 0x60
    u8 mKind;      // at 0x64
};

/**
 * @brief Object initialized by fn_802E0A04
 */
struct Unk802E0A04 {
    u8 pad00[0x10];            // at 0x0
    f32 unk10;                 // at 0x10
    f32 unk14;                 // at 0x14
    u8 pad18[0x74];            // at 0x18
    RPBoxStageHit* unk8C;      // at 0x8C
    RPBoxStageHit* arr90[5];   // at 0x90
    RPGrpCaptureTexture* unkA4; // at 0xA4
};

/**
 * @brief Builds the object's sub-objects and capture texture
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_802E0A04(Unk802E0A04* pObj) {
    pObj->unk8C = new RPBoxStageHit(pObj, 0);
    pObj->unk8C->unk0C();

    for (int i = 0; i < 5; i++) {
        pObj->arr90[i] = new RPBoxStageHit(pObj, 1);
        pObj->arr90[i]->unk0C();
    }

    pObj->unk10 = 0.01f;
    pObj->unk14 = 0.001f;

    pObj->unkA4 =
        new RPGrpCaptureTexture(static_cast<Unk802E0364_Glb*>(lbl_804BF958)->mpScreen, GX_TF_RGB565, 0);

    pObj->unkA4->GetCapTexture()->setWrapS(GX_REPEAT);
    pObj->unkA4->GetCapTexture()->setWrapT(GX_REPEAT);
    pObj->unkA4->SetEfbFlags(6);
    pObj->unkA4->GetCapTexture()->setClearColor(nw4r::ut::Color(0));
}

/**
 * @brief Initializes the object and its fields
 *
 * @param pObj Object to initialize
 * @return The initialized object
 */
extern "C" void* fn_802E0C58(Unk802E0C58* pObj) {
    fn_801C2A20(pObj);

    pObj->vtable = (void*)lbl_803C9100;
    pObj->unkA8 = 0;
    pObj->unkC8 = (void*)lbl_803C9168;
    pObj->unkB0 = 0xFFFFFFFF;
    pObj->unkB8 = 0xFFFFFFFF;
    pObj->unkB4 = 0xFFFFFFFF;
    pObj->unkAC = 0xFFFFFFFF;
    pObj->unkC0 = 0.0f;
    pObj->unkBC = 0.0f;
    pObj->unkC4 = 0;
    pObj->unk18 = 0;
    pObj->unk1C = 0;
    pObj->unk20 = 0;
    pObj->unk24 = 0;
    pObj->unk28 = 0;
    pObj->unk2C = 0;
    pObj->unk30 = 0;
    pObj->unk34 = 0;

    return pObj;
}

/**
 * @brief Sets the object's position to the value held by the global manager
 */
extern "C" void fn_802E0364(Unk802E0C58Obj* pObj) {
    RPBoxStageObject* pObject = pObj->mpObject;
    f32 value = static_cast<Unk802E0364_Glb*>(lbl_804BF958)->unk9C->unkSlots[0]->unk138;
    nw4r::math::VEC3 vec;

    vec.x = 0.0f;
    vec.z = 0.0f;
    vec.y = value;

    pObject->mPos = vec;
}
/**
 * @brief Advances the stage's state machine and the model of the current mode
 */
extern "C" void fn_802DF174(Unk802E0C58Obj* pObj) {
    pObj->mState.Calc(lbl_804BDC30);

    switch (pObj->mState.mState) {
    case 0: {
        f32 zero;
        f32 timer;
        timer = pObj->mState.mTimer;
        zero = 0.0f;
        if (zero == timer) {
            pObj->mUnkA8 |= 4;
            UnkBoxScene* pScene = static_cast<UnkBoxScene*>(lbl_804BF958);
            pScene->mpMgr->mpInfo->mpCamera->RequestState(1);
        }

        if (pObj->mState.mPrevState == ERPBoxState_1 && pObj->mState.mTimer > 1.0f &&
            pObj->mState.mUnk18 == 0) {
            pObj->mpModels[1]->GetModelAnm()->Cancel(
                RPGrpModelAnm::Anm_TexPat, 0);

            RPGrpTexture texture(pObj->mpCaptureTexture);
            pObj->mpModels[1]->ReplaceTexture(
                "box_TV.2", texture, true);

            pObj->mpModels[1]->GetModelAnm()->Cancel(
                RPGrpModelAnm::Anm_TexSrt, 0);
            pObj->mpModels[1]->GetModelAnm()->Start(
                RPGrpModelAnm::Anm_TexSrt, 1, 0.0f);
            pObj->mpModels[1]->GetModelAnm()->SetUpdateRate(
                RPGrpModelAnm::Anm_TexSrt, 1, 0.0f);
            pObj->mState.mUnk18 = 1;
            return;
        }

        if (pObj->mState.mTimer >= 1200.0f) {
            pObj->mState.mNextState = ERPBoxState_1;
        }
        break;
    }

    case 1: {
        f32 zero;
        f32 timer;
        f32 threshold;
        timer = pObj->mState.mTimer;
        zero = 0.0f;
        threshold = 15.0f;

        if (zero == timer) {
            UnkBoxScene* pScene = static_cast<UnkBoxScene*>(lbl_804BF958);
            pScene->mpMgr->mpInfo->mpCamera->RequestState(2);

            pObj->mUnkD0 = 0.0f;
            pObj->mUnkCC++;
            if (pObj->mUnkCC > 4) {
                pObj->mUnkCC = 0;
            }

            pObj->mpModels[1]->GetModelAnm()->Start(
                RPGrpModelAnm::Anm_TexPat, 0, 1.0f);
            pObj->mpModels[1]->GetModelAnm()->SetUpdateRate(
                RPGrpModelAnm::Anm_TexPat, 0, 0.0f);
            pObj->mpModels[1]->GetModelAnm()->Cancel(
                RPGrpModelAnm::Anm_TexSrt, 1);
            pObj->mpModels[1]->GetModelAnm()->Start(
                RPGrpModelAnm::Anm_TexSrt, 0, 0.0f);
            pObj->mUnkA8 &= ~4;
        }

        s32 active = 0;
        if (threshold < pObj->mState.mTimer &&
            pObj->mState.mTimer < 800.0f + threshold) {
            active = 1;
        }
        if (active != 0) {
            pObj->mUnkD0 += fn_802CACB8(lbl_804BF958);
        }

        pObj->mpModels[1]->GetModelAnm()->SetFrame(
            RPGrpModelAnm::Anm_TexSrt, 0,
            800.0f * (f32)pObj->mUnkCC + pObj->mUnkD0);
        pObj->mpModels[1]->GetModelAnm()->SetUpdateRate(
            RPGrpModelAnm::Anm_TexSrt, 0, 0.0f);

        if (pObj->mState.mTimer >= 1.0f + (2.0f * threshold + 800.0f)) {
            UnkBoxScene* pScene = static_cast<UnkBoxScene*>(lbl_804BF958);
            if (pScene->mpA0->mState == 4) {
                pObj->mState.Reset(ERPBoxState_1);
            } else {
                pObj->mState.mNextState = ERPBoxState_0;
            }
        }
        break;
    }
    }
}

/**
 * @brief Resets the object when it is not running
 */
extern "C" void fn_802E03A0(Unk802E0C58Obj* pObj) {
    switch (pObj->mMode) {
    case 0:
        fn_802DF174(pObj);
        break;
    }
}

extern "C" void fn_801DABE8(void* pObj, void* pArg);
extern "C" void fn_801DAABC(void* pObj, void* pArg);
extern "C" void fn_802328F4(void* pObj, void* pArg);
extern const nw4r::math::VEC3* const lbl_803C90E8[5];

//! Points the scene's light, fog, light map and bloom at the mode's resources
static inline void LoadStageScene(Unk802E0C58Obj* pObj) { // fabricated
    RPGrpLightManager* pLightMgr;
    RPGrpDrawPathLightMap* pLightMap;
    RPGrpDrawPathBloom* pBloom;
    RPGrpFogManager* pFogMgr;

    RPGrpModelScene* pScene =
        RPGrpModelManager::GetCurrent()->GetModelScene(0);
    pLightMgr = pScene->mpLightManager;
    pFogMgr = pScene->mpFogManager;

    pLightMap = RPGrpModelManager::GetCurrent()
                    ->GetDrawPathManager(0)
                    ->GetDrawPathLightMap();
    pBloom = RPGrpModelManager::GetCurrent()
                 ->GetDrawPathManager(0)
                 ->GetDrawPathBloom();

    pLightMgr->LoadScnLight(pObj->mHandles[pObj->mMode],
                            sResNames[pObj->mMode], 0.0f, -1);
    pFogMgr->LoadScnFog(pObj->mHandles[pObj->mMode],
                        sResNames[pObj->mMode], 0.0f);

    if (pObj->mMode == 0) {
        fn_801DABE8(pLightMgr, fn_802CA910(sLightNames[pObj->mMode]));
    } else {
        s32 index = static_cast<Unk802E0364_Glb*>(lbl_804BF958)->unkAC->unk0 - 1;
        fn_801DABE8(pLightMgr, fn_802CA910(sLightNames[index]));
    }

    void* pLightName = fn_802CA910(sLightMapNames[pObj->mMode]);
    fn_801DAABC(pLightMap->GetLightTextureManager(), pLightName);
    void* pBloomName = fn_802CA910(sBloomNames[pObj->mMode]);
    fn_802328F4((u8*)pBloom->GetBloom() + 0x7C, pBloomName);
}

/**
 * @brief Loads the stage scene resources for the current mode
 */
extern "C" void fn_802E03B8(Unk802E0C58Obj* pObj) {
    BOOL mode = TRUE;
    BOOL isMenu = TRUE;
    s32 state = static_cast<Unk802E0364_Glb*>(lbl_804BF958)->unkAC->unk0;
    if (state != 2 && state != 3) isMenu = FALSE;
    if (!isMenu && state != 4) mode = FALSE;
    pObj->mMode = mode != 0;

    LoadStageScene(pObj);

    RPBoxStageObject* pObject = pObj->mpObject;
    pObject->unk4 = 3;
    pObject->unk44 = RPUtlDohMath::AXIS_YP.x;
    pObject->unk48 = RPUtlDohMath::AXIS_YP.y;
    pObject->unk4C = RPUtlDohMath::AXIS_YP.z;
    if (!(pObject->mFlags & 1)) {
        pObject->mScale.x = pObject->mScale.y = pObject->mScale.z = 1e20f;
    }

    switch (pObj->mMode) {
    case 0:
        pObj->mState.Reset(ERPBoxState_1);
        pObj->mUnkCC = 0;
        pObj->mUnkD0 = 0.0f;
        for (int i = 0; i < 4; i++) {
            fn_802DEDDC((Unk802DEDDC_Obj*)pObj->mpPair[i]);
        }
        break;
    case 1:
        for (int i = 0; i < 5; i++) {
            Vec positions[5] = {
                {-132.0f, 0.0f, 0.0f},
                {0.0f, 0.0f, -110.0f},
                {132.0f, 0.0f, 0.0f},
                {0.0f, 0.0f, 14.0f},
                {0.0f, 32.0f, 0.0f},
            };
            nw4r::math::VEC3 pos;
            pos.x = positions[i].x;
            pos.y = positions[i].y;
            pos.z = positions[i].z;
            pObj->mpObjects[i]->SetPos(pos);
            RPBoxStageObject* pObject = pObj->mpObjects[i];
            pObject->unk4 = 3;
            const nw4r::math::VEC3* pAxis = lbl_803C90E8[i];
            pObject->unk44 = pAxis->x;
            pObject->unk48 = pAxis->y;
            pObject->unk4C = pAxis->z;
            if (!(pObject->mFlags & 1)) {
                pObject->mScale.x = pObject->mScale.y = pObject->mScale.z =
                    1e20f;
            }
        }
        break;
    }
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802E0CEC(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802E0D2C(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * TODO(fork): R13 kept: the destructive destructor is written out by hand
 * because `Unk802E0C58Obj::~Unk802E0C58Obj() {}` emits 0x58 bytes against
 * retail's 0x5C - retail guards the base stub's destructor with a second null
 * check that no plain destructor body produces - and spelling it as the class
 * destructor would also move the mangled name onto the thunk that calls it
 * (fn_802DE634 for the sibling dtor fn_802DDED0).
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802E0BFC(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destructor
 */
RPBoxStagePair::~RPBoxStagePair() {}

/**
 * @brief Builds the object's entries and models
 */
RPBoxStagePair::RPBoxStagePair(u8 index) : mIndex(index) {
    static const char* sNames[] = {"box_rope", "box_rope_kage"};

    RPGrpModelResManager* pResMgr = RPGrpModelResManager::GetCurrent();
    RPGrpHandle handle = pResMgr->CreateData(
        RPGrpModelResManager::Type_ResFile,
        fn_802CA910("G3D/box_ring.brres"), 0);

    for (int i = 0; i < 2; i++) {
        mpModels[i] = RPGrpModel::Construct(handle, sNames[i], 3, 0, 0);
        mpModels[i]->CreateRecord(lbl_804C53D0);
    }
}
