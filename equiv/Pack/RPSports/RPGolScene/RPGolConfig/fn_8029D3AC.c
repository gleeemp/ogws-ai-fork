#include <Pack/types_pack.h>

/**
 * @brief Mode holder reached through lbl_804BF8C4, as seen by this function
 *
 * fabricated: the struct is unnamed in the binary; other units reach the
 * same object and the same offset.
 */
struct GolMode {
    u8 pad_00[0x94];
    s32 m94; // at 0x94
};

extern "C" {
extern GolMode* lbl_804BF8C4;
}

/**
 * @brief Whether the current mode is a match kickoff mode
 */
extern "C" BOOL fn_8029D3AC() {
    s32 mode = lbl_804BF8C4->m94;

    if (mode == 3 || mode == 6) {
        return TRUE;
    }
    if (mode == 4 || mode == 7) {
        return TRUE;
    }
    return mode == 5 || mode == 8;
}
