// Behaviour-equivalent tier: the field's one-shot entry setter, written from the disassembly;
// certified by equiv_test, not by bytes.
// Once per field it latches a "set" flag, stores the value into the slot the field's current
// index names, and hands the wind object, that index and the value to the zone collision
// lookup of the field manager.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolWind.h>

//! Wind object shared by the field manager's own functions (0x80 bytes at .sbss:0x0)
extern RPGolWind868* lbl_804BF868;

extern "C" void fn_80290C48(void* pObj, s32 index, s32 value, s32 count);

/**
 * @brief Sets the field's current entry once
 *
 * @param pField Object
 * @param value Value for the current entry
 */
extern "C" void fn_802B9648(RPGolWindField* pField, void* value) {
    if (pField->mD4 != 0) {
        return;
    }

    pField->mD4 = 1;
    pField->mEntries[pField->mIndex] = (s32)value;

    if (value != NULL) {
        fn_80290C48(lbl_804BF868, pField->mIndex, (s32)value, 0);
    }
}
