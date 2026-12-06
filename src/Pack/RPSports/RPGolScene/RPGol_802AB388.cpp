#include <Pack/types_pack.h>

#include <nw4r/math/math_types.h>

// Extern Functions
extern "C" void fn_802AB32C(void* pObj, int arg);
extern "C" void fn_802AC2A0(u32 value) __attribute__((never_inline));
extern "C" void fn_802AC0E4(u8 arg);

// Extern Data
extern "C" u8* lbl_804BF920;

extern "C" u32 fn_802ABD08() {
    return *(u32*)(lbl_804BF920 + 0x20);
}

extern "C" void fn_802ABD14() {
    *(u32*)(lbl_804BF920 + 0x20) = 0;
}

extern "C" bool fn_802ABD24() {
    return *(u32*)(lbl_804BF920 + 0x2C) == 0;
}

extern "C" bool fn_802ABD38() {
    return *(u32*)(lbl_804BF920 + 0x2C) == 5;
}

extern "C" void fn_802AC2AC() {}

extern "C" void* fn_802ABB50(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_802AB32C(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_802ABBA8(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_802AB32C(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_802ABC00(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_802AB32C(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_802ABC58(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_802AB32C(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_802ABCB0(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_802AB32C(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

//! Object reached through lbl_804BF920 at offset 0x14
extern "C" int fn_802B9624(void* pObj);
extern "C" void fn_802B9648(void* pObj, void* a, void* b, void* c);

extern "C" void fn_802AC1C4(void* a, void* b, void* c) {
    u8* pMgr = *(u8**)(lbl_804BF920 + 0x14);
    if (fn_802B9624(pMgr) == 0) {
        fn_802B9648(pMgr, b, a, c);
    }
}

//! Object with a virtual table and a reference count
struct UnkGolObj {
    virtual void vfn08(); // at 0x8
    virtual void vfn0C(); // at 0xC

    u8 pad_04[0x14];  // at 0x4
    UnkGolObj* p18;   // at 0x18
    UnkGolObj* p1C;   // at 0x1C
    u32 count20;      // at 0x20
};

extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);

extern "C" void fn_802AB318(void* pObj);

extern "C" void fn_802AC238(UnkGolObj* pObj) {
    if (pObj->p1C != NULL) {
        pObj->p18 = pObj->p1C;
        pObj->p1C = NULL;
        fn_802AB318(pObj->p18);
    }
    pObj->p18->vfn0C();
    pObj->count20++;
}

extern "C" void* fn_802AC3D0(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

// Extern Functions used by fn_802AB388
extern "C" void fn_802AB30C(void* pObj);
extern "C" int fn_802AB2D4(void* pObj);
extern "C" int fn_802AB2B8(void* pObj);
extern "C" void fn_802977C8(void* pObj);
extern "C" void fn_8028E2EC(void* pObj, int arg);

// Extern Data used by fn_802AB388
extern "C" u8* lbl_804BF890;
extern "C" void* lbl_804BF850;


extern "C" void fn_802AC2A0(u32 value) __attribute__((never_inline)) {
    *(u32*)(lbl_804BF920 + 0x1C) = value;
}

// Extern Functions used by fn_802ABA78
extern "C" int fn_802AB2F4(void* pObj);
extern "C" int fn_802AB230(void* pObj, int a, int b);
extern "C" void fn_802AAD34(void* pObj, int a, const char* fmt, ...);
extern "C" int fn_8029D978();

// Extern Data used by fn_802ABA78
extern "C" u8* lbl_804BF918;
extern "C" u8 lbl_8038E9C0[];


// Extern Functions used by fn_802AC0E4
extern "C" int fn_8029D3AC();
extern "C" void fn_801F9390(void* pObj, s32 count, u32 arg);
extern "C" u16 fn_801F8010();

// Extern Data used by fn_802AC0E4
extern "C" u8* lbl_804BF740;
extern "C" u8* lbl_804BF8D0;
extern "C" u8* lbl_804BF948;

extern "C" void fn_802AC0E4(u8 arg) {
    u8* pObj = lbl_804BF920;
    *(u32*)(pObj + 0x24) = 0;
    pObj[0x28] = arg;
    int flag = 0;

    if (fn_8029D3AC() != 0) {
        u8* pMgr = lbl_804BF8D0;
        fn_801F9390(lbl_804BF740,
                     (s32)((u8*)*(u32*)(pMgr + 0x334) - (pMgr + 4)) / 0xCC,
                     0xA0A0A0A1);
        if ((u16)fn_801F8010() == 0) {
            flag = 1;
        }
    }

    if (arg != 0 &&
        (*(u8*)(*(u32*)(lbl_804BF8D0 + 0x334) + 0x38) != 0 || flag != 0)) {
        *(u32*)(pObj + 0x2C) = 3;
    } else {
        *(u32*)(pObj + 0x2C) = 0;
        *(u8*)(*(u32*)(lbl_804BF948 + 0xBC) + 0xB4) = 0;
    }
}

//! Mode holder reached through lbl_804BF8C4
struct UnkGolMode {
    u8 pad_00[0x94]; // at 0x0
    s32 m94;         // at 0x94
};

//! Object handled by fn_802AC2B0
struct Unk802AC2B0 {
    u8 pad_00[0x4]; // at 0x0
    u32 m04;        // at 0x4
    u32 m08;        // at 0x8
    u32 m0C;        // at 0xC
    u32 m10;        // at 0x10
    u32 m14;        // at 0x14
    u32 m18;        // at 0x18
    u32 m1C;        // at 0x1C
    u32 m20;        // at 0x20
};

extern "C" UnkGolMode* lbl_804BF8C4;


extern "C" void fn_802AB388(void* pObj) {
    fn_802AB30C(pObj);
    u8* pObj2 = *(u8**)(lbl_804BF890 + 0x6B4);
    if (fn_802AB2D4(pObj) != 0) {
        if (fn_802AB2B8(pObj) != 0) {
            if (pObj2[0x5C] != 0) {
                fn_802977C8(pObj2);
            }
            fn_8028E2EC(lbl_804BF850, 0);
        }
    }
    fn_802AC2A0(*(u32*)(lbl_804BF920 + 4) + 0x18);
}

extern "C" void fn_802ABA78(void* pObj) {
    fn_802AB30C(pObj);
    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_8028E2EC(lbl_804BF850, 0);
    }
    if (fn_802AB2F4(pObj) != 0) {
        u8* pMgr = lbl_804BF918;
        fn_802AAD34(pMgr, 0, (const char*)&lbl_8038E9C0[0x32], fn_8029D978());
    }
    if (fn_802AB230(pObj, 0x3C, 0) == 0 && fn_802AB230(pObj, 0x1E, 0) == 0) {
        fn_802AC2A0(*(u32*)(lbl_804BF920 + 4) + 0x18);
    }
}


extern "C" f32 lbl_804C44C4;
extern "C" f32 lbl_804C44C8;

extern "C" void fn_802AB63C(void* pObj) {
    fn_802AB30C(pObj);
    u8* pGol = *(u8**)(lbl_804BF890 + 0x6B4);
    u8* pMgr = *(u8**)(lbl_804BF8D0 + 0x334);
    if (fn_802AB2F4(pObj) != 0) {
        f32 dist = PSVECSquareDistance((const Vec*)(pMgr + 0x54), *(const Vec**)(pGol + 0x4C));
        f32 len = nw4r::math::FSqrt(dist);
        f32 x = lbl_804C44C4 * len;
        f32 rounded = x >= 0.0f ? x + lbl_804C44C8 : x - lbl_804C44C8;
        s16 v = nw4r::math::F32ToS16(rounded);
        fn_802AAD34(lbl_804BF918, 0, (const char*)&lbl_8038E9C0[0x1C], v);
    }
    if (fn_802AB230(pObj, 0x78, 0) == 0) {
        if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
            fn_8028E2EC(lbl_804BF850, 0);
        }
        fn_802AC2A0(*(u32*)(lbl_804BF920 + 4) + 0x18);
    }
}


extern "C" void fn_802AB30C(void* pObj);
extern "C" int fn_802AB2F4(void* pObj);
extern "C" int fn_802AB230(void* pObj, int a, int b);
extern "C" int fn_802AB2D4(void* pObj);
extern "C" int fn_802AB2B8(void* pObj);
extern "C" int fn_802AB198(void* pObj, u32 arg, int b);
extern "C" void fn_802BABE8(void* pObj, int a, int b);
extern "C" void fn_8028ED90(void* pObj, void* q);
extern "C" void fn_802B51C4();
extern "C" void fn_8029E62C(u32 pObj, int arg);
extern "C" f32 fn_8029E760(void* pObj);
extern "C" void fn_802A2620(void* pObj);
extern "C" void fn_8029F0A0(void* pObj, int a, int b);
extern "C" void fn_802AC2A0(u32 value) __attribute__((never_inline));

extern "C" u8* lbl_804BF890;
extern "C" u8* lbl_804BF8D0;
extern "C" u8* lbl_804BF920;
extern "C" u8* lbl_804BF948;
extern "C" u8* lbl_804BF868;
extern "C" u8* lbl_804BF900;
extern "C" f32 lbl_804C44C4;
extern "C" f32 lbl_804C44C8;

//! Object called through the vtable slot at 0x28 (fabricated)
struct UnkGolVirtual {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
};

extern "C" void fn_802AB778(void* pObj) {
    fn_802AB30C(pObj);
    if (fn_802AB2D4(pObj) != 0) {
        fn_802AB2B8(pObj);
    }
    u8* pGol = *(u8**)(lbl_804BF890 + 0x6B4);
    u8* pMgr = *(u8**)(lbl_804BF8D0 + 0x334);
    if (fn_802AB230(pObj, 0x1E, 0) == 0) {
        fn_802AB2F4(pObj);
        if (fn_802AB230(pObj, 0x78, 0) == 0) {
            if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
                fn_802BABE8(lbl_804BF948, 2, 1);
                u8* q = *(u8**)(lbl_804BF948 + 0xBC);
                *(u32*)(q + 0x34) = 3;
                q[0x38] = 0;
                q[0x40] = 1;
                lbl_804BF868[0x6C] = 1;
                u8* p868 = lbl_804BF868;
                p868[0x88] = 1;
                fn_8028ED90(p868, q);
                fn_802B51C4();
                lbl_804BF8D0[0x344] = 1;
                u8* p = lbl_804BF8D0;
                fn_8029E62C(*(u32*)(p + 0x334), 0);
                p[0x33D] = 1;
                p = lbl_804BF8D0;
                fn_8029E62C(*(u32*)(p + 0x334), 0);
                p[0x33D] = 1;
            }
            if (fn_802AB2F4(pObj) != 0) {
                f32 x = lbl_804C44C4 * fn_8029E760(pMgr);
                s16 v = nw4r::math::F32ToS16(x >= 0.0f ? x + lbl_804C44C8 : x - lbl_804C44C8);
                (void)v;
                UnkGolVirtual* pVirt = ((UnkGolVirtual**)(lbl_804BF900 + 0xC))[*(u32*)(lbl_804BF900 + 0x1C)];
                pVirt->v28();
                fn_802A2620(lbl_804BF8D0);
            }
            if (fn_802AB198(pObj, pGol[0x5C] == 0, 0) == 0) {
                u8 local = pGol[0x5C];
                if (fn_802AB2F4(pObj) != 0) {
                    s32 m = *(s32*)(pGol + 0x98);
                    if (m == 2 && *(s32*)(pGol + 0x9C) / 4 > 0x78) {
                        local = 0;
                    }
                    if (m == 3 && *(s32*)(pGol + 0x9C) / 4 > 0x78) {
                        local = 0;
                    }
                    if (m == 1 && *(s32*)(pGol + 0x9C) / 4 > 0x5A) {
                        local = 0;
                    }
                }
                if (fn_802AB198(pObj, local, 0) == 0) {
                    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
                        fn_802BABE8(lbl_804BF948, 2, 0);
                        fn_8029F0A0(pMgr, 0, 0);
                    }
                    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
                        if (*(s32*)(pGol + 0x98) != 0) {
                            fn_802AC2A0(*(u32*)(lbl_804BF920 + 4) + 0x54);
                        } else if (*(s32*)(pMgr + 0x24) == 2) {
                            fn_802AC2A0(*(u32*)(lbl_804BF920 + 4) + 0x2C);
                        } else {
                            fn_802AC2A0(*(u32*)(lbl_804BF920 + 4) + 0x40);
                        }
                    }
                }
            }
        }
    }
}
