#include <Pack/types_pack.h>

#include <egg/gfxe.h>
#include <revolution/GX.h>

// Extern Functions
extern "C" void fn_8021BC9C(void* pObj, void* pArg, s32, s32, s32);
extern "C" void fn_8021BCB4(void* pObj, void* pArg, s32, s32, s32);

// Narrow view of the link helpers for callers that pass only two args; the
// extra registers carry through untouched, as retail's callers leave them.
typedef void (*LinkHelper2)(void* pObj, void* pArg);
extern "C" void fn_8021BCC0(void* pObj, void* pArg, s32 arg1, s32 arg2,
                            s32 arg3);
extern "C" void fn_8021BCA8(void* pObj, void* pArg);
extern "C" void fn_8021BE50(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_8021C04C(void* pObj, s32 arg);
extern "C" void fn_8021C0DC(void* pObj, s32 arg);
extern "C" void fn_8021CB60(void* pObj);
extern "C" void fn_8021CBF4(void* pObj);
extern "C" void fn_8021CC18(void* pObj);
extern "C" void fn_8021D194(void* pObj);
extern "C" void fn_8021D200(void* pObj);
extern "C" void fn_8021DB78(void* pObj);
extern "C" void* fn_8024C450(void* pObj, s32 index);
extern "C" void* fn_8024C474(void* pObj, s32 index);
extern "C" void* fn_8024C484(void* pObj, s32 index);
extern "C" void* fn_8024C4A8(void* pObj, s32 index);
extern "C" void* fn_8024C4B8(void* pObj, s32 index);
extern "C" void* fn_8024C4DC(void* pObj, s32 index);
extern "C" void* fn_8024C4EC(void* pObj, s32 index);
extern "C" void* fn_8024C510(void* pObj, s32 row, s32 column);
extern "C" void fn_8024C53C(void* pObj, void** pOut, s32 index);
extern "C" void fn_8024CCA4(void* pObj);
extern "C" void fn_8021D634(void* pObj);
extern "C" void fn_8021D8AC(void* pObj);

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
    void* field_208[5];              // at 0x208
    void* field_21C[4];              // at 0x21C
    void* field_22C[4];              // at 0x22C
    void* field_23C[5];              // at 0x23C
    void* field_250[5];              // at 0x250
    void* field_264[4];              // at 0x264
    void* field_274[4];              // at 0x274
    void* field_284[5];              // at 0x284
    s32 field_298[5];                // at 0x298
    void* field_2AC[4];              // at 0x2AC
    void* field_2BC[4];              // at 0x2BC
    void* field_2CC[5];              // at 0x2CC
};

/**
 * @brief Loads the pointers of the scene resource into the object
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_802210D0(Unk80220994* pObj) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        fn_8021DB78(pObj->children[i]);
    }

    fn_8024CCA4(pObj->field_14);

    for (i = 3; i >= 0; i--) {
        void** pGrid = pObj->field_18[i];
        void* t0[4];
        void* t1[4];
        void* t2[4];
        void* t3[4];

        pGrid[0] = fn_8024C510(pObj->field_14, 4, i);
        pGrid[1] = fn_8024C510(pObj->field_14, 0, i);
        pGrid[2] = fn_8024C510(pObj->field_14, 1, i);
        pGrid[3] = fn_8024C510(pObj->field_14, 2, i);
        pGrid[4] = fn_8024C510(pObj->field_14, 3, i);
        pGrid[5] = fn_8024C4EC(pObj->field_14, 0);
        pGrid[6] = fn_8024C4EC(pObj->field_14, 1);
        pGrid[7] = fn_8024C4EC(pObj->field_14, 2);
        pGrid[8] = fn_8024C4EC(pObj->field_14, 3);
        fn_8024C53C(pObj->field_14, t0, 0);
        pGrid[9] = t0[0];
        fn_8024C53C(pObj->field_14, t1, 1);
        pGrid[10] = t1[0];
        fn_8024C53C(pObj->field_14, t2, 2);
        pGrid[11] = t2[0];
        fn_8024C53C(pObj->field_14, t3, 3);
        pGrid[12] = t3[0];
        pGrid[13] = fn_8024C4EC(pObj->field_14, 4);
        pGrid[14] = fn_8024C4EC(pObj->field_14, 5);
        pGrid[15] = fn_8024C4EC(pObj->field_14, 6);
        pGrid[16] = fn_8024C4EC(pObj->field_14, 7);
        pGrid[17] = fn_8024C4EC(pObj->field_14, 8);
    }

    pObj->field_298[0] = (s32)fn_8024C4DC(pObj->field_14, 4);
    pObj->field_298[1] = (s32)fn_8024C4DC(pObj->field_14, 0);
    pObj->field_298[2] = (s32)fn_8024C4DC(pObj->field_14, 1);
    pObj->field_298[3] = (s32)fn_8024C4DC(pObj->field_14, 2);
    pObj->field_298[4] = (s32)fn_8024C4DC(pObj->field_14, 3);

    pObj->field_2AC[0] = fn_8024C4B8(pObj->field_14, 0);
    pObj->field_2AC[1] = fn_8024C4B8(pObj->field_14, 1);
    pObj->field_2AC[2] = fn_8024C4B8(pObj->field_14, 2);
    pObj->field_2AC[3] = fn_8024C4B8(pObj->field_14, 3);

    {
        void* t0[4];
        void* t1[4];
        void* t2[4];
        void* t3[4];

        fn_8024C53C(pObj->field_14, t0, 0);
        pObj->field_2BC[0] = t0[1];
        fn_8024C53C(pObj->field_14, t1, 1);
        pObj->field_2BC[1] = t1[1];
        fn_8024C53C(pObj->field_14, t2, 2);
        pObj->field_2BC[2] = t2[1];
        fn_8024C53C(pObj->field_14, t3, 3);
        pObj->field_2BC[3] = t3[1];
    }

    pObj->field_2CC[0] = fn_8024C4B8(pObj->field_14, 4);
    pObj->field_2CC[1] = fn_8024C4B8(pObj->field_14, 5);
    pObj->field_2CC[2] = fn_8024C4B8(pObj->field_14, 6);
    pObj->field_2CC[3] = fn_8024C4B8(pObj->field_14, 7);
    pObj->field_2CC[4] = fn_8024C4B8(pObj->field_14, 8);

    // TODO(fork): the body of this spin left no trace in the binary.
    i = 0;
    while (++i <= 17) {
    }

    pObj->field_208[0] = fn_8024C4A8(pObj->field_14, 4);
    pObj->field_208[1] = fn_8024C4A8(pObj->field_14, 0);
    pObj->field_208[2] = fn_8024C4A8(pObj->field_14, 1);
    pObj->field_208[3] = fn_8024C4A8(pObj->field_14, 2);
    pObj->field_208[4] = fn_8024C4A8(pObj->field_14, 3);

    pObj->field_21C[0] = fn_8024C484(pObj->field_14, 0);
    pObj->field_21C[1] = fn_8024C484(pObj->field_14, 1);
    pObj->field_21C[2] = fn_8024C484(pObj->field_14, 2);
    pObj->field_21C[3] = fn_8024C484(pObj->field_14, 3);

    {
        void* t0[4];
        void* t1[4];
        void* t2[4];
        void* t3[4];

        fn_8024C53C(pObj->field_14, t0, 0);
        pObj->field_22C[0] = t0[2];
        fn_8024C53C(pObj->field_14, t1, 1);
        pObj->field_22C[1] = t1[2];
        fn_8024C53C(pObj->field_14, t2, 2);
        pObj->field_22C[2] = t2[2];
        fn_8024C53C(pObj->field_14, t3, 3);
        pObj->field_22C[3] = t3[2];
    }

    pObj->field_23C[0] = fn_8024C484(pObj->field_14, 4);
    pObj->field_23C[1] = fn_8024C484(pObj->field_14, 5);
    pObj->field_23C[2] = fn_8024C484(pObj->field_14, 6);
    pObj->field_23C[3] = fn_8024C484(pObj->field_14, 7);
    pObj->field_23C[4] = fn_8024C484(pObj->field_14, 8);

    pObj->field_250[0] = fn_8024C474(pObj->field_14, 4);
    pObj->field_250[1] = fn_8024C474(pObj->field_14, 0);
    pObj->field_250[2] = fn_8024C474(pObj->field_14, 1);
    pObj->field_250[3] = fn_8024C474(pObj->field_14, 2);
    pObj->field_250[4] = fn_8024C474(pObj->field_14, 3);

    pObj->field_264[0] = fn_8024C450(pObj->field_14, 0);
    pObj->field_264[1] = fn_8024C450(pObj->field_14, 1);
    pObj->field_264[2] = fn_8024C450(pObj->field_14, 2);
    pObj->field_264[3] = fn_8024C450(pObj->field_14, 3);

    {
        void* t0[4];
        void* t1[4];
        void* t2[4];
        void* t3[4];

        fn_8024C53C(pObj->field_14, t0, 0);
        pObj->field_274[0] = t0[3];
        fn_8024C53C(pObj->field_14, t1, 1);
        pObj->field_274[1] = t1[3];
        fn_8024C53C(pObj->field_14, t2, 2);
        pObj->field_274[2] = t2[3];
        fn_8024C53C(pObj->field_14, t3, 3);
        pObj->field_274[3] = t3[3];
    }

    pObj->field_284[0] = fn_8024C450(pObj->field_14, 4);
    pObj->field_284[1] = fn_8024C450(pObj->field_14, 5);
    pObj->field_284[2] = fn_8024C450(pObj->field_14, 6);
    pObj->field_284[3] = fn_8024C450(pObj->field_14, 7);
    pObj->field_284[4] = fn_8024C450(pObj->field_14, 8);
}

//! Object whose virtual at 0xC the scene reset calls
//! TODO(fork): R13 kept, the class behind this virtual is not identified.
class UnkPosSource {
public:
    virtual void unk00(); // at 0x8
    virtual void unk0C(); // at 0xC
};

extern "C" void fn_802229B8(void* pObj);
extern "C" void fn_80218E84(void* pObj);
extern "C" void fn_8024C728(void* pObj);

// TODO(fork): 99.02% registers: in the field_138 and field_168 loops the outer
// induction pointer is r28 and the inner r29 where retail has r29 outside and
// r28 inside; every other instruction matches. The allocator trace says why a
// spelling cannot move it: both are the compiler's own reduced induction
// pointers, created outer first at equal degree, and an equal-degree tie is
// coloured in reverse creation order, so the earlier value takes the lower
// register; the inner is derived from the outer (row base plus 8) and could
// only be created first as an absolute address, which loses retail's 0x138
// displacement. Row pointer, row walk, function-scope row pointer,
// pre-decrement walk, the explicit pointer-plus-index form, a named element
// and three counter declarations: every combination still differs in the same
// ten (2026-12-24, batch 3724: 12 combinations, 5 traces; batch 3763: 39 more
// spellings - row base plain, pointee-const and pointer-const, a walking inner
// pointer, block-scope inner counters, long and swapped declarations - the same
// ten again, so retail's r28 is held by a value alive across loop 1 that no
// spelling of these two nests defines without an instruction retail lacks).
/**
 * @brief Resets the sub objects and relinks the sound objects
 *
 * @param pObj Object to reset
 */
extern "C" void fn_80220F88(Unk80220994* pObj) {
    s32 i, j;

    for (i = 3; i >= 0; i--) {
        for (j = 2; j >= 0; j--) {
            ((UnkPosSource*)pObj->field_138[i][j])->unk0C();
        }
    }

    for (i = 3; i >= 0; i--) {
        fn_802229B8(pObj->field_1C8[i]);
    }

    for (i = 3; i >= 0; i--) {
        for (j = 5; j >= 0; j--) {
            fn_80218E84(pObj->field_168[i][j]);
        }
    }

    for (i = 3; i >= 0; i--) {
        Unk80220994Child* pChild = pObj->children[i];

        pChild->field_2C = 0;
        pChild->field_30 = 0;
        pChild->field_34 = 0;
        ((LinkHelper2)fn_8021BC9C)(pChild, pObj->field_168[i][0]);
        fn_8021D8AC(pChild);
    }

    fn_8024C728(pObj->field_14);

    for (i = 3; i >= 0; i--) {
        Unk80220994Child* pChild = pObj->children[i];
        void fn_8021BCC0(void* pObj, void* pArg);

        fn_8021BCC0(pChild, pObj->field_18[i][0]);
        ((LinkHelper2)fn_8021BCB4)(pChild, pObj->field_138[i][0]);
        fn_8021BCA8(pChild, pObj->field_1C8[i]);
    }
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

extern "C" void fn_80220D88(Unk80220994* pObj) {
    EGG::ShadowTexture::BeginDrawQuad(EGG::ShadowTexture::cBlend_0);
    GXSetAlphaUpdate(FALSE);

    Unk80220994Child** pp = &pObj->children[3];

    do {
        Unk80220994Child* pChild = *pp;

        if (pChild->field_3C != 0) {
            fn_8021CB60(pChild);
        }

        pp--;
    } while (pp >= pObj->children);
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

extern "C" void fn_80220C80(Unk80220994* pObj, s32 index, s32 index2, s32 arg3,
                            s32 arg4) {
    Unk80220994Child* pChild = pObj->children[index];

    pChild->field_2C = index2;
    pChild->field_30 = arg3;
    pChild->field_34 = arg4;
    fn_8021BCC0(pChild, pObj->field_18[index][index2], index2, arg3, arg4);
    pChild->field_38 = pObj->field_298[index2];
    ((LinkHelper2)fn_8021BCB4)(pChild, pObj->field_138[index][arg3]);
    ((LinkHelper2)fn_8021BC9C)(pChild, pObj->field_168[index][arg4]);
    fn_8021D8AC(pChild);
}

extern "C" void fn_80220C08(Unk80220994* pObj, s32 index, s32 index2) {
    Unk80220994Child* pChild = pObj->children[index];

    s32 arg1 = pChild->field_30;
    s32 arg2 = pChild->field_34;

    pChild->field_2C = index2;
    fn_8021BCC0(pChild, pObj->field_18[index][index2], index2, arg1, arg2);
    pChild->field_38 = pObj->field_298[index2];
}

extern "C" void fn_80220BDC(Unk80220994* pObj, s32 index, s32 index2, s32 arg3,
                            s32 arg4) {
    Unk80220994Child* pChild = pObj->children[index];

    pChild->field_30 = index2;
    fn_8021BCB4(pChild, pObj->field_138[index][index2], index2, arg3, arg4);
}

extern "C" void fn_80220BB0(Unk80220994* pObj, s32 index, s32 index2, s32 arg3,
                            s32 arg4) {
    Unk80220994Child* pChild = pObj->children[index];

    pChild->field_34 = index2;
    fn_8021BC9C(pChild, pObj->field_168[index][index2], index2, arg3, arg4);
}

extern "C" void fn_80220B9C(Unk80220994* pObj, s32 index, s32 value) {
    pObj->children[index]->field_3C = value;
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

extern "C" void* fn_802209C4(Unk80220994* pObj, s32 index) {
    Unk80220994Child* pChild = pObj->children[index];

    if (pChild->field_2C == 0) {
        return pObj->field_208[1];
    }

    return pObj->field_208[pChild->field_2C];
}

extern "C" void* fn_80220994(Unk80220994* pObj, s32 index) {
    Unk80220994Child* pChild = pObj->children[index];

    if (pChild->field_2C == 0) {
        return pObj->field_250[1];
    }

    return pObj->field_250[pChild->field_2C];
}
