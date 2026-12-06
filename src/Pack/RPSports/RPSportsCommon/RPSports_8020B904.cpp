#include <types.h>

/**
 * @brief Object operated on by this unit
 */
struct Unk8020B904 {
    u8 pad_00[0x19E8]; // at 0x0
    u8 flag19E8;       // at 0x19E8
};

/**
 * @brief Returns a flag of the object
 */
extern "C" u8 fn_8020BAA4(Unk8020B904* pObj) {
    return pObj->flag19E8;
}
