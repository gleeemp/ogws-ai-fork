#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_80278AF4(void* pObj, s32 arg);

// Extern Data
extern void* lbl_804BF708;
extern f32 lbl_804BF808;
extern f32 lbl_804C3838;

extern "C" s32 fn_80271EE8(void* pObj) {
    return *(u32*)(*(u8**)((u8*)pObj + 0x100) + 0x14) == 0;
}

extern "C" void fn_80271EFC(void) {}

extern "C" void fn_80271F00(void) {}

extern "C" void fn_80271F04(void) {}

extern "C" void fn_80271F08(void) {}

extern "C" void fn_80271F0C(void) {}

extern "C" void fn_80271F10(void) {}

extern "C" void fn_80272090(void* pObj) {
    u8* pSelf = (u8*)pObj;
    f32 value = lbl_804C3838;
    s32 zero = 0;

    *(s32*)(pSelf + 0xFC) = zero;
    *(f32*)(pSelf + 0xF8) = value;
}

extern "C" f32 fn_8027287C(void) {
    return lbl_804BF808;
}

extern "C" void fn_802728FC(void) {}

extern "C" s32 fn_80272900(void) {
    return 0;
}

extern "C" void fn_8027281C(void* pObj) {
    u8* pSelf = (u8*)pObj;

    if (*(s32*)((u8*)lbl_804BF708 + 0x8) != 1) {
        *(s32*)(*(u8**)(pSelf + 0x108) + 0x274) = *(s32*)(pSelf + 0x120);
        fn_80278AF4(*(void**)(pSelf + 0x108), 0xD);
    }

    f32 value = lbl_804C3838;
    s32 zero = 0;

    *(s32*)(pSelf + 0xFC) = zero;
    *(f32*)(pSelf + 0xF8) = value;
}

// BEGIN fn_80271C58
extern void* lbl_804BF740;
extern f32 lbl_804C3870;
extern "C" void* fn_801F9390(void* pMgr, int idx);
extern "C" f32 fn_801F8360(void* p, int idx);
extern "C" void* fn_801F93FC(void* pMgr);
extern "C" void* fn_801F9410(void* pMgr);
extern "C" u32 fn_801F7EA8();
extern "C" s32 fn_80271C58(u8* pObj) {
    void* pMgr = lbl_804BF740;
    fn_801F93FC(pMgr);
    fn_801F9410(pMgr);
    u8* p = *(u8**)(pObj + 0x100);
    if (*(s32*)(p + 0x10) == 0) {
        if (*(s32*)(p + 0x14) == 0) {
            f32 a = fn_801F8360(fn_801F9390(pMgr, 0), 0);
            f32 b = fn_801F8360(fn_801F9390(pMgr, 1), 0);
            if (a <= lbl_804C3870) {
                if (b <= lbl_804C3870) {
                    return 1;
                }
            }
        } else if (fn_801F8360(fn_801F9390(pMgr, 0), 0) <= lbl_804C3870) {
            return 1;
        }
    } else if (*(s32*)(p + 0x10) == 1) {
        fn_801F9390(pMgr, -1);
        if ((s32)(u8)fn_801F7EA8() <= 5) {
            return 1;
        }
    }
    return 0;
}
// END fn_80271C58

/**
 * @brief Calls the 20th virtual of two objects and the 8th of two more
 */
struct Pad28 { u8 pad_00[0x28]; };
class Sec54 : public Pad28 {
public:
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
};
class Main24 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
};
extern "C" void fn_80272884(u8* pObj) {
    ((Sec54*)*(void**)(pObj + 0x108))->v19();
    ((Sec54*)*(void**)(pObj + 0x10C))->v19();
    ((Main24*)*(void**)(pObj + 0x138))->v7();
    ((Main24*)*(void**)(pObj + 0x13C))->v7();
}

