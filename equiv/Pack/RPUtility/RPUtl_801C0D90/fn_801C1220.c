// Behaviour-equivalent tier: entry setup. The entry at `idx` (0x3C bytes each) gets the position in its
// 0x10 and 0x04 vectors; its object gets the position in its 0x08 vector, a state word of 1 at 0x04 and the
// scale at 0x44, and the scale in three floats at 0x14..0x1C when its flags bit 0 is clear. The 0x28 and
// 0x1C vectors are cleared to VEC3_ZERO, 0x34 to 0 and 0x38 to 1.
#include <Pack/types_pack.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

#include <Pack/RPUtility/RPUtlDohMath.h>

// Data defined in the unit
extern "C" const f32 lbl_804C1AA0;
extern "C" const f32 lbl_804C1AA4;

/**
 * @brief Object tracked by the entries of this unit
 */
struct Unk801C0D90_Obj {
    u8 mFlags;               // at 0x00
    u8 pad_0x01[0x3];        // at 0x01
    u32 unk04;               // at 0x04
    nw4r::math::VEC3 mVec08; // at 0x08
    f32 unk14;               // at 0x14
    f32 unk18;               // at 0x18
    f32 unk1C;               // at 0x1C
    int unk20;               // at 0x20
    nw4r::math::VEC3 mVec24; // at 0x24
    nw4r::math::VEC3 mVec30; // at 0x30
    u8 pad_0x3C[0x8];        // at 0x3C
    f32 unk44;               // at 0x44
    u8 pad_0x48[0x14];       // at 0x48
    u32 mUnk5C;              // at 0x5C
};

/**
 * @brief Entry of the table of this unit
 */
struct Unk801C0D90_Entry {
    Unk801C0D90_Obj* mpObj;  // at 0x00
    nw4r::math::VEC3 mVec04; // at 0x04
    nw4r::math::VEC3 mVec10; // at 0x10
    nw4r::math::VEC3 mVec1C; // at 0x1C
    nw4r::math::VEC3 mVec28; // at 0x28
    f32 unk34;               // at 0x34
    f32 unk38;               // at 0x38
};

/**
 * @brief Manager of the tracked objects of this unit
 */
struct Unk801C0D90 {
    u8 pad_0x00[0xE4];            // at 0x00
    void** mpVtbl;                // at 0xE4
    u8 mCount;                    // at 0xE8
    u8 pad_0xE9[0x3];             // at 0xE9
    Unk801C0D90_Entry* mpEntries; // at 0xEC
    f32 unkF0;                    // at 0xF0
    f32 unkF4;                    // at 0xF4
    f32 unkF8;                    // at 0xF8
    f32 unkFC;                    // at 0xFC
    f32 unk100;                   // at 0x100
    f32 unk104;                   // at 0x104
    u8 unk108;                    // at 0x108
};

/**
 * @brief Sets up one entry of the specified manager
 *
 * @param pMgr Manager
 * @param idx Index of the entry
 * @param pPos Position
 * @param scale Scale
 */
extern "C" void fn_801C1220(Unk801C0D90* pMgr, int idx, const Vec* pPos,
                            f32 scale) {
    Unk801C0D90_Entry* pEntry = &pMgr->mpEntries[idx];

    pEntry->mVec10.x = pPos->x;
    pEntry->mVec10.y = pPos->y;
    pEntry->mVec10.z = pPos->z;

    Unk801C0D90_Obj* pObj = pEntry->mpObj;
    pObj->mVec08.x = pPos->x;
    pObj->mVec08.y = pPos->y;
    pObj->mVec08.z = pPos->z;
    pObj->unk04 = 1;
    pObj->unk44 = scale;

    if ((pObj->mFlags & 1) == 0) {
        pObj->unk1C = scale;
        pObj->unk18 = scale;
        pObj->unk14 = scale;
    }

    pEntry->mVec28.x = RPUtlDohMath::VEC3_ZERO.x;
    pEntry->mVec28.y = RPUtlDohMath::VEC3_ZERO.y;
    pEntry->mVec28.z = RPUtlDohMath::VEC3_ZERO.z;
    pEntry->unk34 = lbl_804C1AA4;
    pEntry->unk38 = lbl_804C1AA0;

    pEntry->mVec1C.x = RPUtlDohMath::VEC3_ZERO.x;
    pEntry->mVec1C.y = RPUtlDohMath::VEC3_ZERO.y;
    pEntry->mVec1C.z = RPUtlDohMath::VEC3_ZERO.z;

    pEntry->mVec04.x = pPos->x;
    pEntry->mVec04.y = pPos->y;
    pEntry->mVec04.z = pPos->z;
}
