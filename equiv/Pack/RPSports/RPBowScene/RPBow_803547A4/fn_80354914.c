// Behaviour-equivalent tier: the bowling unit's append of a source record onto its entry array,
// written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// First block of an entry: a word, then 37 floats (0x98 bytes)
struct UnkB118Blk0 {
    u32 field_0x00;
    f32 field_0x04[37];
};

// Second block of an entry: 19 floats (0x4C bytes)
struct UnkB118Blk1 {
    f32 field_0x00[19];
};

// Entry of the array at offset 0xC
struct UnkB118 {
    UnkB118Blk0 blk0;   // at 0x0
    f32 field_0x98;     // at 0x98
    UnkB118Blk1 blk1;   // at 0x9C
    u32 field_0xE8;     // at 0xE8
    u32 field_0xEC;     // at 0xEC
    u8 pad_0xF0[0x24];  // at 0xF0
    u8 field_0x114;     // at 0x114
};

// Record copied into an entry (only the blocks this body reads)
struct UnkSource118 {
    u8 pad_0x00[0x10];  // at 0x0
    UnkB118Blk1 blk1;   // at 0x10
    u8 pad_0x5C[0x4];   // at 0x5C
    UnkB118Blk0 blk0;   // at 0x60
    f32 field_0xF8;     // at 0xF8
};

// Object operated on by this unit (only the fields this body reaches)
struct Unk803547A4 {
    u8 pad_00[0x8];     // at 0x0
    s32 field_0x08;     // at 0x8
    UnkB118* pArrayB;   // at 0xC
    s32 field_0x10;     // at 0x10
    UnkB118* pCurrent;  // at 0x14
};

/**
 * @brief Appends a copy of a source record to the array at offset 0xC, if the array is
 *        allocated and not full, makes it the current entry and clears its flags
 *
 * @param pObj Object
 * @param pSrc Record to copy
 */
extern "C" void fn_80354914(Unk803547A4* pObj, UnkSource118* pSrc) {
    if (pObj->pArrayB == NULL) {
        return;
    }

    if (pObj->field_0x10 >= pObj->field_0x08) {
        return;
    }

    UnkB118* pEntry = &pObj->pArrayB[pObj->field_0x10];
    pObj->field_0x10++;
    pObj->pCurrent = pEntry;

    pEntry->blk0 = pSrc->blk0;
    pEntry->field_0x98 = pSrc->field_0xF8;
    pEntry->blk1 = pSrc->blk1;
    pEntry->field_0xEC = 0;
    pEntry->field_0x114 = 0;
}
