// Behaviour-equivalent tier: finds a value in the nine-entry sports table.
#include <types.h>

//! Nine-word lookup table
struct Unk801E7118 {
    u32 values[9]; // at 0x0
};

extern "C" const u32 lbl_80386EE0[10];

/**
 * @brief Finds the table index of a value
 *
 * @param value Value to find
 * @return Table index, or 9 when the value is not in the table
 */
extern "C" s32 fn_801E718C(s32 value) {
    if (value == -1) {
        return 9;
    }
    Unk801E7118 table = *(Unk801E7118*)lbl_80386EE0;
    for (s32 i = 0; i < 9; i++) {
        if (table.values[i] == value) {
            return i;
        }
    }
    return 9;
}
