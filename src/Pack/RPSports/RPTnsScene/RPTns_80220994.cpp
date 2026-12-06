#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_8021BC9C(void* pObj, void* pArg);
extern "C" void fn_8021BCB4(void* pObj, void* pArg);
extern "C" void fn_8021BCC0(void* pObj, void* pArg, s32 arg1, s32 arg2,
                            s32 arg3);
extern "C" void fn_8021BE50(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_8021C04C(void* pObj, s32 arg);
extern "C" void fn_8021C0DC(void* pObj, s32 arg);
extern "C" void fn_8021CB60(void* pObj);
extern "C" void fn_8021CBF4(void* pObj);
extern "C" void fn_8021CC18(void* pObj);
extern "C" void fn_8021D194(void* pObj);
extern "C" void fn_8021D200(void* pObj);
extern "C" void fn_8021D634(void* pObj);
extern "C" void fn_8021D8AC(void* pObj);
extern "C" void BeginDrawQuad__Q23EGG13ShadowTextureFQ33EGG13ShadowTexture5Blend(
    s32 blend);
extern "C" void GXSetAlphaUpdate(s32 enable);

// Extern Data
extern s32 lbl_804A6000[4];

/**
 * @brief Unknown sub-object operated on by this unit
 */
struct Unk80220994Child {
    u8 pad_00[0x2C];  // at 0x0
    s32 field_2C;     // at 0x2C
    s32 field_30;     // at 0x30
    s32 field_34;     // at 0x34
    s32 field_38;     // at 0x38
    s32 field_3C;     // at 0x3C
    u8 pad_40[0x80];  // at 0x40
    u32 field_C0;     // at 0xC0
};

/**
 * @brief Unknown object operated on by this unit
 */
struct Unk80220994 {
    u8 pad_00[0x4];                  // at 0x0
    Unk80220994Child* children[4];   // at 0x4
    void* field_14;                  // at 0x14
    void* field_18[4][18];           // at 0x18
    void* field_138[4][3];           // at 0x138
    void* field_168[4][6];           // at 0x168
    void* field_1C8[4];              // at 0x1C8
    u8 pad_1D8[0x208 - 0x1D8];       // at 0x1D8
    void* field_208[4];              // at 0x208
    u8 pad_218[0x250 - 0x218];       // at 0x218
    void* field_250[4];              // at 0x250
    u8 pad_260[0x298 - 0x260];       // at 0x260
    s32 field_298[4];                // at 0x298
};

extern "C" void* fn_80220994(Unk80220994* pObj, s32 index) {
    Unk80220994Child* pChild = pObj->children[index];

    if (pChild->field_2C == 0) {
        return pObj->field_250[1];
    }

    return pObj->field_250[pChild->field_2C];
}

extern "C" void* fn_802209C4(Unk80220994* pObj, s32 index) {
    Unk80220994Child* pChild = pObj->children[index];

    if (pChild->field_2C == 0) {
        return pObj->field_208[1];
    }

    return pObj->field_208[pChild->field_2C];
}

extern "C" void fn_802209F4(Unk80220994* pObj, u32 mask) {
    Unk80220994Child* pChild;
    Unk80220994Child** pp = &pObj->children[3];

    do {
        pChild = *pp;

        if (pChild->field_3C != 0) {
            pChild->field_C0 &= ~mask;
        }

        pp--;
    } while (pp >= pObj->children);
}

extern "C" void fn_80220A2C(Unk80220994* pObj, u32 mask) {
    Unk80220994Child* pChild;
    Unk80220994Child** pp = &pObj->children[3];

    do {
        pChild = *pp;

        if (pChild->field_3C != 0) {
            pChild->field_C0 |= mask;
        }

        pp--;
    } while (pp >= pObj->children);
}

extern "C" void fn_80220A60(Unk80220994* pObj, s32 arg1, s32 arg2) {
    Unk80220994Child** pp = &pObj->children[3];

    do {
        Unk80220994Child* pChild = *pp;

        if (pChild->field_3C != 0) {
            fn_8021BE50(pChild, arg1, arg2);
        }

        pp--;
    } while (pp >= pObj->children);
}

extern "C" void fn_80220AD4(Unk80220994* pObj, s32 arg) {
    Unk80220994Child** pp = &pObj->children[3];

    do {
        Unk80220994Child* pChild = *pp;

        if (pChild->field_3C != 0) {
            fn_8021C04C(pChild, arg);
        }

        pp--;
    } while (pp >= pObj->children);
}

extern "C" void fn_80220B38(Unk80220994* pObj, s32 arg) {
    Unk80220994Child** pp = &pObj->children[3];

    do {
        Unk80220994Child* pChild = *pp;

        if (pChild->field_3C != 0) {
            fn_8021C0DC(pChild, arg);
        }

        pp--;
    } while (pp >= pObj->children);
}

extern "C" void fn_80220B9C(Unk80220994* pObj, s32 index, s32 value) {
    pObj->children[index]->field_3C = value;
}



extern "C" void fn_80220C08(Unk80220994* pObj, s32 index, s32 index2) {
    Unk80220994Child* pChild = pObj->children[index];

    s32 arg1 = pChild->field_30;
    s32 arg2 = pChild->field_34;

    pChild->field_2C = index2;
    fn_8021BCC0(pChild, pObj->field_18[index][index2], index2, arg1, arg2);
    pChild->field_38 = pObj->field_298[index2];
}

extern "C" void fn_80220C80(Unk80220994* pObj, s32 index, s32 index2, s32 arg3,
                            s32 arg4) {
    Unk80220994Child* pChild = pObj->children[index];

    pChild->field_2C = index2;
    pChild->field_30 = arg3;
    pChild->field_34 = arg4;
    fn_8021BCC0(pChild, pObj->field_18[index][index2], index2, arg3, arg4);
    pChild->field_38 = pObj->field_298[index2];
    fn_8021BCB4(pChild, pObj->field_138[index][arg3]);
    fn_8021BC9C(pChild, pObj->field_168[index][arg4]);
    fn_8021D8AC(pChild);
}

extern "C" void fn_80220D34(Unk80220994* pObj) {
    Unk80220994Child** pp = &pObj->children[3];

    do {
        Unk80220994Child* pChild = *pp;

        if (pChild->field_3C != 0) {
            fn_8021D634(pChild);
        }

        pp--;
    } while (pp >= pObj->children);
}

extern "C" void fn_80220D88(Unk80220994* pObj) {
    BeginDrawQuad__Q23EGG13ShadowTextureFQ33EGG13ShadowTexture5Blend(0);
    GXSetAlphaUpdate(0);

    Unk80220994Child** pp = &pObj->children[3];

    do {
        Unk80220994Child* pChild = *pp;

        if (pChild->field_3C != 0) {
            fn_8021CB60(pChild);
        }

        pp--;
    } while (pp >= pObj->children);
}

extern "C" void fn_80220DF0(Unk80220994* pObj) {
    Unk80220994Child** pp = &pObj->children[3];

    do {
        Unk80220994Child* pChild = *pp;

        if (pChild->field_3C != 0) {
            fn_8021CBF4(pChild);
        }

        pp--;
    } while (pp >= pObj->children);
}

extern "C" void fn_80220E44(Unk80220994* pObj) {
    Unk80220994Child** pp = &pObj->children[3];

    do {
        Unk80220994Child* pChild = *pp;

        if (pChild->field_3C != 0) {
            fn_8021CC18(pChild);
        }

        pp--;
    } while (pp >= pObj->children);
}

extern "C" void fn_80220E98(Unk80220994* pObj) {
    Unk80220994Child** pp = &pObj->children[3];

    do {
        Unk80220994Child* pChild = *pp;

        if (pChild->field_3C != 0) {
            fn_8021D194(pChild);
        }

        pp--;
    } while (pp >= pObj->children);
}

extern "C" void fn_80220EEC(Unk80220994* pObj) {
    Unk80220994Child** pp = &pObj->children[3];

    do {
        Unk80220994Child* pChild = *pp;

        if (pChild->field_3C != 0) {
            fn_8021D200(pChild);
        }

        pp--;
    } while (pp >= pObj->children);
}

extern "C" void fn_80220F40(Unk80220994* pObj) {
    s32* pDst = &lbl_804A6000[3];
    Unk80220994Child** pp = &pObj->children[2];
    s32 count = 3;

    do {
        s32 value = pp[1]->field_2C;

        if (value < 1 || value > 4) {
            value = 0;
        }

        *pDst = value;
        pp--;
        pDst--;
    } while (--count >= 0);
}
