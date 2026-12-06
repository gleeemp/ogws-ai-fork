#include <types.h>

/**
 * @brief Object whose state is rebuilt from the value below
 */
struct Unk80256E68 {
    u8 pad_00[0xC]; // at 0x0
    s32 mUnk0C;     // at 0xC
    u8 pad_10[0x4]; // at 0x10
    u8 mUnk14;      // at 0x14
    u8 mUnk15;      // at 0x15
};

// Extern Functions
extern "C" s32 fn_8026E62C(void* pObj);

/**
 * @brief Rebuilds the state of the object below
 *
 * @param pObj Object asked for its state
 * @param pState Object to rebuild
 */
// TODO(fork): 95.34% registers: the condition builds one instruction fewer than retail (mwcc
// falls through into mUnk14 = 0 where retail jumps to it) and keeps the 1 of mUnk15 in r0,
// where retail reuses the return register r3 for it.
extern "C" s32 fn_80256E68(void* pObj, Unk80256E68* pState) {
    if (fn_8026E62C(pObj) != 0) {
        pState->mUnk15 = 1;

        if (pState->mUnk0C < 13 && pState->mUnk0C >= 9) {
            pState->mUnk14 = 0;
        } else {
            pState->mUnk14 = 1;
        }

        return 1;
    }

    return 0;
}
