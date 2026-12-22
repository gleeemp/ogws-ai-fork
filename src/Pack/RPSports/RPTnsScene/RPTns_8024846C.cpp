#include <Pack/RPSports/RPTnsScene/RPTns_8024846C.h>
#include <Pack/RPSports/RPTnsScene/RPTnsScene.h>
#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>
#include <math.h>

// Declarations of data defined in other units

// Declarations of data used by fn_8024846C

/**
 * @brief Table filled by fn_8024846C (fabricated)
 */
struct Unk804A61B8Table {
    f32 values[90];
};

extern "C" Unk804A61B8Table lbl_804A61B8;

// Declarations of data used by fn_8024846C (second table)
extern "C" f32 lbl_804A6320[];

//! Name table copied by fn_8024A384 (fabricated)
struct RPNameTable4 {
    const char* names[4]; // at 0x0
};

//! Name table copied by fn_8024A384 (fabricated)
struct RPNameTable11 {
    const char* names[11]; // at 0x0
};

extern "C" RPNameTable4 lbl_8038C670;
extern "C" RPNameTable11 lbl_8038C680;
extern "C" const char* lbl_804C30E8;
extern "C" const char* lbl_804C30EC;
extern "C" char lbl_8038C6AC[];

// TODO(fork): 98.70% registers: retail holds the accessor in r27 and the animation
// destination cursor in r29; mwcc gives the cursor r27 and the accessor r29, and the
// second and third loops rotate the same way.
extern "C" void fn_8024A384(Unk803C4E7C* pObj) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    pAccessor->mountArchive(
        RPSysResourceManager::GetFileFromArchive(
            RPUtlGameResourceMgr::instance()->getArchive(1),
            lbl_8038C6AC + 0x113, NULL),
        NULL);
    pObj->mpLayout =
        RPSysLayout::create(NULL, pAccessor, lbl_8038C6AC + 0x11E);

    RPNameTable4 anmNames = lbl_8038C670;
    s32 i = 3;
    const char** ppAnmName = &anmNames.names[3];
    u8* pAnm = (u8*)pObj + 0xC;
    do {
        ((RPSysLytAnmObj**)pAnm)[3] =
            pObj->mpLayout->createAnmObj(NULL, pAccessor, *ppAnmName);
        ppAnmName--;
        pAnm -= 4;
    } while ((i -= 1) >= 0);

    RPNameTable11 paneNames = lbl_8038C680;
    i = 0xA;
    const char** ppPaneName = &paneNames.names[0xA];
    u8* pPane = (u8*)pObj + 0x28;
    do {
        *(nw4r::lyt::Pane**)(pPane + 0x1C) =
            pObj->mpLayout->findPane(*ppPaneName);
        ppPaneName--;
        pPane -= 4;
    } while ((i -= 1) >= 0);

    const char* textNames[2] = {lbl_804C30E8, lbl_804C30EC};
    i = 1;
    const char** ppTextName = &textNames[1];
    u8* pText = (u8*)pObj + 0x4;
    do {
        *(RPSysLytTextBox**)(pText + 0x48) =
            pObj->mpLayout->findTextBox(*ppTextName);
        ppTextName--;
        pText -= 4;
    } while ((i -= 1) >= 0);
}

// TODO(fork): 42.49% scheduling: both tables written as element assignments;
// retail fills the first table through a local copy (GPR blocks).
extern "C" void fn_8024846C(void) {
    lbl_804A61B8.values[0] = -0.991132f;
    lbl_804A61B8.values[1] = 0.0f;
    lbl_804A61B8.values[2] = 0.132883f;
    lbl_804A61B8.values[3] = -0.004954f;
    lbl_804A61B8.values[4] = 0.999305f;
    lbl_804A61B8.values[5] = -0.036947f;
    lbl_804A61B8.values[6] = -0.13279f;
    lbl_804A61B8.values[7] = -0.037278f;
    lbl_804A61B8.values[8] = -0.990443f;
    lbl_804A61B8.values[9] = -0.81585f;
    lbl_804A61B8.values[10] = 0.0f;
    lbl_804A61B8.values[11] = -0.578263f;
    lbl_804A61B8.values[12] = -0.014128f;
    lbl_804A61B8.values[13] = 0.999701f;
    lbl_804A61B8.values[14] = 0.019933f;
    lbl_804A61B8.values[15] = 0.578091f;
    lbl_804A61B8.values[16] = 0.024432f;
    lbl_804A61B8.values[17] = -0.815607f;
    lbl_804A61B8.values[18] = 0.784435f;
    lbl_804A61B8.values[19] = 0.0f;
    lbl_804A61B8.values[20] = -0.620212f;
    lbl_804A61B8.values[21] = 0.132797f;
    lbl_804A61B8.values[22] = 0.976808f;
    lbl_804A61B8.values[23] = 0.16796f;
    lbl_804A61B8.values[24] = 0.605828f;
    lbl_804A61B8.values[25] = -0.214116f;
    lbl_804A61B8.values[26] = 0.766242f;
    lbl_804A61B8.values[27] = -0.859773f;
    lbl_804A61B8.values[28] = 0.0f;
    lbl_804A61B8.values[29] = 0.510676f;
    lbl_804A61B8.values[30] = 0.051043f;
    lbl_804A61B8.values[31] = 0.994992f;
    lbl_804A61B8.values[32] = 0.085936f;
    lbl_804A61B8.values[33] = -0.508119f;
    lbl_804A61B8.values[34] = 0.099952f;
    lbl_804A61B8.values[35] = -0.855468f;
    lbl_804A61B8.values[36] = 0.792867f;
    lbl_804A61B8.values[37] = 0.0f;
    lbl_804A61B8.values[38] = -0.609395f;
    lbl_804A61B8.values[39] = -0.011699f;
    lbl_804A61B8.values[40] = 0.999816f;
    lbl_804A61B8.values[41] = -0.015221f;
    lbl_804A61B8.values[42] = 0.609283f;
    lbl_804A61B8.values[43] = 0.019198f;
    lbl_804A61B8.values[44] = 0.792721f;
    lbl_804A61B8.values[45] = 0.906308f;
    lbl_804A61B8.values[46] = 0.0f;
    lbl_804A61B8.values[47] = -0.422618f;
    lbl_804A61B8.values[48] = -0.055163f;
    lbl_804A61B8.values[49] = 0.991445f;
    lbl_804A61B8.values[50] = -0.118297f;
    lbl_804A61B8.values[51] = 0.419003f;
    lbl_804A61B8.values[52] = 0.130526f;
    lbl_804A61B8.values[53] = 0.898554f;
    lbl_804A61B8.values[54] = 1.0f;
    lbl_804A61B8.values[55] = 0.0f;
    lbl_804A61B8.values[56] = 0.0f;
    lbl_804A61B8.values[57] = 0.0f;
    lbl_804A61B8.values[58] = 0.999848f;
    lbl_804A61B8.values[59] = 0.017452f;
    lbl_804A61B8.values[60] = 0.0f;
    lbl_804A61B8.values[61] = -0.017452f;
    lbl_804A61B8.values[62] = 0.999848f;
    lbl_804A61B8.values[63] = 0.5f;
    lbl_804A61B8.values[64] = 0.0f;
    lbl_804A61B8.values[65] = -0.866026f;
    lbl_804A61B8.values[66] = -0.030224f;
    lbl_804A61B8.values[67] = 0.999391f;
    lbl_804A61B8.values[68] = -0.01745f;
    lbl_804A61B8.values[69] = 0.865498f;
    lbl_804A61B8.values[70] = 0.034899f;
    lbl_804A61B8.values[71] = 0.499695f;
    lbl_804A61B8.values[72] = -0.859773f;
    lbl_804A61B8.values[73] = 0.0f;
    lbl_804A61B8.values[74] = 0.510676f;
    lbl_804A61B8.values[75] = 0.051043f;
    lbl_804A61B8.values[76] = 0.994992f;
    lbl_804A61B8.values[77] = 0.085936f;
    lbl_804A61B8.values[78] = -0.508119f;
    lbl_804A61B8.values[79] = 0.099952f;
    lbl_804A61B8.values[80] = -0.855468f;
    lbl_804A61B8.values[81] = 0.792867f;
    lbl_804A61B8.values[82] = 0.0f;
    lbl_804A61B8.values[83] = -0.609395f;
    lbl_804A61B8.values[84] = -0.011699f;
    lbl_804A61B8.values[85] = 0.999816f;
    lbl_804A61B8.values[86] = -0.015221f;
    lbl_804A61B8.values[87] = 0.609283f;
    lbl_804A61B8.values[88] = 0.019198f;
    lbl_804A61B8.values[89] = 0.792721f;
    lbl_804A6320[0] = -109.69576f;
    lbl_804A6320[1] = 15.162841f;
    lbl_804A6320[2] = -155.32607f;
    lbl_804A6320[3] = 62.9697f;
    lbl_804A6320[4] = 21.137291f;
    lbl_804A6320[5] = -494.11465f;
    lbl_804A6320[6] = 126.24172f;
    lbl_804A6320[7] = 10.936904f;
    lbl_804A6320[8] = -274.10696f;
    lbl_804A6320[9] = -75.75381f;
    lbl_804A6320[10] = 13.497676f;
    lbl_804A6320[11] = -171.60257f;
    lbl_804A6320[12] = 154.217f;
    lbl_804A6320[13] = 43.076584f;
    lbl_804A6320[14] = 249.26381f;
    lbl_804A6320[15] = 138.27095f;
    lbl_804A6320[16] = 49.073643f;
    lbl_804A6320[17] = 296.52286f;
    lbl_804A6320[18] = -14.0f;
    lbl_804A6320[19] = 15.982549f;
    lbl_804A6320[20] = 340.99985f;
    lbl_804A6320[21] = 250.86551f;
    lbl_804A6320[22] = 9.0349f;
    lbl_804A6320[23] = 50.499687f;
    lbl_804A6320[24] = -75.75381f;
    lbl_804A6320[25] = 13.497676f;
    lbl_804A6320[26] = -171.60257f;
    lbl_804A6320[27] = 154.217f;
    lbl_804A6320[28] = 43.076584f;
    lbl_804A6320[29] = 249.26381f;
}



extern "C" {

/**
 * @brief Returns a mask from the value at offset 0x8
 */
s32 fn_80248BB8(Unk8024846C* pObj) {
    u32 value = pObj->field_0x08;
    return (value >> 31) == 0 ? (1 << value) : 0;
}

/**
 * @brief Adds to the value at offset 0x18
 */
void fn_80248BD4(Unk8024846C* pObj, f32 value) {
    pObj->field_0x18.f += value;
}

/**
 * @brief Resets the value at offset 0x34 and scales 0x18
 */
void fn_80248BE4(Unk8024846C* pObj) {
    if (pObj->field_0x34 != 0) {
        f32 factor;
        f32 value = pObj->field_0x18.f;
        pObj->field_0x34 = 0;
        factor = 0.95f;
        pObj->field_0x18.f = value * factor;
    }
}

extern "C" void* fn_801F9390(void* pMgr, s32 id);
extern "C" void fn_801F7EFC(void* pRes, f32 value);
extern "C" void fn_801F7EC4(void* pRes, f32 value);
extern "C" void* lbl_804BF740;
extern "C" f32 lbl_804C30B4;
extern "C" f32 lbl_804C30BC;

/**
 * @brief Moves the object's timing towards the requested one
 */
void fn_80248C0C(Unk8024846C* pObj, f32 value) {
    if (pObj->field_0x30 != 0) {
        pObj->field_0x30 = 0;

        pObj->field_0x20.f = 0.1f * value + pObj->field_0x20.f;
        if (pObj->field_0x20.f > 1.1f) {
            pObj->field_0x20.f = 1.1f;
        } else if (pObj->field_0x20.f < 0.0f) {
            pObj->field_0x20.f = 0.0f;
        }

        pObj->field_0x1C.f = (pObj->field_0x20.f - pObj->field_0x1C.f) * 0.2f + pObj->field_0x1C.f;
        if (pObj->field_0x1C.f > 1.0f) {
            pObj->field_0x1C.f = 1.0f;
        }

        void* pRes = fn_801F9390(lbl_804BF740, pObj->field_0x04);
        fn_801F7EFC(pRes, pObj->field_0x1C.f);
        fn_801F7EC4(pRes, pObj->field_0x20.f);
    }
}

/**
 * @brief Sets the flags at 0x30 and 0x34
 */
void fn_80248CD0(Unk8024846C* pObj) {
    pObj->field_0x30 = 1;
    pObj->field_0x34 = 1;
}

/**
 * @brief Returns the value at offset 0x10
 */
u32 fn_80248CE0(Unk8024846C* pObj) {
    return pObj->field_0x10;
}

/**
 * @brief Converts a float to an integer
 */
s32 fn_80248CE8(f32 value) {
    return (s32)value;
}




class RPTnsSndObject;

/**
 * @brief Child object held in the pointer array
 */
struct UnkChild8024846C {
    u32 field_0x00;              // offset 0x0, size 0x4
    u8 pad_04[0x4C];             // offset 0x4, size 0x4C
    s32 field_0x50;              // offset 0x50, size 0x4
    RPTnsSndObject* field_0x54;  // offset 0x54, size 0x4
    u32 field_0x58;              // offset 0x58, size 0x4
    u8* field_0x5C;              // offset 0x5C, size 0x4
};

/**
 * @brief Global object at lbl_804A6398
 */
struct Unk804A6398 {
    f32 field_0x0;  // offset 0x0, size 0x4
    f32 field_0x4;  // offset 0x4, size 0x4
    f32 field_0x8;  // offset 0x8, size 0x4
};

// Declarations of functions defined in other units
extern "C" void fn_801BE340(void* pObj);
extern "C" void fn_8024002C(Unk803C4E7C* pChild);
extern "C" void fn_80240074(Unk803C4E7C* pChild);
extern "C" void fn_80240090(Unk803C4E7C* pChild);
// Declarations of data defined in other units
Unk804A6398 lbl_804A6398;
extern "C" Vec lbl_804A4770;
extern "C" void fn_801BD9F4(nw4r::math::VEC3* pOut,
                            const nw4r::math::MTX33* pMtx,
                            const nw4r::math::VEC3* pVec);
extern "C" s32 fn_801BC7C8(void* pObj, f32* pVec, f32 radius);
extern "C" s32 fn_801BC418(void* pObj, f32* pOut);
extern "C" s32 fn_8023BEF4(void* pObj, f32* pVec, f32* pOut1, f32* pOut2,
                           f32 radius);
extern "C" void fn_801BE348(void* pObj);
extern "C" void fn_801BD8C0(void* pDst0, void* pDst1, void* pSrc);

/**
 * @brief Dispatches on the flag at 0x4C
 */
void fn_80249284(Unk8024846C* pObj) {
    if (pObj->field_0x4C != 0) {
        fn_801BE340((void*)pObj->field_0x48);
    } else {
        fn_801BE340(pObj);
    }
}

/**
 * @brief Resets the three global floats
 */
void fn_802499D8(void) {
    lbl_804A6398.field_0x0 = 0.0f;
    lbl_804A6398.field_0x4 = 9.0f;
    lbl_804A6398.field_0x8 = 0.0f;
}

/**
 * @brief Clears the low bit of four child flags
 */
void fn_802499F8(Unk803C4E58* pObj) {
    Unk803C4E7C** ppEntry = &pObj->mppChildren[1];
    s32 i = 3;

    pObj->mUnk18 = 0;
    do {
        ppEntry[2]->mFlags &= ~1;
        ppEntry--;
    } while ((i -= 1) >= 0);
}


/**
 * @brief Releases four children
 */
void fn_80249CD4(Unk803C4E58* pObj) {
    Unk803C4E7C** ppEntry = &pObj->mppChildren[1];
    s32 i = 3;

    pObj->mUnk18 = 0;
    do {
        fn_80240074(ppEntry[2]);
        i--;
        ppEntry--;
    } while (i >= 0);
}

/**
 * @brief Releases four children
 */
void fn_80249D24(Unk803C4E58* pObj) {
    Unk803C4E7C** ppEntry = &pObj->mppChildren[1];
    s32 i = 3;

    do {
        fn_80240090(ppEntry[2]);
        i--;
        ppEntry--;
    } while (i >= 0);
}

extern "C" void fn_802400A4(void* pObj);
extern "C" u32 lbl_803C4E58[];
extern "C" u32 lbl_803C4E7C[];

/**
 * @brief Constructor: four children of 0x60 bytes, stored back to front
 */
// TODO(fork): 92.75% registers: mwcc strength-reduces the descending index into a
// moving pointer; retail keeps both i and i*4 induction variables.
void* fn_80249D6C(Unk8024846C* pObj) {
    fn_802400A4(pObj);
    pObj->field_0x00 = (u32)lbl_803C4E58;

    s32 i = 3;
    do {
        UnkChild8024846C* pChild = (UnkChild8024846C*)::operator new(0x60);
        if (pChild != NULL) {
            fn_802400A4(pChild);
            pChild->field_0x00 = (u32)lbl_803C4E7C;
            pChild->field_0x58 = 0;
        }
        ((UnkChild8024846C**)&pObj->field_0x08)[i] = pChild;
        pChild->field_0x5C = (u8*)pObj;
    } while ((i -= 1) >= 0);

    pObj->field_0x1C.s = 1;
    return pObj;
}

/**
 * @brief Counts down the value at 0x18 and releases four children
 */
void fn_80249C74(Unk803C4E58* pObj) {
    s32 count = --pObj->mUnk18;
    if (count < 0) {
        pObj->mUnk18 = 0;
    }

    Unk803C4E7C** ppEntry = &pObj->mppChildren[1];
    s32 i = 3;
    do {
        fn_8024002C(ppEntry[2]);
        i--;
        ppEntry--;
    } while (i >= 0);
}

/**
 * @brief Destroys and optionally frees an object
 */
void* fn_8024997C(Unk803C4E48* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The head destructor checks the pointer again before the base one
        pObj->UnkDebugHead::~UnkDebugHead();

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys and optionally frees an object
 */
void* fn_8024A514(Unk803C4E58* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The head destructor checks the pointer again before the base one
        pObj->UnkDebugHead::~UnkDebugHead();

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys and optionally frees an object
 */
void* fn_8024A570(Unk803C4E7C* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The head destructor checks the pointer again before the base one
        pObj->UnkDebugHead::~UnkDebugHead();

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

// Declarations of functions defined in other units, used by fn_8024A5CC
extern "C" void fn_8024AB30(void* pObj);
extern "C" void* fn_8022C5C0(void* pObj);
extern "C" s32 fn_80216D84(void* pObj);
extern "C" void fn_802281FC(void* pObj, Vec* pVec, Vec* pBasis, f32* pOut1, f32* pOut2);
extern "C" int fn_801BE1A8(void* pDst, void* pSrc);
extern "C" void fn_801BDDE0(f32* pOut, f32* pBasis, nw4r::math::MTX34* pMtx);
extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);

// Declarations of data defined in other units, used by fn_8024A5CC
extern void* lbl_804BF768;
extern "C" Vec lbl_804A4794;
extern s32 sTVMode__Q23EGG6Screen;
extern "C" const f32 lbl_804C3120;
extern "C" char lbl_803C4BA8[];
extern "C" char lbl_803C4B9C[];

/**
 * @brief Camera object updated by fn_8024A5CC, as seen by this unit
 */
struct Unk8024A5CC {
    u8 pad_00[0x8];
    Vec field_08;          // at 0x8
    u8 pad_14[0x38 - 0x14];
    f32 field_38;          // at 0x38
    u8 pad_3C[0x64 - 0x3C];
    f32 field_64;          // at 0x64
    u8 pad_68[0x8C - 0x68];
    f32 field_8C;          // at 0x8C
    f32 field_90;          // at 0x90
    f32 field_94;          // at 0x94
    f32 field_98;          // at 0x98
};

// TODO(fork): 89.96% scheduling: camera update blocks differ
/**
 * @brief Updates the camera orientation and draw path parameters
 */
extern "C" void fn_8024A5CC(Unk8024A5CC* pObj) {
    fn_8024AB30(pObj);

    void* pTarget = fn_8022C5C0(*(void**)((u8*)lbl_804BF768 + 0x1C));
    Vec target;
    if (pTarget == NULL) {
        s32 idx = fn_80216D84(*(void**)((u8*)*(void**)((u8*)lbl_804BF768 + 0x24) + 0x1A0));
        void* pEntry = *(void**)((u8*)*(void**)((u8*)lbl_804BF768 + 0x18) + idx * 4 + 0x4);
        target = *(Vec*)((u8*)pEntry + 0x74);
        pObj->field_98 = ((const f32*)&lbl_804C3120)[idx];
    } else if (*(s32*)((u8*)*(void**)((u8*)*(void**)((u8*)lbl_804BF768 + 0x24) + 0x1A0) + 0x4) ==
               2) {
        u8* pChain = (u8*)*(void**)((u8*)*(void**)((u8*)lbl_804BF768 + 0x24) + 0x1A0);
        if (*(f32*)((u8*)pTarget + 0x1C0) > 0.0f) {
            if (pObj->field_98 <= 0.0f) {
                pObj->field_94 = 0.0f;
            }
            s32 idx = *(s32*)(pChain + 0x28);
            void* pEntry = *(void**)((u8*)*(void**)((u8*)lbl_804BF768 + 0x18) + idx * 4 + 0x4);
            target = *(Vec*)((u8*)pEntry + 0x74);
        } else {
            if (pObj->field_98 >= 0.0f) {
                pObj->field_94 = 0.0f;
            }
            s32 idx = *(s32*)(pChain + 0x2C);
            void* pEntry = *(void**)((u8*)*(void**)((u8*)lbl_804BF768 + 0x18) + idx * 4 + 0x4);
            target = *(Vec*)((u8*)pEntry + 0x74);
        }
        target.y = *(f32*)((u8*)pTarget + 0xC);
        pObj->field_98 = *(f32*)((u8*)pTarget + 0x1C0);
    } else {
        if (pObj->field_98 != 0.0f) {
            pObj->field_94 = 0.0f;
            pObj->field_98 = 0.0f;
        }
        target = *(Vec*)((u8*)pTarget + 0x8);
    }

    Vec diff;
    diff.x = pObj->field_08.x - target.x;
    diff.y = pObj->field_08.y - target.y;
    diff.z = pObj->field_08.z - target.z;
    f32 mag = PSVECMag(&diff);

    Vec norm;
    if (mag == 0.0f) {
        norm = lbl_804A4794;
    } else {
        f32 scale = 1.0f / mag;
        norm.x = diff.x * scale;
        norm.y = diff.y * scale;
        norm.z = diff.z * scale;
    }

    if (mag == 0.0f) {
        pObj->field_38 = 45.0f;
    } else {
        pObj->field_38 = 45.0f * (f32)pow(150.0, 2.0) /
                         (f32)pow((f64)mag, 2.0);
    }
    if (pObj->field_38 < 45.0f) {
        pObj->field_38 = 45.0f;
    } else if (pObj->field_38 > 45.0f) {
        pObj->field_38 = 45.0f;
    }

    f32 outX;
    f32 outY;
    fn_802281FC(pObj, &norm, (Vec*)((u8*)pObj + 0x68), &outX, &outY);

    bool clamped = false;
    f32 angleX = pObj->field_8C;
    f32 angleY = pObj->field_90;
    f32 limitX = (15.0f * pObj->field_38) / 45.0f;
    if (angleX > outX + limitX) {
        angleX = outX + limitX;
        clamped = true;
    } else if (angleX < outX - limitX) {
        angleX = outX - limitX;
        clamped = true;
    }
    f32 limitY = ((sTVMode__Q23EGG6Screen == 1 ? 28.0f : 18.0f) *
                  pObj->field_38) /
                 45.0f;
    if (angleY > outY + limitY) {
        angleY = outY + limitY;
        clamped = true;
    } else if (angleY < outY - limitY) {
        angleY = outY - limitY;
        clamped = true;
    }
    if (angleX > 180.0f) {
        angleX = 180.0f;
    } else if (angleX < (-180.0f)) {
        angleX = -180.0f;
    }
    if (angleY > 90.0f) {
        angleY = 90.0f;
    } else if (angleY < (-90.0f)) {
        angleY = -90.0f;
    }

    Vec dir;
    if (fn_801BE1A8(&dir, &pObj->field_08) == 0) {
        dir = lbl_804A4794;
    }
    f32 out2X;
    f32 out2Y;
    fn_802281FC(pObj, &dir, (Vec*)((u8*)pObj + 0x68), &out2X, &out2Y);

    pObj->field_8C = (0.995f * (pObj->field_8C - out2X)) + out2X;
    pObj->field_90 = (0.995f * (pObj->field_90 - out2Y)) + out2Y;

    if (clamped) {
        pObj->field_94 += 0.0007f;
        if (pObj->field_94 > 0.075f) {
            pObj->field_94 = 0.075f;
        }
    } else {
        pObj->field_94 = 0.0f;
    }

    f32 top = 5.0f - (0.8f * pObj->field_64);
    pObj->field_8C = (pObj->field_94 * (angleX - pObj->field_8C)) + pObj->field_8C;
    pObj->field_90 = (pObj->field_90 + (pObj->field_94 * (angleY - pObj->field_90)));
    if (pObj->field_8C >= top) {
        pObj->field_8C = top;
    }

    nw4r::math::MTX34 mtx;
    nw4r::math::MTX34RotXYZFIdx(&mtx, 0.7111111f * pObj->field_8C,
                                 0.7111111f * pObj->field_90, 0.0f);
    fn_801BDDE0((f32*)((u8*)pObj + 0x14), (f32*)((u8*)pObj + 0x68), &mtx);

    void* pDrawPath = RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);
    void* pSub = *(void**)((u8*)pDrawPath + 0x30);
    f32 posMag = PSVECMag(&pObj->field_08);
    if (posMag < 0.0001f) {
        posMag = 0.0001f;
    }
    void* pDest = *(void**)((u8*)pSub + 0xC);
    *(f32*)((u8*)pDest + 0x84) = posMag;
    if (!((1.85f * posMag) > 0.0f)) {
        system_halt(lbl_803C4BA8, 0x77, lbl_803C4B9C);
    }
    *(f32*)((u8*)pDest + 0x88) = 1.85f * posMag;
    *(f32*)((u8*)pDest + 0x90) = 1.8f;
}


// Declarations of functions defined in other units
extern "C" void* fn_801F8F5C(void* pObj, s32 idx);
extern "C" s32 fn_801F8D9C(void* pEntry);
extern "C" s32 fn_801F8E04(void* pMgr);
extern "C" void* fn_801F8EEC(void* pMgr, s32 index);
extern "C" s32 fn_801F8DEC(void* pEntry);
extern "C" s32 fn_801F8D70(void* pEntry);
extern "C" s32 fn_801F8DE0(void* pEntry);
extern "C" u32 fn_801F938C(void* pMgr);
extern "C" void* fn_801BE444(void* pObj);

// Declarations of data defined in other units
extern "C" void* lbl_804BF740;
extern "C" f32 lbl_804C30B4;
extern "C" f32 lbl_804C30BC;

/**
 * @brief Sets the object's card state from an index into the player's records
 */
// TODO(fork): 99.90% scheduling: every register, the frame and the instruction set match; the 1.0f and the 0.0f of the
// FSqrt test load in the opposite order, each int-to-float conversion's two stores are swapped, and one fsubs names
// the other register. Fifteen other spellings of the ratio (named and inline conversions, declared and initialised
// locals, swapped extern order, a scoped block) all score this.
extern "C" void fn_80248D00(Unk8024846C* pObj, s32 arg) {
    void* pBase = (void*)lbl_804BF730->mpUnk90;
    s32 count = fn_801F8E04(pBase);
    pObj->field_0x28 = arg;
    void* pEntry = fn_801F8EEC(pBase, arg);
    pObj->field_0x2C = fn_801F8DEC(pEntry);
    pObj->field_0x0C = fn_801F8D70(pEntry);

    s32 denom = count - 1;
    f32 ratio = (f32)arg / (f32)denom;
    f32 inv = 1.0f - ratio;
    f32 root = nw4r::math::FSqrt(inv * inv * inv);

    s32 value = (s32)(2000.0f * root + 0.5f);
    if (value >= 1000) {
        value += 50;
        value -= value % 100;
    } else if (value >= 100) {
        value += 5;
        value -= value % 10;
    }

    pObj->field_0x18.f = value;
    pObj->field_0x10 = fn_801F938C(lbl_804BF740);
    pObj->field_0x14 = fn_801F8DE0(pEntry) == 1;
}

/**
 * @brief Sets the object's progress from a normalized value
 */
// TODO(fork): 99.89% registers: the second int-to-float conversion writes its result into f0
// where retail writes it into f1, the constant's own register; every other instruction matches,
// and naming the result, casting it and reordering the two stores all leave it as it is.
void fn_80248EBC(Unk8024846C* pObj, f32 value) {
    s32 count = fn_801F8E04((void*)lbl_804BF730->mpUnk90);
    s32 index = (s32)(value * (f32)count);
    if (index > count - 1) {
        index = count - 1;
    }
    fn_80248D00(pObj, (count - 1) - index);

    f32 root;
    if (!(value * value * value <= 0.0f)) {
        root = value * value * value * nw4r::math::FrSqrt(value * value * value);
    } else {
        root = 0.0f;
    }

    s32 rounded = (s32)(2000.0f * root + 0.5f);
    if (rounded >= 1000) {
        rounded += 50;
        rounded -= rounded % 100;
    } else if (rounded >= 100) {
        rounded += 5;
        rounded -= rounded % 10;
    }

    pObj->field_0x18.f = rounded;
    pObj->field_0x10 = fn_801F938C(lbl_804BF740);
}

// Declarations of data defined in other units
extern "C" u32 lbl_803C4E48[];

/**
 * @brief Updates the global with a new value
 */
void fn_80249024(s32 arg0, s32 arg1) {
    Unk804BF730* pObj = lbl_804BF730;
    fn_80248D00((Unk8024846C*)arg0,
                fn_801F8D9C(fn_801F8F5C(pObj->mpUnk90, arg1)));
}

// Declarations of functions defined in other units
extern "C" void* fn_801F9390(void* pMgr, s32 playerNo);
extern "C" const char* fn_801F84C0(void* pPlayer);
extern "C" s32 fn_801F8494(void* pPlayer);
extern "C" f32 fn_801F7EE0(void* pPlayer);
extern "C" f32 fn_801F7F18(void* pPlayer);
extern "C" f32 fn_801EFA00(void* pObj, s32 index);
extern "C" s32 fn_801F93C4(void* pMgr, s32 playerNo);

// Declarations of data defined in other units
extern "C" Unk803C38C8* lbl_804BF770;
extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;

// TODO(fork): 95.69% registers: the instruction set, the store order and the
// int-to-float sequence match retail slot for slot; left are the register homes
// of the LCG update (retail keeps the new seed in r0 and the shifted value in
// r3, mwcc picks r3 and r5) and the first of the two stores of the difficulty
// (retail stores the unrounded f1, mwcc the rounded f0). Six declaration and
// statement orders of the LCG and four spellings of the pair of stores score
// this; RPTns_8022A988's matched LCG is copied verbatim.
/**
 * @brief Fills a player's record from the player data, or with a random
 * progress while the player number is past the last player of the match
 *
 * @param pObj Player record
 * @param playerNo Player number, 0-based
 * @param arg2 Offset added to the record's layout offset at 0xC
 */
// TODO(fork): 97.56% registers: retail rounds the difficulty a second time before storing it
// (the same single rounded again, then the unrounded register stored to 0x1C) and keeps the
// random state's first word in r3 while leaving the seed's product in r4; a f64 temporary
// reaches the extra conversion at 98.88 but only through a cast onto itself, and every honest
// order of the two stores leaves the registers as they are.
extern "C" void fn_80249068(Unk8024846C* pObj, s32 playerNo, s32 arg2) {
    pObj->field_0x04 = playerNo;

    void* pPlayer = fn_801F9390(lbl_804BF740, playerNo);

    pObj->field_0x0C = arg2 + 0x68;
    pObj->field_0x10 = (u32)fn_801F84C0(pPlayer);
    pObj->field_0x14 = fn_801F8494(pPlayer);

    if (pObj->field_0x04 < lbl_804BF770->mNumPlayers) {
        if (lbl_804BF730->mpUnk68 != NULL) {
            pObj->field_0x18.f =
                fn_801EFA00(lbl_804BF730->mpUnk68, pObj->field_0x04);
        }

        pObj->field_0x20.f = fn_801F7EE0(pPlayer);

        f32 value = fn_801F7F18(pPlayer);
        pObj->field_0x1C.f = value;
        pObj->field_0x24 = value;

        pObj->field_0x08 = fn_801F93C4(lbl_804BF740, pObj->field_0x04);
    } else {
        u32 seed = lbl_804BF678;
        u32 x = lbl_804BF67C;

        seed = seed * 0x41C64E6D + 0x3039;
        lbl_804BF678 = seed;
        if ((x & 1) != 0) {
            x ^= 0x11020;
        }
        u32 y = x >> 1;
        s32 value = ((seed ^ y) >> 1) & 0xFFFF;
        lbl_804BF67C = y;

        f32 progress = (f32)value / 32767.0f * 2400.0f;
        pObj->field_0x18.f = progress;
        pObj->field_0x20.f = progress;
        pObj->field_0x1C.f = progress;
        pObj->field_0x24 = progress;
        pObj->field_0x08 = -1;
    }
}


/**
 * @brief Constructor
 */
void* fn_80249908(Unk8024846C* pObj) {
    fn_801BE444(pObj);
    pObj->field_0x00 = (u32)lbl_803C4E48;

    void* p1 = ::operator new(0x44);
    if (p1 != NULL) {
        p1 = fn_801BE444(p1);
    }
    pObj->field_0x44 = (u32)p1;

    void* p2 = ::operator new(0x44);
    if (p2 != NULL) {
        p2 = fn_801BE444(p2);
    }
    pObj->field_0x48 = (u32)p2;
    pObj->field_0x4C = 0;
    return pObj;
}

// Declarations of functions defined in other units
extern "C" void __ct__15RP_DEBUG_STUB_2Fv(void* pObj);

// Declarations of data defined in other units
extern "C" u32 lbl_803C4E38[];
extern "C" u8 lbl_804BDE00;
extern "C" f32 lbl_804C30B4;

/**
 * @brief Constructor
 */


// Declarations of data defined in other units
extern "C" f32 lbl_804C3118;

extern "C" s32 fn_8023198C(void* pMgr, s32 index, const EGG::Vector3f* pSrc,
                           EGG::Vector3f* pDst);
extern "C" void fn_8023191C(void* pMgr, const EGG::Vector3f* pSrc,
                            EGG::Vector3f* pDst);

/**
 * @brief Manager at lbl_804BF768, as fn_80249EC4 sees it
 *
 * fabricated: name and body; the fields are the ones the function reads.
 */
struct Unk804BF768Mgr {
    u8 pad00[0x14];        // at 0x0
    u8* mpUnk14;          // at 0x14
    u8* mpUnk18;          // at 0x18
    u8 pad1C[0x34 - 0x1C]; // at 0x1C
    void* mpUnk34;        // at 0x34
};

/**
 * @brief Sub-object at +0x14 of the manager, as fn_80249EC4 sees it
 *
 * fabricated: name and body; the fields are the ones the function reads.
 */
struct Unk8023198CMgr {
    u8 pad00[0x20]; // at 0x0
    s32 mUnk20;     // at 0x20
};

extern "C" u32 fn_8021CB1C(RPTnsSndObject* pObj);

// Declarations of functions defined in other units, used by fn_80249DFC
extern "C" void* fn_80220994(void* pObj, s32 index);
extern "C" void fn_801AF40C(void);

// Declarations of data defined in other units, used by fn_80249DFC
extern "C" u8 lbl_804C30F0;
extern "C" u8 lbl_804C30F1;
extern "C" u8 lbl_804C30F2;
extern "C" u8 lbl_804C30F3;

/**
 * @brief Draws the player's layout and Mii icon
 *
 * @param pObj Player widget
 */
extern "C" void fn_80249DFC(Unk803C4E7C* pObj) {
    int flag = 0;
    u32 flags = pObj->mFlags;

    if (!(flags & 2)) {
        if (flags & 4) {
            flag = 1;
        }
    }

    if (flag) {
        return;
    }

    pObj->mpLayout->draw();

    if (pObj->mpPane1C->IsVisible()) {
        GXColor color = {lbl_804C30F0, lbl_804C30F1, lbl_804C30F2,
                         lbl_804C30F3};
        color.a = pObj->mpPane->GetGlbAlpha();

        nw4r::lyt::Pane* pPane = pObj->mpPane44;
        RPSysKokeshiIcon* pIcon = (RPSysKokeshiIcon*)fn_80220994(
            ((Unk804BF768Mgr*)lbl_804BF768)->mpUnk18, pObj->mUnk54->mUnk40);
        RPSysLayout::drawKokeshiIcon(RPGrpRenderer::GetCurrentScreen(),
                                     pPane, pIcon, color);
    }

    fn_801AF40C();
}

// TODO(fork): R4 kept: the children and the sound table are read through byte
// offsets because this unit's UnkChild8024846C and the header's Unk803C4E7C
// disagree about +0x54, and RPTnsSndMgr types the table at +0x18 as u32*.

/**
 * @brief Copies the reference sound objects' ids into this object's children
 *
 * @param pObj Training player record
 */
extern "C" void fn_80249A28(Unk8024846C* pObj) {
    if (pObj->field_0x18.s > 0) {
        return;
    }

    Unk804BF768Mgr* pMgr = (Unk804BF768Mgr*)lbl_804BF768;
    Unk8023198CMgr* pRef = (Unk8023198CMgr*)pMgr->mpUnk14;
    u8* pSounds = pMgr->mpUnk18;
    RPTnsSndObject* pSound;

    if (pRef->mUnk20 != 0) {
        RPTnsSndObject** ppSound = (RPTnsSndObject**)(pSounds + 0xC);
        UnkChild8024846C** ppChild = (UnkChild8024846C**)((u8*)pObj + 0xC);
        s32 i = 3;
        do {
            pSound = ppSound[1];
            s32 value = fn_8021CB1C(pSound);
            UnkChild8024846C* pChild = ppChild[2];
            pChild->field_0x50 = value;
            pChild->field_0x54 = pSound;
            pChild->field_0x58 |= 1;
            ppSound--;
            ppChild--;
        } while (--i >= 0);
    } else {
        UnkChild8024846C* pChild;
        UnkChild8024846C** ppChild = (UnkChild8024846C**)((u8*)pObj + 0xC);
        RPTnsSndObject** ppSound = (RPTnsSndObject**)(pSounds + 0xC);
        s32 i = 3;
        do {
            pSound = ppSound[1];
            pChild = ppChild[2];
            pChild->field_0x50 = 0;
            pChild->field_0x54 = pSound;
            pChild->field_0x58 |= 1;
            ppSound--;
            ppChild--;
        } while (--i >= 0);
    }
}

// TODO(fork): 99.93% registers: walking ppPane gives the player index and the
// loop pointer retail's r30/r29, but MWCC folds &mpPane24[3] into the base
// register (0x30) where retail keeps the member offset as a displacement
// (0xc(r31) + 0x24), and the message pointer lands in r28 instead of r30.
/**
 * @brief Binds the player animation to its pane and syncs the player UI
 */
void fn_80249EC4(Unk803C4E7C* pObj) {
    pObj->mpLayout->unbindAllAnmObj();

    if (pObj->mFlags & 1) {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm14, pObj->mpPane, true);
        if (!(pObj->mFlags & 2)) {
            pObj->mFlags = (pObj->mFlags | 2) & ~4;
            pObj->mpAnm14->restart();
        } else if (pObj->mpAnm14->isFinished()) {
            pObj->mFlags |= 4;
        } else {
            pObj->mFlags &= ~4;
        }
    } else {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj, pObj->mpPane, true);

        bool skip = !(pObj->mFlags & 2) && (pObj->mFlags & 4);
        if (skip) {
            return;
        }
        if (pObj->mFlags & 2) {
            pObj->mFlags &= ~6;
            pObj->mpAnmObj->restart();
        } else if (pObj->mpAnmObj->isFinished()) {
            pObj->mFlags |= 4;
        } else {
            pObj->mFlags &= ~4;
        }
    }

    EGG::Vector3f vec = pObj->mUnk54->mVec44;
    vec.y += 6.5f;

    EGG::Vector3f out;
    s32 player;
    s32 result = fn_8023198C(((Unk8023198CMgr*)((Unk804BF768Mgr*)lbl_804BF768)->mpUnk14),
                             pObj->mUnk50, &vec, &out);
    fn_8023191C(((Unk804BF768Mgr*)lbl_804BF768)->mpUnk14, &out, &out);

    out.y += -35.0f;

    if (pObj->mpUnk5C->mUnk1C != 0) {
        f32 limit = (sTVMode__Q23EGG6Screen == 1) ? 217.0f
                                                  : 195.0f;
        if (out.x > limit) {
            out.x = limit;
        } else if (out.x < -limit) {
            out.x = -limit;
        }

        if (((Unk8023198CMgr*)((Unk804BF768Mgr*)lbl_804BF768)->mpUnk14)->mUnk20 != 0) {
            f32 limit2 = (sTVMode__Q23EGG6Screen == 1) ? 64.0f
                                                       : 87.0f;
            if (pObj->mUnk50 == 0) {
                if (out.x > -limit2) {
                    out.x = -limit2;
                }
            } else if (out.x < limit2) {
                out.x = limit2;
            }
        }
        pObj->mpPane1C->SetVisible(true);
    } else {
        pObj->mpPane1C->SetVisible(result != 0);
    }
    pObj->mpPane1C->SetTranslate(out);

    player = pObj->mUnk54->mpEntry38->mPlayerIndex;
    if (player < 0) {
        pObj->mpPane34->SetVisible(false);
    } else {
        pObj->mpPane34->SetVisible(true);
        nw4r::lyt::Pane** ppPane = pObj->mpPane24 + 3;
        for (s32 i = 3; i >= 0; i--) {
            if (EGG::CoreControllerMgr::instance()
                    ->getNthController(player)
                    ->getChannelID() == i) {
                RPSysLayout::bindAnmObjToPane(pObj->mpAnm10, *ppPane, true);
            } else {
                RPSysLayout::bindAnmObjToPane(pObj->mpAnm0C, *ppPane, true);
            }
            ppPane--;
        }
    }

    if (player >= 0) {
        RPSysLayout::castToPicture(pObj->mpPane38)->applyPlayerColor(player);
        RPSysLayout::castToPicture(pObj->mpPane3C)->applyPlayerColor(player);
        RPSysLayout::castToPicture(pObj->mpPane40)->applyPlayerColor(player);
    } else {
        RPSysLayout::castToPicture(pObj->mpPane38)->applyCpuColor();
        RPSysLayout::castToPicture(pObj->mpPane3C)->applyCpuColor();
        RPSysLayout::castToPicture(pObj->mpPane40)->applyCpuColor();
    }

    RPSysMessage* pMsg = (RPSysMessage*)((Unk804BF768Mgr*)lbl_804BF768)->mpUnk34;
    pObj->mpText48->setMessage(pMsg, 0x529E, 0, 1,
                               pObj->mUnk54->mpEntry38->mMessageArg);
    pObj->mpText4C->setMessage(pMsg, 0x529E, 0, 1,
                               pObj->mUnk54->mpEntry38->mMessageArg);

    pObj->mpLayout->calc();
}

/**
 * @brief Plays the animation at its last frame
 */
void fn_8024A304(Unk803C4E7C* pObj) {
    pObj->mUnk50 = 0;
    pObj->mUnk54 = 0;
    pObj->mFlags = 4;
    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj, pObj->mpPane, true);

    RPSysLytAnmObj* pAnmObj = pObj->mpAnmObj;
    pAnmObj->play((s16)(pAnmObj->getFrameMax() - lbl_804C3118));
}


/**
 * @brief Constructor
 */
/**
 * @brief Constructor
 */
extern "C" void* fn_802491A8(Unk8024846C* pObj) {
    // RULE-EXCEPTION: R13, a member constructor (the class-owning spelling)
    // scores at most 71.6%: mwcc schedules the float load after the vtable
    // store, retail before it. The direct base constructor call is the only
    // form that keeps the function byte-identical.
    __ct__15RP_DEBUG_STUB_2Fv(pObj);
    f32 value = 0.0f;
    pObj->field_0x00 = (u32)lbl_803C4E38;
    pObj->field_0x04 = 0;
    pObj->field_0x0C = (u32)&lbl_804BDE00;
    pObj->field_0x10 = (u32)&lbl_804BDE00 + 8;
    pObj->field_0x14 = 0;
    pObj->field_0x18.f = value;
    pObj->field_0x1C.f = value;
    pObj->field_0x20.f = value;
    pObj->field_0x24 = value;
    pObj->field_0x30 = 0;
    pObj->field_0x34 = 0;
    pObj->field_0x08 = -1;
    pObj->field_0x28 = 0;
    pObj->field_0x2C = 0;
    return pObj;
}

Unk803C4E38::~Unk803C4E38() {}

/**
 * @brief Vtable of the sub-object at +0x4, as fn_8024929C sees its slot at 0x40
 */
struct Unk8024929CVtbl {
    u8 pad00[0x40]; // offset 0x0, size 0x40
    void* (*field_40)(void* pThis, s32 arg); // offset 0x40, size 0x4
};

struct Unk8024929CSub {
    u8 pad00[0x44]; // offset 0x0, size 0x44
    Unk8024929CVtbl* mpVtbl; // offset 0x44, size 0x4
};

/**
 * @brief Advances the object along its facing direction until it is clear
 */
// TODO(fork): 90.95% registers: `one` (1.0f) lives in a volatile FPR, so this
// function saves one callee-saved float fewer than retail (frame 0xd0 against
// 0xe0) and every local is 0x10 short; the step copy from pVec is three
// lfs/stfs where retail copies the three words, and the first scaled product
// gets an extra frsp.
void fn_8024929C(void* pObj, f32* pVec) {
    u8* pBytes = (u8*)pObj;

    if (*(s32*)((u8*)*(void**)((u8*)lbl_804BF768 + 0x2C) + 0x14) != 1) {
        nw4r::math::VEC3 fwd;
        f32 diff[3];
        f32 step[3];
        f32 boundsMin[3];
        f32 boundsMax[3];
        f32 stepLen;
        s32 found;
        s32 i;

        fn_801BD9F4(&fwd, (const nw4r::math::MTX33*)(pBytes + 0x14),
                    (const nw4r::math::VEC3*)&lbl_804A6398);

        *(f32*)(pBytes + 0x50) = *(f32*)(pBytes + 8) + fwd.x;
        *(f32*)(pBytes + 0x54) = *(f32*)(pBytes + 0xC) + fwd.y;
        *(f32*)(pBytes + 0x58) = *(f32*)(pBytes + 0x10) + fwd.z;

        diff[0] = *(f32*)(pBytes + 0x50) - pVec[0];
        diff[1] = *(f32*)(pBytes + 0x54) - pVec[1];
        diff[2] = *(f32*)(pBytes + 0x58) - pVec[2];

        f32 len = PSVECMag((const Vec*)diff);

        if (len == 0.0f) {
            diff[0] = lbl_804A4770.x;
            diff[1] = lbl_804A4770.y;
            diff[2] = lbl_804A4770.z;
        } else {
            f32 scale = 2.0f / len;
            diff[0] *= scale;
            diff[1] *= scale;
            diff[2] *= scale;
        }

        {
            void* pSub = *(void**)((u8*)lbl_804BF768 + 0x28);
            void* pCtx2 = *(void**)((u8*)pSub + 0x38);
            void* pCtx = *(void**)((u8*)*(void**)((u8*)pSub + 0x34) + 0xC);

            step[0] = pVec[0];
            step[1] = pVec[1];
            step[2] = pVec[2];
            stepLen = 0.0f;
            const f32 zero = 0.0f;
            const f32 one = 2.0f;

            for (;;) {
                if (stepLen + one >= len) {
                    stepLen = len;
                    step[0] = *(f32*)(pBytes + 0x50);
                    step[1] = *(f32*)(pBytes + 0x54);
                    step[2] = *(f32*)(pBytes + 0x58);
                } else {
                    stepLen += one;
                    step[0] += diff[0];
                    step[1] += diff[1];
                    step[2] += diff[2];
                }

                boundsMin[0] = zero;
                boundsMin[1] = zero;
                boundsMin[2] = zero;
                boundsMax[0] = zero;
                boundsMax[1] = zero;
                boundsMax[2] = zero;
                found = 0;

                if (fn_801BC7C8(pCtx, step, 2.7f) != 0) {
                    f32 hit[4];
                    while (fn_801BC418(pCtx, hit) != 0) {
                        f32 scaled[3];
                        scaled[0] = hit[0] * hit[3];
                        scaled[1] = hit[1] * hit[3];
                        scaled[2] = hit[2] * hit[3];
                        for (i = 0; i < 3; i++) {
                            if (scaled[i] < boundsMin[i]) {
                                boundsMin[i] = scaled[i];
                            } else if (scaled[i] > boundsMax[i]) {
                                boundsMax[i] = scaled[i];
                            }
                        }
                        found = 1;
                    }
                }

                if (pCtx2 != NULL) {
                    f32 outVec[3];
                    f32 outScale[3];
                    if (fn_8023BEF4(pCtx2, step, outVec, outScale,
                                    2.7f) != 0) {
                        f32 scaled[3];
                        scaled[0] = outVec[0] * outScale[0];
                        scaled[1] = outVec[1] * outScale[0];
                        scaled[2] = outVec[2] * outScale[0];
                        for (i = 0; i < 3; i++) {
                            if (scaled[i] < boundsMin[i]) {
                                boundsMin[i] = scaled[i];
                            } else if (scaled[i] > boundsMax[i]) {
                                boundsMax[i] = scaled[i];
                            }
                        }
                        found = 1;
                    }
                }

                if (found != 0) {
                    step[0] += boundsMin[0] + boundsMax[0];
                    step[1] += boundsMin[1] + boundsMax[1];
                    step[2] += boundsMin[2] + boundsMax[2];
                    *(f32*)(pBytes + 8) = step[0] - fwd.x;
                    *(f32*)(pBytes + 0xC) = step[1] - fwd.y;
                    *(f32*)(pBytes + 0x10) = step[2] - fwd.z;
                    break;
                }

                if (!(stepLen < len)) {
                    break;
                }
            }
        }
    }

    fn_801BE348(pObj);
    {
        void* pSubObj = *(void**)(pBytes + 4);
        void* pResult =
            ((Unk8024929CSub*)pSubObj)->mpVtbl->field_40(pSubObj, 0);
        void* p44 = *(void**)(pBytes + 0x44);
        fn_801BD8C0((u8*)p44 + 8, (u8*)p44 + 0x14, pResult);
        fn_801BE348(p44);
        void* p48 = *(void**)(pBytes + 0x48);
        fn_801BD8C0((u8*)p48 + 8, (u8*)p48 + 0x14, pResult);
        fn_801BE348(p48);
    }
}

// Declarations of functions defined in other units, used by fn_80249740
extern "C" void fn_801BE3CC(void* pObj, u16 handle, const char* pName, s32 arg3,
                            s32 arg4, s32 arg5, s32 arg6);

// Declarations of data defined in other units, used by fn_80249740
extern "C" char lbl_8038C608[];

/**
 * @brief Object reached at +0x44 of the training scene, as fn_80249740 sees it
 */
struct Unk80249740Model {
    u8 pad_00[0x4];   // at 0x0
    RPGrpModel* mp04; // at 0x4
};

/**
 * @brief Creates the model resources of the training scene
 */
// TODO(fork): 99.12% layout/types: retail passes a fifth, defaulted-zero
// argument to the 0x10 vtable slot of RegistFromResFile; widening the pure
// virtual reaches 100% but its definitions live in RPGrpModelAnmImplement.cpp,
// outside this ticket's files (the same shape is noted in RPSportsLytTitleBG.cpp).
extern "C" void fn_80249740(Unk8024846C* pObj) {
    RPUtlGameResourceMgr* pResMgr = RPUtlGameResourceMgr::instance();
    RPGrpModelResManager* pModelResMgr = RPGrpModelResManager::GetCurrent();

    void* pFile = pResMgr->getFile(lbl_8038C608, 0);
    RPGrpHandle handle = pModelResMgr->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile);
    fn_801BE3CC(pObj, handle, lbl_8038C608 + 0x15, 2, -1, 0, 3);

    RPGrpModelAnm* pAnm = ((RPGrpModel*)pObj->field_0x04)->GetModelAnm();
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_TexPat, 1);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_TexPat, 0, handle,
                            lbl_8038C608 + 0x15);
    pAnm->Start(RPGrpModelAnm::Anm_TexPat, 0, 0.0f);
    pAnm->SetUpdateRate(RPGrpModelAnm::Anm_TexPat, 0, 0.0f);
    pAnm->SetFrame(RPGrpModelAnm::Anm_TexPat, 0, 2.0f);

    pFile = pResMgr->getFile(lbl_8038C608 + 0x20, 0);
    handle = pModelResMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFile);
    fn_801BE3CC((void*)pObj->field_0x44, handle, lbl_8038C608 + 0x37, 2, -1, 0,
                0);
    ((Unk80249740Model*)pObj->field_0x44)->mp04->CreateBoundingInfo(1);

    pFile = pResMgr->getFile(lbl_8038C608 + 0x44, 0);
    handle = pModelResMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFile);
    fn_801BE3CC((void*)pObj->field_0x48, handle, lbl_8038C608 + 0x5A, 2, -1, 0,
                0x100);
}

} // extern "C"

// Declarations of data used by fn_80249B08
extern "C" void fn_80240008(void* pObj);

/**
 * @brief One entry of fn_80249B08's distance table
 *
 * fabricated: name and body; the record is a stack local in the binary.
 */
struct Unk80249B08Entry {
    s32 mId;   // at 0x0
    f32 mDist; // at 0x4
};

/**
 * @brief Object with the four actors fn_80249B08 sorts
 *
 * fabricated: name and body; the object is unnamed in the binary.
 */
struct Unk80249B08 {
    u8 pad00[0x8];   // at 0x0
    void* mpObjs[4]; // at 0x8
};

/**
 * @brief Actor fn_80249B08 measures
 *
 * fabricated: name and body; the fields are the ones the function reads.
 */
struct Unk80249B08Actor {
    u8 pad00[0x44];          // at 0x0
    nw4r::math::VEC3 mVec44;  // at 0x44
    u8 pad50[0x54 - 0x50];    // at 0x50
    s32 mUnk54;              // at 0x54
};

/**
 * @brief Target fn_80249B08 measures the actors against
 *
 * fabricated: name and body; the fields are the ones the function reads.
 */
struct Unk80249B08Target {
    u8 pad00[0x8];           // at 0x0
    nw4r::math::VEC3 mVec08;  // at 0x8
    u8 pad14[0x2C - 0x14];    // at 0x14
    nw4r::math::VEC3 mVec2C;  // at 0x2C
};

/**
 * @brief Sorts the four actors by distance and updates them
 *
 * @param pObj Object
 */
// TODO(fork): 99.09% registers: the no-distance constant is hoisted into the loop preheader's
// last slot where retail opens the block with it, and the counter's init lands two slots earlier;
// declaring that constant first, reading it in the branch instead, and moving the actor read
// behind the id store each fail to move both.
extern "C" void fn_80249B08(Unk80249B08* pObj) {
    Unk80249B08Entry entries[4];
    f32 noDist = 0.0f;

    s32 i = 3;
    do {
        Unk80249B08Actor* pActor = (Unk80249B08Actor*)pObj->mpObjs[i];
        entries[i].mId = i;
        if (pActor->mUnk54 == 0) {
            entries[i].mDist = noDist;
        } else {
            u8* pA = *(u8**)((u8*)lbl_804BF768 + 0x14);
            u8* pB = *(u8**)(pA + 0x18);
            Unk80249B08Target* pTarget = *(Unk80249B08Target**)(pB + 0x2C);

            nw4r::math::VEC3 diff;
            nw4r::math::VEC3Sub(&diff, &pTarget->mVec08, &pActor->mVec44);
            entries[i].mDist = pTarget->mVec2C.x * diff.x
                               + pTarget->mVec2C.y * diff.y
                               + pTarget->mVec2C.z * diff.z;
        }
    } while (--i >= 0);

    i = 3;
    do {
        s32 j = i - 1;
        do {
            if (entries[i].mDist < entries[j].mDist) {
                Unk80249B08Entry tmp = entries[i];
                entries[i] = entries[j];
                entries[j] = tmp;
            }
        } while (--j >= 0);
    } while (--i >= 1);

    i = 3;
    do {
        fn_80240008(pObj->mpObjs[entries[i].mId]);
    } while (--i >= 0);
}
