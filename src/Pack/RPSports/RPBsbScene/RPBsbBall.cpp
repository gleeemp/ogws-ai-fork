#include <Pack/types_pack.h>

// Forward declarations
struct Unk8024E9F4Mgr;

// Extern Functions
extern "C" void __dl__FPv(void* pBlock);
extern "C" void fn_801BFE0C(void* pObj, s32 freeFlag);
extern "C" void fn_8025307C(void* pObj);
extern "C" void* fn_80264E68(void* pMgr, s32 index);
extern "C" void* fn_8027039C(void* pObj);
extern "C" void fn_802703B4(void* pObj);
extern "C" s32 fn_80271D74(void* pObj);
extern "C" void fn_801F5634(void* pMgr, s32 arg1, s32 arg2, void* pArg);
extern "C" void fn_80278AF4(void* pObj, s32 arg);
extern "C" void fn_8024F4C4(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_8028BFD0(void* pArg0, void* pArg1, f32 arg2);
extern "C" void fn_80253DBC(void* pObj, s32 arg);
extern "C" void fn_80257568(void* pArg0, void* pArg1);
extern "C" f32 fn_801BEB1C(f32 arg);

// Extern Data
extern Unk8024E9F4Mgr* lbl_804BF730;
extern f32 lbl_804BDE44;
extern f32 lbl_804BDE48;
extern f32 lbl_804BDE4C;
extern f32 lbl_804BDE50;
extern f32 lbl_804BDE54;
extern f32 lbl_804C32B8;
extern f32 lbl_804C32C4;
extern u8 lbl_804C32BC;
extern u8 lbl_804C32BD;
extern u8 lbl_804C32BE;
extern u8 lbl_804C32BF;
extern u8 lbl_804C32C0;
extern u8 lbl_804C32C1;
extern u8 lbl_804C32C2;
extern u8 lbl_804C32C3;

/**
 * @brief Entry whose vtable pointer sits at 0x28
 */
struct Unk8024EC90Base {
    char pad_00[0x28]; // at 0x0
};
struct Unk8024EC90Obj : Unk8024EC90Base {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
};

/**
 * @brief Header of an entry, up to its vtable pointer
 */
struct UnkEntry8024E9A4Base {
    char pad_00[0x28]; // at 0x0
};

/**
 * @brief Entry of the arrays operated on by this unit
 */
struct UnkEntry8024E9A4 : UnkEntry8024E9A4Base {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    char pad_2C[0x414 - 0x2C]; // at 0x2C
};

/**
 * @brief Object operated on by the functions in this unit
 */
struct Unk8024E9A4 {
    char pad0[0x14];
    s32 mState;  // at 0x14
    f32 mTimer;  // at 0x18
    f32 mTimer2; // at 0x1C
    u8 mFlag20;  // at 0x20
    char pad21[0x28 - 0x21];
    void* mpUnk28;  // at 0x28
    char pad2C[0x100 - 0x2C];
    void** mppUnk100; // at 0x100
    char pad_104[0x4]; // at 0x104
    void* mpUnk108; // at 0x108
    char pad10C[0x11C - 0x10C];
    void* mpUnk11C; // at 0x11C
    void* mpUnk120; // at 0x120
    char pad124[0x128 - 0x124];
    void* mpUnk128; // at 0x128
    char pad12C[0x13C - 0x12C];
    void* mpUnk13C; // at 0x13C
    char pad140[0x224 - 0x140];
    void* mpUnk224; // at 0x224
    void* mpUnk228; // at 0x228
    char pad22C[0x280 - 0x22C];
    void* mpUnk280; // at 0x280
    char pad284[0x294 - 0x284];
    void* mpUnk294; // at 0x294
    char pad298[0x2A8 - 0x298];
    void* mpUnk2A8; // at 0x2A8
    void* mpUnk2AC; // at 0x2AC
    void* mpUnk2B0; // at 0x2B0
    void* mpUnk2B4; // at 0x2B4
};

/**
 * @brief Sub-object at 0x28, with the members this unit reads
 */
struct Unk8024E9F4Sub {
    char pad_00[0x100]; // at 0x0
    void** mppUnk100;   // at 0x100
    char pad_104[0x4];  // at 0x104
    void* mpUnk108;     // at 0x108
    char pad_10C[0x120 - 0x10C];
    void* mpUnk120;  // at 0x120
    char pad_124[0x4]; // at 0x124
    void* mpUnk128;  // at 0x128
    char pad_12C[0x294 - 0x12C];
    void* mpUnk294;  // at 0x294
};

/**
 * @brief Object pointed to by lbl_804BF730
 */
struct Unk8024E9F4Mgr {
    char pad_00[0x6C]; // at 0x0
    void* mUnk6C;      // at 0x6C
};

/**
 * @brief Tests whether the object is in a state that is not 0 or 30
 */
extern "C" s32 fn_8024E9A4(Unk8024E9A4* pObj) {
    if (pObj->mState == 0 || pObj->mState == 30) {
        return 0;
    }
    return 1;
}

/**
 * @brief Tests whether the object is in state 30
 */
extern "C" s32 fn_8024E9C8(Unk8024E9A4* pObj) {
    return pObj->mState == 30;
}

/**
 * @brief Resets the object to its initial state
 */
extern "C" void fn_8024E9DC(Unk8024E9A4* pObj, u8 flag) {
    pObj->mState = 10;
    pObj->mFlag20 = flag;
    pObj->mTimer = 0.0f;
}

/**
 * @brief Resets the object state and timer
 */
extern "C" void fn_8024EC1C(Unk8024E9A4* pObj) {
    pObj->mState = 0;
    pObj->mTimer = 0.0f;
}

/**
 * @brief Destroys the given object and optionally frees it
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_8024EC30(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        fn_801BFE0C(pObj, 0);
        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8024EC88() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_8024EC8C() {}

/**
 * @brief Passes an object's field to another function
 */
extern "C" void fn_8024ED8C(Unk8024E9A4* pObj) {
    fn_8027039C(pObj->mpUnk13C);
}

/**
 * @brief Updates an object's field when a condition holds
 */
extern "C" void fn_8024ED94(Unk8024E9A4* pObj) {
    if (fn_80271D74(pObj) != 0) {
        fn_802703B4(pObj->mpUnk13C);
    }
}

/**
 * @brief Copies several pointers of the object into an output struct
 */
extern "C" void fn_8024EDD0(Unk8024E9A4* pObj, void** ppOut) {
    ppOut[0] = pObj->mpUnk11C;
    ppOut[1] = pObj->mpUnk120;
    ppOut[2] = pObj->mpUnk128;
    ppOut[3] = pObj->mpUnk2B0;
    ppOut[4] = pObj->mpUnk2B4;
    ppOut[5] = pObj->mpUnk280;
    ppOut[6] = pObj->mpUnk224;
    ppOut[7] = pObj->mpUnk228;
    ppOut[8] = NULL;
}

/**
 * @brief Releases the entries and dispatches them
 */
extern "C" void fn_8024EC90(Unk8024E9A4* pObj) {
    s32 i;

    fn_8025307C(pObj->mpUnk128);
    for (i = 0; i < 9; i++) {
        Unk8024EC90Obj* pEntry = (Unk8024EC90Obj*)fn_80264E68(pObj->mpUnk2B0, i);
        if (pEntry != NULL) {
            pEntry->V16();
        }
    }
}

/**
 * @brief Dispatches every entry of the two arrays
 */
extern "C" void fn_8024ECFC(Unk8024E9A4* pObj) {
    s32 i;
    UnkEntry8024E9A4* pEntry;

    pEntry = (UnkEntry8024E9A4*)pObj->mpUnk2A8;
    i = 0;
    for (; i < 9; i++) {
        pEntry->V12();
        pEntry++;
    }

    pEntry = (UnkEntry8024E9A4*)pObj->mpUnk2AC;
    i = 0;
    for (; i < 9; i++) {
        pEntry->V12();
        pEntry++;
    }
}

/**
 * @brief Advances the ball's state machine
 *
 * @param pObj Object
 * @return Always 0
 */
extern "C" s32 fn_8024E9F4(Unk8024E9A4* pObj) {
    Unk8024E9F4Sub* pSub = (Unk8024E9F4Sub*)pObj->mpUnk28;
    u32 state = pObj->mState;
    void* p108 = pSub->mpUnk108;
    void* pMgr = lbl_804BF730->mUnk6C;
    void* pEntry = *pSub->mppUnk100;
    u8 buf[4];

    switch (state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
        break;
    case 10: {
        if (pObj->mTimer > lbl_804BDE44) {
            buf[0] = lbl_804C32BC;
            buf[1] = lbl_804C32BD;
            buf[2] = lbl_804C32BE;
            buf[3] = lbl_804C32BF;

            fn_801F5634(pMgr, 5, 1, buf);
            pObj->mState++;
        }
        break;
    }
    case 11: {
        fn_80278AF4(p108, 0xD);

        if (pObj->mFlag20) {
            fn_8024F4C4(pSub, 0, 0);
        }

        f32 scale = lbl_804BDE48;

        fn_8028BFD0(pSub->mpUnk294, pSub->mpUnk120, scale);

        ((u8*)pSub->mpUnk120)[0xF4] = 1;
        ((u8*)pSub->mpUnk120)[0x124] = 0;

        fn_80253DBC(pSub->mpUnk128, 0);
        fn_80257568(pEntry, pSub->mpUnk120);

        f32 timer = lbl_804BDE50 + fn_801BEB1C(lbl_804BDE54);

        pObj->mTimer = lbl_804C32B8;
        pObj->mTimer2 = timer;
        pObj->mState++;
        break;
    }
    case 12: {
        if (pObj->mTimer > lbl_804BDE4C) {
            pObj->mState++;
        }
        break;
    }
    case 13: {
        if (pObj->mTimer > lbl_804BDE4C + pObj->mTimer2) {
            pObj->mState++;
        }
        break;
    }
    case 14: {
        if (pObj->mTimer >= lbl_804BDE48) {
            pObj->mState = 20;
        }
        break;
    }
    case 20: {
        buf[0] = lbl_804C32C0;
        buf[1] = lbl_804C32C1;
        buf[2] = lbl_804C32C2;
        buf[3] = lbl_804C32C3;

        fn_801F5634(pMgr, 5, 1, buf);
        pObj->mState++;
        break;
    }
    case 21: {
        fn_80278AF4(p108, 3);
        pObj->mState = 30;
        break;
    }
    }

    pObj->mTimer += lbl_804C32C4;
    return 0;
}
