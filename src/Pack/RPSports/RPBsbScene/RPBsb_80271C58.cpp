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

extern "C" void fn_802729E4(u8* pObj) {
    ((Sec54*)*(void**)(pObj + 0x108))->v15();
    ((Sec54*)*(void**)(pObj + 0x10C))->v15();
    ((Main24*)*(void**)(pObj + 0x138))->v2();
    ((Main24*)*(void**)(pObj + 0x13C))->v2();
}

extern "C" void fn_801C4914(void* pObj);
extern "C" void fn_80268954(void* pObj);
extern "C" void fn_80272908(u8* pObj) {
    fn_801C4914(pObj);
    *(s32*)(pObj + 0xFC) = 0;
    fn_80268954(*(void**)(pObj + 0x118));
    ((Sec54*)*(void**)(pObj + 0x108))->v16();
    ((Sec54*)*(void**)(pObj + 0x10C))->v16();
    for (s32 i = 0; i < 2; i++) {
        ((Main24*)*(void**)(pObj + i * 4 + 0x12C))->v1();
    }
    ((Main24*)*(void**)(pObj + 0x138))->v3();
    ((Main24*)*(void**)(pObj + 0x13C))->v3();
    ((Main24*)*(void**)(pObj + 0xEC))->v3();
}

// BEGIN fn_80271D74
extern "C" u32 fn_801F7E8C(void* p);
extern "C" u32 fn_801F7E70(void* p);
extern "C" s32 fn_80271D74(u8* pObj) {
    void* pGlobal = lbl_804BF708;
    void* pMgr = lbl_804BF740;
    void* p30 = fn_801F93FC(pMgr);
    void* p31 = fn_801F9410(pMgr);
    u8* p = *(u8**)(pObj + 0x100);
    if (*(s32*)(p + 0x10) == 0) {
        if (*(s32*)(p + 0x14) == 0) {
            f32 a = fn_801F8360(fn_801F9390(pMgr, 0), 0);
            f32 b = fn_801F8360(fn_801F9390(pMgr, 1), 0);
            if (a <= lbl_804C3838) {
                if (b <= lbl_804C3838) {
                    return 1;
                }
            }
        } else if (fn_801F8360(fn_801F9390(pMgr, 0), 0) <= lbl_804C3838) {
            return 1;
        }
    } else if (*(s32*)((u8*)pGlobal + 8) != 1 && p30 == 0) {
        s32 sum = 0;
        for (s32 i = 0; i < (s32)p31; i++) {
            void* q = fn_801F9390(pMgr, i);
            u8 a = fn_801F7EA8();
            u8 b = fn_801F7E8C(q);
            u8 c = fn_801F7E70(q);
            sum = sum + b + (c + a);
        }
        if (sum == 0) {
            return 1;
        }
    }
    return 0;
}
// END fn_80271D74

// BEGIN fn_80271F14
extern f32 lbl_804BE30C;
extern f32 lbl_804BE310;
extern u8* lbl_804BF730;
extern "C" void fn_802713E0(void* pObj, f32 v);
extern "C" void fn_80271294(void* pObj, f32 v);
extern "C" void fn_8025E4CC(void* p, int a, f32 b, f32 c);
extern "C" void fn_80268754(void* p);
extern "C" void fn_801F8890(void* p, int id);
extern "C" void fn_801C48F4(void* p, void* q);
struct Pad28b {
    u8 pad_00[0x28]; // at 0x00
};

class VAnm11Cb : public Pad28b {
public:
    virtual void vf08(); // at 0x08
    virtual void vf0C(); // at 0x0C
    virtual void vf10(); // at 0x10
    virtual void vf14(); // at 0x14
    virtual void vf18(); // at 0x18
    virtual void vf1C(); // at 0x1C
    virtual void vf20(); // at 0x20
    virtual void vf24(); // at 0x24
    virtual void vf28(); // at 0x28
    virtual void vf2C(); // at 0x2C
    virtual void vf30(f32 value); // at 0x30
};

class VSelfb : public Pad28b {
public:
    virtual void vf08(); // at 0x08
    virtual void vf0C(); // at 0x0C
    virtual void vf10(); // at 0x10
    virtual void vf14(); // at 0x14
    virtual void vf18(); // at 0x18
    virtual void vf1C(); // at 0x1C
    virtual void vf20(); // at 0x20
    virtual void vf24(); // at 0x24
    virtual void vf28(); // at 0x28
    virtual void vf2C(); // at 0x2C
    virtual void vf30(); // at 0x30
    virtual void vf34(); // at 0x34
    virtual void vf38(); // at 0x38
    virtual void vf3C(); // at 0x3C
    virtual void vf40(); // at 0x40
    virtual void vf44(); // at 0x44
    virtual void vf48(); // at 0x48
    virtual void vf4C(); // at 0x4C
    virtual void vf50(); // at 0x50
    virtual void vf54(); // at 0x54
    virtual void vf58(); // at 0x58
    virtual void vf5C(); // at 0x5C
    virtual void vf60(); // at 0x60
    virtual void vf64(); // at 0x64
    virtual void vf68(); // at 0x68
    virtual void vf6C(); // at 0x6C
    virtual void vf70(); // at 0x70
    virtual void vf74(); // at 0x74
    virtual void vf78(); // at 0x78
    virtual void vf7C(); // at 0x7C
    virtual void vf80(); // at 0x80
    virtual void vf84(); // at 0x84
    virtual void vf88(); // at 0x88
    virtual void vf8C(); // at 0x8C
    virtual void vf90(void* pArg); // at 0x90
};

extern "C" void fn_80271F14(u8* pObj) {
    f32 f31 = *(f32*)(pObj + 0xF0);
    u8* p = *(u8**)(pObj + 0x128);
    u8* q = *(u8**)(p + 8);
    if (*(u8*)(q + 0xAD) == 0) {
        fn_802713E0(pObj, f31);
    } else {
        fn_80271294(pObj, f31);
        fn_8025E4CC(*(void**)(pObj + 0x120), 0, f31, lbl_804C3838);
    }
    ((VAnm11Cb*)*(void**)(pObj + 0x11C))->vf30(f31);
    ((VSelfb*)pObj)->vf90(*(void**)(*(u8**)(pObj + 0x118) + 0xEC));
    fn_80268754(*(void**)(pObj + 0x118));
    f32 f = *(f32*)(pObj + 0xF8) + f31;
    *(f32*)(pObj + 0xF8) = f;
    switch (*(s32*)(pObj + 0xFC)) {
    case 0:
        if (f > lbl_804BE30C) {
            switch (*(s32*)(*(u8**)(pObj + 0x100) + 0x10)) {
            case 1:
                fn_801F8890(*(void**)(lbl_804BF730 + 0x70), 0x44);
                break;
            case 2:
                fn_801F8890(*(void**)(lbl_804BF730 + 0x70), 0x45);
                break;
            case 3:
                fn_801F8890(*(void**)(lbl_804BF730 + 0x70), 0x46);
                break;
            }
            *(f32*)(pObj + 0xF8) = lbl_804C3838;
            (*(s32*)(pObj + 0xFC))++;
        }
        break;
    case 1:
        if (f > lbl_804BE310) {
            fn_801C48F4(pObj, pObj + 0x8C);
        }
        break;
    }
}
// END fn_80271F14

// BEGIN fn_80272644
extern f32 lbl_804BE308;
extern u8 lbl_804C3874;
extern u8 lbl_804C3875;
extern u8 lbl_804C3876;
extern u8 lbl_804C3877;
extern "C" void fn_8027383C(void* p, int id);
extern "C" void fn_801FBEB4(void* p);
extern "C" s32 fn_801FBE84(void* p);
extern "C" void fn_801F5634(void* p, int a, int b, void* pBuf);
extern "C" void fn_80272644(u8* pObj) {
    u8* pGlobal = (u8*)lbl_804BF708;
    u8* pMgr = (u8*)lbl_804BF730;
    f32 f31 = *(f32*)(pObj + 0xF0);
    u8* pD = *(u8**)(pMgr + 0x6C);
    s32 n = *(s32*)(pGlobal + 8);
    *(s32*)(*(u8**)(pObj + 0x120) + 0x54) = 0;
    fn_8025E4CC(*(void**)(pObj + 0x120), 0, f31, lbl_804C3838);
    ((VAnm11Cb*)*(void**)(pObj + 0x11C))->vf30(f31);
    f32 f = *(f32*)(pObj + 0xF8) + f31;
    *(f32*)(pObj + 0xF8) = f;
    switch (*(s32*)(pObj + 0xFC)) {
    case 0:
        if (f > lbl_804BE308) {
            fn_8027383C(*(void**)(pObj + 0x134), 0x4E);
            if (n == 1) {
                fn_801C48F4(pObj, pObj + 0x6C);
            } else {
                if (*(void**)((u8*)lbl_804BF730 + 0x74) != NULL) {
                    fn_801FBEB4(*(void**)((u8*)lbl_804BF730 + 0x74));
                }
                (*(s32*)(pObj + 0xFC))++;
            }
        }
        break;
    case 1: {
        void* pPad = *(void**)((u8*)lbl_804BF730 + 0x74);
        bool active = pPad != NULL && fn_801FBE84(pPad) != 0;
        if (active) {
            u8 buf[4];
            buf[0] = lbl_804C3874;
            buf[1] = lbl_804C3875;
            buf[2] = lbl_804C3876;
            buf[3] = lbl_804C3877;
            fn_801F5634(pD, 5, 1, buf);
            (*(s32*)(pObj + 0xFC))++;
        }
        break;
    }
    case 2:
        fn_80278AF4(*(void**)(pObj + 0x108), 3);
        *(u8*)(*(u8**)(pObj + 0x120) + 0x124) = 0;
        if (fn_80271D74(pObj)) {
            fn_801C48F4(pObj, pObj + 0x4C);
        } else {
            fn_801C48F4(pObj, pObj + 0x6C);
        }
        break;
    }
}
// END fn_80272644

// BEGIN fn_802720A4
extern f32 lbl_804BE328;
extern f32 lbl_804BE32C;
extern f32 lbl_804BE33C;
extern u8* spInstance__13RPSndAudioMgr;
extern "C" void fn_80254AD0(void* p, void* q);
extern "C" s32 fn_802571A0(void* p, void* q);
extern "C" void fn_80253DBC(void* p, int flag);
extern "C" s32 fn_801EE6A8(void* p);
extern "C" void fn_8028C450(void* p);

class V130 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(f32 value);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
};

class V138 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};

class VAudio {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(int value);
};

extern "C" void fn_802720A4(u8* pObj) {
    u8* p100 = *(u8**)(pObj + 0x100);
    u8* p130 = *(u8**)(pObj + 0x130);
    u8* p128 = *(u8**)(pObj + 0x128);
    u8* p0 = *(u8**)p100;
    u8* p138;
    u8 buf[0x10];

    fn_80254AD0(buf, *(u8**)(p128 + 8));
    *(u8**)(p130 + 0x14) = p128;
    ((V130*)p130)->v3(*(f32*)(pObj + 0xF0));

    u8* p = *(u8**)(pObj + 0x128);
    f32 f31 = *(f32*)(pObj + 0xF0);
    u8* q = *(u8**)(p + 8);
    if (*(u8*)(q + 0xAD) == 0) {
        fn_802713E0(pObj, f31);
    } else {
        fn_80271294(pObj, f31);
        fn_8025E4CC(*(void**)(pObj + 0x120), 0, f31, lbl_804C3838);
    }
    ((VAnm11Cb*)*(void**)(pObj + 0x11C))->vf30(f31);
    ((VSelfb*)pObj)->vf90(*(void**)(*(u8**)(pObj + 0x118) + 0xEC));
    fn_80268754(*(void**)(pObj + 0x118));

    switch (*(s32*)(pObj + 0xFC)) {
    case 0:
        ((V130*)p130)->v7();
        (*(s32*)(pObj + 0xFC))++;
        break;
    case 1:
        if (*(u8*)(p130 + 0x3C) != 0) {
            f32 zero = lbl_804C3838;
            *(f32*)(pObj + 0xF4) = zero;
            *(f32*)(*(u8**)(p128 + 8) + 0xB8) = zero;
            *(f32*)(pObj + 0xF8) = zero;
            (*(s32*)(pObj + 0xFC))++;
        } else if (*(s32*)(*(u8**)(pObj + 0x138) + 0x18) == 6) {
            f32 zero = lbl_804C3838;
            *(s32*)(pObj + 0xFC) = 3;
            *(f32*)(pObj + 0xF8) = zero;
        }
        if (fn_801EE6A8(lbl_804BF730) != 0) {
            p138 = *(u8**)(pObj + 0x138);
            if (*(s32*)(p138 + 0x18) != 6) {
                *(s32*)(p138 + 0x18) = 5;
                fn_8028C450(*(void**)(p138 + 0x14));
                if (*(u8*)(p138 + 0x28) != 0) {
                    VAudio* pAudio =
                        *(VAudio**)(spInstance__13RPSndAudioMgr + 0x92C);
                    s32 value = (s32)lbl_804BE33C;
                    if (pAudio != NULL) {
                        if (pAudio != NULL) {
                            pAudio->v4(value);
                        }
                    }
                    *(u8*)(p138 + 0x28) = 0;
                }
            }
            *(s32*)(pObj + 0xFC) = 4;
        }
        break;
    case 2:
        if (*(s32*)(*(u8**)(pObj + 0x138) + 0x18) == 6) {
            f32 zero = lbl_804C3838;
            (*(s32*)(pObj + 0xFC))++;
            *(f32*)(pObj + 0xF8) = zero;
        } else if (*(f32*)(pObj + 0xF8) > lbl_804BE328) {
            *(s32*)(pObj + 0xFC) = 0;
        }
        if (fn_802571A0(p0, buf) != 0) {
            fn_80253DBC(p128, 0);
        }
        if (fn_801EE6A8(lbl_804BF730) != 0) {
            p138 = *(u8**)(pObj + 0x138);
            if (*(s32*)(p138 + 0x18) != 6) {
                *(s32*)(p138 + 0x18) = 5;
                fn_8028C450(*(void**)(p138 + 0x14));
                if (*(u8*)(p138 + 0x28) != 0) {
                    VAudio* pAudio =
                        *(VAudio**)(spInstance__13RPSndAudioMgr + 0x92C);
                    s32 value = (s32)lbl_804BE33C;
                    if (pAudio != NULL) {
                        if (pAudio != NULL) {
                            pAudio->v4(value);
                        }
                    }
                    *(u8*)(p138 + 0x28) = 0;
                }
            }
            *(s32*)(pObj + 0xFC) = 4;
        }
        break;
    case 3:
        if (*(f32*)(pObj + 0xF8) > lbl_804BE32C) {
            fn_801C48F4(pObj, pObj + 0x6C);
        }
        break;
    case 4:
        if (*(s32*)(*(u8**)(pObj + 0x138) + 0x18) == 6) {
            f32 zero = lbl_804C3838;
            *(s32*)(pObj + 0xFC) = 3;
            *(f32*)(pObj + 0xF8) = zero;
        }
        if (fn_802571A0(p0, buf) != 0) {
            fn_80253DBC(p128, 0);
        }
        break;
    }

    *(f32*)(pObj + 0xF8) = *(f32*)(pObj + 0xF8) + *(f32*)(pObj + 0xF0);
}
// END fn_802720A4

// BEGIN fn_80272428
extern s32 lbl_804BE330;
extern f32 lbl_804C383C;
extern f32 lbl_804C3840;
extern "C" void fn_801BFD48(void* p, s32 a, s32 b);
extern "C" void fn_80272428(u8* pObj) {
    *(f32*)(pObj + 0xF8) = lbl_804C3838;
    *(s32*)(pObj + 0xFC) = 0;
    fn_80278AF4(*(void**)(pObj + 0x108), 3);
    *(u8**)(*(u8**)(pObj + 0x130) + 0x14) = *(u8**)(pObj + 0x128);

    u8* p100 = *(u8**)(pObj + 0x100);
    if (*(s32*)(p100 + 0x10) == 0 && *(s32*)(p100 + 0x14) == 0) {
        if (*(u8*)(*(u8**)(pObj + 0x120) + 0xF5) != 0) {
            u8* q = *(u8**)(pObj + 0x138);
            fn_801BFD48(q, 0x4000, 0);
            *(s32*)(q + 0x18) = 0;
            *(s32*)(q + 0x1C) = 2;
            *(s32*)(q + 0x20) = 3;
            *(u8*)(q + 0x28) = 0;
            *(f32*)(q + 0x2C) = lbl_804C3838;
            *(f32*)(q + 0x30) = lbl_804C3840 * (lbl_804C383C * (f32)lbl_804BE330);
            return;
        }
        u8* q = *(u8**)(pObj + 0x138);
        fn_801BFD48(q, 0x4000, 0);
        *(s32*)(q + 0x18) = 0;
        *(s32*)(q + 0x1C) = 0;
        *(s32*)(q + 0x20) = 1;
        *(u8*)(q + 0x28) = 0;
        *(f32*)(q + 0x2C) = lbl_804C3838;
        *(f32*)(q + 0x30) = lbl_804C3840 * (lbl_804C383C * (f32)lbl_804BE330);
        return;
    }
    if (*(u8*)(*(u8**)(pObj + 0x120) + 0xF5) != 0) {
        u8* q = *(u8**)(pObj + 0x138);
        fn_801BFD48(q, 0x4000, 0);
        *(s32*)(q + 0x18) = 0;
        *(s32*)(q + 0x1C) = 2;
        *(s32*)(q + 0x20) = -1;
        *(u8*)(q + 0x28) = 0;
        *(f32*)(q + 0x2C) = lbl_804C3838;
        *(f32*)(q + 0x30) = lbl_804C383C * (f32)lbl_804BE330;
        return;
    }
    u8* q = *(u8**)(pObj + 0x138);
    fn_801BFD48(q, 0x4000, 0);
    *(s32*)(q + 0x18) = 0;
    *(s32*)(q + 0x1C) = 0;
    *(s32*)(q + 0x20) = -1;
    *(u8*)(q + 0x28) = 0;
    *(f32*)(q + 0x2C) = lbl_804C3838;
    *(f32*)(q + 0x30) = lbl_804C383C * (f32)lbl_804BE330;
}
// END fn_80272428
