#include <Pack/types_pack.h>

// Extern Functions

// Extern Data
extern f32 lbl_804BDC30;
extern f32 lbl_804C57D8;
extern f32 lbl_804C5828;
extern f32 lbl_804C57E8;
extern f32 lbl_804C57FC;
extern f32 lbl_804C5824;
extern f32 lbl_804C582C;
extern f32 lbl_804C5834;
extern f32 lbl_804C5830;
extern f32 lbl_804C5838;
extern f32 lbl_804C583C;
extern f32 lbl_804C5840;
extern f32 lbl_804C5844;
extern f32 lbl_80391858[];
extern f32 lbl_80391870[];
extern u8 lbl_803C9CE8[];
extern u8 lbl_803C9D1C[];

/**
 * @brief Object operated on by fn_803055D8
 */
struct Unk803055D8 {
    s32 unk00;     // at 0x00
    s32 unk04;     // at 0x04
    s32 unk08;     // at 0x08
    s32 unk0C;     // at 0x0C
    f32 unk10;     // at 0x10
    f32 unk14;     // at 0x14
    s32 unk18;     // at 0x18
    u8 pad1C[0x30]; // at 0x1C
    u8 unk4C;      // at 0x4C
};

/**
 * @brief Object operated on by fn_80305A50
 */
struct Unk80305A50 {
    s32 unk00; // at 0x00
    u8 pad04[0x4]; // at 0x04
    f32 unk08; // at 0x08
    f32 unk0C; // at 0x0C
};

/**
 * @brief Object operated on by fn_80305A64
 */
struct Unk80305A64 {
    s32 unk00;      // at 0x00
    u8 pad04[0x4];  // at 0x04
    f32 unk08;      // at 0x08
    f32 unk0C;      // at 0x0C
    f32 unk10;      // at 0x10
    f32 unk14;      // at 0x14
    u8 pad18[0xC];  // at 0x18
    f32 unk24;      // at 0x24
};

/**
 * @brief Object operated on by fn_80305AA8
 */
struct Unk80305AA8 {
    s32 unk00;      // at 0x00
    u8 unk04;       // at 0x04
    u8 pad05[0x1];  // at 0x05
    u16 unk06;      // at 0x06
    f32 unk08;      // at 0x08
    f32 unk0C;      // at 0x0C
    f32 unk10;      // at 0x10
    f32 unk14;      // at 0x14
    f32 unk18;      // at 0x18
    f32 unk1C;      // at 0x1C
    f32 unk20;      // at 0x20
    f32 unk24;      // at 0x24
    f32 unk28;      // at 0x28
    f32 unk2C;      // at 0x2C
};

/**
 * @brief Object operated on by fn_80305BE8
 */
struct Unk80305BE8 {
    u8 pad00[0x4];  // at 0x00
    f32 unk04;      // at 0x04
    f32 unk08;      // at 0x08
    u8 pad0C[0x8];  // at 0x0C
    u16 unk14;      // at 0x14
};

/**
 * @brief Object operated on by fn_80305B7C
 */
struct Unk80305B7C {
    u8 pad00[0x18]; // at 0x00
    void* unk18;    // at 0x18
    u8 pad1C[0x14]; // at 0x1C
    void* unk30;    // at 0x30
};

/**
 * @brief Object operated on by fn_80305BCC
 */
struct Unk80305BCC {
    u8 pad00[0x8]; // at 0x00
    f32 unk08;     // at 0x08
};

/**
 * @brief Object operated on by fn_80305DE4
 */
struct Unk80305DE4 {
    s32 unk00; // at 0x00
    f32 unk04; // at 0x04
    f32 unk08; // at 0x08
    f32 unk0C; // at 0x0C
    f32 unk10; // at 0x10
    u16 unk14; // at 0x14
};

/**
 * @brief Resets the object
 */
extern "C" void fn_803055D8(Unk803055D8* pObj) {
    f32 v = lbl_804C57D8;

    pObj->unk0C = -1;
    pObj->unk08 = -1;
    pObj->unk18 = 0;
    pObj->unk14 = v;
    pObj->unk10 = v;
    pObj->unk04 = 0;
    pObj->unk00 = 0;
    pObj->unk4C = 0;
}

/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_80305738(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_80305778(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Returns the constant 3
 */
extern "C" s32 fn_803057B8() {
    return 3;
}

/**
 * @brief Restarts the object
 */
extern "C" void fn_80305A50(Unk80305A50* pObj) {
    pObj->unk0C = pObj->unk08;
    pObj->unk00 = 0;
}

/**
 * @brief Advances the object's value
 */
extern "C" void fn_80305A64(Unk80305A64* pObj) {
    f32 v = pObj->unk08;
    f32 add = lbl_804C5824;
    f32 max = lbl_804C57FC;
    v += add;
    pObj->unk08 = v;
    if (v > max) {
        pObj->unk08 = max;
    }

    f32 one = lbl_804C57E8;
    pObj->unk14 = one;
    pObj->unk24 = one;
    pObj->unk00 = 0;
    pObj->unk10 = one;
    pObj->unk0C = pObj->unk08;
}

/**
 * @brief Sets the vtable of the object
 */
extern "C" void fn_80305B7C(Unk80305B7C* pObj) {
    pObj->unk30 = lbl_803C9CE8;
}

/**
 * @brief Applies one frame of acceleration to the object
 */
// TODO(fork): 97.09% registers: retail reloads unk08 for the negation (lfs f0,8(r3); fneg) and tests the bool with extrwi., ours reuses f1 and emits rlwinm.
extern "C" void fn_80305BE8(Unk80305BE8* pObj, f32 f1, u32 idx) {
    f32 f2;
    f32 f3;
    if (f1 > lbl_804C582C) {
        f3 = f1 * lbl_804C5830;
        if (f3 > lbl_804C5834) {
            f3 = lbl_804C5834;
        }
    } else {
        f3 = lbl_804C5834;
    }

    f2 = lbl_804C582C;
    switch (idx) {
    case 0:
        f2 = lbl_804C5838;
        break;
    case 1:
        f2 = lbl_804C5838;
        break;
    case 2:
        f2 = lbl_804C583C;
        break;
    case 3:
        f2 = lbl_804C5838;
        break;
    case 4:
        f2 = lbl_804C5838;
        break;
    case 5: {
        bool le = pObj->unk08 <= lbl_804C5828;
        if (le) {
            pObj->unk14 |= 1;
            pObj->unk04 = -pObj->unk08;
        } else {
            f2 = lbl_804C5840;
        }
        break;
    }
    case 6:
        f2 = lbl_804C5838;
        break;
    case 7:
        f2 = lbl_804C5828;
        break;
    case 8:
        f2 = lbl_804C5844;
        break;
    }
    pObj->unk04 += f2 * f3;
}

/**
 * @brief Initializes the object from the per-index tables
 */
extern "C" void fn_80305AA8(Unk80305AA8* pObj) {
    f32 max = lbl_804C57FC;
    f32 zero = lbl_804C57E8;

    pObj->unk04 = 0;
    pObj->unk06 = 0;
    pObj->unk08 = max;
    pObj->unk20 = zero;
    pObj->unk1C = max;
    pObj->unk28 = zero;
    pObj->unk2C = max;

    s32 idx = pObj->unk04;
    if (idx >= 5) {
        idx = 4;
    }

    f32 a = lbl_80391858[idx];
    f32 b = lbl_80391870[idx];

    pObj->unk0C = zero;
    pObj->unk14 = zero;
    pObj->unk18 = zero;
    pObj->unk00 = 2;
    pObj->unk08 = (max - a) + lbl_804C5824;
    pObj->unk2C = (max - b) / (max - a);
    pObj->unk10 += a;
    pObj->unk28 += a;
    if (pObj->unk08 > max) {
        pObj->unk08 = max;
    }

    pObj->unk14 = zero;
    pObj->unk24 = zero;
    pObj->unk00 = 0;
    pObj->unk10 = zero;
    pObj->unk0C = pObj->unk08;
}

/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_80305B8C(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Tests whether the value at 0x8 is at most the limit
 */
extern "C" s32 fn_80305BCC(Unk80305BCC* pObj) {
    return pObj->unk08 <= lbl_804C5828;
}

/**
 * @brief Resets the object
 */

/**
 * @brief Resets the object
 */
extern "C" void fn_80305DE4(Unk80305DE4* pObj) {
    f32 g;
    f32 f;
    f = lbl_804C5834;
    g = lbl_804C582C;

    pObj->unk00 = 0;
    pObj->unk08 = f;
    pObj->unk0C = f;
    pObj->unk10 = f;
    pObj->unk04 = g;
    pObj->unk14 = 0;
}

/**
 * @brief Sets the vtable of the object
 */
extern "C" void fn_80305E0C(Unk80305B7C* pObj) {
    pObj->unk18 = lbl_803C9D1C;
}

/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_80305E1C(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}
