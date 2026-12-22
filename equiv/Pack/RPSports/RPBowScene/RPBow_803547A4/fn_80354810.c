// Behaviour-equivalent tier: the bowling unit's append of a source array onto its entry array,
// written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// Entry of the array at offset 0x4: a word, then 7 floats (0x20 bytes)
struct UnkA20 {
    u32 field_0x00;
    f32 field_0x04[7];
};

// Entry of the array at offset 0xC (only the fields this body writes)
struct UnkB118 {
    u8 pad_0x00[0xE8];  // at 0x0
    u32 field_0xE8;     // at 0xE8
    u32 field_0xEC;     // at 0xEC
};

// Object operated on by this unit (only the fields this body reaches)
struct Unk803547A4 {
    u8 pad_0x00[0x4];   // at 0x0
    UnkA20* pArrayA;    // at 0x4
    u8 pad_0x08[0x14 - 0x8];  // at 0x8
    UnkB118* pCurrent;  // at 0x14
    s32 field_0x18;     // at 0x18: capacity of the array at offset 0x4
    s32 field_0x1C;     // at 0x1C: number of entries in the array at offset 0x4
};

/**
 * @brief Appends count entries copied from a source array to the array at offset 0x4, up to
 *        the limit at offset 0x18, and records the append on the current entry
 *
 * @param pObj Object
 * @param pSrc Entries to append
 * @param count Number of entries
 */
extern "C" void fn_80354810(Unk803547A4* pObj, const UnkA20* pSrc, s32 count) {
    if (pObj->pCurrent == NULL) {
        return;
    }

    pObj->pCurrent->field_0xE8 = pObj->field_0x1C;
    pObj->pCurrent->field_0xEC = count;

    for (s32 i = 0; i < count; i++) {
        if (pObj->field_0x1C < pObj->field_0x18) {
            pObj->pArrayA[pObj->field_0x1C] = pSrc[i];
            pObj->field_0x1C++;
        }
    }
}
