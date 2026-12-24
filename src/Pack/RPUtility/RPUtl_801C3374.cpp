#include <Pack/RPUtility.h>
#include <Pack/RPUtility/RPUtlLytBase.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelMaterial.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysTextWriter.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <egg/gfxe.h>
#include <egg/math.h>

#include <nw4r/math.h>

#include <revolution/GX.h>

// Declarations of functions defined in other units
extern "C" void fn_801C4704(void* pObj);

/**
 * @brief Layout entry used by the functions below
 */
struct Unk801C3374_Entry {
    u8 pad_0x00[0x05]; // at 0x00
    u8 mU8_05;        // at 0x05
    u16 mU16_06;      // at 0x06
    s16 mS16_08;      // at 0x08
    u8 pad_0x0A[0x0A]; // at 0x0A
    f32 mF32_14;      // at 0x14
};

/**
 * @brief Object operated on by the functions below
 */
struct Unk801C3374 {
    u8 pad_0x00[0x08];            // at 0x00
    u32 mIndex08;                // at 0x08
    u8 mFlag0C;                  // at 0x0C
    u8 mFlag0D;                  // at 0x0D
    u8 pad_0x0E[0x9C - 0x0E];     // at 0x0E
    Unk801C3374_Entry* mpEntries9C[2]; // at 0x9C
    Unk801C3374_Entry* mpEntriesA4[2]; // at 0xA4
    u8 mFlagAC;                  // at 0xAC
    u8 mFlagAD;                  // at 0xAD
    u8 pad_0xAE[0xB0 - 0xAE];     // at 0xAE
    void* mpObjB0;               // at 0xB0
};

/**
 * @brief Selects an entry
 */
extern "C" void fn_801C33F0(Unk801C3374* pObj, u32 index) {
    if (pObj->mFlag0C != 0) {
        return;
    }

    pObj->mIndex08 = index;
    pObj->mFlag0C = 1;
    pObj->mFlag0D = 0;

    Unk801C3374_Entry* pEntry = pObj->mpEntries9C[index];
    pEntry->mF32_14 = (f32)pEntry->mS16_08;
    pEntry->mU8_05 = 0;
    pEntry->mU16_06 = 1;
    pObj->mpEntries9C[pObj->mIndex08]->mF32_14 = 0.0f;

    if (pObj->mpObjB0 != NULL) {
        fn_801C4704(pObj->mpObjB0);
    }
}

/**
 * @brief Prepares the current entry
 */
extern "C" void fn_801C3374(Unk801C3374* pObj) {
    if (pObj->mFlagAC != 0) {
        return;
    }

    Unk801C3374_Entry* pEntry = pObj->mpEntriesA4[pObj->mIndex08];
    pEntry->mF32_14 = (f32)pEntry->mS16_08;
    pEntry->mU8_05 = 0;
    pEntry->mU16_06 = 1;
    pObj->mpEntriesA4[pObj->mIndex08]->mF32_14 = 0.0f;
    pObj->mFlagAC = 1;
    pObj->mFlagAD = 0;
}
