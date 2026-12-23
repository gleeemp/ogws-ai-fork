#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80225530.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80227C3C.h>

#include <nw4r/math/math_arithmetic.h>
#include <nw4r/math/math_types.h>
#include <revolution/MTX.h>

#include <Pack/RPKernel/RPSysKokeshiManager.h>

#include <Pack/RPGraphics/RPGrpShadowTexture.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPUtility/RPUtlModel.h>

// Extern Functions
extern "C" void fn_801BE340(void* pObj);
extern "C" void fn_80249284(void* pObj);
extern "C" void fn_80225A00(void* pObj, int arg1, int arg2);
extern "C" s32 fn_8021C480(RPTnsSndObject* pObj);
extern "C" void fn_801BDDE0(f32* pOut, f32* pA, nw4r::math::MTX34* pB);
extern "C" int fn_801BE1A8(f32* pDst, f32* pSrc);
extern "C" void* fn_8021BD48();
extern "C" s32 fn_80216D84(void* pObj);
extern "C" f64 asin(f64 x);
extern "C" f32 lbl_804A4770[3];
extern "C" f32 lbl_804A477C[3];
extern "C" f32 lbl_804A4794[3];
extern "C" void fn_801BE348(void* pObj);
extern "C" void fn_80225F10(void* pObj, s32 arg);
extern "C" void fn_802263E4(void* pObj);
extern "C" void fn_80225530(void* pObj);
extern "C" void fn_8024929C(void* pObj, nw4r::math::VEC3* pVec);
extern "C" void fn_801BD8C0(void* pDst0, void* pDst1, void* pSrc);
extern "C" void fn_801FFE90(void* pObj);
extern "C" void fn_801FFCF8(void* pObj, f32 arg);
extern "C" void fn_801FFD00(void* pObj);
extern "C" void fn_801C7E80(void* pObj, s32 arg0, void* pArg, void* pAction);
extern "C" void* fn_8021CB48(void* pObj);
extern "C" void* spInstance__19RPSysKokeshiManager;

/**
 * @brief Sub-object pointed to by the object
 */
struct UnkTnsSub {
    u8 pad_00[0x4]; // offset 0x0, size 0x4
    u32 field_4;   // offset 0x4, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct UnkTns8022775C {
    u8 pad_00[0x4C];  // offset 0x0, size 0x4C
    UnkTnsSub* p4C;   // offset 0x4C, size 0x4
    UnkTnsSub* p50;   // offset 0x50, size 0x4
    UnkTnsSub* p54;   // offset 0x54, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct UnkTns80226D58 {
    u8 pad_00[0x8];   // offset 0x0, size 0x8
    void* field_8;    // offset 0x8, size 0x4
    u8 pad_C[0x40];   // offset 0xC, size 0x40
    void* field_4C;   // offset 0x4C, size 0x4
    void* field_50;   // offset 0x50, size 0x4
    void* field_54;   // offset 0x54, size 0x4
};

/**
 * @brief Stores three values into the object's sub-objects
 */
extern "C" void fn_8022775C(UnkTns8022775C* pObj, u32 arg0, u32 arg1,
                            u32 arg2) {
    pObj->p4C->field_4 = arg0;
    pObj->p50->field_4 = arg1;
    pObj->p54->field_4 = arg2;
}

/**
 * @brief Releases the object's sub-objects
 */
extern "C" void fn_80226D58(UnkTns80226D58* pObj) {
    fn_801BE340(pObj->field_50);
    fn_801BE340(pObj->field_4C);
    fn_801BE340(pObj->field_54);
    fn_80249284(pObj->field_8);
}

/**
 * @brief Forwards to a helper with fixed arguments
 */
extern "C" void fn_80226D4C(void* pObj) {
    fn_80225A00(pObj, 5, 1);
}

/**
 * @brief Forwards to a helper depending on the mode
 */
extern "C" void fn_80226D00(void* pObj, int mode) {
    switch (mode) {
    case 0:
        fn_80225A00(pObj, 3, 1);
        return;
    case 1:
        fn_80225A00(pObj, 4, 1);
        return;
    case 2:
        fn_80225A00(pObj, 7, 1);
        return;
    }
}

/**
 * @brief Registers the trial's models with the shadow texture and syncs state
 *
 * @param pObj Object
 */
extern "C" void fn_80226BCC(Unk803C4230* pObj) {
    pObj->unk0C();
    pObj->mUnk08 = *(u32*)((u8*)pObj->mpUnk04 + 0x1C);

    Unk803C4230Owner* pOwner = pObj->mpUnkAC;
    RPGrpModel* pModel = pObj->mpUnk50->mpModel;
    pModel->SetReverseCulling(pOwner->mUnk14 != 0);

    RPGrpShadowTexture* pShadow =
        *(RPGrpShadowTexture**)((u8*)pObj->mpUnk04 + 0x18);
    pShadow->ResetList();
    pShadow->AddModel(pObj->mpUnk4C->mpModel, 1.0f);
    pShadow->AddModel(pObj->mpUnk50->mpModel, 1.0f);
    pShadow->AddModel(pObj->mpUnk54->mpModel, 1.0f);
    pShadow->AddModelUseMaterial(
        (*(Unk803C4230Node**)((u8*)pObj->mUnk08 + 0x44))->mpModel, 1.0f);

    pObj->mpUnk50->mpModel->mpRecord =
        *(RPGrpModelRecord**)((u8*)pObj->mpUnk04 + 0x24);
    pObj->mpUnk4C->mpModel->mpRecord =
        *(RPGrpModelRecord**)((u8*)pObj->mpUnk04 + 0x28);

    if (*(s32*)((u8*)pObj->mpUnk04 + 0x2C) == 0) {
        pObj->mUnkB0 = 0;
    } else {
        pObj->mUnkB0 = *(s32*)((u8*)pObj->mpUnk04 + 0x20);
    }
}

/**
 * @brief Destructor
 */
Unk803C4230::~Unk803C4230() {}

/**
 * @brief Vector of three floats
 */
struct UnkTnsVec3 {
    f32 x; // offset 0x0, size 0x4
    f32 y; // offset 0x4, size 0x4
    f32 z; // offset 0x8, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct UnkTns80227BD8 {
    u8 pad_00[0x4];   // offset 0x0, size 0x4
    u32 field_4;      // offset 0x4, size 0x4
    u8 pad_08[0x8];   // offset 0x8, size 0x8
    u32 field_10;     // offset 0x10, size 0x4
    u32 field_14;     // offset 0x14, size 0x4
    u32 field_18[1];  // offset 0x18, size 0x4
    u8 pad_1C[0x7C];  // offset 0x1C, size 0x7C
    u32 field_98;     // offset 0x98, size 0x4
    u32 field_9C;     // offset 0x9C, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct UnkTns80227BD8Arg {
    u8 pad_00[0x40];  // offset 0x0, size 0x40
    u32 field_40;     // offset 0x40, size 0x4
    u8 pad_44[0x78];  // offset 0x44, size 0x78
    u32 field_BC;     // offset 0xBC, size 0x4
};

extern "C" const f32 lbl_804C26F8;
extern "C" const f32 lbl_804C26FC;
extern "C" const f32 lbl_804C26E8[2];
extern "C" void fn_8022A17C(void* pObj0, void* pObj1, void* pObj2, void* pObj3,
                            f32 value);
extern "C" void fn_80225D14(void* pObj);
extern "C" const f32 lbl_804C2778;
extern "C" UnkTnsVec3 lbl_804A6030[3];

/**
 * @brief Initialises the three skill vectors
 */
// TODO(fork): 80.33% registers: retail materialises one address per element
// (addi r5/r4/r3 off the base) for the y/z stores and keeps the base for x;
// mwcc folds the three element addresses into the base (15 instructions
// against retail's 18).
extern "C" void fn_802278D0() {
    UnkTnsVec3& rVec0 = lbl_804A6030[0];
    UnkTnsVec3& rVec1 = lbl_804A6030[1];
    UnkTnsVec3& rVec2 = lbl_804A6030[2];
    rVec0.x = 0.875f;
    rVec0.y = 0.0f;
    rVec0.z = lbl_804C2778;
    rVec1.x = 0.0f;
    rVec1.y = 0.0f;
    rVec1.z = 0.0f;
    rVec2.x = 0.0f;
    rVec2.y = 0.0f;
    rVec2.z = 0.0f;
}

extern Unk804BF768* lbl_804BF768;
extern void* lbl_804BF770;

extern "C" void fn_80216C14(void* pObj, u32 id);
extern "C" void fn_80216B98(void* pObj, void* pArg, s32 arg0, s32 arg1);
extern "C" void fn_80216C9C(void* pObj, void* pArg, s32 arg);
extern "C" void fn_80227C3C(void* pObj, void* pArg, u32 value);
extern "C" void fn_80242E4C(void* pObj, s32 index, u32 value);
extern "C" void fn_801C7CA0(void* pObj);

/**
 * @brief Object at 0x30 of the scene context, as fn_80227918 sees it
 */
struct UnkTns80227918Score {
    u8 pad_00[0x10]; // 0x0
    void* mpUnk10;   // 0x10 (the score display)
};

/**
 * @brief Object operated on by this unit
 */
struct UnkTns80227918 {
    u8 pad_00[0x38];  // 0x0
    s32 mCounts[2][5]; // 0x38 (per side and row)
    s32 mTally[6];    // 0x60 (rows a side has finished)
    s32 field_78;     // 0x78
    u8 pad_7C[0xC];    // 0x7C
    s32 field_88;     // 0x88
    u8 pad_8C[0x20];   // 0x8C
    s32 field_AC;     // 0xAC
};

/**
 * @brief Advances the sequence counter and notifies the scene
 */
extern "C" void fn_80227918(UnkTns80227918* pObj, s32 arg1) {
    s32 target = pObj->field_AC;
    s32 limit = ((Unk802356E4At770*)lbl_804BF770)->mUnk0C;

    if (pObj->field_78 < ((Unk802356E4At770*)lbl_804BF770)->mUnk0C) {
        s32* pCount = &pObj->mCounts[arg1][pObj->field_78];
        s32 count = *pCount + 1;
        *pCount = count;

        if (count == target) {
            s32 half = (limit + 1) / 2;
            s32 tally = pObj->mTally[arg1] + 1;
            pObj->mTally[arg1] = tally;

            if (half == tally) {
                pObj->field_88 = 3;
                fn_80216C14(pObj, 0x39);
            } else {
                pObj->field_88 = 2;
                s32 next = pObj->field_78 + 1;
                pObj->field_78 = next;
                pObj->mCounts[0][next] = 0;
                pObj->mCounts[1][pObj->field_78] = 0;
            }
        }

        fn_80242E4C(((UnkTns80227918Score*)lbl_804BF768->mpUnk30)->mpUnk10,
                    arg1, *pCount);
    }
}

/**
 * @brief Object operated on by this unit
 */
struct UnkTns80227A10 {
    u8 pad_00[0x4];   // 0x0
    s32 field_4;      // 0x4
    u8 pad_08[0x8];   // 0x8
    u32 field_10;     // 0x10
    u8 pad_14[0x6C];  // 0x14
    s32 field_80;     // 0x80
    s32 field_84;     // 0x84
};

/**
 * @brief Handles the mode-specific scene transitions
 */
extern "C" void fn_80227A10(UnkTns80227A10* pObj, void* pArg, int mode) {
    switch (mode) {
    case 0:
        if (pObj->field_4 != 2) {
            break;
        }
        fn_80216C14(pObj, 0x36);
        fn_80227C3C(pObj, pArg, pObj->field_10);
        pObj->field_80 = 1;
        fn_80216B98(pObj, pArg, 0, -1);
        break;
    case 1:
        if (pObj->field_4 != 2) {
            break;
        }
        fn_80216C14(pObj, 0x38);
        fn_80227C3C(pObj, pArg, pObj->field_10);
        break;
    case 2:
        if (pObj->field_4 != 2) {
            break;
        }
        fn_80216C14(pObj, 0x35);
        fn_80227C3C(pObj, pArg, pObj->field_10 ^ 1);
        fn_80216B98(pObj, pArg, 2, -1);
        break;
    case 3:
        fn_80216C14(pObj, 0x38);
        if (pObj->field_84 == -1) {
            pObj->field_84 = 1;
        } else {
            pObj->field_84 = pObj->field_84 + 1;
        }
        if (pObj->field_84 == 1) {
            pObj->field_80 = 2;
            fn_80216C9C(pObj, pArg, 6);
        } else {
            pObj->field_80 = 3;
            fn_80227C3C(pObj, pArg, pObj->field_10);
        }
        break;
    case 4:
        fn_80216C14(pObj, 0x38);
        fn_80216C9C(pObj, pArg, 6);
        pObj->field_80 = 4;
        if (pObj->field_84 == -1) {
            pObj->field_84 = 0;
        }
        break;
    case 5:
        break;
    case 6:
        if (pObj->field_4 != 3) {
            pObj->field_4 = 3;
        }
        break;
    case 7:
    case 8:
        break;
    case 9:
        fn_801C7CA0(lbl_804BF768->mpUnk2C);
        break;
    }
}

/**
 * @brief Updates the object's state from the argument and mode
 */
extern "C" void fn_80227BD8(UnkTns80227BD8* pObj, UnkTns80227BD8Arg* pArg,
                            int mode) {
    switch (mode) {
    case 0:
        pArg->field_BC = 2;
        pObj->field_4 = 2;
        pObj->field_9C = pArg->field_40;
        break;
    case 1:
        u32 prev = pObj->field_14;
        u32 val = pObj->field_18[pArg->field_40] & 1;
        pObj->field_98 = pObj->field_9C;
        pObj->field_10 = (prev ^ val) ^ 1;
        pObj->field_9C = pArg->field_40;
        break;
    }
}

extern "C" int fn_80225C60(Unk803C4230* pObj, int idx) {
    if (pObj->mpUnkAC->mUnk14 != 0) {
        switch (idx) {
        case 0:
            idx = 5;
            break;
        case 1:
            idx = 6;
            break;
        case 2:
            idx = 3;
            break;
        case 3:
            idx = 4;
            break;
        case 4:
            idx = 0xC;
            break;
        case 5:
            idx = 0xD;
            break;
        case 6:
            idx = 0xA;
            break;
        case 7:
            idx = 0xB;
            break;
        case 8:
            idx = 0x10;
            break;
        case 9:
            idx = 0x11;
            break;
        case 10:
            idx = 0xE;
            break;
        case 11:
            idx = 0xF;
            break;
        case 12:
            idx = 2;
            break;
        case 13:
            idx = 1;
            break;
        case 14:
            idx = 9;
            break;
        case 15:
            idx = 8;
            break;
        case 16:
        case 17:
            break;
        }
    }
    return idx;
}

/**
 * @brief Node at 0x4C of the object below, as this function sees it
 */
struct UnkTns802265B4Node {
    char pad_00[0x8]; // offset 0x0, size 0x8
    nw4r::math::VEC3 mPos;  // offset 0x8, size 0xC
    nw4r::math::MTX33 mRot; // offset 0x14, size 0x24
};

/**
 * @brief Scene pointer held at 0x4 of the object below
 */
struct UnkTns802265B4Scene {
    char pad_00[0x40]; // offset 0x0, size 0x40
    s32 field_40;      // offset 0x40, size 0x4
    char pad_44[0x78]; // offset 0x44, size 0x78
    u32 field_BC;      // offset 0xBC, size 0x4
    u32 mFlags;        // offset 0xC0, size 0x4
};

/**
 * @brief Object this function operates on
 */
struct UnkTns802265B4 {
    char pad_00[0x4];    // offset 0x0, size 0x4
    UnkTns802265B4Scene* mpScene; // offset 0x4, size 0x4
    char pad_08[0x44];   // offset 0x8, size 0x44
    UnkTns802265B4Node* mpNode4C; // offset 0x4C, size 0x4
    void* mpNode50;      // offset 0x50, size 0x4
    char pad_54[0x4];    // offset 0x54, size 0x4
    f32 mAngleX;         // offset 0x58, size 0x4
    f32 mAngleY;         // offset 0x5C, size 0x4
    char pad_60[0x4C];   // offset 0x60, size 0x4C
    Unk803C4230Owner* mpOwner; // offset 0xAC, size 0x4
    char pad_B0[0x12];   // offset 0xB0, size 0x12
    u16 field_C2;        // offset 0xC2, size 0x2
};

/**
 * @brief Table reached from offset 0x44 of the model of the 0x50 node
 *
 * fabricated: the class is not named in the binary; only the entry at 0x3C
 * and its arguments are read from the retail call, which passes the model
 * itself as the first argument.
 */
struct UnkTns802265B4Vtbl {
    char pad_00[0x3C]; // offset 0x0, size 0x3C
    void (*field_3C)(void* pThis, u16 arg, nw4r::math::MTX34* pMtx,
                     void* pArg); // offset 0x3C, size 0x4
    void* (*field_40)(void* pThis, s32 arg); // offset 0x40, size 0x4
    char pad_44[0x10];                      // offset 0x44, size 0x10
    void (*field_54)(void* pThis, s32 arg0, s32 arg1,
                     f32 arg2);   // offset 0x54, size 0x4
    char pad_58[0x4]; // offset 0x58, size 0x4
    u16 (*field_5C)(void* pThis); // offset 0x5C, size 0x4
};

/**
 * @brief Model of the 0x50 node, as this function sees it
 */
struct UnkTns802265B4Model {
    char pad_00[0x44];                // offset 0x0, size 0x44
    UnkTns802265B4Vtbl* mpVtbl;       // offset 0x44, size 0x4
};

/**
 * @brief Table reached from offset 0x44 of the 0x50 node, as fn_802263E4 uses it
 *
 * fabricated: the entry at 0x3C takes this, a joint index and the matrix; the
 * retail call sets no fourth argument.
 */
struct UnkTns802263E4Vtbl {
    char pad_00[0x3C]; // offset 0x0, size 0x3C
    void (*field_3C)(void* pThis, u16 arg,
                     nw4r::math::MTX34* pMtx); // offset 0x3C, size 0x4
};

struct UnkTns802263E4Model {
    char pad_00[0x44];               // offset 0x0, size 0x44
    UnkTns802263E4Vtbl* mpVtbl;      // offset 0x44, size 0x4
};

extern "C" const f32 lbl_804C2718;
extern "C" void fn_801BDA58(nw4r::math::MTX33* pOut,
                            const nw4r::math::MTX33* pA,
                            const nw4r::math::MTX33* pB, f32 t);

/**
 * @brief Object fn_802263E4 operates on
 */
struct Unk802263E4Obj {
    u8 pad_00[0x4];  // offset 0x0
    u8* field_4;     // offset 0x4
    u8* field_8;     // offset 0x8
    u8 pad_0C[0x44]; // offset 0xC
    void* field_50;  // offset 0x50
    u8 pad_54[0xC];  // offset 0x54
    f32 field_60;    // offset 0x60
    u8 pad_64[0x48]; // offset 0x64
    u8* field_AC;    // offset 0xAC
    u8 pad_B0[0x10]; // offset 0xB0
    u16 field_C0;    // offset 0xC0
};

/**
 * @brief Rebuilds the node's matrix and blends the object's position into it
 *
 * @param pObj Object
 */
// TODO(fork): 92.38% registers: the table call is now a real RPGrpModel
// method (r12), but the scene pointer and the paired stores are still
// allocated and scheduled differently.
extern "C" void fn_802263E4(void* pArg) {
    Unk802263E4Obj* pObj = (Unk802263E4Obj*)pArg;
    nw4r::math::VEC3 pos;
    nw4r::math::MTX33 rotA;
    nw4r::math::MTX34 mtx;
    nw4r::math::MTX33 rotB;

    RPGrpModel* pModel = *(RPGrpModel**)((u8*)pObj->field_50 + 4);
    pModel->GetWorldMtx(pObj->field_C0, &mtx);

    rotA.a[0] = mtx.m[0][0];
    rotA.a[1] = mtx.m[1][0];
    rotA.a[2] = mtx.m[2][0];
    rotA.a[3] = mtx.m[0][1];
    rotA.a[4] = mtx.m[1][1];
    rotA.a[5] = mtx.m[2][1];
    rotA.a[6] = mtx.m[0][2];
    rotA.a[7] = mtx.m[1][2];
    rotA.a[8] = mtx.m[2][2];

    pos.x = mtx.m[0][3] + mtx.m[0][0] * lbl_804A6030[0].x +
            mtx.m[0][1] * lbl_804A6030[0].y +
            mtx.m[0][2] * lbl_804A6030[0].z;
    pos.y = mtx.m[1][3] + mtx.m[1][0] * lbl_804A6030[0].x +
            mtx.m[1][1] * lbl_804A6030[0].y +
            mtx.m[1][2] * lbl_804A6030[0].z;
    pos.z = mtx.m[2][3] + mtx.m[2][0] * lbl_804A6030[0].x +
            mtx.m[2][1] * lbl_804A6030[0].y +
            mtx.m[2][2] * lbl_804A6030[0].z;

    u8* pScene = *(u8**)(pObj->field_4 + 0x14);
    rotB = *(nw4r::math::MTX33*)(pScene + 0x30);

    if (*(s32*)(pObj->field_AC + 0x14) != 0) {
        nw4r::math::VEC3Scale((nw4r::math::VEC3*)&rotB.a[0],
                              (nw4r::math::VEC3*)&rotB.a[0], lbl_804C2718);
        nw4r::math::VEC3Scale((nw4r::math::VEC3*)&rotB.a[6],
                              (nw4r::math::VEC3*)&rotB.a[6], lbl_804C2718);
        rotA.a[0] = -rotA.a[0];
        rotA.a[1] = -rotA.a[1];
        rotA.a[2] = -rotA.a[2];
    }

    nw4r::math::VEC3Lerp((nw4r::math::VEC3*)(pObj->field_8 + 8), &pos,
                         (nw4r::math::VEC3*)(pScene + 0x24), pObj->field_60);
    fn_801BDA58((nw4r::math::MTX33*)(pObj->field_8 + 0x14), &rotA, &rotB,
                pObj->field_60);
}

/**
 * @brief Advances the object's leaning state for one frame
 */
// TODO(fork): 76.37% jump table: the mode switch's blocks are laid out in
// another order than retail's and its jump table is a named external symbol;
// the saved FPR assignment differs (retail keeps f25..f31).
extern "C" void fn_80225F10(void* pObj, s32) {
    u8* pBytes = (u8*)pObj;
    RPGrpModel* pModel = *(RPGrpModel**)((u8*)*(void**)(pBytes + 0x50) + 4);
    RPGrpModelAnm* pAnm = pModel->GetModelAnm();
    f32 ratio = (*(f32*)((u8*)*(void**)((u8*)*(void**)(pBytes + 4) + 0xC) +
                         0x48) -
                 0.4f) /
                0.6f;
    if (ratio < 0.0f) {
        ratio = 0.0f;
    }

    *(s32*)(pBytes + 0xBC) += 1;

    f32* pVec = (f32*)fn_8021CB48(*(void**)(pBytes + 4));
    f32 len = nw4r::math::FSqrt(pVec[0] * pVec[0] + pVec[2] * pVec[2]);

    switch (*(s32*)(pBytes + 0xD0)) {
    case 0:
        if (*(s32*)(pBytes + 0xBC) < 5) {
            break;
        }
        *(f32*)(pBytes + 0xDC) = ratio;
        if (len < 0.01f) {
            fn_80225A00(pObj, 0, 0);
        } else if (pVec[0] > 0.0f) {
            fn_80225A00(pObj, 1, 1);
        } else {
            fn_80225A00(pObj, 2, 1);
        }
        break;
    case 1:
        *(f32*)(pBytes + 0xDC) = ratio;
        if (len > 0.009f) {
            if (pVec[0] < (-0.005f)) {
                fn_80225A00(pObj, 0, 1);
            } else {
                fn_80225A00(pObj, 1, 0);
            }
        } else {
            fn_80225A00(pObj, 0, 1);
        }
        break;
    case 2:
        *(f32*)(pBytes + 0xDC) = ratio;
        if (len > 0.009f) {
            if (pVec[0] > 0.005f) {
                fn_80225A00(pObj, 0, 1);
            } else {
                fn_80225A00(pObj, 2, 0);
            }
        } else {
            fn_80225A00(pObj, 0, 1);
        }
        break;
    case 3:
    case 4:
    case 7:
        if (*(s32*)(pBytes + 0xBC) < 30) {
            break;
        }
        if (*(s32*)(pBytes + 0xBC) < 5) {
            break;
        }
        *(f32*)(pBytes + 0xDC) = ratio;
        if (len < 0.01f) {
            fn_80225A00(pObj, 0, 0);
        } else if (pVec[0] > 0.0f) {
            fn_80225A00(pObj, 1, 1);
        } else {
            fn_80225A00(pObj, 2, 1);
        }
        break;
    case 6:
        if (*(s32*)((u8*)*(void**)(pBytes + 4) + 0xC8) == 0) {
            fn_80225A00(pObj, 0, 1);
        }
        break;
    }

    {
        Unk8022C11C* pRamp = (Unk8022C11C*)(pBytes + 0xE0);
        s32 mode = *(s32*)(pBytes + 0xD0);

        if ((u32)(mode - 1) <= 1) {
            pRamp->mRate =
                *(f32*)(pBytes + 0xB4) * (9.5f * len);
            {
                f32 rampValue = pRamp->mValue;
                f32 limit = pRamp->mLimit;

                if (*(f32*)(pBytes + 0xC4) >= 0.0f) {
                    f32 threshold = 0.5f * limit;
                    const f32* pEntry = &lbl_804C26E8[1];
                    s32 i = 1;
                    do {
                        f32 a = *pEntry - *(f32*)(pBytes + 0xC4);
                        if (a < 0.0f) {
                            a += limit;
                        }
                        f32 b = rampValue - *pEntry;
                        if (b < 0.0f) {
                            b += limit;
                        }
                        if (a + b < threshold) {
                            f32 t = len / 0.23f;
                            if (t > 1.0f) {
                                t = 1.0f;
                            } else if (t < 0.0f) {
                                t = 0.0f;
                            }
                            fn_8022A17C(
                                *(void**)((u8*)*(void**)(pBytes + 4) + 4),
                                *(void**)((u8*)*(void**)(pBytes + 4) + 0x40),
                                *(void**)((u8*)*(void**)((u8*)*(void**)((u8*)lbl_804BF768 +
                                                         0x28) +
                                              0x34) +
                                          0x10),
                                *(void**)(pBytes + 4), t);
                        }
                        pEntry--;
                    } while (--i >= 0);
                }
                *(f32*)(pBytes + 0xC4) = rampValue;
            }
        }

        if (pRamp->IsArrived()) {
            if (mode == 5) {
                fn_80225A00(pObj, 6, 1);
            } else if ((mode >= 3 && mode <= 4) || mode == 7) {
                fn_80225A00(pObj, 0, 1);
            }
        }
        pRamp->Update();

        {
            s32 idx = fn_80225C60((Unk803C4230*)pObj, *(s32*)(pBytes + 0xD4));
            pAnm->Start(RPGrpModelAnm::Anm_Chr, (u16)idx, 0.0f);
            pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, (u16)idx, 0.0f);
            pAnm->SetFrame(RPGrpModelAnm::Anm_Chr, (u16)idx, pRamp->mValue);
        }
        {
            s32 idx = fn_80225C60((Unk803C4230*)pObj, *(s32*)(pBytes + 0xD8));
            pAnm->Start(RPGrpModelAnm::Anm_Chr, (u16)idx, 0.0f);
            pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, (u16)idx, 0.0f);
            pAnm->SetFrame(RPGrpModelAnm::Anm_Chr, (u16)idx, pRamp->mValue);
        }
    }

    fn_80225D14(pObj);
}

/**
 * @brief Turns the 0x4C node towards its target
 */
// TODO(fork): 92.80% big: the table call at 0x44 and the mode test at 0xBC
// are hypotheses from the retail sequences; scheduling left.
extern "C" void fn_802265B4(UnkTns802265B4* pObj) {
    nw4r::math::MTX34 mtx;
    UnkTns802265B4Model* pModel =
        *(UnkTns802265B4Model**)((u8*)pObj->mpNode50 + 4);
    pModel->mpVtbl->field_3C(pModel, pObj->field_C2, &mtx, pObj->mpNode50);

    UnkTns802265B4Node* pNode = pObj->mpNode4C;
    pNode->mPos.x = mtx.m[0][3];
    pNode->mPos.y = mtx.m[1][3];
    pNode->mPos.z = mtx.m[2][3];

    f32 basis[9];
    if (pObj->mpOwner->mUnk14 != 0) {
        basis[0] = -mtx.m[0][2];
        basis[1] = -mtx.m[1][2];
        basis[2] = -mtx.m[2][2];
        basis[3] = mtx.m[0][0];
        basis[4] = mtx.m[1][0];
        basis[5] = mtx.m[2][0];
        basis[6] = mtx.m[0][1];
        basis[7] = mtx.m[1][1];
        basis[8] = mtx.m[2][1];
    } else {
        basis[0] = mtx.m[0][2];
        basis[1] = mtx.m[1][2];
        basis[2] = mtx.m[2][2];
        basis[3] = mtx.m[0][0];
        basis[4] = mtx.m[1][0];
        basis[5] = mtx.m[2][0];
        basis[6] = mtx.m[0][1];
        basis[7] = mtx.m[1][1];
        basis[8] = mtx.m[2][1];
    }

    UnkTns802265B4Scene* pScene = pObj->mpScene;
    if ((pScene->mFlags & 4) != 0 || pScene->field_BC == 1) {
        pNode->mRot.a[0] = basis[0];
        pNode->mRot.a[1] = basis[1];
        pNode->mRot.a[2] = basis[2];
        pNode->mRot.a[3] = basis[3];
        pNode->mRot.a[4] = basis[4];
        pNode->mRot.a[5] = basis[5];
        pNode->mRot.a[6] = basis[6];
        pNode->mRot.a[7] = basis[7];
        pNode->mRot.a[8] = basis[8];
        pObj->mAngleX = 0.0f;
        pObj->mAngleY = 0.0f;
        return;
    }

    if ((pScene->mFlags & 0x10) != 0) {
        pObj->mAngleY = 0.0f;
        pObj->mAngleX = 50.0f;

        nw4r::math::MTX34 rot;
        nw4r::math::MTX34RotXYZFIdx(
            &rot, 0.7111111f * pObj->mAngleX, 0.7111111f * pObj->mAngleY,
            0.0f);

        f32 out[9];
        fn_801BDDE0(out, basis, &rot);
        pNode->mRot.a[0] = out[3];
        pNode->mRot.a[1] = out[4];
        pNode->mRot.a[2] = out[5];
        pNode->mRot.a[3] = out[6];
        pNode->mRot.a[4] = out[7];
        pNode->mRot.a[5] = out[8];
        pNode->mRot.a[6] = out[0];
        pNode->mRot.a[7] = out[1];
        pNode->mRot.a[8] = out[2];
        return;
    }

    f32 target[3];
    if ((pScene->mFlags & 2) != 0) {
        u8* pA = *(u8**)((u8*)lbl_804BF768 + 0x14);
        u8* pB = *(u8**)(pA + 0x18);
        u8* pTargetObj = *(u8**)(pB + 0x2C);
        target[0] = *(f32*)(pTargetObj + 8);
        target[1] = *(f32*)(pTargetObj + 0xC);
        target[2] = *(f32*)(pTargetObj + 0x10);
    } else {
        void* pFound = fn_8021BD48();
        if (pFound != NULL) {
            target[0] = *(f32*)((u8*)pFound + 8);
            target[1] = *(f32*)((u8*)pFound + 0xC);
            target[2] = *(f32*)((u8*)pFound + 0x10);
        } else {
            s32 index = fn_80216D84(
                *(void**)((u8*)*(u8**)((u8*)lbl_804BF768 + 0x24) + 0x1A0));
            if (index == pScene->field_40) {
                target[0] = lbl_804A4770[0];
                target[1] = lbl_804A4770[1];
                target[2] = lbl_804A4770[2];
            } else {
                u8* pEntry = *(u8**)((u8*)lbl_804BF768 + 0x18) + index * 4;
                void* pEntryObj = *(void**)(pEntry + 4);
                target[0] = *(f32*)((u8*)pEntryObj + 0x44);
                target[1] = *(f32*)((u8*)pEntryObj + 0x48);
                target[2] = *(f32*)((u8*)pEntryObj + 0x4C);
            }
        }
    }

    f32 dir[3];
    dir[0] = target[0] - pNode->mPos.x;
    dir[1] = target[1] - pNode->mPos.y;
    dir[2] = target[2] - pNode->mPos.z;
    if (fn_801BE1A8(dir, dir) == 0) {
        dir[0] = lbl_804A4794[0];
        dir[1] = lbl_804A4794[1];
        dir[2] = lbl_804A4794[2];
    }

    f32 cross[3];
    PSVECCrossProduct((Vec*)&basis[3], (Vec*)dir, (Vec*)cross);
    if (fn_801BE1A8(cross, cross) == 0) {
        cross[0] = lbl_804A477C[0];
        cross[1] = lbl_804A477C[1];
        cross[2] = lbl_804A477C[2];
    }

    f32 scratch[3];
    PSVECCrossProduct((Vec*)dir, (Vec*)cross, (Vec*)scratch);

    f32 dot1 = dir[0] * basis[3] + dir[1] * basis[4] + dir[2] * basis[5];
    if (dot1 > 1.0f) {
        dot1 = 1.0f;
    } else if (dot1 < -1.0f) {
        dot1 = -1.0f;
    }

    f32 rejected[3];
    rejected[0] = dir[0] - basis[3] * dot1;
    rejected[1] = dir[1] - basis[4] * dot1;
    rejected[2] = dir[2] - basis[5] * dot1;
    if (fn_801BE1A8(rejected, rejected) == 0) {
        rejected[0] = lbl_804A4794[0];
        rejected[1] = lbl_804A4794[1];
        rejected[2] = lbl_804A4794[2];
    }

    f32 dot2 = rejected[0] * basis[0] + rejected[1] * basis[1] +
               rejected[2] * basis[2];
    f32 dotZ = rejected[0] * basis[6] + rejected[1] * basis[7] +
               rejected[2] * basis[8];
    if (dot2 > 1.0f) {
        dot2 = 1.0f;
    } else if (dot2 < -1.0f) {
        dot2 = -1.0f;
    }

    f32 angleY = (f32)asin((f64)dot2) * 57.295776f;
    if (dotZ < 0.0f) {
        if (angleY >= 0.0f) {
            angleY += 90.0f;
        } else {
            angleY -= 90.0f;
        }
    }

    f32 angleX = -((f32)asin((f64)dot1) * 57.295776f);
    if (angleX > 60.0f) {
        angleX = 60.0f;
    } else if (angleX < -60.0f) {
        angleX = -60.0f;
    }

    if (angleY > 90.0f) {
        angleY = 90.0f;
    } else if (angleY < -90.0f) {
        angleY = -90.0f;
    }

    pObj->mAngleX = 0.1f * (angleX - pObj->mAngleX) + pObj->mAngleX;
    pObj->mAngleY = 0.1f * (angleY - pObj->mAngleY) + pObj->mAngleY;

    nw4r::math::MTX34 rot;
    nw4r::math::MTX34RotXYZFIdx(
        &rot, 0.7111111f * pObj->mAngleX, 0.7111111f * pObj->mAngleY, 0.0f);

    f32 out[9];
    fn_801BDDE0(out, basis, &rot);
    pNode->mRot.a[0] = out[3];
    pNode->mRot.a[1] = out[4];
    pNode->mRot.a[2] = out[5];
    pNode->mRot.a[3] = out[6];
    pNode->mRot.a[4] = out[7];
    pNode->mRot.a[5] = out[8];
    pNode->mRot.a[6] = out[0];
    pNode->mRot.a[7] = out[1];
    pNode->mRot.a[8] = out[2];
}

/**
 * @brief Object at 0x8 of the object below, as this function sees it
 */
struct UnkTns80226DA0Scene8 {
    char pad_00[0x48]; // offset 0x0, size 0x48
    void* field_48;    // offset 0x48, size 0x4
    s32 field_4C;      // offset 0x4C, size 0x4
};

/**
 * @brief Action table of the objects at 0xC8 and 0xCC of the object below
 *
 * fabricated: the class is not named in the binary; only the four entries
 * this function calls are read from the retail calls.
 */
struct UnkTns80226DA0ActionVtbl {
    char pad_00[0xC];  // offset 0x0, size 0xC
    void (*field_C)(void* pThis);  // offset 0xC, size 0x4
    void (*field_10)(void* pThis); // offset 0x10, size 0x4
    char pad_14[0x6C]; // offset 0x14, size 0x6C
    void (*field_80)(void* pThis, void* pArg); // offset 0x80, size 0x4
    char pad_84[0x4];                          // offset 0x84, size 0x4
    void (*field_88)(void* pThis);             // offset 0x88, size 0x4
};

/**
 * @brief Action object held at 0xC8 and 0xCC of the object below
 */
struct UnkTns80226DA0Action {
    UnkTns80226DA0ActionVtbl* mpVtbl; // offset 0x0, size 0x4
};

/**
 * @brief Object this function operates on
 */
struct UnkTns80226DA0 {
    char pad_00[0x4];  // offset 0x0, size 0x4
    void* field_4;     // offset 0x4, size 0x4
    UnkTns80226DA0Scene8* field_8; // offset 0x8, size 0x4
    f32 field_C;       // offset 0xC, size 0x4
    f32 field_10;      // offset 0x10, size 0x4
    f32 field_14;      // offset 0x14, size 0x4
    nw4r::math::MTX33 field_18; // offset 0x18, size 0x24
    f32 field_3C;      // offset 0x3C, size 0x4
    f32 field_40;      // offset 0x40, size 0x4
    f32 field_44;      // offset 0x44, size 0x4
    char pad_48[0x4];  // offset 0x48, size 0x4
    UnkTns802265B4Node* mpNode4C; // offset 0x4C, size 0x4
    UnkTns802265B4Node* mpNode50; // offset 0x50, size 0x4
    UnkTns802265B4Node* mpNode54; // offset 0x54, size 0x4
    f32 field_58;      // offset 0x58, size 0x4
    f32 field_5C;      // offset 0x5C, size 0x4
    f32 field_60;      // offset 0x60, size 0x4
    char pad_64[0x4C]; // offset 0x64, size 0x4C
    void* field_B0;    // offset 0xB0, size 0x4
    char pad_B4[0x4];  // offset 0xB4, size 0x4
    s32 field_B8;      // offset 0xB8, size 0x4
    char pad_BC[0xC];  // offset 0xBC, size 0xC
    UnkTns80226DA0Action* field_C8; // offset 0xC8, size 0x4
    UnkTns80226DA0Action* field_CC; // offset 0xCC, size 0x4
};

/**
 * @brief Updates the scene object for one frame
 */
// TODO(fork): 89.10% registers: the material loop is a pointer walk where
// retail indexes from count-1, and the action-loop temporaries are scheduled
// differently; the paired stores at the start are false positives.
extern "C" void fn_80226DA0(UnkTns80226DA0* pObj) {
    if (pObj->field_B8 != 0) {
        ((RPSysKokeshiManager*)spInstance__19RPSysKokeshiManager)
            ->SetMatTevColorEffect(
                (RPGrpModel*)*(void**)((u8*)pObj->mpNode4C + 4), 0, 0x46,
                0x46, 0x5A);
        ((RPSysKokeshiManager*)spInstance__19RPSysKokeshiManager)
            ->SetMatTevColorEffect(
                (RPGrpModel*)*(void**)((u8*)pObj->mpNode50 + 4), 0, 0x46,
                0x46, 0x5A);
        ((RPSysKokeshiManager*)spInstance__19RPSysKokeshiManager)
            ->SetMatTevColorEffect(
                (RPGrpModel*)*(void**)((u8*)pObj->mpNode54 + 4), 0, 0x46,
                0x46, 0x5A);

        RPGrpModel* pModel =
            *(RPGrpModel**)((u8*)pObj->field_8->field_48 + 4);
        u16 count = pModel->GetMaterialNum();
        RPGrpModelMaterial** ppMaterial = pModel->mppMaterials + count;
        while (ppMaterial > pModel->mppMaterials) {
            --ppMaterial;
            RPGrpModelMaterial* pMaterial = *ppMaterial;
            pMaterial->mTevColors[RPGrpModelMaterial::ETevColor_Reg0].a = 0;
            pMaterial->mTevColors[RPGrpModelMaterial::ETevColor_Reg0].r = 0x46;
            pMaterial->mTevColors[RPGrpModelMaterial::ETevColor_Reg0].g = 0x46;
            pMaterial->mTevColors[RPGrpModelMaterial::ETevColor_Reg0].b = 0x5A;
            pMaterial->SetSyncFlags(RPGrpModelMaterial::ESyncFlag_ResMatTev);
        }
    }

    UnkTns802265B4Node* pNode50 = pObj->mpNode50;
    pNode50->mRot = pObj->field_18;
    pNode50->mPos.x = pObj->field_C;
    pNode50->mPos.y = pObj->field_10;
    pNode50->mPos.z = pObj->field_14;
    fn_80225F10(pObj, *(s32*)&pObj->field_18._20);

    void* pModeObj = *(void**)((u8*)lbl_804BF768 + 0x2C);
    u16 modeWord = *(u16*)((u8*)pModeObj + 8);
    f32 modeFloat = *(f32*)((u8*)pModeObj + 0xC);
    switch (*(s32*)((u8*)pModeObj + 0x14)) {
    case 0: {
        void* pMat50 = *(void**)((u8*)*(void**)((u8*)pObj->mpNode50 + 4) + 0x38);
        *(u16*)pMat50 |= 1;
        *(u16*)((u8*)pMat50 + 0x40) = modeWord;

        void* pMat4C = *(void**)((u8*)*(void**)((u8*)pObj->mpNode4C + 4) + 0x38);
        *(u16*)pMat4C |= 1;
        *(u16*)((u8*)pMat4C + 0x40) = modeWord;

        void* pMat8 =
            *(void**)((u8*)*(void**)((u8*)pObj->field_8 + 4) + 0x38);
        *(u16*)pMat8 |= 1;
        *(u16*)((u8*)pMat8 + 0x40) = modeWord;
        break;
    }
    case 1: {
        void* pMat50 = *(void**)((u8*)*(void**)((u8*)pObj->mpNode50 + 4) + 0x38);
        *(u16*)pMat50 |= 2;
        *(f32*)((u8*)pMat50 + 4) = modeFloat;

        void* pMat4C = *(void**)((u8*)*(void**)((u8*)pObj->mpNode4C + 4) + 0x38);
        *(u16*)pMat4C |= 2;
        *(f32*)((u8*)pMat4C + 4) = modeFloat;

        void* pMat8 =
            *(void**)((u8*)*(void**)((u8*)pObj->field_8 + 4) + 0x38);
        *(u16*)pMat8 |= 2;
        *(f32*)((u8*)pMat8 + 4) = modeFloat;
        break;
    }
    default:
        break;
    }

    fn_801BE348(pObj->mpNode50);

    void* pOwner = *(void**)((u8*)pObj->field_4 + 0x14);
    if (*(s32*)((u8*)pOwner + 8) == 3 ||
        *(s32*)((u8*)pOwner + 0x58) != 0) {
        pObj->field_60 -= 0.2f;
        if (pObj->field_60 < 0.0f) {
            pObj->field_60 = 0.0f;
        }
    } else {
        pObj->field_60 = 1.0f;
    }

    fn_802263E4(pObj);
    pObj->field_8->field_4C = pObj->field_B8;

    nw4r::math::VEC3 vec = pNode50->mPos;
    vec.y += 10.0f;
    fn_8024929C(pObj->field_8, &vec);

    fn_802265B4((UnkTns802265B4*)pObj);

    void* pInner8 = *(void**)((u8*)pObj->field_8 + 4);
    void* pResult =
        ((UnkTns802265B4Model*)pInner8)->mpVtbl->field_40(pInner8, 0);
    fn_801BD8C0((u8*)pObj->mpNode54 + 8, (u8*)pObj->mpNode54 + 0x14,
                pResult);

    fn_801BE348(pObj->mpNode4C);
    fn_801BE348(pObj->mpNode54);

    void* pPosObj = *(void**)((u8*)*(void**)((u8*)pObj->mpNode50 + 4) + 0x40);
    pPosObj = *(void**)((u8*)pPosObj + 8);
    pObj->field_3C = *(f32*)((u8*)pPosObj + 0x18);
    pObj->field_40 = *(f32*)((u8*)pPosObj + 0x28);
    pObj->field_44 = *(f32*)((u8*)pPosObj + 0x38);

    if (pObj->field_B0 != NULL) {
        fn_801FFE90(*(void**)((u8*)pObj->mpNode4C + 4));
        fn_801FFCF8(pObj->field_B0, 1.0f);
        fn_801FFD00(pObj->field_B0);
    }

    if (*(s32*)((u8*)pModeObj + 0x14) != 1) {
        void* pVecObj = fn_8021CB48(pObj->field_4);
        f32 vecY = *(f32*)((u8*)pVecObj + 8);
        f32 vecX = *(f32*)pVecObj;
        f32 distSq = vecX * vecX + vecY * vecY;
        f32 dist = 0.0f;
        if (distSq > 0.0f) {
            dist = distSq * nw4r::math::FrSqrt(distSq);
        }

        f32 t1 = (dist + 0.1f) / 0.2f;
        if (t1 > 1.0f) {
            t1 = 1.0f;
        } else if (t1 < 0.0f) {
            t1 = 0.0f;
        }

        void* pField4Sub = *(void**)((u8*)pObj->field_4 + 0xC);
        f32 t2 = (*(f32*)((u8*)pField4Sub + 0x48) - 0.4f) / 0.20000002f;
        if (t2 > 1.0f) {
            t2 = 1.0f;
        } else if (t2 < 0.0f) {
            t2 = 0.0f;
        }

        f32 value = (1.0f - t2) * t1;

        s32 modes[2];
        if (value >= 0.5f) {
            modes[0] = 0;
            modes[1] = 1;
        } else if (value > 0.0f) {
            modes[0] = 1;
            modes[1] = 0;
        } else {
            modes[0] = 0;
            modes[1] = 0;
        }

        if ((*(u32*)((u8*)pObj->field_4 + 0xC0) & 8) != 0 ||
            *(s32*)((u8*)pObj->field_4 + 0xBC) == 0) {
            modes[0] = 0;
            modes[1] = 0;
        }

        for (int i = 1; i >= 0; i--) {
            UnkTns80226DA0Action* pAction =
                *(UnkTns80226DA0Action**)((u8*)pObj + 0xC8 + i * 4);
            void* pInner =
                *(void**)((u8*)*(void**)((u8*)pObj->mpNode4C + 4) + 0x40);
            void* pPos = (u8*)*(void**)((u8*)pInner + 8) + 0xC;

            if (modes[i] != 0) {
                pAction->mpVtbl->field_C(pAction);
                pAction->mpVtbl->field_80(pAction, pPos);
                pAction->mpVtbl->field_88(pAction);
                fn_801C7E80(pModeObj, 2, pPos, pAction);
            } else {
                pAction->mpVtbl->field_10(pAction);
                fn_801C7E80(pModeObj, 1, NULL, pAction);
            }
        }

        fn_80225530(pObj);

        void* pObjF = *(void**)((u8*)pObj->field_4 + 0x38);
        s32 var = *(s32*)((u8*)pObjF + 8) < 0
                      ? 4
                      : *(s32*)((u8*)pObjF + 4);
        RPGrpModel* pModel8 = *(RPGrpModel**)((u8*)pObj->field_8 + 4);
        RPGrpModelAnm* pAnm8 = pModel8->GetModelAnm();
        pAnm8->SetFrame(RPGrpModelAnm::Anm_TexPat, 0, (f32)var);
    }
}

// Extern Functions
extern "C" void fn_8021DAC4(u8* p, u16 frames, RPGrpModel* pModel0,
                            RPGrpModel* pModel1);

// Extern Functions
extern "C" void fn_80218F9C(Unk803C4230* pObj);
extern "C" void fn_801BE444(void* pObj);

// Extern Data
extern "C" const char lbl_8038B4A0[];        // joint name table
extern "C" const char* lbl_803C4150[]; // animation name table
extern "C" const char* lbl_804BDDE0;   // trial model archive
extern "C" const char* lbl_804C26F0;   // first effect name
extern "C" const char* lbl_804C26F4;   // second effect name

/**
 * @brief Loads the models, the animation and the effects of the trial
 */
// TODO(fork): 97.18% registers: the model-anm pointer and the name table swap
// two callee-saved registers; the two stores at 0x38 of the models still have
// no named member in RPGrpModel.h.
extern "C" void fn_8022750C(Unk803C4230* pObj) {
    RPGrpModelResManager* pModelResMgr = RPGrpModelResManager::GetCurrent();
    RPUtlGameResourceMgr* pGameResMgr = RPUtlGameResourceMgr::instance();

    if (pObj->mpKokeshi != NULL) {
        pObj->mpKokeshi->LoadResource();

        RPSysKokeshi* pKokeshi = pObj->mpKokeshi;
        pObj->mpUnk4C->mpModel = pKokeshi->GetNigaoeModel();
        pObj->mpUnk50->mpModel = pKokeshi->GetBodyModel();
        pObj->mpUnk54->mpModel = pKokeshi->GetLeftHandModel();

        pObj->mpKokeshi->ApplyLightTexture(0);
    }

    pObj->mpUnk4C->mpModel->CreateBoundingInfo(RPGrpModel::BoundOption_Sphere);
    pObj->mpUnk50->mpModel->CreateBoundingInfo(RPGrpModel::BoundOption_Sphere);
    pObj->mpUnk54->mpModel->CreateBoundingInfo(RPGrpModel::BoundOption_Sphere);

    pObj->mJointIndex0 =
        pObj->mpUnk50->mpModel->GetJointIndex(lbl_8038B4A0 + 0x143);
    pObj->mJointIndex1 =
        pObj->mpUnk50->mpModel->GetJointIndex(lbl_8038B4A0 + 0x14B);

    void* pBinary = pGameResMgr->getFile(lbl_804BDDE0, 0);
    RPGrpHandle handle = pModelResMgr->CreateData(
        RPGrpModelResManager::Type_ResFile, pBinary, 0);

    RPGrpModelAnm* pModelAnm = pObj->mpUnk50->mpModel->GetModelAnm();
    pModelAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 0x16);

    for (s32 i = 0x16 - 1; i >= 0; i--) {
        pModelAnm->RegistFromResFile(RPGrpModelAnm::Anm_Chr, i, handle,
                                     lbl_803C4150[i]);
    }

    pModelAnm->SetEnableQuaternionBlend(true);

    if (*(s32*)((u8*)pObj->mpUnk04 + 0x24) == 0) {
        u8* pModeObj = *(u8**)((u8*)lbl_804BF768 + 0x2C);
        fn_8021DAC4((u8*)pObj->mpUnk04, *(u16*)(pModeObj + 4),
                    pObj->mpUnk50->mpModel, pObj->mpUnk4C->mpModel);
    }

    *(s32*)((u8*)pObj->mpUnk50->mpModel + 0x38) =
        *(s32*)((u8*)pObj->mpUnk04 + 0x24);
    *(s32*)((u8*)pObj->mpUnk4C->mpModel + 0x38) =
        *(s32*)((u8*)pObj->mpUnk04 + 0x28);

    const char* pEffectNames[2] = {lbl_804C26F0, lbl_804C26F4};
    for (s32 i = 1; i >= 0; i--) {
        pObj->mpEffects[i] = new RPSysEffect(pEffectNames[i], 0, 0);
    }
}

// TODO(fork): 60.79% big: the effect and the two vtable calls are written
// with raw offsets; the frame is 0x10 short of retail's and the matrix
// setup is guessed.
/**
 * @brief Builds the trial: the kokeshi, the three model nodes and its state
 *
 * @param pObj Object
 * @param pGenInfo Mii generation parameters
 * @param pOwner Owner handed in by the caller
 * @return The object
 */
// TODO(fork): 84.89% other: the vtable store at 0x0 is missing. It comes from
// the class's real constructor, and this placeholder is a free function whose
// symbol must stay fn_80227778 to pair; the four Unk8022C11C ramps are built
// with placement new in a loop, as retail does.
extern "C" Unk803C4230* fn_80227778(Unk803C4230* pObj,
                                    const RPSysKokeshiGenInfo* pGenInfo,
                                    Unk803C4230Owner* pOwner) {
    fn_80218F9C(pObj);

    Unk8022C11C* pRamp = (Unk8022C11C*)((u8*)pObj + 0xE0);
    for (s32 i = 0; i < 4; i++, pRamp = (Unk8022C11C*)((u8*)pRamp + 0x24)) {
        new (pRamp) Unk8022C11C();
    }

    pObj->mpKokeshi = NULL;
    if (pGenInfo != NULL) {
        pObj->mpKokeshi = new RPSysKokeshi(pGenInfo);
    }

    pObj->mpUnk4C = (Unk803C4230Node*)new Unk803C17E8();
    pObj->mpUnk50 = (Unk803C4230Node*)new Unk803C17E8();
    pObj->mpUnk54 = (Unk803C4230Node*)new Unk803C17E8();

    pObj->mpUnkAC = pOwner;
    pObj->mUnkB0 = 0;
    pObj->mJointIndex0 = 0;
    pObj->mJointIndex1 = 0;
    pObj->mUnkB4 = 1.0f;
    pObj->mUnkB8 = 0;

    return pObj;
}

/**
 * @brief One of the two hit-effect entries at 0x88 of the object
 */
struct UnkTns80225530Entry {
    nw4r::math::VEC3 mPos;   // at 0x0
    f32 mUnk0C;             // at 0xC
    nw4r::math::VEC3 mVec10; // at 0x10
    u16 mUnk1C;             // at 0x1C
    u16 mUnk1E;             // at 0x1E
    s32 mUnk20;             // at 0x20
};

/**
 * @brief Object fn_80225530 operates on, with its two hit-effect entries
 */
struct UnkTns80225530Obj {
    char pad_00[0x64];             // at 0x0
    UnkTns80225530Entry mEntry[2]; // at 0x64
};

/**
 * @brief Spawns the trial's hit effect for the object's two entries
 *
 * @param pObj Object
 */
extern "C" void fn_80225530(void* pObj) {
    Unk803C4230* pThis = (Unk803C4230*)pObj;
    UnkTns80225530Entry* pEntry = &((UnkTns80225530Obj*)pObj)->mEntry[1];

    for (s32 i = 1; i >= 0; i--, pEntry--) {
        f32 mtx[3][4];

        RPGrpModel* pSub = pThis->mpUnk50->mpModel;
        pSub->GetWorldMtx(pEntry->mUnk1C, (nw4r::math::MTX34*)mtx);

        PSMTXMultVec((const f32(*)[4])mtx, (const Vec*)&pEntry->mVec10,
                     (Vec*)&pEntry->mPos);

        if (pEntry->mPos.y >= pEntry->mUnk0C) {
            pEntry->mUnk20 = 0;
        } else {
            if (pEntry->mUnk20 == 0) {
                const char* pEffectName = lbl_8038B4A0 + 0x126;
                RPSysEffect effect(pEffectName, 0, 0);
                effect.create();

                nw4r::math::VEC3 pos = pEntry->mPos;
                pos.y = 0.0f;
                effect.setPos(pos);
                effect.update();

                pThis->mpUnk04->mpSndObject->startSound((u32)0x22, (u32)0);

                f32 mtx2[3][4];
                void* pModeMgr = lbl_804BF768->mpUnk2C;
                mtx2[0][3] = pos.x;
                mtx2[1][3] = pos.y;
                mtx2[2][3] = pos.z;
                fn_801C7E80(pModeMgr, 3, mtx2, NULL);
            }
            pEntry->mUnk20 = 1;
        }
    }
}

// Extern Data
extern "C" const f32 lbl_804C2718;
const s32 lbl_8038B448[22] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0};

/**
 * @brief Picks the trial's pose value and frame offset for a mode
 *
 * @param pObj Object
 * @param mode Pose mode
 * @param pOutValue Pose value
 * @param pOutFrame Frame offset
 */
extern "C" void fn_8022569C(Unk803C4230* pThis, s32 mode, s32* pOutValue,
                            s32* pOutFrame) {
    s32 i;
    UnkTns80225A00Entry* pEntry;
    s32 value;
    s32 frame;

    switch (mode) {
    case 0:
        if (((Unk80227C3C*)((Unk802356E4Mgr*)lbl_804BF768->mpUnk24)
                                 ->mpUnk1A0)
                    ->state == 2 &&
            fn_8021C480(pThis->mpUnk04) != 0) {
            if (pThis->mpUnk04->mUnk80 == 1) {
                value = 2;
            } else if (pThis->mpUnk04->mUnk80 == 0) {
                value = 1;
            } else {
                value = 0;
            }
        } else {
            value = 0;
        }
        break;
    case 1:
        if (fn_8021C480(pThis->mpUnk04) != 0 &&
            pThis->mpUnk04->mUnk80 == 1) {
            value = 4;
        } else {
            value = 3;
        }
        break;
    case 2:
        if (fn_8021C480(pThis->mpUnk04) != 0 &&
            pThis->mpUnk04->mUnk80 == 0) {
            value = 6;
        } else {
            value = 5;
        }
        break;
    case 3:
        if (pThis->mpUnk04->mpUnk0C->mUnk44 >= 0.4f) {
            value = 0xF;
        } else {
            value = 0xE;
        }
        break;
    case 4:
        if (pThis->mpUnk04->mpUnk0C->mUnk44 >= 0.4f) {
            value = 0x11;
        } else {
            value = 0x10;
        }
        break;
    case 5:
        value = 0x12;
        break;
    case 6:
        value = 0x13;
        break;
    case 7:
        value = 0x14;
        break;
    }

    switch (value) {
    case 1:
    case 2: {
        f32 weight;
        f32 remaining;
        f32 total;
        total = 0.0f;
        remaining = 1.0f;
        pEntry = pThis->mHistory;
        for (i = 0; i < 4; i++, pEntry++) {
            weight = remaining * pEntry->field_1C;
            remaining -= weight;
            if (remaining < 0.0f) {
                remaining = 0.0f;
            }
            if (fn_80225C60(pThis, pEntry->field_00) == 0x14) {
                total += weight;
            }
        }
        if (total > 0.0f) {
            value = 0;
        }
        break;
    }
    case 6: {
        f32 weight;
        f32 remaining;
        f32 total;
        total = 0.0f;
        remaining = 1.0f;
        UnkTns80225A00Entry* pEntry = pThis->mHistory;
        for (s32 i = 0; i < 4; i++, pEntry++) {
            weight = remaining * pEntry->field_1C;
            remaining -= weight;
            if (remaining < 0.0f) {
                remaining = 0.0f;
            }
            if (fn_80225C60(pThis, pEntry->field_00) == 0x14) {
                total += weight;
            }
        }
        if (total > 0.0f) {
            value = 5;
        }
        break;
    }
    case 4: {
        f32 weight;
        f32 remaining;
        f32 total;
        total = 0.0f;
        remaining = 1.0f;
        UnkTns80225A00Entry* pEntry = pThis->mHistory;
        for (s32 i = 0; i < 4; i++, pEntry++) {
            weight = remaining * pEntry->field_1C;
            remaining -= weight;
            if (remaining < 0.0f) {
                remaining = 0.0f;
            }
            if (fn_80225C60(pThis, pEntry->field_00) == 0x14) {
                total += weight;
            }
        }
        if (total > 0.0f) {
            value = 3;
        }
        break;
    }
    }

    switch (mode) {
    case 0:
    case 1:
    case 2:
        frame = value + 7;
        break;
    case 7:
        frame = 21;
        break;
    default:
        frame = value;
        break;
    }

    *pOutValue = value;
    *pOutFrame = frame;
}

// TODO(fork): 85.43% registers: the descending blend loop is a do-while now;
// the callee-saved allocation still spans fewer registers than retail's
// r22..r31, and the stack array order differs.
/**
 * @brief Blends the four history poses onto the model's animation slots
 *
 * @param pObj Object
 */
extern "C" void fn_80225D14(void* pObj) {
    Unk803C4230* pThis = (Unk803C4230*)pObj;
    u8* pBytes = (u8*)pThis;
    RPGrpModelAnm* pAnm = pThis->mpUnk50->mpModel->GetModelAnm();

    f32 max = 1.0f;
    f32 remaining = max;
    s32 anms1[4];
    s32 anms2[4];
    f32 weights[4];

    UnkTns80225A00Entry* pEntry = (UnkTns80225A00Entry*)(pBytes + 0xD4);
    for (s32 i = 0; i < 4; i++, pEntry++) {
        pEntry->field_1C += pEntry->field_20;
        if (pEntry->field_1C > max) {
            pEntry->field_1C = max;
        }
        f32 weight = remaining * pEntry->field_1C;
        remaining -= weight;
        weights[i] = weight;
        anms1[i] = fn_80225C60(pThis, pEntry->field_00);
        anms2[i] = fn_80225C60(pThis, pEntry->field_04);
    }

    UnkTns80225A00Entry* pEntries = (UnkTns80225A00Entry*)(pBytes + 0xD4);
    s32 i = 3;
    do {
        f32 blend;
        if (anms2[i] != anms1[i]) {
            pAnm->SetBlendAnm(RPGrpModelAnm::Anm_Chr, i * 2 + 1, (u8)anms1[i]);
            blend = pEntries[i].field_08;
            pAnm->SetBlendWeight(RPGrpModelAnm::Anm_Chr, i * 2 + 1,
                                 (1.0f - blend) * weights[i], 0);
        } else {
            pAnm->RemoveBlendAnm(RPGrpModelAnm::Anm_Chr, i * 2 + 1, 0);
            blend = 1.0f;
        }
        pAnm->SetBlendAnm(RPGrpModelAnm::Anm_Chr, i * 2, anms2[i]);
        pAnm->SetBlendWeight(RPGrpModelAnm::Anm_Chr, i * 2, blend * weights[i],
                             0);
    } while (--i >= 0);
}

// Extern Data
extern "C" const f32 lbl_804C2770;
f32 lbl_804A603C[3];
f32 lbl_804A6048[4];

/**
 * @brief One of the two entries at 0x64, as fn_802273AC resets it
 */
struct UnkTns802273ACHit {
    f32 field_00;   // at 0x0
    f32 field_04;   // at 0x4
    f32 field_08;   // at 0x8
    f32 field_0C;   // at 0xC
    f32 field_10;   // at 0x10
    f32 field_14;   // at 0x14
    f32 field_18;   // at 0x18
    u16 field_1C;   // at 0x1C
    char unk1E[0x20 - 0x1E]; // at 0x1E
    s32 field_20;   // at 0x20
};

/**
 * @brief One of the four pose-history entries at 0xD4
 */
struct UnkTns802273ACHistory {
    s32 field_00;   // at 0x0
    s32 field_04;   // at 0x4
    f32 field_08;   // at 0x8
    char unk0C[0x1C - 0xC]; // at 0xC
    f32 field_1C;   // at 0x1C
    f32 field_20;   // at 0x20
};

/**
 * @brief Layout of the object fn_802273AC resets
 */
struct UnkTns802273ACView {
    char unk00[0x58];               // at 0x0
    f32 field_58;                   // at 0x58
    f32 field_5C;                   // at 0x5C
    f32 field_60;                   // at 0x60
    UnkTns802273ACHit hit[2];        // at 0x64
    char unkAC[0xBC - 0xAC];         // at 0xAC
    s32 field_BC;                   // at 0xBC
    char unkC0[0xC4 - 0xC0];         // at 0xC0
    f32 field_C4;                   // at 0xC4
    char unkC8[0xD4 - 0xC8];         // at 0xC8
    UnkTns802273ACHistory history[4]; // at 0xD4
};

/**
 * @brief Resets the trial's pose history and joint caches
 *
 * @param pObj Object
 */
extern "C" void fn_802273AC(Unk803C4230* pObj) {
    UnkTns802273ACView* pView = (UnkTns802273ACView*)pObj;

    pView->field_BC = 0;
    pView->field_58 = 0.0f;
    pView->field_5C = 0.0f;
    pView->field_60 = 0.0f;
    pView->field_C4 = -1.0f;

    UnkTns802273ACHistory* pHistory = &pView->history[3];
    s32 i = 3;
    do {
        pHistory->field_00 = 0;
        pHistory->field_04 = 0;
        pHistory->field_08 = 1.0f;
        pHistory->field_1C = 1.0f;
        pHistory->field_20 = 1.0f;
        pHistory--;
    } while (--i >= 0);

    {
        UnkTns802273ACHit* pHit = &pView->hit[1];
        s32 i = 1;
        do {
            pHit->field_00 = lbl_804A4770[0];
            pHit->field_04 = lbl_804A4770[1];
            pHit->field_08 = lbl_804A4770[2];
            pHit->field_20 = 0;
            pHit--;
        } while (--i >= 0);
    }

    pView->hit[0].field_0C = 0.0f;
    pView->hit[0].field_10 = lbl_804A603C[0];
    pView->hit[0].field_14 = lbl_804A603C[1];
    pView->hit[0].field_18 = lbl_804A603C[2];

    pView->hit[0].field_1C =
        pObj->mpUnk50->mpModel->GetJointIndex(lbl_8038B4A0 + 0x134);

    pView->hit[1].field_0C = 3.0f;
    pView->hit[1].field_10 = lbl_804A6048[0];
    pView->hit[1].field_14 = lbl_804A6048[1];
    pView->hit[1].field_18 = lbl_804A6048[2];

    pView->hit[1].field_1C =
        pObj->mpUnk50->mpModel->GetJointIndex(lbl_8038B4A0 + 0x13D);

    fn_80225A00(pObj, 0, 1);
}

/**
 * @brief Switches the trial to the pose a mode asks for
 *
 * @param pObj Object
 * @param mode Pose mode
 * @param force Restart even when the mode is already active
 */
// TODO(fork): 96.34% registers: the entry-history shift is strength-reduced
// onto a different base pointer than retail's (r3 = &entry[3] against
// r4 = &entry[3] - 0xD4), which shifts the loop's registers. The object is
// still reached by offset because no class of this unit owns 0xD4.
extern "C" void fn_80225A00(void* pObj, int mode, int force) {
    u8* pBytes = (u8*)pObj;
    f32 blend;
    f32 speed = 1.0f;

    switch (mode) {
    case 0:
        blend = 0.08f;
        break;
    case 1:
    case 2:
        blend = 0.08f;
        break;
    case 3:
    case 4:
        blend = 0.3f;
        break;
    case 5:
        blend = 0.2f;
        break;
    case 6:
        blend = speed;
        break;
    case 7: {
        blend = speed;
        u8* pData = *(u8**)(pBytes + 0x4);
        u8* pArg = *(u8**)(pData + 0x14);
        if (*(s32*)(pArg + 0x58) != 0) {
            speed = 0.0f;
            break;
        }

        f32 frames = *(f32*)(pArg + 0x14);
        if (*(s32*)((u8*)*(void**)(pData + 0x38) + 0x14) != 0) {
            frames = -frames;
        }

        speed = (frames - (-0.5f)) / 1.8f;
        if (speed > 1.0f) {
            speed = 1.0f;
        } else if (speed < 0.0f) {
            speed = 0.0f;
        }
        break;
    }
    default:
        break;
    }

    s32 value;
    s32 frame;
    fn_8022569C((Unk803C4230*)pObj, mode, &value, &frame);

    if (force == 0 && value == *(s32*)(pBytes + 0xD4)) {
        return;
    }

    *(s32*)(pBytes + 0xD0) = mode;

    UnkTns80225A00Entry* pEntries = (UnkTns80225A00Entry*)(pBytes + 0xD4);
    s32 i = 3;
    do {
        pEntries[i] = pEntries[i - 1];
    } while (--i >= 1);

    u8* pModel = *(u8**)((u8*)*(void**)(pBytes + 0x50) + 4);
    RPGrpModelAnm* pModelAnm = *(RPGrpModelAnm**)(pModel + 0x2C);
    s32 anmIdx = fn_80225C60((Unk803C4230*)pObj, value);
    u16 idx = (u16)anmIdx;

    s32 numFrame = pModelAnm->GetNumFrame(RPGrpModelAnm::Anm_Chr, idx);
    ((Unk8022C11C*)(pBytes + 0xE0))
        ->Set(0.0f, (f32)numFrame, *(f32*)(pBytes + 0xB4),
              lbl_8038B448[idx]);

    *(s32*)(pBytes + 0xD4) = value;
    *(s32*)(pBytes + 0xD8) = frame;
    *(f32*)(pBytes + 0xDC) = speed;
    *(f32*)(pBytes + 0xF0) = 0.0f;
    *(f32*)(pBytes + 0xF4) = blend;
    *(s32*)(pBytes + 0xBC) = 0;
    *(f32*)(pBytes + 0xC4) = -1.0f;
}
