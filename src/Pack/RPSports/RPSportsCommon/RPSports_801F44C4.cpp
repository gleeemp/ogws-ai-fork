#include <types.h>
#include <nw4r/ut/ut_Color.h>

// Declarations of functions defined in other units
extern "C" void CopyFromAnother__Q23EGG6ScreenFRCQ23EGG6Screen(void* pDst,
                                                              void* pSrc);

extern u8 lbl_804C2044;
extern f32 lbl_804C2050;
extern u8 lbl_804C2045;
extern u8 lbl_804C2046;
extern u8 lbl_804C2047;
extern u16 lbl_804C2040[2];

struct UnkSub;

/**
 * @brief Virtual table of the objects driven by this unit
 */
struct UnkSubVtbl {
    u8 pad_00[0x1C];                               // at 0x0
    void (*mpFn1C)(UnkSub* pSub, u8 idx, s32 arg); // at 0x1C
    u8 pad_20[4];                                  // at 0x20
    s32 (*mpFn24)(UnkSub* pSub, s32 arg);          // at 0x24
    void (*mpFn28)(UnkSub* pSub, s32 arg);         // at 0x28
};

/**
 * @brief State object driven by this unit
 */
struct UnkSub {
    u8 pad_00[4];       // at 0x0
    s32 m04;            // at 0x4
    s32 m08;            // at 0x8
    s32 m0C;            // at 0xC
    s32 m10;            // at 0x10
    f32 m14;            // at 0x14
    f32 m18;            // at 0x18
    s32 m1C;            // at 0x1C
    u8 pad_20[4];       // at 0x20
    s16 m24;            // at 0x24
    s8 m26;             // at 0x26
    UnkSubVtbl* mpVtbl; // at 0x28
    s16 m2C;            // at 0x2C
    u8 m2E;             // at 0x2E
    u8 m2F;             // at 0x2F
    u8 m30;             // at 0x30
    u8 m31;             // at 0x31
    u8 pad_32[2];       // at 0x32
    f32 m34;            // at 0x34
    u8 pad_38[8];       // at 0x38
    u8 m40;             // at 0x40
    s8 m41;             // at 0x41
    u8 pad_42[2];       // at 0x42
    u32 m44;            // at 0x44
    u32 m48;            // at 0x48
    u32 m4C;            // at 0x4C
    u32 m50;            // at 0x50
    u32 m54;            // at 0x54
    u32 m58;            // at 0x58
};

/**
 * @brief Entry of the three-slot tables of this unit
 */
struct UnkBase28 {
    u8 pad_00[0x28];
};

/**
 * @brief Virtual object driven by this unit (vptr at 0x28, call slot at 0x1C)
 */
struct UnkVirtual : UnkBase28 {
    virtual void fn00();
    virtual void fn04();
    virtual void fn08();
    virtual void fn0C();
    virtual void fn10(u8 idx, s32 arg);
    virtual void fn1C(u8 idx, s32 arg);
};

struct UnkEntry {
    u8 m00;       // at 0x0
    u8 m01;       // at 0x1
    u8 m02;       // at 0x2
    u8 m03;       // at 0x3
    UnkSub* mp04; // at 0x4
    u8 m08;       // at 0x8
    u8 m09;       // at 0x9
    u8 pad_0A[6]; // at 0xA
    void* mp10;   // at 0x10
    u16 m14;      // at 0x14
    u8 pad_16[2]; // at 0x16
};

/**
 * @brief Object driven by this unit
 */
struct Unk801F44C4 {
    union {
        UnkEntry* mpEntries;  // at 0x0
        UnkEntry mEntries[3]; // at 0x0
        struct {
            u8 pad_00[0x20]; // at 0x0
            void* mpVtbl20;  // at 0x20
            s16 m24;         // at 0x24
            s8 m26;          // at 0x26
            void* mpVtbl28;  // at 0x28
            s16 m2C;         // at 0x2C
            u8 m2E;          // at 0x2E
            u8 m2F;          // at 0x2F
            u8 m30;          // at 0x30
            u8 m31;          // at 0x31
            u8 pad_32[2];    // at 0x32
            f32 m34;         // at 0x34
            UnkSub* mp38;    // at 0x38
            union {
                void* mp3C; // at 0x3C
                struct {
                    u8 pad_3C[2]; // at 0x3C
                    u8 m3E;       // at 0x3E
                    u8 pad_3F;    // at 0x3F
                } mPtrView;
            };
            u8 m40;       // at 0x40
            s8 m41;       // at 0x41
            u8 pad_42[2]; // at 0x42
            s32 m44;      // at 0x44
        } mView;
    };
    s32 m48;         // at 0x48
    UnkSub* mp4C;    // at 0x4C
    UnkSub* mp50;    // at 0x50
    UnkSub* mp54;    // at 0x54
    UnkSub* mp58[3]; // at 0x58
    u8 pad_64[0x3C]; // at 0x64
    UnkSub* mpA0[2]; // at 0xA0
    UnkSub* mpA8;    // at 0xA8
};

/**
 * @brief Copies a screen into the screen of the current entry
 */
extern "C" s32 fn_801F4944(Unk801F44C4* pObj) {
    CopyFromAnother__Q23EGG6ScreenFRCQ23EGG6Screen(
        pObj->mView.mp3C, pObj->mpEntries[pObj->mView.m24].mp10);
    return 0;
}

/**
 * @brief Initialises the state object
 */
extern "C" void fn_801F4984(UnkSub* pSub) {
    pSub->m10 = -1;
    pSub->m0C = -1;
    pSub->m18 = 0.0f;
    pSub->m14 = 0.0f;
    pSub->m1C = 0;
    pSub->m08 = 0;
    pSub->m04 = 0;
    pSub->m24 = -1;
    pSub->m26 = -1;
    pSub->m2C = 0;

    nw4r::ut::Color color(lbl_804C2044, lbl_804C2045, lbl_804C2046, lbl_804C2047);

    pSub->m2E = color.r;
    pSub->m2F = color.g;
    pSub->m30 = color.b;
    pSub->m31 = color.a;
    pSub->m34 = 0.0f;
}

/**
 * @brief Starts the state object on an entry
 */
extern "C" void fn_801F49F8(UnkSub* pSub, s16 entry, s8 player) {
    pSub->m24 = entry;
    pSub->m26 = player;
    pSub->m2C = -1;
    pSub->m10 = -1;
    pSub->m0C = -1;
    pSub->m18 = 0.0f;
    pSub->m14 = 0.0f;
    pSub->m1C = 0;
    pSub->m08 = 1;
    pSub->m04 = 1;
}

/**
 * @brief Initialises the state object
 */
extern "C" void fn_801F4C14(UnkSub* pSub) {
    pSub->m10 = -1;
    pSub->m0C = -1;
    pSub->m18 = 0.0f;
    pSub->m14 = 0.0f;
    pSub->m1C = 0;
    pSub->m08 = 0;
    pSub->m04 = 0;
    pSub->m24 = -1;
    pSub->m26 = -1;
    pSub->m2C = 0;

    nw4r::ut::Color color(lbl_804C2044, lbl_804C2045, lbl_804C2046, lbl_804C2047);

    pSub->m2E = color.r;
    pSub->m2F = color.g;
    pSub->m30 = color.b;
    pSub->m31 = color.a;
    pSub->m34 = 0.0f;
}

/**
 * @brief Advances the state of the state object
 */
extern "C" void fn_801F4C88(UnkSub* pSub) {
    pSub->m18 = pSub->m14;
    s32 next = pSub->m08;
    if (next != -1) {
        if (next != pSub->m04) {
            pSub->m0C = pSub->m04;
            pSub->m04 = next;
        }
        pSub->m08 = -1;
    }
    if (pSub->m04 != pSub->m0C) {
        pSub->m10 = pSub->m0C;
        pSub->m18 = 0.0f;
        pSub->m14 = 0.0f;
        pSub->m1C = 0;
    } else {
        pSub->m14 = pSub->m14 + lbl_804C2050;
    }
    pSub->m0C = pSub->m04;
}

/**
 * @brief Starts the state object on an entry with an explicit colour
 */
// TODO(fork): 66.00% scheduling: retail hoists the colour loads above the first stores (-1 in r11);
// ours keeps them after the stores (-1 in r8)
extern "C" void fn_801F4A34(UnkSub* pSub, s16 entry, s16 duration, u8* pColor) {
    pSub->m08 = -1;
    pSub->m04 = -1;
    u8 r = pColor[0];
    u8 g = pColor[1];
    u8 b = pColor[2];
    u8 a = pColor[3];
    pSub->m24 = entry;
    pSub->m26 = -1;
    pSub->m2C = duration;
    pSub->m2E = r;
    pSub->m2F = g;
    pSub->m30 = b;
    pSub->m31 = a;
    pSub->m10 = -1;
    pSub->m0C = -1;
    pSub->m18 = 0.0f;
    pSub->m14 = 0.0f;
    pSub->m1C = 0;
    pSub->m08 = 1;
    pSub->m04 = 1;
}

/**
 * @brief Resets the state of the state object
 */
extern "C" void fn_801F4D00(UnkSub* pSub) {
    pSub->m10 = -1;
    pSub->m0C = -1;
    pSub->m18 = 0.0f;
    pSub->m14 = 0.0f;
    pSub->m1C = 0;
    pSub->m08 = 0;
    pSub->m04 = 0;
    pSub->m24 = -1;
    pSub->m26 = -1;
}

/**
 * @brief Clears a flag of the state object
 */
extern "C" void fn_801F4D34(Unk801F44C4* pObj) {
    pObj->mpA8->m58 = 0;
}

/**
 * @brief Tests whether the state object of a slot is busy
 */
extern "C" s32 fn_801F4E7C(Unk801F44C4* pObj, u32 index) {
    UnkSub* pSub = pObj->mpA0[index];
    s32 result = 0;

    if (pSub->m04 != 1) {
        if (pSub->m08 != 1) {
            result = 1;
        }
    }
    return result;
}

/**
 * @brief Tests whether the state object of a slot is busy
 */
extern "C" s32 fn_801F4FA8(Unk801F44C4* pObj, u32 index) {
    UnkSub* pSub = pObj->mp58[index];
    s32 result = 0;

    if (pSub->m04 != 1) {
        if (pSub->m08 != 1) {
            result = 1;
        }
    }
    return result;
}

/**
 * @brief Sets a flag of the state object of a slot
 */
extern "C" void fn_801F4FDC(Unk801F44C4* pObj, u32 index) {
    pObj->mp58[index]->m40 |= 2;
}

/**
 * @brief Sets a flag of the state object of a slot
 */
extern "C" void fn_801F4FF8(Unk801F44C4* pObj, u32 index) {
    pObj->mp58[index]->m40 |= 1;
}

/**
 * @brief Gets the player of the state object
 */
extern "C" u8 fn_801F5240(Unk801F44C4* pObj) {
    return pObj->mView.mPtrView.m3E;
}

extern "C" void fn_801F5248(Unk801F44C4* pObj) {
    UnkEntry* pEntry = pObj->mEntries;

    for (int i = 0; i < 3; pEntry++, i++) {
        if ((pEntry->m14 |= 4) != 0) {
            ((UnkVirtual*)pObj->mp54)->fn1C(i, 1);
            return;
        }
    }
}

/**
 * @brief Sets a flag of the state object of a slot
 */
extern "C" void fn_801F5524(Unk801F44C4* pObj, u8 id, u8 value) {
    s32 index;

    if (id == pObj->mEntries[0].m09) {
        index = 0;
    } else if (id == pObj->mEntries[1].m09) {
        index = 1;
    } else if (id == pObj->mEntries[2].m09) {
        index = 2;
    } else {
        index = pObj->mEntries[0].m01;
        pObj->mEntries[index].m09 = id;
        pObj->mEntries[0].m01 = (pObj->mEntries[0].m01 + 1) % 3;
    }
    ((UnkVirtual*)pObj->mp50)->fn1C(index, value);
    pObj->mEntries[index].m14 |= 2;
    *(u16*)&pObj->mEntries[index].mp04->m04 |= 1;
}

/**
 * @brief Sets a flag of the state object of a slot
 */
extern "C" void fn_801F5634(Unk801F44C4* pObj, u8 id, s32 value) {
    // TODO(fork): 96.50% registers: retail truncates the slot index to a byte
    // at the call and at the entry lookup; mwcc elides both here.
    u8 index;

    if (id == pObj->mEntries[0].m09) {
        index = 0;
    } else if (id == pObj->mEntries[1].m09) {
        index = 1;
    } else if (id == pObj->mEntries[2].m09) {
        index = 2;
    } else {
        index = pObj->mEntries[0].m01;
        pObj->mEntries[index].m09 = id;
        pObj->mEntries[0].m01 = (pObj->mEntries[0].m01 + 1) % 3;
    }
    ((UnkVirtual*)pObj->mp4C)->fn10(index, lbl_804C2040[value]);
    pObj->mEntries[index].m14 |= 1;
    *(u16*)&pObj->mEntries[index].mp04->m04 |= 1;
}

/**
 * @brief Tests whether the state object of the slot is busy
 */
extern "C" s32 fn_801F54B8(Unk801F44C4* pObj) {
    UnkSub* pSub = pObj->mp50;
    s32 busy = pSub->m04 == 1 || pSub->m08 == 1;

    return busy != 0 && *(u8*)&pSub->m44 != 0;
}

extern "C" s32 fn_801F54FC(Unk801F44C4* pObj) {
    UnkSub* pSub = pObj->mp50;

    return pSub->m04 != 1 && pSub->m08 != 1;
}

extern "C" s32 fn_801F560C(Unk801F44C4* pObj) {
    UnkSub* pSub = pObj->mp4C;

    return pSub->m04 != 1 && pSub->m08 != 1;
}

/**
 * @brief Initialises the object of this unit
 */
extern "C" void fn_801F67CC(u8* pObj, u8 arg) {
    *(u8*)(pObj + 0x0) = arg;
    s16 neg = -1;
    *(u8*)(pObj + 0x2) = 0;
    *(u32*)(pObj + 0x4C) = 0;
    *(u32*)(pObj + 0x50) = 0;
    *(u32*)(pObj + 0x54) = 0;
    *(u32*)(pObj + 0xA8) = 0;
    *(u32*)(pObj + 0xAC) = 0;
    *(u32*)(pObj + 0xB4) = 0;
    *(u8*)(pObj + 0x8) = 0;
    *(u8*)(pObj + 0x9) = 0;
    *(u32*)(pObj + 0xC) = 0;
    *(u32*)(pObj + 0x10) = 0;
    *(u32*)(pObj + 0x4) = 0;
    *(s16*)(pObj + 0x14) = 0;
    *(s16*)(pObj + 0x16) = neg;
    *(s16*)(pObj + 0x18) = neg;
    *(u8*)(pObj + 0x20) = 0;
    *(u8*)(pObj + 0x21) = 0;
    *(u32*)(pObj + 0x24) = 0;
    *(u32*)(pObj + 0x28) = 0;
    *(u32*)(pObj + 0x1C) = 0;
    *(s16*)(pObj + 0x2C) = 0;
    *(s16*)(pObj + 0x2E) = neg;
    *(s16*)(pObj + 0x30) = neg;
    *(u8*)(pObj + 0x38) = 0;
    *(u8*)(pObj + 0x39) = 0;
    *(u32*)(pObj + 0x3C) = 0;
    *(u32*)(pObj + 0x40) = 0;
    *(u32*)(pObj + 0x34) = 0;
    *(s16*)(pObj + 0x44) = 0;
    *(s16*)(pObj + 0x46) = neg;
    *(s16*)(pObj + 0x48) = neg;
    *(u32*)(pObj + 0x58) = 0;
    *(u32*)(pObj + 0x5C) = 0;
    *(u32*)(pObj + 0x60) = 0;
    *(u32*)(pObj + 0x64) = 0;
    *(u32*)(pObj + 0x68) = 0;
    *(u32*)(pObj + 0x6C) = 0;
    *(u32*)(pObj + 0x70) = 0;
    *(u32*)(pObj + 0x74) = 0;
    *(u32*)(pObj + 0x78) = 0;
    *(u32*)(pObj + 0x7C) = 0;
    *(u32*)(pObj + 0x80) = 0;
    *(u32*)(pObj + 0x84) = 0;
    *(u32*)(pObj + 0x88) = 0;
    *(u32*)(pObj + 0x8C) = 0;
    *(u32*)(pObj + 0x90) = 0;
    *(u32*)(pObj + 0x94) = 0;
    *(u32*)(pObj + 0x98) = 0;
    *(u32*)(pObj + 0x9C) = 0;
    *(u32*)(pObj + 0xA0) = 0;
    *(u32*)(pObj + 0xA4) = 0;
}


extern "C" void fn_801F67C8() {}

extern "C" void fn_801F68A8() {}

extern "C" void* fn_801F68AC(void* pMem, s32 flag) {
    if (pMem != NULL && flag > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

extern "C" void fn_801F68EC() {}

extern "C" void* fn_801F68F0(void* pMem, s32 flag) {
    if (pMem != NULL && flag > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

extern "C" void fn_801F6930() {}

extern "C" void* fn_801F6934(void* pMem, s32 flag) {
    if (pMem != NULL && flag > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

extern "C" s32 fn_801F6974() {
    return 0;
}

extern "C" void* fn_801F697C(void* pMem, s32 flag) {
    if (pMem != NULL && flag > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

extern "C" void* fn_801F69BC(void* pMem, s32 flag) {
    if (pMem != NULL && flag > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

extern "C" void* fn_801F69FC(void* pMem, s32 flag) {
    if (pMem != NULL && flag > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

extern "C" void fn_801F6A3C() {}
