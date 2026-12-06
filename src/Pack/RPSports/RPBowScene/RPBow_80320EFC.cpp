#include <Pack/RPSports/RPBowScene/bowling.h>

#include <string.h>

// Declarations of functions defined in other units
extern "C" void fn_8031EB18(u32 id);
extern "C" void fn_80347A2C(u32 id);
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(void* pHandle, int freeFlag);
extern "C" void __dt__Q23EGG8DisposerFv(void* pObj, int freeFlag);
extern "C" void List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(void* pList, void* pObj);
extern "C" void __dl__FPv(void* pMem);
extern "C" void __destroy_arr(void* pArray, void* pDtor, int count, int size);

// Extern Data
extern "C" u8 __vt__19RPSndAudioActorBase[];
extern "C" u8 sActorList__19RPSndAudioActorBase[];

/**
 * @brief Destroys and optionally frees the specified sound actor
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80323680(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                if ((u8*)pObj + 0x3C != NULL) {
                    *(u32*)((u8*)pObj + 0x40) = 0;
                    *(u32*)((u8*)pObj + 0x44) = 0;
                    __destroy_arr((u8*)pObj + 0x48, (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4,
                                  8);
                }

                if (pObj != NULL) {
                    *(void**)pObj = __vt__19RPSndAudioActorBase;
                    List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(
                        sActorList__19RPSndAudioActorBase, pObj);
                    __dt__Q23EGG8DisposerFv(pObj, 0);
                }
            }
        }

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Object holding the table fn_80321FB0 interpolates
 */
struct Unk804BF9A8 {
    u8 pad_00[0x4];  // offset 0x0, size 0x4
    f32* pTable;     // offset 0x4, size 0x4
};

// Declarations of data defined in other units
extern "C" Unk804BF9A8* lbl_804BF9A8;
extern "C" s32 lbl_804C5DC8;

/**
 * @brief Object operated on by this unit
 */
struct Unk80320EFC {
    // total size: 0x528
    u8 pad_00[0x4B4];       // offset 0x0, size 0x4B4
    f32 field_0x4B4;        // offset 0x4B4, size 0x4
    f32 field_0x4B8;        // offset 0x4B8, size 0x4
    f32 field_0x4BC;        // offset 0x4BC, size 0x4
    f32 field_0x4C0;        // offset 0x4C0, size 0x4
    f32 field_0x4C4;        // offset 0x4C4, size 0x4
    f32 field_0x4C8;        // offset 0x4C8, size 0x4
    f32 field_0x4CC;        // offset 0x4CC, size 0x4
    f32 field_0x4D0;        // offset 0x4D0, size 0x4
    u8 pad_4D4[0x14];       // offset 0x4D4, size 0x14
    u8 unk_0x4E8[0x30];     // offset 0x4E8, size 0x30
    u32 field_0x518;        // offset 0x518, size 0x4
    u32 field_0x51C;        // offset 0x51C, size 0x4
    u32 field_0x520;        // offset 0x520, size 0x4
    u32 field_0x524;        // offset 0x524, size 0x4
};

/**
 * @brief Object tested against the bounds handled by this unit
 */
struct UnkBBox {
    // total size: 0x10
    f32 field_0x00;         // offset 0x0, size 0x4
    u8 pad_04[0x4];         // offset 0x4, size 0x4
    f32 field_0x08;         // offset 0x8, size 0x4
};

/**
 * @brief Bounds used by the test of this unit
 */
struct UnkBBoxBounds {
    // total size: 0x5C
    u8 pad_00[0x10];        // offset 0x0, size 0x10
    f32 field_0x10;         // offset 0x10, size 0x4
    u8 pad_14[0x38];        // offset 0x14, size 0x38
    f32 field_0x4C;         // offset 0x4C, size 0x4
    f32 field_0x50;         // offset 0x50, size 0x4
    f32 field_0x54;         // offset 0x54, size 0x4
    f32 field_0x58;         // offset 0x58, size 0x4
};

extern "C" void fn_80320EFC() {}

/**
 * @brief Interpolates the table of this object at the given position
 *
 * @param a Row selector
 * @param b Position inside the row
 * @return Interpolated value
 */
extern "C" f32 fn_80321FB0(f32 a, f32 b) {
    f32 t = a - 1.0f;
    s32 idx = (s32)t;

    if (idx >= 14) {
        idx = 14;
    }

    f32 frac = t - (f32)idx;

    if (idx < 0) {
        idx = 0;
        frac = 0.0f;
    }

    s32 n = lbl_804C5DC8;
    f32 values[32];

    if (n > 0) {
        f32* pLoBase = lbl_804BF9A8->pTable;
        f32* pHiBase = lbl_804BF9A8->pTable;

        for (s32 i = 0; i < n; i++) {
            s32 i0 = idx < 6 ? idx : 6;
            s32 i1 = idx + 1 < 6 ? idx + 1 : 6;

            f32 lo = pLoBase[i0 + 0x5ED];
            f32 hi = pHiBase[i1 + 0x5ED];

            if (lo < 0.0f) {
                lo = 0.0f;
            }

            if (hi < 0.0f) {
                hi = 0.0f;
            }

            values[i] = frac * (hi - lo) + lo;
            pLoBase += 16;
            pHiBase += 16;
        }
    }

    s32 j = (s32)b;
    f32 frac2 = b - (f32)j;

    if (j < 0) {
        j = 0;
    }

    if (j >= n - 1) {
        return values[n - 1];
    }

    return frac2 * (values[j + 1] - values[j]) + values[j];
}

extern "C" void fn_8032212C() {}

extern "C" void fn_80322B68() {}

extern "C" void fn_80323228() {}

/**
 * @brief Maps an angle to a value between the two ranges of this object
 *
 * @param pObj Unknown object
 * @param angle Angle in radians
 * @return Mapped value
 */
extern "C" f32 fn_80321F0C(Unk80320EFC* pObj, f32 angle) {
    f32 deg = 180.0f * angle / 3.14159f;

    f32 t;

    if (deg < 0.0f) {
        t = (deg - pObj->field_0x4B4) / (pObj->field_0x4B8 - pObj->field_0x4B4);

        if (t < 0.0f) {
            t = 0.0f;
        }

        if (t > 1.0f) {
            t = 1.0f;
        }

        return pObj->field_0x4BC + t * (pObj->field_0x4C0 - pObj->field_0x4BC);
    }

    t = (deg - pObj->field_0x4C4) / (pObj->field_0x4C8 - pObj->field_0x4C4);

    if (t < 0.0f) {
        t = 0.0f;
    }

    if (t > 1.0f) {
        t = 1.0f;
    }

    return pObj->field_0x4CC + t * (pObj->field_0x4D0 - pObj->field_0x4CC);
}

/**
 * @brief Checks the state of the object handled by this unit
 *
 * @param pObj Unknown object
 * @return Whether the state is the expected one
 */
extern "C" u32 fn_80322114(Unk80320EFC* pObj) {
    return *(u32*)(*(u8**)((u8*)pObj + 0x518) + 0x78) == 2;
}

/**
 * @brief Retests this object against its bounds
 *
 * @param pObj Unknown object
 * @param a First parameter
 * @param b Second parameter
 * @param c Third parameter
 * @param d Fourth parameter
 * @param e Fifth parameter
 * @param value Value applied to the rates of this object
 */
extern "C" void fn_803231A4(Unk80320EFC* pObj, u32 a, u32 b, u32 c, u32 d, u8 e,
                            f32 value) {
    pObj->field_0x524 = a;
    pObj->field_0x518 = b;

    pObj->field_0x51C = c;
    pObj->field_0x520 = d;

    memset(pObj->unk_0x4E8, 0, sizeof(pObj->unk_0x4E8));

    ((u8*)pObj)[0x4FE] = e;

    fn_8031EB18(pObj->field_0x518);

    *(f32*)((u8*)pObj + 0x500) = value;
    *(f32*)((u8*)pObj + 0x4F0) = value;
    *(u32*)((u8*)pObj + 0x510) = 1000;

    fn_80347A2C(pObj->field_0x524);
}

/**
 * @brief Tests the specified objects against each other
 *
 * @param unused Unused
 * @param pBox Unknown object
 * @param pBounds Unknown object
 * @return Whether the two objects are apart
 */
extern "C" u32 fn_80323734(u32 unused, const UnkBBox* pBox,
                           const UnkBBoxBounds* pBounds) {
    (void)unused;

    if (pBox->field_0x08 < pBounds->field_0x10) {
        return 0;
    }

    if (pBox->field_0x00 > pBounds->field_0x4C && pBox->field_0x00 < pBounds->field_0x50 &&
        pBox->field_0x08 > pBounds->field_0x54 && pBox->field_0x08 < pBounds->field_0x58) {
        return 0;
    }

    return 1;
}
