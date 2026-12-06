#include <Pack/RPSports/RPBowScene/bowling.h>

/**
 * @brief Compound member of the data blob copied by this unit
 */
struct Unk80335CE4Pair {
    u32 field_0x00;  // offset 0x0, size 0x4
    u32 field_0x04;  // offset 0x4, size 0x4
};

/**
 * @brief Data blob copied by this unit
 */
struct Unk80335CE4Data {
    // total size: 0x3C
    u32 field_0x00;  // offset 0x0, size 0x4
    u32 field_0x04;  // offset 0x4, size 0x4
    u32 field_0x08;  // offset 0x8, size 0x4
    u32 field_0x0C;  // offset 0xC, size 0x4
    f32 field_0x10;  // offset 0x10, size 0x4
    Unk80335CE4Pair field_0x14;  // offset 0x14, size 0x8
    u32 field_0x1C;  // offset 0x1C, size 0x4
    u32 field_0x20;  // offset 0x20, size 0x4
    u32 field_0x24;  // offset 0x24, size 0x4
    u32 field_0x28;  // offset 0x28, size 0x4
    u32 field_0x2C;  // offset 0x2C, size 0x4
    u32 field_0x30;  // offset 0x30, size 0x4
    u32 field_0x34;  // offset 0x34, size 0x4
    f32 field_0x38;  // offset 0x38, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80335CE4 {
    // total size: 0x40
    void* pData;             // offset 0x0, size 0x4
    Unk80335CE4Data data;    // offset 0x4, size 0x3C
};

/**
 * @brief Copies a data blob into this object and fixes up its offsets
 *
 * @param pObj Unknown object
 * @param pData Data blob to copy
 */
extern "C" void fn_80335CE4(Unk80335CE4* pObj, const Unk80335CE4Data* pData) {
    if (pData == NULL) {
        return;
    }

    if (pObj->pData != NULL) {
        return;
    }

    Unk80335CE4Data* pData2 = &pObj->data;

    pObj->pData = (void*)pData;
    *pData2 = *pData;

    pObj->pData = pData2;
    pData2->field_0x00 = (u32)((const u8*)pData + pData->field_0x00);
    pData2->field_0x04 = (u32)((const u8*)pData + pData->field_0x04);
    pData2->field_0x08 = (u32)((const u8*)pData + pData->field_0x08);
    pData2->field_0x0C = (u32)((const u8*)pData + pData->field_0x0C);
}
