// Behaviour-equivalent tier: builds the collision grid of an RPGolClub7E88
// object from a collision file, written from the disassembly; certified by
// equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolClub.h>

#include <nw4r/math/math_types.h>

/**
 * @brief One collision plane built from an entry by fn_802A70D0
 *
 * The unit defines this struct in its own source, not in a header; the
 * offsets are the unit's.
 */
struct RPGolKColPlane {
    f32 m0;               // at 0x0
    nw4r::math::VEC2 m4;  // at 0x4
    nw4r::math::VEC2 mC;  // at 0xC
    nw4r::math::VEC2 m14; // at 0x14
};

/**
 * @brief Header of a collision file, as fn_802A7248 reads it
 *
 * The four words at 0x0 are offsets from the start of the file; the rest are
 * copied into the object. The unit defines this struct in its own source.
 */
struct RPGolKColFile {
    s32 m4;       // at 0x0 (offset of the first vertex array)
    s32 m8;       // at 0x4 (offset of the second vertex array)
    s32 mEntries; // at 0x8 (offset of the entry table)
    s32 m10;      // at 0xC (offset of the end of the entry table)
    f32 m14;      // at 0x10
    f32 m18;      // at 0x14
    f32 m1C;      // at 0x18
    f32 m20;      // at 0x1C
    u32 m24;      // at 0x20
    u32 m28;      // at 0x24
    u32 m2C;      // at 0x28
    u32 m30;      // at 0x2C
    u32 m34;      // at 0x30
    u32 m38;      // at 0x34
    f32 m3C;      // at 0x38
};

extern "C" {
extern const f32 lbl_804C4318;
void fn_802A70D0(RPGolClub7E88* pObj, RPGolKColEntry* pEntry, RPGolKColPlane* pPlane);
void* __construct_new_array(void* pArray, void* pCtor, void* pDtor, u32 elemSize, u32 count);
}

//! The array element constructor and destructor __construct_new_array takes.
//! Retail defines them in this unit; they are declared here so that both
//! objects name the same code address for them.
extern "C" void fn_802A740C(void) {
}

extern "C" void* fn_802A73CC(void* pMem, s32 count) {
    if (pMem != 0 && count > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

/**
 * @brief Builds the collision grid of the object from a file
 *
 * @param pObj Object
 * @param pFile Collision file
 */
extern "C" void fn_802A7248(RPGolClub7E88* pObj, RPGolKColFile* pFile) {
    pObj->mp4 = (u8*)pFile->m4;
    pObj->mp8 = (u8*)pFile->m8;
    pObj->mpEntries = (RPGolKColEntry*)pFile->mEntries;
    pObj->mp10 = (u8*)pFile->m10;

    pObj->mUnk14 = pFile->m14;
    pObj->mUnk18 = pFile->m18;
    pObj->mUnk1C = pFile->m1C;
    pObj->mUnk20 = pFile->m20;
    pObj->mUnk24 = pFile->m24;
    pObj->mUnk28 = pFile->m28;
    pObj->mUnk2C = pFile->m2C;
    pObj->mUnk30 = pFile->m30;
    pObj->mUnk34 = pFile->m34;
    pObj->mUnk38 = pFile->m38;
    pObj->mUnk3C = pFile->m3C;

    pObj->mp4 = (u8*)pFile + (u32)pObj->mp4;
    pObj->mp8 = (u8*)pFile + (u32)pObj->mp8;
    pObj->mpEntries = (RPGolKColEntry*)((u8*)pFile + (u32)pObj->mpEntries);
    pObj->mp10 = (u8*)pFile + (u32)pObj->mp10;

    pObj->mUnk40[0] = lbl_804C4318;
    pObj->mUnk40[1] = lbl_804C4318;
    pObj->mUnk40[2] = lbl_804C4318;
    pObj->mUnk54 = lbl_804C4318;

    pObj->mp58 = NULL;
    pObj->mp280 = pObj->mUnk7C - 1;

    pObj->mUnk5C = ((u32)pObj->mp10 - (u32)pObj->mpEntries) / 0x10 - 1;
    s32 n = pObj->mUnk5C + 1;
    pObj->mp60 = (u8*)__construct_new_array(
        ::operator new[](n * 0x1C + 0x10), (void*)fn_802A740C,
        (void*)fn_802A73CC, 0x1C, n);

    for (s32 i = 1; i <= pObj->mUnk5C; i++) {
        RPGolKColPlane* pPlane = (RPGolKColPlane*)(pObj->mp60 + i * 0x1C);
        fn_802A70D0(pObj, &pObj->mpEntries[i], pPlane);
    }

    pObj->mp64 = NULL;
}
