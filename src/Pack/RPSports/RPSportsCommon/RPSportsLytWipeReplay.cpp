#include <types.h>

// Declarations of functions defined in other units
extern "C" void fn_801F3314();
extern "C" void Capture__19RPGrpCaptureTextureFi(void* pTexture, s32 format);

// Declarations of data defined in other units
extern "C" {
}

/**
 * @brief Common members of the wipe layout objects
 */
struct WipeObj {
    // total size: 0x5C
    u8 pad_0x00[0x4];   // offset 0x0, size 0x4
    s32 field_0x04;    // offset 0x4, size 0x4
    s32 field_0x08;    // offset 0x8, size 0x4
    s32 field_0x0C;    // offset 0xC, size 0x4
    s32 field_0x10;    // offset 0x10, size 0x4
    f32 field_0x14;    // offset 0x14, size 0x4
    f32 field_0x18;    // offset 0x18, size 0x4
    s32 field_0x1C;    // offset 0x1C, size 0x4
    u8 pad_0x20[0x4];   // offset 0x20, size 0x4
    s16 field_0x24;    // offset 0x24, size 0x2
    s8 field_0x26;     // offset 0x26, size 0x1
    u8 pad_0x27[0x9];   // offset 0x27, size 0x9
    f32 field_0x30;    // offset 0x30, size 0x4
    f32 field_0x34;    // offset 0x34, size 0x4
    u8 pad_0x38[0x6];   // offset 0x38, size 0x6
    u8 field_0x3E;     // offset 0x3E, size 0x1
    u8 pad_0x3F[0x1];   // offset 0x3F, size 0x1
    u8 field_0x40;     // offset 0x40, size 0x1
    u8 pad_0x41[0x3];   // offset 0x41, size 0x3
    s32 field_0x44;    // offset 0x44, size 0x4
    u8 pad_0x48[0xC];   // offset 0x48, size 0xC
    f32 field_0x54;    // offset 0x54, size 0x4
    s32 field_0x58;    // offset 0x58, size 0x4
};

/**
 * @brief Entry of the wipe layout table
 */
struct WipeEntry {
    u8 pad_0x00[0x4];  // at 0x0
    void* field_0x04;  // at 0x4
    u8 field_0x08;    // at 0x8
    u8 pad_0x09[0xF];  // at 0x9
};

/**
 * @brief Fields captured by the wipe layout, as two groups of two
 */
struct WipeCapture {
    u8 pad_0x00[0x3F];   // at 0x0
    s8 field_0x3F[1];    // at 0x3F
    u8 pad_0x40[0x4];    // at 0x40
    void* field_0x44[1]; // at 0x44
};

/**
 * @brief Object linked from a wipe object at 0x2C
 */
struct WipeTarget {
    u8 pad_0x00[0x8]; // at 0x0
    u16 field_0x08;  // at 0x8
};

// Extern Data
extern "C" void* spCurrentView__13RPGrpRenderer;

extern s32 lbl_804BDC0C;
extern u8 lbl_804BF615;

/**
 * @brief Updates the wipe target flags for the current entry
 *
 * @param pObj Object
 */
extern "C" void fn_801F4070(WipeObj* pObj) {
    WipeTarget* pTarget;
    s32 index;
    s32 flag;

    if (pObj->field_0x04 != 1) {
        return;
    }
    if (lbl_804BDC0C != 1) {
        return;
    }

    pTarget = *(WipeTarget**)((u8*)pObj + 0x38 + pObj->field_0x26 * 4);
    if ((pTarget->field_0x08 & 2) == 0) {
        return;
    }

    index = pObj->field_0x24;
    if (index >= 0) {
        WipeEntry* pEntry = (WipeEntry*)*(u8**)pObj + index;
        flag = pEntry->field_0x08 == lbl_804BF615;
    } else {
        flag = 0;
    }
    if (flag != 0) {
        pTarget->field_0x08 |= 1;
        return;
    }
    pTarget->field_0x08 &= ~1;
}

extern "C" void fn_801F3780(WipeObj* pObj);

/**
 * @brief Refreshes the wipe state and runs the layout update when enabled
 *
 * @param pObj Object
 * @param arg Flag
 */
extern "C" void fn_801F3A34(WipeObj* pObj, s32 arg) {
    if (arg == 0 && pObj->field_0x26 == 1) {
        pObj->field_0x3E = 0;
    }
    if (pObj->field_0x3E == 0) {
        return;
    }
    fn_801F3780(pObj);
}

extern "C" void fn_801F3274(WipeObj* pObj) {
    s32 found;
    WipeTarget* pTarget = *(WipeTarget**)((u8*)pObj + 0x2C);
    s16 index;
    u32 entry;

    if (pTarget == NULL) {
        return;
    }
    if ((pTarget->field_0x08 & 2) == 0) {
        return;
    }

    index = *(s16*)((u8*)pObj + 0x24);
    found = 0;
    if (index != -1) {
        entry = (u32)((WipeEntry*)*(u8**)pObj)[index].field_0x04;
    } else {
        entry = 0;
    }
    if (entry != 0) {
        if (index != -1) {
            entry = (u32)((WipeEntry*)*(u8**)pObj)[index].field_0x04;
        } else {
            entry = 0;
        }
        if ((u32)spCurrentView__13RPGrpRenderer == entry) {
            found = 1;
        }
    }
    if (found != 0) {
        pTarget->field_0x08 |= 1;
        return;
    }
    pTarget->field_0x08 &= ~1;
}

extern "C" void* fn_801F26E4(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_801F2724(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_801F2764(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void fn_801F27A4() {
    fn_801F3314();
}

/**
 * @brief Resets the wipe object's state
 *
 * @param pObj Wipe object
 */
extern "C" void fn_801F23E8(WipeObj* pObj) {
    pObj->field_0x10 = -1;
    pObj->field_0x0C = -1;
    pObj->field_0x18 = 0.0f;
    pObj->field_0x14 = 0.0f;
    pObj->field_0x1C = 0;
    pObj->field_0x08 = 0;
    pObj->field_0x04 = 0;
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    pObj->field_0x34 = 0.0f;
    pObj->field_0x30 = 0.0f;
    pObj->field_0x40 = 0;
    pObj->field_0x58 = 0;
    pObj->field_0x54 = 0.0f;
}

extern "C" void fn_801F27A8(WipeObj* pObj) {
    pObj->field_0x10 = -1;
    pObj->field_0x0C = -1;
    pObj->field_0x18 = 0.0f;
    pObj->field_0x14 = 0.0f;
    pObj->field_0x1C = 0;
    pObj->field_0x08 = 0;
    pObj->field_0x04 = 0;
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    pObj->field_0x34 = 0.0f;
    pObj->field_0x30 = 0.0f;
    pObj->field_0x40 = 0;
}

extern "C" s32 fn_801F2B1C(WipeObj* pObj) {
    return pObj->field_0x44 - 3 == 0;
}

extern "C" void fn_801F2F74(WipeObj* pObj) {
    pObj->field_0x10 = -1;
    pObj->field_0x0C = -1;
    pObj->field_0x18 = 0.0f;
    pObj->field_0x14 = 0.0f;
    pObj->field_0x1C = 0;
    pObj->field_0x08 = 0;
    pObj->field_0x04 = 0;
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    pObj->field_0x34 = 0.0f;
    pObj->field_0x30 = 0.0f;
    pObj->field_0x40 = 0;
}

extern "C" s32 fn_801F3638() {
    return 0;
}

extern "C" void fn_801F3640(WipeObj* pObj) {
    pObj->field_0x10 = -1;
    pObj->field_0x0C = -1;
    pObj->field_0x18 = 0.0f;
    pObj->field_0x14 = 0.0f;
    pObj->field_0x1C = 0;
    pObj->field_0x08 = 0;
    pObj->field_0x04 = 0;
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    pObj->field_0x34 = 0.0f;
    pObj->field_0x30 = 0.0f;
    pObj->field_0x40 = 0;
}

extern "C" void* fn_801F4030(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Runs the capture pass of this wipe layout
 *
 * @param pObj Object
 */
extern "C" void fn_801F3680(WipeObj* pObj) {
    WipeTarget* pTarget;
    s32 index;
    s32 flag;
    s32 i;

    if (pObj->field_0x04 == 0 && pObj->field_0x3E == 0) {
        return;
    }

    if (lbl_804BDC0C == 1) {
        index = pObj->field_0x24;
        if (index >= 0) {
            WipeEntry* pEntry = (WipeEntry*)*(u8**)pObj + index;
            flag = pEntry->field_0x08 == lbl_804BF615;
        } else {
            flag = 0;
        }
        pTarget = *(WipeTarget**)((u8*)pObj + 0x38);
        if (flag != 0) {
            pTarget->field_0x08 |= 1;
            return;
        }
        pTarget->field_0x08 &= ~1;
        return;
    }
    if (lbl_804BDC0C == 3) {
        for (i = 0; i < 2; i++) {
            WipeCapture* pCapture = (WipeCapture*)pObj;
            s32 flag2 = pCapture->field_0x3F[i];

            if (flag2 == lbl_804BF615) {
                Capture__19RPGrpCaptureTextureFi(pCapture->field_0x44[i], -1);
            }
        }
    }
}
