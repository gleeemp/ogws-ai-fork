#include <types.h>

/**
 * @brief Object operated on by this unit
 */
struct Unk80244270 {
    u8 pad_000[0x178]; // offset 0x0, size 0x178
};

/**
 * @brief Marks the object at the given index
 *
 * @param pObject Object
 * @param index Index of the object
 */
extern "C" void fn_802449D4(Unk80244270* pObject, s32 index) {
    // The objects are 0x2C bytes apart; the flag sits at 0x178 of each
    u8* pEntry = (u8*)pObject + index * 0x2C;

    *(u32*)(pEntry + 0x178) = 1;
}
