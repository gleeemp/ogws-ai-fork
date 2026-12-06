#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_802AB30C(void);
extern "C" void fn_802AC2A0(void* pObj);
extern "C" s32 fn_802AB2D4(void* pObj);
extern "C" s32 fn_802AB2B8(void* pObj);
extern "C" void fn_8029F0A0(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_802BABE8(void* pObj, s32 arg1, s32 arg2);
extern "C" s32 fn_802AB230(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_802AB114(void* pObj, s32 arg1);
extern "C" s32 fn_802AB0E4(void* pObj);
extern "C" s32 fn_802AB198(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_8028EBCC(void);
extern "C" void fn_8028EB20(void);
extern "C" void fn_802AB12C(void* pObj);
extern "C" void fn_802AB144(void* pObj);
extern "C" s32 fn_802AB120(void* pObj);
extern "C" s32 fn_802AB138(void* pObj);

// Forward declarations
struct Unk30 {
    u32 words[12];
};

struct VtObj {
    virtual void v0(); // at 0x8
    virtual void v1(); // at 0xC
    virtual void v2(void* pArg); // at 0x10
};

extern "C" void fn_8029D2C4(void* a, s32 index, void* b, void* c);
extern "C" void fn_802977C8();
extern "C" void fn_8029D238(void* a, u32 b, u32 c);
extern "C" void fn_802937C8(void* pObj);
extern "C" void fn_802A0674(void* pObj, u32 a, u32 b);
extern "C" void fn_8028E2EC(void* pObj, u32 a);

// Extern Data
extern u8* lbl_804BF920;
extern u8* lbl_804BF8D0;
extern u8* lbl_804BF948;
extern u8* lbl_804BF8C4;
extern u8* lbl_804BF890;
extern u8* lbl_804BF868;
extern u8* lbl_804BF850;
extern f32 lbl_804C4A40;


/**
 * @brief Updates the golf scene's shot state
 *
 * @param pObj Object
 */
extern "C" void fn_802BC6FC(void* pObj) {
    fn_802AB30C();

    if (fn_802AB230(pObj, 10, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AB114(pObj, 0x6C);
    }

    if (fn_802AB198(pObj, fn_802AB0E4(pObj) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(*(u8**)(lbl_804BF920 + 0x10) + 0x68);
}

/**
 * @brief Updates the golf scene's shot state
 *
 * @param pObj Object
 */
extern "C" void fn_802BD9F8(void* pObj) {
    fn_802AB30C();

    if (fn_802AB230(pObj, 10, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AB114(pObj, 0x6D);
    }

    if (fn_802AB198(pObj, fn_802AB0E4(pObj) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(*(u8**)(lbl_804BF920 + 0xC) + 0x7C);
}

/**
 * @brief Copies a matrix out of the golf object after updating it
 *
 * @param pDst Destination matrix
 * @param pSrc Source object
 */
extern "C" void fn_802BDD70(u8* pDst, u8* pSrc) {
    VtObj* pObj = *(VtObj**)(pSrc + 0x29C);
    u8* pOther = *(u8**)(pSrc + 0xC);

    pObj->v2(*(void**)(pOther + 0x1C));

    u8* pData = *(u8**)(pSrc + 0x29C);
    *(Unk30*)pDst = *(Unk30*)(pData + 0x84);
}

/**
 * @brief Copies a matrix out of one golf object entry after updating it
 *
 * @param pDst Destination matrix
 * @param pBase Base object
 * @param index Entry index
 */
extern "C" void fn_802BDE24(u8* pDst, u8* pBase, s32 index) {
    u8* pEntry = pBase + index * 0x24;
    u8* pOther = *(u8**)(pBase + 0xC);

    VtObj* pObj = *(VtObj**)(pEntry + 0x48);
    pObj->v2(*(void**)(pOther + 0x1C));

    u8* pData = *(u8**)(pEntry + 0x48);
    *(Unk30*)pDst = *(Unk30*)(pData + 0x84);
}

/**
 * @brief Runs the golf scene's object state machine
 *
 * @param pObj Object
 */
extern "C" void fn_802BC7D0(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_8028EBCC();
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AB12C(pObj);
    }

    if (fn_802AB198(pObj, fn_802AB120(pObj) == 0, 0) == 0) {
        if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
            fn_802AB144(pObj);
        }

        if (fn_802AB230(pObj, 1, 0) == 0) {
            if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
                fn_8028EB20();
            }

            if (fn_802AB198(pObj, fn_802AB138(pObj) == 0, 0) == 0) {
                fn_802AC2A0(*(u8**)(lbl_804BF920 + 0x10) + 0x40);
            }
        }
    }
}

/**
 * @brief Runs the golf scene's object state machine
 *
 * @param pObj Object
 */
extern "C" void fn_802BDACC(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_8028EBCC();
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AB12C(pObj);
    }

    if (fn_802AB198(pObj, fn_802AB120(pObj) == 0, 0) == 0) {
        if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
            fn_802AB144(pObj);
        }

        if (fn_802AB230(pObj, 1, 0) == 0) {
            if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
                fn_8028EB20();
            }

            if (fn_802AB198(pObj, fn_802AB138(pObj) == 0, 0) == 0) {
                fn_802AC2A0(*(u8**)(lbl_804BF920 + 0xC) + 0x40);
            }
        }
    }
}

/**
 * @brief Updates the golf object at 0x10
 */
extern "C" void fn_802BC7A0(void) {
    fn_802AB30C();
    fn_802AC2A0(*(u8**)(lbl_804BF920 + 0x10) + 0x40);
}

/**
 * @brief Updates the golf object at 0xC
 */
extern "C" void fn_802BDA9C(void) {
    fn_802AB30C();
    fn_802AC2A0(*(u8**)(lbl_804BF920 + 0xC) + 0x40);
}

/**
 * @brief Resets the shot state and forwards it to the scene
 *
 * @param pObj Object
 */
extern "C" void fn_802BC904(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        u8* p = *(u8**)(lbl_804BF920 + 0x10);

        for (s32 i = 0; i < 10; i++) {
            fn_8029D2C4(lbl_804BF8C4, i + 1, p + 0xD8 + i * 4,
                        p + 0x100 + i * 4);
        }

        f32 zero = lbl_804C4A40;
        for (s32 i = 0; i < 10; i++) {
            *(f32*)(p + 0xA4 + i * 4) = zero;
        }
        *(u32*)(p + 0xCC) = 0;
        *(u32*)(p + 0xD0) = 0;
        *(u32*)(p + 0xD4) = 0;

        u8* pCtx = *(u8**)(lbl_804BF890 + 0x6B4);
        if (*(u8*)(pCtx + 0x5C) != 0) {
            fn_802977C8();
        }

        u8* pBase = *(u8**)(lbl_804BF920 + 0x10);
        u32 index = *(u32*)(pBase + 0xCC);
        fn_8029D238(lbl_804BF8C4, *(u32*)(pBase + 0xD8 + index * 4),
                    *(u32*)(pBase + 0x100 + index * 4));

        fn_802937C8(lbl_804BF868);
        fn_802A0674(*(u8**)(lbl_804BF8D0 + 0x334), 0, 0);
        fn_8028E2EC(lbl_804BF850, 0);
    }

    switch (*(s32*)(lbl_804BF8C4 + 0x94)) {
    case 4:
        fn_802AC2A0(*(u8**)(lbl_804BF920 + 0x10) + 0x18);
        break;
    case 7:
        fn_802AC2A0(*(u8**)(lbl_804BF920 + 0x10) + 0x2C);
        break;
    }
}

/**
 * @brief Updates the golf scene state
 *
 * @param pObj Object
 */
extern "C" void fn_802BD0F8(void* pObj) {
    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_8029F0A0(*(u8**)(lbl_804BF8D0 + 0x334), 0, 0);
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802BABE8(lbl_804BF948, 2, 0);
    }

    fn_802AC2A0(*(u8**)(lbl_804BF920 + 0xC) + 0xCC);
}

/**
 * @brief Initializes the golf scene's shot state
 *
 * @param pObj Object
 */
extern "C" void fn_802BCCE0(void* pObj) {
    fn_802BABE8(lbl_804BF948, 2, 1);

    u8* pState = *(u8**)(lbl_804BF948 + 0xBC);
    *(s32*)(pState + 0x34) = 2;
    *(u8*)(pState + 0x38) = 0;

    for (s32 i = 0; i < 5; i++) {
        s32 value = *(s32*)((u8*)pObj + 0xEC) + i;
        s32 offset = 4 - i;

        if (value > 5) {
            *(u8*)(pState + offset + 0x41) = 0;
        } else if (value == 5) {
            *(u8*)(pState + offset + 0x41) = 5;
        } else {
            *(u8*)(pState + offset + 0x41) = 1;
        }
    }
}
