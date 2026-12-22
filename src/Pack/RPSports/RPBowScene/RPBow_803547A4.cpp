#include <Pack/RPSports/RPBowScene/RPBow_Entry.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>

//! Number of entries in the pool allocated by fn_80354B44
#define ENTRY_POOL_COUNT 100

/**
 * @brief Object copied by fn_80354914
 */
struct UnkSource118 {
    // total size: 0x118
    u8 pad_0x00[0x10];          // offset 0x0, size 0x10
    UnkB118Blk1 blk1;           // offset 0x10, size 0x4C
    u8 pad_0x5C[0x60 - 0x5C];   // offset 0x5C, size 0x4
    UnkB118Blk0 blk0;           // offset 0x60, size 0x98
    f32 field_0xF8;             // offset 0xF8, size 0x4
    u8 pad_0xFC[0x118 - 0xFC];  // offset 0xFC, size 0x1C
};

/**
 * @brief Appends an entry to the array at offset 0x28
 *
 * @param pObj Object
 * @param id Identifier of the entry
 * @param pStart First position of the entry
 * @param pEnd Second position of the entry
 */
extern "C" void fn_803547A4(Unk803547A4* pObj, u8 id, const nw4r::math::VEC3* pStart,
                            const nw4r::math::VEC3* pEnd) {
    if (pObj->pArrayC == NULL) {
        return;
    }

    if (pObj->field_0x24 >= pObj->field_0x20) {
        return;
    }

    UnkC20* pEntry = &pObj->pArrayC[pObj->field_0x24++];
    pEntry->field_0x04 = id;
    pEntry->vec_0x08 = *pStart;
    pEntry->vec_0x14 = *pEnd;
    pEntry->field_0x00 = pObj->field_0x10;
}

/**
 * @brief Appends entries to the array at offset 0x4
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
        if (pObj->field_0x1C >= pObj->field_0x18) {
            continue;
        }

        pObj->pArrayA[pObj->field_0x1C] = *pSrc;
        pObj->field_0x1C++;
        pSrc++;
    }
}

/**
 * @brief Sets three positions of the current entry
 *
 * @param pObj Object
 * @param pPos1 First position
 * @param pPos2 Second position
 * @param pPos3 Third position
 */
extern "C" void fn_803548A8(Unk803547A4* pObj, const nw4r::math::VEC3* pPos1,
                            const nw4r::math::VEC3* pPos2, const nw4r::math::VEC3* pPos3) {
    if (pObj->pCurrent == NULL) {
        return;
    }

    pObj->pCurrent->vec_0xF0 = *pPos1;
    pObj->pCurrent->vec_0xFC = *pPos2;
    pObj->pCurrent->vec_0x108 = *pPos3;
    pObj->pCurrent->field_0x114 = 1;
}

/**
 * @brief Appends an entry to the array at offset 0xC
 *
 * @param pObj Object
 * @param pSrc Entry to append
 */
// TODO(fork): 98.51% scheduling: the two trailing zero stores keep `li r0, 0` where retail materialises it
extern "C" void fn_80354914(Unk803547A4* pObj, UnkSource118* pSrc) {
    if (pObj->pArrayB == NULL) {
        return;
    }

    if (pObj->field_0x10 >= pObj->field_0x08) {
        return;
    }

    UnkB118* pEntry = &pObj->pArrayB[pObj->field_0x10++];
    pObj->pCurrent = pEntry;
    pEntry->blk0.field_0x00 = pSrc->blk0.field_0x00;
    pEntry->blk0.field_0x04 = pSrc->blk0.field_0x04;
    pEntry->blk0.field_0x08 = pSrc->blk0.field_0x08;
    pEntry->blk0.field_0x0C = pSrc->blk0.field_0x0C;
    pEntry->blk0.field_0x10 = pSrc->blk0.field_0x10;
    pEntry->blk0.field_0x14 = pSrc->blk0.field_0x14;
    pEntry->blk0.field_0x18 = pSrc->blk0.field_0x18;
    pEntry->blk0.field_0x1C = pSrc->blk0.field_0x1C;
    pEntry->blk0.field_0x20 = pSrc->blk0.field_0x20;
    pEntry->blk0.field_0x24 = pSrc->blk0.field_0x24;
    pEntry->blk0.field_0x28 = pSrc->blk0.field_0x28;
    pEntry->blk0.field_0x2C = pSrc->blk0.field_0x2C;
    pEntry->blk0.field_0x30 = pSrc->blk0.field_0x30;
    pEntry->blk0.field_0x34 = pSrc->blk0.field_0x34;
    pEntry->blk0.field_0x38 = pSrc->blk0.field_0x38;
    pEntry->blk0.field_0x3C = pSrc->blk0.field_0x3C;
    pEntry->blk0.field_0x40 = pSrc->blk0.field_0x40;
    pEntry->blk0.field_0x44 = pSrc->blk0.field_0x44;
    pEntry->blk0.field_0x48 = pSrc->blk0.field_0x48;
    pEntry->blk0.field_0x4C = pSrc->blk0.field_0x4C;
    pEntry->blk0.field_0x50 = pSrc->blk0.field_0x50;
    pEntry->blk0.field_0x54 = pSrc->blk0.field_0x54;
    pEntry->blk0.field_0x58 = pSrc->blk0.field_0x58;
    pEntry->blk0.field_0x5C = pSrc->blk0.field_0x5C;
    pEntry->blk0.field_0x60 = pSrc->blk0.field_0x60;
    pEntry->blk0.field_0x64 = pSrc->blk0.field_0x64;
    pEntry->blk0.field_0x68 = pSrc->blk0.field_0x68;
    pEntry->blk0.field_0x6C = pSrc->blk0.field_0x6C;
    pEntry->blk0.field_0x70 = pSrc->blk0.field_0x70;
    pEntry->blk0.field_0x74 = pSrc->blk0.field_0x74;
    pEntry->blk0.field_0x78 = pSrc->blk0.field_0x78;
    pEntry->blk0.field_0x7C = pSrc->blk0.field_0x7C;
    pEntry->blk0.field_0x80 = pSrc->blk0.field_0x80;
    pEntry->blk0.field_0x84 = pSrc->blk0.field_0x84;
    pEntry->blk0.field_0x88 = pSrc->blk0.field_0x88;
    pEntry->blk0.field_0x8C = pSrc->blk0.field_0x8C;
    pEntry->blk0.field_0x90 = pSrc->blk0.field_0x90;
    pEntry->blk0.field_0x94 = pSrc->blk0.field_0x94;
    pEntry->field_0x98 = pSrc->field_0xF8;
    pEntry->blk1.field_0x00 = pSrc->blk1.field_0x00;
    pEntry->blk1.field_0x04 = pSrc->blk1.field_0x04;
    pEntry->blk1.field_0x08 = pSrc->blk1.field_0x08;
    pEntry->blk1.field_0x0C = pSrc->blk1.field_0x0C;
    pEntry->blk1.field_0x10 = pSrc->blk1.field_0x10;
    pEntry->blk1.field_0x14 = pSrc->blk1.field_0x14;
    pEntry->blk1.field_0x18 = pSrc->blk1.field_0x18;
    pEntry->blk1.field_0x1C = pSrc->blk1.field_0x1C;
    pEntry->blk1.field_0x20 = pSrc->blk1.field_0x20;
    pEntry->blk1.field_0x24 = pSrc->blk1.field_0x24;
    pEntry->blk1.field_0x28 = pSrc->blk1.field_0x28;
    pEntry->blk1.field_0x2C = pSrc->blk1.field_0x2C;
    pEntry->blk1.field_0x30 = pSrc->blk1.field_0x30;
    pEntry->blk1.field_0x34 = pSrc->blk1.field_0x34;
    pEntry->blk1.field_0x38 = pSrc->blk1.field_0x38;
    pEntry->blk1.field_0x3C = pSrc->blk1.field_0x3C;
    pEntry->blk1.field_0x40 = pSrc->blk1.field_0x40;
    pEntry->blk1.field_0x44 = pSrc->blk1.field_0x44;
    pEntry->blk1.field_0x48 = pSrc->blk1.field_0x48;
    pObj->pCurrent->field_0xEC = 0;
    pObj->pCurrent->field_0x114 = 0;
}
/**
 * @brief Clears the counts and the current entry of this object
 *
 * @param pObj Object
 */
extern "C" void fn_80354B2C(Unk803547A4* pObj) {
    pObj->field_0x10 = 0;
    pObj->pCurrent = NULL;
    pObj->field_0x1C = 0;
    pObj->field_0x24 = 0;
}

/**
 * @brief Allocates the arrays of this object
 *
 * @param pObj Object
 * @param count Number of entries in the array at offset 0xC
 */
extern "C" void fn_80354B44(Unk803547A4* pObj, s32 count) {
    pObj->field_0x08 = count;
    pObj->field_0x18 = count * 8;

    if (count != 0) {
        pObj->field_0x20 = ENTRY_POOL_COUNT;

        pObj->pArrayB = new UnkB118[count];
        pObj->pArrayA = new UnkA20[pObj->field_0x18];
        pObj->pArrayC = new UnkC20[pObj->field_0x20];
    } else {
        pObj->field_0x20 = 0;
        pObj->pArrayB = NULL;
        pObj->pArrayA = NULL;
        pObj->pArrayC = NULL;
    }
}

/**
 * @brief Empty constructor of an entry of the array at offset 0x28
 */
UnkC20::UnkC20() {}

/**
 * @brief Destructor of an entry of the array at offset 0xC
 */
UnkB118::~UnkB118() {}
