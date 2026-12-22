// Behaviour-equivalent tier: the bowling unit's data-blob copy with offset fix-up,
// written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// Data blob copied by this unit (0x3C bytes); the four leading words are offsets
// from the blob's own start that are rebased onto the blob's address after the copy
struct Unk80335CE4Data {
    u32 mOffset0;   // at 0x0
    u32 mOffset4;   // at 0x4
    u32 mOffset8;   // at 0x8
    u32 mOffsetC;   // at 0xC
    f32 mUnk10;     // at 0x10
    u32 mUnk14;     // at 0x14
    u32 mUnk18;     // at 0x18
    u32 mUnk1C;     // at 0x1C
    u32 mUnk20;     // at 0x20
    u32 mUnk24;     // at 0x24
    u32 mUnk28;     // at 0x28
    u32 mUnk2C;     // at 0x2C
    u32 mUnk30;     // at 0x30
    u32 mUnk34;     // at 0x34
    f32 mUnk38;     // at 0x38
};

// Object operated on by this unit: the blob pointer, then the copied blob
struct Unk80335CE4 {
    void* mpData;                 // at 0x0
    Unk80335CE4Data mData;        // at 0x4
};

/**
 * @brief Copies a data blob into this object, points the object at the copy and
 *        rebases the four leading offsets of the copy onto the source blob's address
 *
 * @param pObj Object
 * @param pData Data blob to copy; ignored when null or when the object already holds one
 */
extern "C" void fn_80335CE4(Unk80335CE4* pObj, const Unk80335CE4Data* pData) {
    if (pData == NULL) {
        return;
    }

    if (pObj->mpData != NULL) {
        return;
    }

    Unk80335CE4Data* pCopy = &pObj->mData;

    pObj->mpData = (void*)pData;
    pCopy->mOffset0 = pData->mOffset0;
    pCopy->mOffset4 = pData->mOffset4;
    pCopy->mOffset8 = pData->mOffset8;
    pCopy->mOffsetC = pData->mOffsetC;
    pCopy->mUnk10 = pData->mUnk10;
    // Both source words are read before either store: the blob may alias the object
    u32 unk14 = pData->mUnk14;
    u32 unk18 = pData->mUnk18;
    pCopy->mUnk14 = unk14;
    pCopy->mUnk18 = unk18;
    pCopy->mUnk1C = pData->mUnk1C;
    pCopy->mUnk20 = pData->mUnk20;
    pCopy->mUnk24 = pData->mUnk24;
    pCopy->mUnk28 = pData->mUnk28;
    pCopy->mUnk2C = pData->mUnk2C;
    pCopy->mUnk30 = pData->mUnk30;
    pCopy->mUnk34 = pData->mUnk34;
    pCopy->mUnk38 = pData->mUnk38;

    pObj->mpData = pCopy;
    pCopy->mOffset0 = (u32)((const u8*)pData + pData->mOffset0);
    pCopy->mOffset4 = (u32)((const u8*)pData + pData->mOffset4);
    pCopy->mOffset8 = (u32)((const u8*)pData + pData->mOffset8);
    pCopy->mOffsetC = (u32)((const u8*)pData + pData->mOffsetC);
}
