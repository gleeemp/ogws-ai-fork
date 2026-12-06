#include <Pack/types_pack.h>

// Extern Functions
extern "C" void PSVECMag();
extern "C" void PSMTXRotRad(void* pMtx, int axis, f32 rad);
extern "C" void PSMTXMultVec(void* pMtx, void* pVec, void* pOut);
extern "C" void PSMTXIdentity(void* pMtx);
extern "C" void MTX34Normalize__12RPUtlDohMathFPQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34Q212RPUtlDohMath9AxisOrder(
    void* pMtx, const void* pSrc, int order);
extern "C" f32 FrSqrt__Q24nw4r4mathFf(f32 x);
extern "C" void fn_801BAF60(void* pObj, f32 x, f32 y, f32 z);
extern "C" void* getNthController__Q23EGG17CoreControllerMgrFi(int index);
extern "C" void* getCoreStatus__Q23EGG14CoreControllerFi(void* pCtrl, int index);
extern "C" void startPatternRumble__Q23EGG14CoreControllerFPCcib(void* pCtrl, const char* pPattern, int arg2, bool arg3);
extern "C" int fn_802D98BC(void* pObj, int arg1);
extern "C" int fn_80304990(void* pObj, u8 arg1);
extern "C" void fn_80310058(void* pObj);
extern "C" void fn_80310068(void* pObj);
extern "C" void fn_80310078(void* pObj);
extern "C" void fn_80310350(void* pObj);
extern "C" void fn_80310E40(void* pObj);
extern "C" void fn_80310FA8(void* pObj);
extern "C" void* fn_802C9A24(void* pObj, int arg1, int arg2, u8 arg3);
extern "C" void* fn_80311040(void* pObj, void* pOwner);
extern "C" int fn_801F93FC(void* pObj);
extern "C" int fn_801F93C4(void* pObj, int arg1);
extern "C" void fn_802F59A0(f32 value) __attribute__((never_inline));
extern "C" void fn_802F5A30(s32 count);

// Extern Data
extern "C" u8* lbl_804BF740;
extern "C" u8* lbl_804BF958;
extern "C" u8* sInstance__Q23EGG17CoreControllerMgr;
extern "C" f32 lbl_804C5370;
extern "C" f32 lbl_804C5374;
extern "C" f64 lbl_804C5378;
extern "C" f32 lbl_804C5380;
extern "C" f32 lbl_804C5384;
extern "C" f64 lbl_804C5388;
extern "C" u32 lbl_804C5390;
extern "C" f32 lbl_804C5398;
extern "C" f32 lbl_804C539C;
extern "C" f32 lbl_804C53A0;
extern "C" f32 lbl_804C53A4;
extern "C" f32 lbl_804C53A8;
extern "C" f32 lbl_804C53AC;
extern "C" f32 lbl_804C53B0;
extern "C" f32 lbl_804C53B4;
extern "C" f32 lbl_804C53B8;
extern "C" f32 lbl_804C53BC;
extern "C" f32 lbl_804C53C0;
extern "C" f32 lbl_804C53C4;
extern "C" f32 lbl_804C53C8;
extern "C" f32 lbl_804C539C;
extern "C" f32 VEC3_ZERO__12RPUtlDohMath[];
extern "C" f32 AXIS_ZN__12RPUtlDohMath[];
extern "C" f32 AXIS_YP__12RPUtlDohMath[];
extern "C" f32 AXIS_YN__12RPUtlDohMath[];
extern "C" u8 lbl_80390D48[];
extern "C" u8 lbl_80390D54[];
extern "C" u8* lbl_80390D60[];
extern "C" u8 lbl_80390D74[];
extern "C" u8 lbl_803C9878[];

extern "C" u32 lbl_804BDC28;
extern "C" f32 lbl_804BDC2C;
extern "C" f32 lbl_804BDC30;
extern "C" f32 lbl_804BDC34;
extern "C" f32 __float_nan;

/**
 * @brief Updates the gauge animation state
 *
 * @param pObj Object
 */
extern "C" void fn_802F5818(u8* pObj) {
    u8* pMgr = lbl_804BF958;

    if (*(u32*)(*(u8**)(pMgr + 0xB0) + 0x1C) == 1) {
        return;
    }

    f32 value = lbl_804C5370;
    switch (*(u32*)(pObj + 0xC)) {
    case 0:
        *(f32*)(pObj + 0x8) = value;
        *(f32*)(pObj + 0x4) = value;
        break;
    case 1: {
        s16 max = *(s16*)(pObj + 0x14);
        if (max < 0) {
            break;
        }
        u16 count = *(u16*)(pObj + 0x10) + 1;
        *(u16*)(pObj + 0x10) = count;
        if ((s16)count < max) {
            break;
        }
        *(u16*)(pObj + 0x10) = 0;
        *(u32*)(pObj + 0xC) = 3;
        break;
    }
    case 2: {
        u16 max = *(u16*)(pObj + 0x12);
        u16 count = *(u16*)(pObj + 0x10) + 1;
        if (max == 0 || (u16)(count) >= max) {
            *(u16*)(pObj + 0x10) = 0;
            *(u32*)(pObj + 0xC) = 1;
        } else {
            *(u16*)(pObj + 0x10) = count;
            value = (f32)count / (f32)max;
        }
        break;
    }
    case 3: {
        u16 max = *(u16*)(pObj + 0x16);
        u16 count = *(u16*)(pObj + 0x10) + 1;
        if (max == 0 || (u16)(count) >= max) {
            *(u16*)(pObj + 0x10) = 0;
            *(u32*)(pObj + 0xC) = 0;
            value = lbl_804C5374;
        } else {
            *(u16*)(pObj + 0x10) = count;
            value = lbl_804C5370 - (f32)count / (f32)max;
        }
        break;
    }
    }

    *(f32*)(pObj + 0x0) = *(f32*)(pObj + 0x4) * (lbl_804C5370 - value) + *(f32*)(pObj + 0x8) * value;
    fn_802F59A0(*(f32*)(pObj + 0x0));
}

/**
 * @brief Stores a scale value
 *
 * @param value Scale value
 */
extern "C" void fn_802F59A0(f32 value) {
    f32 recip;
    lbl_804BDC30 = value;
    if (value > lbl_804C5384) {
        f32 d = (f32)(f64)value;
        f32 one = lbl_804C5370;
        recip = one / d;
    } else {
        recip = lbl_804C5380;
    }
    lbl_804BDC34 = recip;
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 */
extern "C" void fn_802F59CC(u8* pObj) {
    f32 one = lbl_804C5370;
    *(f32*)pObj = one;
    void (*pfn)(s32) = fn_802F5A30;
    pfn(8);
    f32 value = *(f32*)pObj;
    one = lbl_804C5370;
    *(u32*)(pObj + 0xC) = 2;
    *(u16*)(pObj + 0x10) = 0;
    *(f32*)(pObj + 0x4) = value;
    *(f32*)(pObj + 0x8) = one;
    *(u16*)(pObj + 0x12) = 0;
    *(u16*)(pObj + 0x14) = 0;
    *(u16*)(pObj + 0x16) = 0;
}

/**
 * @brief Sets the frame count and its reciprocal
 *
 * @param count Frame count
 */
extern "C" void fn_802F5A30(s32 count) {
    lbl_804BDC28 = count;
    lbl_804BDC2C = lbl_804C5370 / (f32)count;
}

/**
 * @brief Unused
 */
extern "C" void fn_802F5A68() {}

/**
 * @brief Forwards to the scene's sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802F5A6C(u8* pObj) {
    fn_80310058(*(u8**)(pObj + 0xB0));
}

/**
 * @brief Forwards to the scene's sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802F5A74(u8* pObj) {
    fn_80310068(*(u8**)(pObj + 0xB0));
}

/**
 * @brief Gets the current controller index
 *
 * @param pObj Object
 */
extern "C" s32 fn_802F5A7C(u8* pObj) {
    s32 index;

    if (*(u32*)(pObj + 0x14) == 0) {
        u8* pCtrl = *(u8**)(pObj + 0x10);
        if (*(u16*)(pCtrl + 0x1E) & 0x20) {
            index = fn_801F93FC(lbl_804BF740);
        } else {
            index = *(u8*)(pCtrl + 0x18);
        }
    } else {
        index = -1;
    }

    return index;
}

/**
 * @brief Gets the current controller index
 *
 * @param pObj Object
 */
extern "C" s32 fn_802F5AB0(u8* pObj) {
    s32 index;

    if (*(u32*)(pObj + 0x14) != 0) {
        return -1;
    }

    if (*(u32*)(pObj + 0x14) == 0) {
        u8* pCtrl = *(u8**)(pObj + 0x10);
        if (*(u16*)(pCtrl + 0x1E) & 0x20) {
            index = fn_801F93FC(lbl_804BF740);
        } else {
            index = *(u8*)(pCtrl + 0x18);
        }
    } else {
        index = -1;
    }

    return (s8)fn_801F93C4(lbl_804BF740, index);
}

/**
 * @brief Updates the strike zone display
 *
 * @param pObj Object
 */
extern "C" void fn_802F5B1C(u8* pObj) {
    f32 vec[3];
    f32 vec2[3];

    vec2[0] = VEC3_ZERO__12RPUtlDohMath[0];
    vec2[1] = VEC3_ZERO__12RPUtlDohMath[1];
    vec2[2] = VEC3_ZERO__12RPUtlDohMath[2];

    *(f32*)(pObj + 0xA4) = VEC3_ZERO__12RPUtlDohMath[0];
    *(f32*)(pObj + 0xA8) = VEC3_ZERO__12RPUtlDohMath[1];
    *(f32*)(pObj + 0xAC) = VEC3_ZERO__12RPUtlDohMath[2];

    vec[0] = *(f32*)(pObj + 0x84) - *(f32*)(pObj + 0x90);
    vec[1] = *(f32*)(pObj + 0x88) - *(f32*)(pObj + 0x94);
    vec[2] = *(f32*)(pObj + 0x8C) - *(f32*)(pObj + 0x98);
    PSVECMag();
}

/**
 * @brief Updates the boxing scene
 *
 * @param pObj Object
 */
extern "C" void fn_802F5D84(u8* pObj) __attribute__((never_inline));
extern "C" void fn_802F5D84(u8* pObj) {
    int index = fn_802F5A7C(pObj);

    if (index == -1) {
        return;
    }

    u8* pCtrl = (u8*)getNthController__Q23EGG17CoreControllerMgrFi(index);
    fn_802F5B1C(pObj);
}

/**
 * @brief Starts controller rumble patterns
 *
 * @param pObj Object
 */
extern "C" void fn_802F65E8(u8* pObj) {
    int index = fn_802F5A7C(pObj);
    int i;

    if (index == -1) {
        return;
    }

    u8* pCtrl = (u8*)getNthController__Q23EGG17CoreControllerMgrFi(index);
    for (i = 0; i < 2; i++) {
        u8* pPlayer = *(u8**)(pObj + 0x10) + i * 4;
        u8* pStatus = *(u8**)(pPlayer + 0xE8);
        if (*(u32*)(pStatus + 0x680) & 0x40) {
            if (*(u32*)(pStatus + 0x3E0) == 1 || *(u32*)(pStatus + 0x3E0) == 8) {
                startPatternRumble__Q23EGG14CoreControllerFPCcib(pCtrl, (const char*)(lbl_80390D74 + 0x5A), 0, false);
            } else if (*(u32*)(pStatus + 0x3E0) == 7) {
                startPatternRumble__Q23EGG14CoreControllerFPCcib(pCtrl, (const char*)(lbl_80390D74 + 0x61), 0, false);
            } else {
                startPatternRumble__Q23EGG14CoreControllerFPCcib(
                    pCtrl, (const char*)lbl_80390D60[*(u32*)(pStatus + 0x3E4)], 0, false);
            }
        }
    }

    if (fn_802D98BC(*(u8**)(pObj + 0x10), 0x23)) {
        startPatternRumble__Q23EGG14CoreControllerFPCcib(pCtrl, (const char*)(lbl_80390D74 + 0x6F), 0, false);
    }
}

/**
 * @brief Updates the scene and copies its state to the layout
 *
 * @param pObj Object
 */
extern "C" void fn_802F678C(u8* pObj) {
    if (*(s32*)(*(u8**)(pObj + 0x10) + 0x14) == 2) {
        if (*(s32*)(*(u8**)(pObj + 0x10) + 0x50) == 0xA) {
            *(u32*)(pObj + 0x14) = 2;
        } else {
            *(u32*)(pObj + 0x14) = 3;
        }
    }

    *(u32*)(pObj + 0x54) = *(u32*)(pObj + 0x24);
    *(u32*)(pObj + 0x58) = *(u32*)(pObj + 0x28);
    *(u32*)(pObj + 0x5C) = *(u32*)(pObj + 0x2C);
    *(u32*)(pObj + 0x60) = *(u32*)(pObj + 0x30);
    *(u8*)(pObj + 0x64) = *(u8*)(pObj + 0x34);
    *(f32*)(pObj + 0x68) = *(f32*)(pObj + 0x38);

    f32 c = lbl_804C539C;
    f32 d = lbl_804C53A4;
    *(f32*)(pObj + 0x24) = c;
    *(f32*)(pObj + 0x28) = d;
    *(f32*)(pObj + 0x2C) = c;
    *(u32*)(pObj + 0x30) = 0;
    *(f32*)(pObj + 0x38) = c;
    *(u8*)(pObj + 0x34) = 0;

    *(u32*)(pObj + 0x6C) = *(u32*)(pObj + 0x3C);
    *(u32*)(pObj + 0x70) = *(u32*)(pObj + 0x40);
    *(u32*)(pObj + 0x74) = *(u32*)(pObj + 0x44);
    *(u32*)(pObj + 0x78) = *(u32*)(pObj + 0x48);
    *(u8*)(pObj + 0x7C) = *(u8*)(pObj + 0x4C);
    *(f32*)(pObj + 0x80) = *(f32*)(pObj + 0x50);

    *(f32*)(pObj + 0x3C) = c;
    *(f32*)(pObj + 0x40) = d;
    *(f32*)(pObj + 0x44) = c;
    *(u32*)(pObj + 0x48) = 0;
    *(f32*)(pObj + 0x50) = c;
    *(u8*)(pObj + 0x4C) = 0;

    switch (*(s32*)(pObj + 0x14)) {
    case 0:
        fn_802F5D84(pObj);
        break;
    case 1:
        fn_80310350(*(u8**)(pObj + 0xB0));
        break;
    case 2:
        fn_80310078(*(u8**)(pObj + 0xB0));
        break;
    default:
        break;
    }

    u8* pDst = *(u8**)(pObj + 0x10);
    *(u32*)(pDst + 0x20) = *(u32*)(pObj + 0x24);
    *(u32*)(pDst + 0x24) = *(u32*)(pObj + 0x28);
    *(u32*)(pDst + 0x28) = *(u32*)(pObj + 0x2C);
    *(u32*)(pDst + 0x2C) = *(u32*)(pObj + 0x30);
    *(u8*)(pDst + 0x30) = *(u8*)(pObj + 0x34);
    *(f32*)(pDst + 0x34) = *(f32*)(pObj + 0x38);
    *(u32*)(pDst + 0x38) = *(u32*)(pObj + 0x3C);
    *(u32*)(pDst + 0x3C) = *(u32*)(pObj + 0x40);
    *(u32*)(pDst + 0x40) = *(u32*)(pObj + 0x44);
    *(u32*)(pDst + 0x44) = *(u32*)(pObj + 0x48);
    *(u8*)(pDst + 0x48) = *(u8*)(pObj + 0x4C);
    *(f32*)(pDst + 0x4C) = *(f32*)(pObj + 0x50);
}

/**
 * @brief Updates the boxing scene state
 *
 * @param pObj Object
 */
extern "C" void fn_802F6928(u8* pObj) {
    s16 id = (s16)fn_80304990(*(u8**)(*(u8**)(lbl_804BF958 + 0x9C) + 0x438),
                             *(u8*)(*(u8**)(*(u8**)(pObj + 0x10) + 0xB8) + 0x28));

    if (id != -1) {
        *(u16*)(*(u8**)(pObj + 0xB0) + 0x88) = id;
    } else {
        *(u16*)(*(u8**)(pObj + 0xB0) + 0x88) = 0xC;
    }
    *(f32*)(*(u8**)(pObj + 0xB0) + 0x8C) = *(f32*)(*(u8**)(*(u8**)(lbl_804BF958 + 0x9C) + 0x438) + 0x80);

    *(u16*)(pObj + 0x20) = 0;
    *(f32*)(pObj + 0xA4) = VEC3_ZERO__12RPUtlDohMath[0];
    *(f32*)(pObj + 0xA8) = VEC3_ZERO__12RPUtlDohMath[1];
    *(f32*)(pObj + 0xAC) = VEC3_ZERO__12RPUtlDohMath[2];
    fn_80310E40(*(u8**)(pObj + 0xB0));
}

/**
 * @brief Initializes the boxing scene
 *
 * @param pObj Object
 */
extern "C" void fn_802F69F0(u8* pObj) {
    u8* p = pObj;
    int i;

    for (i = 0; i < 2; i++) {
        void** vt = *(void***)(*(u8**)(p + 0x18) + 0x40);
        ((void (*)(void*))vt[0xC / 4])(*(u8**)(p + 0x18));
        vt = *(void***)(*(u8**)(p + 0x18) + 0x40);
        ((void (*)(void*))vt[0x14 / 4])(*(u8**)(p + 0x18));
        *(u32*)(p + 0xB4) = 0;
        *(f32*)(p + 0x24) = lbl_804C539C;
        *(f32*)(p + 0x28) = lbl_804C53A8;
        *(f32*)(p + 0x2C) = lbl_804C539C;
        *(u32*)(p + 0x30) = 0;
        *(f32*)(p + 0x38) = lbl_804C539C;
        *(u8*)(p + 0x34) = 0;
        *(u32*)(p + 0x54) = *(u32*)(p + 0x24);
        *(u32*)(p + 0x58) = *(u32*)(p + 0x28);
        *(u32*)(p + 0x5C) = *(u32*)(p + 0x2C);
        *(u32*)(p + 0x60) = *(u32*)(p + 0x30);
        *(u8*)(p + 0x64) = *(u8*)(p + 0x34);
        *(f32*)(p + 0x68) = *(f32*)(p + 0x38);
        *(f32*)(p + 0x84) = lbl_804C539C;
        *(f32*)(p + 0x88) = lbl_804C53A8;
        *(f32*)(p + 0x8C) = lbl_804C539C;
        *(f32*)(p + 0x9C) = lbl_804C53A4;
        p += 4;
    }

    *(u32*)(pObj + 0x14) = 0;
    if (*(u8*)(*(u8**)(pObj + 0x10) + 0x1C) == 0) {
        if (*(u32*)(*(u8**)(pObj + 0x10) + 0x14) == 2) {
            *(u32*)(pObj + 0x14) = 3;
        } else {
            *(u32*)(pObj + 0x14) = 1;
        }
    }

    fn_80310FA8(*(u8**)(pObj + 0xB0));
    s16 id = (s16)fn_80304990(*(u8**)(*(u8**)(lbl_804BF958 + 0x9C) + 0x438),
                             *(u8*)(*(u8**)(*(u8**)(pObj + 0x10) + 0xB8) + 0x28));
    if (id != -1) {
        *(u16*)(*(u8**)(pObj + 0xB0) + 0x88) = id;
    } else {
        *(u16*)(*(u8**)(pObj + 0xB0) + 0x88) = 0xC;
    }
    *(f32*)(*(u8**)(pObj + 0xB0) + 0x8C) = *(f32*)(*(u8**)(*(u8**)(lbl_804BF958 + 0x9C) + 0x438) + 0x80);

    *(u16*)(pObj + 0x20) = 0;
    *(f32*)(pObj + 0xA4) = VEC3_ZERO__12RPUtlDohMath[0];
    *(f32*)(pObj + 0xA8) = VEC3_ZERO__12RPUtlDohMath[1];
    *(f32*)(pObj + 0xAC) = VEC3_ZERO__12RPUtlDohMath[2];
    fn_80310E40(*(u8**)(pObj + 0xB0));
}

/**
 * @brief Destroys an object and optionally frees it
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" u8* fn_802F6BE0(u8* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }

    return pObj;
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 * @param pOwner Owner object
 */
extern "C" u8* fn_802F6C20(u8* pObj, void* pOwner) {
    *(void**)(pObj + 0x10) = pOwner;
    *(u8**)(pObj + 0xC) = lbl_803C9878;
    *(u32*)(pObj + 0x14) = 0;

    for (int i = 0; i < 2; i++) {
        u8* pItem = (u8*)::operator new(0xA4);
        if (pItem != NULL) {
            pItem = (u8*)fn_802C9A24(pItem, 7, 0x190, i);
        }
        *(u8**)(pObj + 0x18 + i * 4) = pItem;
    }

    u8* pSound = (u8*)::operator new(0x14C);
    if (pSound != NULL) {
        pSound = (u8*)fn_80311040(pSound, pObj);
    }
    *(u8**)(pObj + 0xB0) = pSound;

    return pObj;
}

/**
 * @brief Always returns true
 */
extern "C" u32 fn_802F6CD0() {
    return 1;
}
