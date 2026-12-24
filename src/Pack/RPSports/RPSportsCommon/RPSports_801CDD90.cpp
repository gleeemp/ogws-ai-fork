#include <Pack/RPSports/RPSportsCommon.h>

// Forward declarations
struct Unk801CDD90Vec;

// Declarations of functions defined in other units
extern "C" s32 fn_801CB52C(void* pEntry);
extern "C" s32 fn_801CB55C(void* pEntry);
extern "C" s32 fn_801CB58C(void* pEntry, s32 arg1, s32 arg2);
extern "C" u32 fn_801CB9A0(void* pEntry, Unk801CDD90Vec vec, s32 arg);
extern "C" void fn_801CBA0C(void* pEntry, s32 arg);

//! Vtable of the object handled by this unit
extern u32 lbl_803C1C50[];

/**
 * @brief One slot of the table owned by the object
 */
struct Unk801CDD90Entry {
    s32 field_0x0;  // offset 0x0, size 0x4
    void* pUnk_0x4; // offset 0x4, size 0x4
};

/**
 * @brief Position passed by value to the slot functions
 */
struct Unk801CDD90Vec {
    // total size: 0x8
    f32 x; // offset 0x0, size 0x4
    f32 y; // offset 0x4, size 0x4
};

/**
 * @brief Progress counter object driven by this unit
 *
 * TODO Where the table object and this one share offsets, the counter wins.
 */
struct Unk801CDD90Counter {
    // total size: 0x18
    s32 field_0x0;  // offset 0x0, size 0x4
    s32 field_0x4;  // offset 0x4, size 0x4
    s32 field_0x8;  // offset 0x8, size 0x4
    u8 field_0xC;   // offset 0xC, size 0x1
    u8 field_0xD;   // offset 0xD, size 0x1
    u8 field_0xE;   // offset 0xE, size 0x1
    u8 pad_0xF;     // offset 0xF, size 0x1
    s32 field_0x10; // offset 0x10, size 0x4
    s32 field_0x14; // offset 0x14, size 0x4
};

/**
 * @brief Object owning the table of slots
 */
struct Unk801CDD90 {
    void* vtable;                  // offset 0x0, size 0x4
    Unk801CDD90Entry entries[100]; // offset 0x4, size 0x320
};

// Inline helper that clears all entry pointers (reference: ClearAnimButtonEntries)
static inline void ClearEntries(Unk801CDD90Entry* pEntries) {
    for (int i = 0; i < 100; i++) {
        pEntries[i].pUnk_0x4 = NULL;
    }
}

/**
 * @brief Constructs the object
 *
 * @param pObj Unknown object
 */
extern "C" Unk801CDD90* fn_801CE528(Unk801CDD90* pObj) {
    pObj->vtable = lbl_803C1C50;
    ClearEntries(pObj->entries);
    return pObj;
}

/**
 * @brief Unused
 */
extern "C" void fn_801CE524() {}

/**
 * @brief Finds the first slot holding the given key
 *
 * @param pObj Unknown object
 * @param key Slot key
 * @return Slot index, or -1
 */
// fabricated
static inline s32 FindEntry(const Unk801CDD90* pObj, s32 key) {
    s32 index = -1;

    for (s32 i = 0; i < 100; i++) {
        if (pObj->entries[i].field_0x0 == key && pObj->entries[i].pUnk_0x4 != NULL) {
            index = i;
            break;
        }
    }

    return index;
}

/**
 * @brief Stores a key and its value in the first empty slot
 *
 * @param pObj Unknown object
 * @param key Slot key
 * @param pValue Slot value
 */
extern "C" void fn_801CE404(Unk801CDD90* pObj, u32 key, void* pValue) {
    s32 index = -1;

    for (s32 i = 0; i < 100; i++) {
        if (pObj->entries[i].pUnk_0x4 == NULL) {
            index = i;
            break;
        }
    }

    pObj->entries[index].pUnk_0x4 = pValue;
    pObj->entries[index].field_0x0 = key;
}

/**
 * @brief Finds the first slot holding the given key and processes it
 *
 * @param pObj Unknown object
 * @param key Slot key
 * @param arg1 First argument
 * @param arg2 Second argument
 */
extern "C" s32 fn_801CE31C(Unk801CDD90* pObj, s32 key, s32 arg1, s32 arg2) {
    s32 index = FindEntry(pObj, key);

    return fn_801CB58C(pObj->entries[index].pUnk_0x4, arg1, arg2);
}

/**
 * @brief Finds the slot nearest to the given position
 *
 * @param pObj Unknown object
 * @param vec Reference position
 * @param arg Third argument
 */
extern "C" s32 fn_801CE28C(Unk801CDD90* pObj, const Unk801CDD90Vec& vec, s32 arg) {
    for (s32 i = 0; i < 100; i++) {
        if (pObj->entries[i].pUnk_0x4 != NULL) {
            if (fn_801CB9A0(pObj->entries[i].pUnk_0x4, vec, arg) == 1) {
                return pObj->entries[i].field_0x0;
            }
        }
    }

    return -1;
}

/**
 * @brief Applies a value to every filled slot
 *
 * @param pObj Unknown object
 * @param arg Value to apply
 */
extern "C" void fn_801CE228(Unk801CDD90* pObj, s32 arg) {
    for (s32 i = 0; i < 100; i++) {
        if (pObj->entries[i].pUnk_0x4 != NULL) {
            fn_801CBA0C(pObj->entries[i].pUnk_0x4, arg);
        }
    }
}

/**
 * @brief Finds the first slot holding the given key and tests it
 *
 * @param pObj Unknown object
 * @param key Slot key
 */
extern "C" s32 fn_801CE134(Unk801CDD90* pObj, s32 key) {
    s32 index = FindEntry(pObj, key);

    if (index == -1) {
        return 0;
    }

    return fn_801CB55C(pObj->entries[index].pUnk_0x4);
}

/**
 * @brief Finds the first slot holding the given key and returns its value
 *
 * @param pObj Unknown object
 * @param key Slot key
 */
extern "C" s32 fn_801CE040(Unk801CDD90* pObj, s32 key) {
    s32 index = FindEntry(pObj, key);

    if (index == -1) {
        return 0;
    }

    return fn_801CB52C(pObj->entries[index].pUnk_0x4);
}

/**
 * @brief Resets the counter
 *
 * @param pObj Counter object
 */
extern "C" void fn_801CE024(Unk801CDD90Counter* pObj) {
    pObj->field_0x10 = 0;
    pObj->field_0x14 = 0;
    pObj->field_0xC = 0;
    pObj->field_0xD = 0;
    pObj->field_0xE = 0;
}

/**
 * @brief Returns the value of the counter for the current level
 *
 * @param pObj Counter object
 */
extern "C" s32 fn_801CDE0C(Unk801CDD90Counter* pObj) {
    s32 state = pObj->field_0x10;
    u8 max = 255;

    if (state == 3 && pObj->field_0xE == 1) {
        s32 remaining = pObj->field_0x14;
        s32 result = 0xFF;

        if (remaining > 0) {
            s32 half = pObj->field_0x8 / 2;
            f32 delta = (f32)(remaining - half);

            delta = delta > 0.0f ? delta : -delta;

            result = (s32)((f32)max * ((f32)(s32)delta / (f32)half));
            pObj->field_0x14--;
        }

        return result;
    } else if (state == 1 && pObj->field_0xC == 1) {
        s32 remaining = pObj->field_0x14;
        s32 result = 0xFF;

        if (remaining > 0) {
            result = (s32)((f32)max * ((f32)remaining / (f32)pObj->field_0x0));
            pObj->field_0x14 = remaining - 1;
        } else {
            pObj->field_0x10 = 0;
            pObj->field_0x14 = 0;
        }

        return result;
    } else if (state == 2 && pObj->field_0xD == 1) {
        s32 remaining = pObj->field_0x14;
        s32 result = 0xFF;

        if (remaining > 0) {
            remaining--;
            result = (s32)(255.0f - (f32)remaining / (f32)pObj->field_0x4 * (f32)max);
            pObj->field_0x14 = remaining;
        } else {
            pObj->field_0x10 = 0;
            pObj->field_0x14 = 0;
        }

        return result;
    }

    return 0xFF;
}

/**
 * @brief Stores a value and marks the counter as visible
 *
 * @param pObj Counter object
 * @param value Value to store
 */
extern "C" void fn_801CDDFC(Unk801CDD90Counter* pObj, s32 value) {
    pObj->field_0x4 = value;
    pObj->field_0xD = 1;
}

/**
 * @brief Selects the value the counter counts down from
 *
 * @param pObj Counter object
 * @param level Level index
 */
extern "C" void fn_801CDD90(Unk801CDD90Counter* pObj, s32 level) {
    if (level == 0) {
        pObj->field_0x10 = 0;
        pObj->field_0x14 = 0;
    } else if (level == 1) {
        pObj->field_0x10 = 1;
        pObj->field_0x14 = pObj->field_0x0;
    } else if (level == 2) {
        pObj->field_0x10 = 2;
        pObj->field_0x14 = pObj->field_0x4;
    } else if (level == 3) {
        pObj->field_0x10 = 3;
        pObj->field_0x14 = pObj->field_0x8;
    }
}
