// Behaviour-equivalent tier: rebuilds the flag pair of a state object when the
// object reports itself as active; the phase value selects the first flag.
#include <types.h>

typedef struct Unk80256E68 {
    u8 pad_00[0xC]; // at 0x0
    s32 phase;      // at 0xC
    u8 pad_10[0x4]; // at 0x10
    u8 flagA;       // at 0x14
    u8 flagB;       // at 0x15
} Unk80256E68;

extern "C" s32 fn_8026E62C(void* pObj);

extern "C" s32 fn_80256E68(void* pObj, Unk80256E68* pState) {
    if (!fn_8026E62C(pObj)) {
        return 0;
    }

    pState->flagB = 1;

    if (pState->phase >= 9 && pState->phase < 13) {
        pState->flagA = 0;
    } else {
        pState->flagA = 1;
    }

    return 1;
}
