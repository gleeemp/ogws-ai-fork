#include <Pack/types_pack.h>

// Extern Functions
extern "C" void __ptmf_scall(void* pThis, void* pPmf);
extern "C" void fn_801C48F4(void* pObj, void* pArg);
extern "C" void fn_801C4900(void* pObj, void* pArg);
extern "C" void fn_801BFD48(void* pObj, u32 arg1, u32 arg2);
extern "C" s32 fn_801F8470();
extern "C" void fn_801F8750(void* pObj);
extern "C" void fn_801F9390(void* pObj, int arg);
extern "C" void fn_801F9150(void* pArg0, void* pArg1, int arg2);
extern "C" void fn_80206A10(void* pArg0, int arg1, u32 arg2);
extern "C" void fn_80206A30(void* pArg0, int arg1);
extern "C" void fn_80206AE8(void* pArg0);
extern "C" void fn_8025307C(void* pObj);
extern "C" void fn_80253DBC(void* pObj, int arg);
extern "C" void fn_80254AD0(void* pArg0, void* pArg1);
extern "C" void fn_80253470(void* pObj);
extern "C" s32 fn_802571A0(void* pArg0, void* pArg1);
extern "C" void fn_802574C0(void* pObj, void* pArg);
extern "C" void fn_80257568(void* pObj, void* pArg);
extern "C" void fn_8025889C(void* pObj);
extern "C" void fn_8025F390(void* pObj, int arg);
extern "C" void fn_80268750(void* pObj);
extern "C" void fn_8026884C(void* pObj);
extern "C" void fn_8026C4DC(void* pObj);
extern "C" void fn_80270FE0(u8* pObj, int arg);
extern "C" void fn_80270F58(u8* pObj, int arg);
extern "C" void fn_80271010(u8* pObj, int arg);
extern "C" void fn_80271170(u8* pObj, int arg);
extern "C" void fn_80271564(void* pObj, f32 arg);
extern "C" void fn_8027169C(void* pObj, void* pArg);
extern "C" void fn_802717CC(void* pObj, void* pArg);
extern "C" void fn_802718C8(void* pObj, f32 arg);
extern "C" void fn_802718EC(void* pObj, void* pArg);
extern "C" void fn_80271ADC(void* pObj);
extern "C" void fn_80272884(void* pObj);
extern "C" void fn_80278AF4(void* pObj, int arg);
extern "C" void fn_802728FC(void* pObj);
extern "C" void fn_80272D30(void* pObj, int arg);
extern "C" s32 fn_80273E2C(void* pObj);
extern "C" void fn_802817A4(u8* pObj);
extern "C" void fn_80281A88(u8* pObj, void* pArg1, void* pArg2);
extern "C" void fn_80281DA0(u8* pObj, void* pArg1, u32 arg2);
extern "C" void fn_80281F7C(u8* pObj);
extern "C" void fn_80283E98(void* pObj);
extern "C" void fn_80283EA4(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_80283EAC(void* pObj, s32 arg);
extern "C" void fn_80283EB4(void* pObj);

// Extern Data
extern s32 lbl_804BE598;
extern s32 lbl_804BE5F0;
extern f32 lbl_804BE5F4;
extern f32 lbl_804BE5F8;
extern f32 lbl_804BE5FC;
extern f32 lbl_804BE600;
extern f32 lbl_804BE604;
extern f32 lbl_804BE608;
extern f32 lbl_804BF830;
extern f32 lbl_804BF838;
extern void* lbl_804BF730;
extern void* lbl_804BF740;
extern f64 lbl_804C3D08;

extern "C" void fn_802817A0() {}

extern "C" void fn_8028298C() {}

extern "C" void fn_80282A80() {}

extern "C" u16 fn_80282A00(u8* pObj) {
    return (u16)(*(u32*)(pObj + 0x270) * 10);
}

extern "C" void fn_80282A78(u8* pObj) {
    fn_8025307C(*(void**)(pObj + 0x128));
}

extern "C" void fn_80282A84(u8* pObj) {
    fn_8025889C(*(void**)(pObj + 0x11c));
}

extern "C" void fn_80282990(u8* pObj) {
    fn_801C48F4(pObj, pObj + 0x144);
}

//! @brief Converts the global integer to a float
extern "C" void fn_80281770() {
    lbl_804BF830 = (f32)lbl_804BE598;
}

struct RPSportsInner {
    virtual void v0();
};

struct RPSportsOuter {
    u8 pad_0[0x4];
    RPSportsInner* mpObj;          // at 0x4
    void (RPSportsInner::*mpPmf)(); // at 0x8
    void (RPSportsInner::*mpPmf2)(); // at 0x14
};

//! @brief Calls the member function pointer at offset 0x8
extern "C" void fn_80281710(RPSportsOuter* pObj) {
    (pObj->mpObj->*pObj->mpPmf)();
}

//! @brief Calls the member function pointer at offset 0x14
extern "C" void fn_80281740(RPSportsOuter* pObj) {
    (pObj->mpObj->*pObj->mpPmf2)();
}

//! @brief Resets the object's hit state
extern "C" void fn_80282894(u8* pObj) {
    *(u32*)(pObj + 0xFC) = 0;
    *(f32*)(pObj + 0xF8) = 0.0f;
    *(u8*)(pObj + 0x261) = 0;
    *(u8*)(*(u32*)(pObj + 0x27C) + 0x38) = 0;
    *(u8*)(*(u32*)(pObj + 0x280) + 0x38) = 0;
}

//! @brief Resets the object and flags it when it was idle
extern "C" void fn_802824D0(u8* pObj) {
    *(u32*)(pObj + 0xFC) = 0;
    *(f32*)(pObj + 0xF8) = 0.0f;
    if (*(u8*)(pObj + 0x260) != 0) {
        return;
    }
    *(u8*)(pObj + 0x261) = 1;
    *(u8*)(*(u32*)(pObj + 0x27C) + 0x38) = 1;
    *(u8*)(*(u32*)(pObj + 0x280) + 0x38) = 1;
}

//! @brief Destroys the object and frees it when requested
extern "C" void* fn_802816D0(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

//! @brief Dummy object used to read virtual function tables like the original
struct RPSportsVObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
};

//! @brief Updates the area hit object
extern "C" void fn_80282910(u8* pObj) {
    fn_80283EB4(*(void**)(pObj + 0x204));
    ((RPSportsVObj*)*(void**)(pObj + 0x128))->v3();
}

//! @brief Initializes the area hit object
extern "C" void fn_80282954(u8* pObj) {
    fn_80281F7C(pObj);
    fn_801C48F4(pObj, pObj + 0x2C);
}

//! @brief Advances the timer and tells the hit checker about the remaining time
extern "C" void fn_802825F8(u8* pObj) {
    s32 count = ++*(s32*)(pObj + 0x254);
    fn_80283EAC(*(void**)(pObj + 0x204), lbl_804BE5F0 - count);
    *(u8*)(pObj + 0x260) = 0;
}

//! @brief Object with a virtual table after a 0x28-byte base
struct RPSportsPad28 {
    u8 mPad[0x28];
};

//! @brief Dummy object used to read virtual function tables like the original
struct RPSportsVObj28 {
    RPSportsPad28 mBase;

    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(f32 arg);
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33(f32 arg);
};

//! @brief Updates the hit effects with the current speed
extern "C" void fn_802828BC(u8* pObj) {
    f32 speed = *(f32*)(pObj + 0xF0);
    fn_80271564(pObj, speed);
    ((RPSportsVObj28*)*(void**)(pObj + 0x11C))->v10(*(f32*)(pObj + 0xF0));
    fn_801C48F4(pObj, pObj + 0x164);
}

//! @brief Updates the hit effect and resets its region when it finished
extern "C" void fn_80282644(u8* pObj) {
    ((RPSportsVObj28*)pObj)->v33(*(f32*)(pObj + 0xF0));
    if (*(u8*)(*(u32*)(pObj + 0x11C) + 0x485) != 0) {
        fn_801C48F4(pObj, pObj + 0x1A4);
    }
}

//! @brief Destroys the object and frees it when requested
extern "C" void* fn_802813CC(void* pObj, int size) {
    if (pObj != NULL) {
        fn_80272D30(pObj, 0);
        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

//! @brief Resets the hit state and releases the checker
extern "C" void fn_80282124(u8* pObj) {
    *(u32*)(pObj + 0xFC) = 0;
    *(f32*)(pObj + 0xF8) = 0.0f;
    fn_80283E98(*(void**)(pObj + 0x204));
    *(u8*)(pObj + 0x261) = 0;
    *(u8*)(*(u32*)(pObj + 0x27C) + 0x38) = 0;
    *(u8*)(*(u32*)(pObj + 0x280) + 0x38) = 0;
}

//! @brief Releases the three hit checkers
extern "C" void fn_80282A10(u8* pObj) {
    fn_80272884(pObj);
    ((RPSportsVObj*)*(void**)(pObj + 0x204))->v7();
    ((RPSportsVObj*)*(void**)(pObj + 0x208))->v7();
    ((RPSportsVObj*)*(void**)(pObj + 0x20C))->v7();
}

//! @brief Registers the hit region with the sports manager
extern "C" void fn_80282998(u8* pObj) {
    u8 local[0x30];
    void* pMgr = lbl_804BF740;

    fn_80206AE8(local);
    fn_80206A10(local, 0, *(u32*)(pObj + 0x270));
    fn_801F9150(pMgr, local, -1);
    fn_80206A30(local, -1);
}

//! @brief Connects the hit object to its target and updates it
extern "C" void fn_8028269C(u8* pObj) {
    void* pTarget = *(void**)(pObj + 0x128);
    ((RPSportsVObj*)pTarget)->v3();
    void* pOwner = *(void**)(pObj + 0x130);
    *(u32*)((u8*)pOwner + 0x14) = (u32)pTarget;
    fn_8026C4DC(pOwner);
    fn_8026884C(*(void**)(pObj + 0x118));
    fn_802718EC(pObj, pTarget);
}

//! @brief Sets the speed, updates the effects and frees the hit regions
extern "C" void fn_80282B2C(u8* pObj, f32 arg) {
    *(f32*)(pObj + 0xF0) = arg;
    ((RPSportsVObj28*)pObj)->v1();
    u8* p = pObj;
    for (int i = 0; i < 5; i++) {
        ((RPSportsVObj*)*(void**)(p + 0x27C))->v5();
        p += 4;
    }
    fn_802718C8(pObj, arg);
    fn_801C4900(pObj, pObj + 0xCC);
}

//! @brief Releases the hit effects and the five hit regions
extern "C" void fn_80282A8C(u8* pObj) {
    fn_802728FC(pObj);
    ((RPSportsVObj28*)*(void**)(pObj + 0x11C))->v11();
    ((RPSportsVObj28*)*(void**)(pObj + 0x120))->v11();
    fn_80268750(*(void**)(pObj + 0x118));
    ((RPSportsVObj*)*(void**)(pObj + 0x128))->v5();
    u8* p = pObj;
    for (int i = 0; i < 5; i++) {
        ((RPSportsVObj*)*(void**)(p + 0x27C))->v6();
        p += 4;
    }
}

//! @brief Initializes the hit checkers and clears the hit state
extern "C" void fn_80281F7C(u8* pObj) {
    fn_80271ADC(pObj);
    ((RPSportsVObj*)*(void**)(pObj + 0x20C))->v3();
    fn_801BFD48(*(void**)(pObj + 0x20C), 0x3FFE, 0);
    fn_802717CC(pObj, *(void**)(pObj + 0x11C));
    fn_8027169C(pObj, *(void**)(pObj + 0x120));
    fn_80253DBC(*(void**)(pObj + 0x128), 0);
    fn_8025F390(*(void**)(*(u32*)(pObj + 0x120) + 0x2A8), 1);
    void* pUnk = *(void**)(*(u32*)(pObj + 0x100));
    fn_80257568(pUnk, *(void**)(pObj + 0x120));
    fn_802574C0(pUnk, *(void**)(pObj + 0x11C));
    *(u32*)(pObj + 0x254) = 0;
    *(u32*)(pObj + 0x270) = 0;
    *(u32*)(pObj + 0x274) = 0;
    *(f32*)(pObj + 0x278) = 0.0f;
    *(f32*)(pObj + 0x26C) = 0.0f;
    *(f32*)(pObj + 0x268) = 0.0f;
    *(f32*)(pObj + 0x264) = 0.0f;
}

//! @brief Advances the hit timer and runs the hit sequence
extern "C" void fn_8028204C(u8* pObj) {
    ((RPSportsVObj28*)pObj)->v33(*(f32*)(pObj + 0xF0));
    f32 timer = *(f32*)(pObj + 0xF8) + *(f32*)(pObj + 0xF0);
    *(f32*)(pObj + 0xF8) = timer;
    switch (*(s32*)(pObj + 0xFC)) {
    case 0:
        if (timer > lbl_804BE604) {
            fn_801F8750(*(void**)((u8*)lbl_804BF730 + 0x70));
            fn_80270FE0(pObj, 5);
            *(u8*)(*(u32*)(*(u32*)(pObj + 0x100)) + 0x5C) = 0;
            *(f32*)(pObj + 0xF8) = 0.0f;
            *(s32*)(pObj + 0xFC) = *(s32*)(pObj + 0xFC) + 1;
        }
        break;
    case 1:
        if (timer > lbl_804BE608) {
            fn_80271010(pObj, 1);
            fn_801C48F4(pObj, pObj + 0xCC);
        }
        break;
    }
}

//! @brief Updates the hit target and runs the collision response
extern "C" void fn_80282508(u8* pObj) {
    u8 local[0x18];
    void* pField;
    void* pTarget = *(void**)(pObj + 0x128);
    pField = *(void**)((u8*)pTarget + 0x8);

    fn_80254AD0(local, pField);
    void* pUnk = *(void**)(*(u32*)(pObj + 0x100));
    ((RPSportsVObj28*)pObj)->v33(*(f32*)(pObj + 0xF0));
    if (*(u8*)((u8*)pField + 0xAC) != 0) {
        if (*(u8*)(*(u32*)(pObj + 0x120) + 0x280) != 0) {
            *(u8*)(pObj + 0x260) = 0;
        } else {
            *(u8*)(pObj + 0x260) = 1;
        }
        fn_801C48F4(pObj, pObj + 0x1C4);
    } else if (fn_802571A0(pUnk, local) != 0) {
        fn_80253DBC(pTarget, 0);
        fn_80253470(pTarget);
        *(f32*)(pObj + 0xF8) = lbl_804BF838;
        fn_801C48F4(pObj, pObj + 0x1E4);
    }
}

//! @brief Advances the hit timer and runs the second hit sequence
extern "C" void fn_80282180(u8* pObj) {
    void* pField = *(void**)(*(u32*)(pObj + 0x128) + 0x8);
    ((RPSportsVObj28*)pObj)->v33(*(f32*)(pObj + 0xF0));
    f32 timer = *(f32*)(pObj + 0xF8) + *(f32*)(pObj + 0xF0);
    *(f32*)(pObj + 0xF8) = timer;
    switch (*(s32*)(pObj + 0xFC)) {
    case 0:
        if (fn_80273E2C(*(void**)(pObj + 0x104)) == 0) {
            *(f32*)(pObj + 0xF8) = 0.0f;
            *(s32*)(pObj + 0xFC) = *(s32*)(pObj + 0xFC) + 1;
        }
        break;
    case 1:
        if (timer > lbl_804BE600) {
            if (lbl_804BE5F0 - *(s32*)(pObj + 0x254) == 0) {
                fn_801C48F4(pObj, pObj + 0xAC);
            } else {
                fn_801C48F4(pObj, pObj + 0x164);
            }
        }
        break;
    }
    u8 local[0x10];
    fn_80254AD0(local, pField);
    fn_80281A88(pObj, local, pObj + 0x264);
}

//! @brief Updates the hit region and plays the hit animations for its state
extern "C" void fn_80282274(u8* pObj) {
    if (*(u8*)(pObj + 0x260) != 0) {
        *(u32*)(pObj + 0x25C) = 0;
    } else {
        fn_80281DA0(pObj, pObj + 0x264, *(u32*)(pObj + 0x258));
    }
    fn_80283EA4(*(void**)(pObj + 0x204), lbl_804BE5F0 - *(s32*)(pObj + 0x254), *(s32*)(pObj + 0x25C));
    switch (*(s32*)(pObj + 0x25C)) {
    case 3:
        fn_80270F58(pObj, 0x2C);
        fn_80270F58(pObj, 0x3D);
        fn_80271170(pObj, 0x62);
        break;
    case 2:
        fn_80270F58(pObj, 0x2D);
        fn_80270F58(pObj, 0x3C);
        fn_80271170(pObj, 0x61);
        break;
    case 1:
        fn_80270F58(pObj, 0x2E);
        fn_80270F58(pObj, 0x3B);
        fn_80271170(pObj, 0x60);
        break;
    case 0:
        fn_80270F58(pObj, 0x2B);
        fn_80270F58(pObj, 0x3E);
        break;
    }
    *(u32*)(pObj + 0xFC) = 0;
}

//! @brief Updates the hit target position and advances the hit state
// TODO(fork): 95.79% layout/types: the mode switch needs cases 0, 4, 5 and
// 8 and above in one body; the set beyond 8 is a guess.
extern "C" void fn_80282398(u8* pObj) {
    void* pTarget = *(void**)(pObj + 0x128);
    void* pField = *(void**)((u8*)pTarget + 0x8);
    void* pOther = *(void**)((u8*)pTarget + 0x7C);

    ((RPSportsVObj28*)pObj)->v33(*(f32*)(pObj + 0xF0));
    f32 timer = *(f32*)(pObj + 0xF8) + *(f32*)(pObj + 0xF0);
    *(f32*)(pObj + 0xF8) = timer;
    switch (*(s32*)(pObj + 0xFC)) {
    case 0: {
        u8 local[0xC];
        fn_80254AD0(local, pField);
        *(f32*)(pObj + 0x264) = *(f32*)(local + 0x0);
        *(f32*)(pObj + 0x268) = *(f32*)(local + 0x4);
        *(f32*)(pObj + 0x26C) = *(f32*)(local + 0x8);
        if (*(u8*)((u8*)pField + 0xAA) != 0) {
            switch (*(s32*)((u8*)pOther + 0xC)) {
            case 4:
                *(s32*)(pObj + 0xFC) = *(s32*)(pObj + 0xFC) + 1;
                break;
            case 0:
            case 5:
            case 8:
            case 9:
            case 10:
            case 11:
                *(s32*)(pObj + 0xFC) = *(s32*)(pObj + 0xFC) + 1;
                break;
            }
        }
        break;
    }
    case 1:
        break;
    }
    if (*(f32*)(pObj + 0xF8) > lbl_804BE5FC) {
        fn_801C48F4(pObj, pObj + 0x1E4);
    }
    u8 local2[0xC];
    fn_80254AD0(local2, pField);
    fn_80281A88(pObj, local2, pObj + 0x264);
}

//! @brief Updates the hit reaction sequence
extern "C" void fn_80282704(u8* pObj) {
    s32 state;
    fn_801F9390(lbl_804BF740, -1);
    s32 flag = fn_801F8470();
    f32 speed = *(f32*)(pObj + 0xF0);
    fn_80271564(pObj, speed);
    ((RPSportsVObj28*)*(void**)(pObj + 0x11C))->v10(speed);
    f32 timer = *(f32*)(pObj + 0xF8) + speed;
    *(f32*)(pObj + 0xF8) = timer;
    switch (*(s32*)(pObj + 0xFC)) {
    case 0: {
        if (*(s32*)(pObj + 0x254) < 4) {
            state = 1;
        } else if (*(s32*)(pObj + 0x254) < 7) {
            state = (flag == 0) ? 0 : 2;
        } else {
            state = (flag == 0) ? 2 : 0;
        }
        if (*(s32*)(pObj + 0x258) == state) {
            fn_801C48F4(pObj, pObj + 0x184);
        } else {
            *(s32*)(pObj + 0x258) = state;
            fn_802817A4(pObj);
            fn_80278AF4(*(void**)(pObj + 0x108), 7);
            fn_80270F58(pObj, 0x27);
            *(f32*)(pObj + 0xF8) = 0.0f;
            *(s32*)(pObj + 0xFC) = *(s32*)(pObj + 0xFC) + 1;
        }
        break;
    }
    case 1:
        if (timer > lbl_804BE5F4) {
            fn_80278AF4(*(void**)(pObj + 0x108), 8);
            *(f32*)(pObj + 0xF8) = 0.0f;
            *(s32*)(pObj + 0xFC) = *(s32*)(pObj + 0xFC) + 1;
        }
        break;
    case 2:
        if (timer > lbl_804BE5F8) {
            fn_801C48F4(pObj, pObj + 0x184);
        }
        break;
    }
}
