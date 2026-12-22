// Behaviour-equivalent tier: the first slot of the object's table whose key matches and whose value is set, passed
// with the caller's two arguments to the slot's handler. When no slot matches, the handler gets the object's header
// word instead. A slot with a zero value never matches.
#include <Pack/RPSports/RPSportsCommon.h>

// Declarations of functions defined in other units
extern "C" s32 fn_801CB58C(void* pEntry, s32 arg1, s32 arg2);

//! One slot of the table owned by the object
struct Unk801CDD90Entry {
    s32 field_0x0;  // offset 0x0, size 0x4
    void* pUnk_0x4; // offset 0x4, size 0x4
};

//! Object owning the table of slots
struct Unk801CDD90 {
    void* vtable;                  // offset 0x0, size 0x4
    Unk801CDD90Entry entries[100]; // offset 0x4, size 0x320
};

/**
 * @brief Finds the first slot holding the given key and processes it
 *
 * @param pObj Unknown object
 * @param key Slot key
 * @param arg1 First argument
 * @param arg2 Second argument
 */
extern "C" s32 fn_801CE31C(Unk801CDD90* pObj, s32 key, s32 arg1, s32 arg2) {
    void* pTarget = pObj->vtable;

    for (s32 i = 0; i < 100; i++) {
        Unk801CDD90Entry* pEntry = &pObj->entries[i];
        if (pEntry->field_0x0 == key && pEntry->pUnk_0x4 != NULL) {
            pTarget = pEntry->pUnk_0x4;
            break;
        }
    }

    return fn_801CB58C(pTarget, arg1, arg2);
}
