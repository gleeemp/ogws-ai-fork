#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysEffectBase.h>

/**
 * @brief Screen ratio pair
 */
struct RPGolPowerBarRatio {
    f32 width;  // at 0x0
    f32 height; // at 0x4
};

/**
 * @brief Golf power bar screen object
 *
 * Field offsets come from the retail binary; only the members this unit
 * touches are named.
 */
struct RPGolPowerBar {
    u8 _00[0x04];       // at 0x0
    f32 field_0x04;     // at 0x4
    f32 field_0x08;     // at 0x8
    f32 field_0x0C;     // at 0xC
    f32 field_0x10;     // at 0x10
    f32 field_0x14;     // at 0x14
    f32 field_0x18;     // at 0x18
    f32 field_0x1C;     // at 0x1C
    f32 field_0x20;     // at 0x20
    f32 field_0x24;     // at 0x24
    f32 field_0x28;     // at 0x28
    f32 field_0x2C;     // at 0x2C
    f32 field_0x30;     // at 0x30
    f32 field_0x34;     // at 0x34
    f32 field_0x38;     // at 0x38
    f32 field_0x3C;     // at 0x3C
    u8 field_0x40;      // at 0x40
    f32 field_0x44;     // at 0x44
    f32 field_0x48;     // at 0x48
    f32 field_0x4C;     // at 0x4C
    f32 field_0x50;     // at 0x50
    f32 field_0x54;     // at 0x54
    f32 field_0x58;     // at 0x58
    f32 field_0x5C;     // at 0x5C
    f32 field_0x60;     // at 0x60
    u8 _64[0x04];       // at 0x64
    f32 field_0x68;     // at 0x68
    f32 field_0x6C;     // at 0x6C
    f32 field_0x70;     // at 0x70
    f32 field_0x74;     // at 0x74
    f32 field_0x78;     // at 0x78
    f32 field_0x7C;     // at 0x7C
    f32 field_0x80;     // at 0x80
    f32 field_0x84;     // at 0x84
    f32 field_0x88;     // at 0x88
    u32 field_0x8C;     // at 0x8C
    u32 field_0x90;     // at 0x90
    u32 field_0x94;     // at 0x94
    f32 field_0x98;     // at 0x98
    f32 (*mpPairs)[2]; // at 0x9C (array of 8-byte pairs)
    u32 field_0xA0;     // at 0xA0 (array length)
    u32 field_0xA4;     // at 0xA4
    u8 field_0xA8;      // at 0xA8
    u8 _A9[0x03];       // at 0xA9
    f32 field_0xAC;     // at 0xAC
    f32 field_0xB0;     // at 0xB0
    f32 field_0xB4;     // at 0xB4
    f32 field_0xB8;     // at 0xB8
    f32 field_0xBC;     // at 0xBC
    f32 field_0xC0;     // at 0xC0
    f32 field_0xC4;     // at 0xC4
    f32 field_0xC8;     // at 0xC8
    f32 field_0xCC;     // at 0xCC
    f32 field_0xD0;     // at 0xD0
    f32 field_0xD4;     // at 0xD4
    f32 field_0xD8;     // at 0xD8
    f32 field_0xDC;     // at 0xDC
    f32 field_0xE0;     // at 0xE0
    f32 field_0xE4;     // at 0xE4
    f32 field_0xE8;     // at 0xE8
    f32 field_0xEC;     // at 0xEC
    f32 field_0xF0;     // at 0xF0
    f32 field_0xF4;     // at 0xF4
    f32 field_0xF8;     // at 0xF8
    f32 field_0xFC;     // at 0xFC
    f32 field_0x100;    // at 0x100
    f32 field_0x104;    // at 0x104
    u8 _108[0x80];      // at 0x108
    u32 field_0x188;    // at 0x188
    s32 field_0x18C;    // at 0x18C
    u8 field_0x190;     // at 0x190
    u8 _191[0x03];      // at 0x191
    f32 field_0x194;    // at 0x194
    f32 field_0x198;    // at 0x198
    f32 field_0x19C;    // at 0x19C
    f32 field_0x1A0;    // at 0x1A0
    s32 field_0x1A4;    // at 0x1A4
    f32 field_0x1A8;    // at 0x1A8
    f32 field_0x1AC;    // at 0x1AC
    f32 field_0x1B0;    // at 0x1B0
    f32 field_0x1B4;    // at 0x1B4
    f32 field_0x1B8;    // at 0x1B8
    u32 field_0x1BC;    // at 0x1BC
};

/**
 * @brief Panel object reached through the static panel array
 *
 * The vtable pointer sits after the object data, at 0x68.
 */
class RPGolPowerBarPanel {
public:
    u8 _00[0x68];  // at 0x0

    virtual void v00();                        // at 0x8
    virtual void v01();                        // at 0xC
    virtual void v02();                        // at 0x10
    virtual void v03();                        // at 0x14
    virtual void v04();                        // at 0x18
    virtual void v05();                        // at 0x1C
    virtual void v06();                        // at 0x20
    virtual void v07();                        // at 0x24
    virtual void v08();                        // at 0x28
    virtual void v09();                        // at 0x2C
    virtual void v10();                        // at 0x30
    virtual void v11();                        // at 0x34
    virtual void v12();                        // at 0x38
    virtual void v13();                        // at 0x3C
    virtual void v14();                        // at 0x40
    virtual void v15();                        // at 0x44
    virtual void v16();                        // at 0x48
    virtual void v17();                        // at 0x4C
    virtual void v18();                        // at 0x50
    virtual void v54(f32 value, int a, int b);  // at 0x54
};

/**
 * @brief One entry of the static panel array
 */
struct RPGolPowerBarEntry {
    u8 _00[0x04];    // at 0x0
    u8* field_0x04;  // at 0x4
    u8 _08[0x48];    // at 0x8
};

/**
 * @brief Small dynamic array of screen ratio pairs
 */
struct RPGolPowerBarArray {
    RPGolPowerBarRatio* mpData; // at 0x0
    s32 mCount;                 // at 0x4
    s32 mIndex;                 // at 0x8
};

/**
 * @brief Power bar object that owns the screen ratio array
 */
struct RPGolPowerBarObject {
    void* mpVtable;           // at 0x0
    u8 _04[0x98];             // at 0x4
    RPGolPowerBarArray array; // at 0x9C
};

extern "C" {

extern u8 lbl_804A8DF8[];
extern u8 lbl_803C8108[];
extern u8 lbl_804A8E08[];
extern const char lbl_8038EE00[];

extern u8* lbl_804BF8D0;
extern u8* lbl_804BF900;
extern RPSysEffect* lbl_804BF930;
extern RPSysEffect* lbl_804BF934;
extern u8 lbl_804BF938;

extern const f32 lbl_804C4694;
extern const f32 lbl_804C4698;
extern const f32 lbl_804C46C4;
extern const f32 lbl_804C4724;
extern const f32 lbl_804C480C;

extern void fn_80290A48(void* pObj);
extern void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
extern void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
extern void __dl__FPv(void* pBlock);
extern f32 fn_802A7CD8(void* pObj, u16 arg, f32 value);
extern f32 fn_802A8110(void* pObj, u16 arg, f32 value);
extern void fn_80290AE4();
extern void __construct_array(void* pArray, void* pCtor, void* pDtor,
                              u32 elemSize, u32 count);
extern void __register_global_object(void* pObject, void* pDtor, void* pLink);
extern void* fn_802A0CA8(u8* pObj);
extern void setExAccParam__19RPSysCoreControllerFiff(void* pController,
                                                   int idx, f32 threshold,
                                                   f32 rate);
extern void fn_802B4A14(RPGolPowerBar* pPowerBar);
extern void fn_802B499C(RPGolPowerBar* pPowerBar);
extern void fn_802B4BAC(RPGolPowerBar* pPowerBar);
extern RPGolPowerBarArray* fn_802B4D90(RPGolPowerBarArray* pArray, s32 count);

extern void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                          u32 count);
extern void* __nwa__FUl(u32 size);
extern void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                  u32 elemSize, u32 count);
extern void __ct__Q33EGG6Screen11TVModeRatioFv(RPGolPowerBarRatio* pRatio);

} // extern "C"

/**
 * @brief Tests whether the power bar is in its swing state
 */
extern "C" u32 fn_802B1A0C(RPGolPowerBar* pPowerBar) {
    u32 result = 0;

    if (pPowerBar->field_0x1A4 == 3 && pPowerBar->field_0x18C > 0x46) {
        result = 1;
    }

    return result;
}

/**
 * @brief Advances the power bar state
 */
extern "C" void fn_802B1A34(RPGolPowerBar* pPowerBar) {
    switch (pPowerBar->field_0x1A4) {
    case 0:
        fn_802B4A14(pPowerBar);
        fn_802B499C(pPowerBar);
        break;
    case 1:
    case 2:
    case 3: {
        f32 value = pPowerBar->field_0x0C;
        pPowerBar->field_0x1A4 = 3;
        pPowerBar->field_0x18C = 0x46;
        pPowerBar->field_0x10 = value;
        break;
    }
    case 4:
        break;
    }
}

/**
 * @brief Releases both power bar panels
 */
extern "C" void fn_802B23C8() {
    lbl_804BF930->create();
    lbl_804BF934->create();
}

/**
 * @brief Flags the power bar resources for release
 */
extern "C" void fn_802B23BC() {
    lbl_804BF938 = 1;
}

/**
 * @brief Resets the power bar to its initial values
 */
extern "C" void fn_802B4988(RPGolPowerBar* pPowerBar) {
    pPowerBar->field_0x40 = 1;
    pPowerBar->field_0x1B8 = lbl_804C4694;
}

/**
 * @brief Destroys the static array of power bar panels
 */
extern "C" void fn_802B4F10() {
    __destroy_arr(lbl_804A8E08, (void*)fn_80290AE4, 0x50, 8);
}

/**
 * @brief Kills and flushes both power bar effects
 */
extern "C" void fn_802B2350() {
    lbl_804BF930->forceKill();
    lbl_804BF934->forceKill();
    lbl_804BF930->update();
    lbl_804BF934->update();
}

/**
 * @brief Creates both power bar effects
 */
extern "C" void fn_802B25D0() {
    lbl_804BF930 = new RPSysEffect(lbl_8038EE00 + 0x8A, 2, 0);
    lbl_804BF934 = new RPSysEffect(lbl_8038EE00 + 0x9B, 2, 0);
}


/**
 * @brief Resets the power bar's gauge values
 */
extern "C" void fn_802B499C(RPGolPowerBar* pPowerBar) {
    pPowerBar->field_0x190 = 0;
    pPowerBar->field_0x1A0 = lbl_804C4694;
    pPowerBar->field_0x19C = lbl_804C4694;
    pPowerBar->field_0x1A8 = lbl_804C4694;
    pPowerBar->field_0x1BC = 0;
    pPowerBar->field_0x1AC = lbl_804C4694;
    pPowerBar->field_0x1B0 = lbl_804C4694;
    pPowerBar->field_0x1B4 = lbl_804C4694;
    pPowerBar->field_0x1B8 = lbl_804C4694;
    pPowerBar->field_0xEC = lbl_804C4694;
    pPowerBar->field_0xF0 = lbl_804C4694;
    pPowerBar->field_0xF4 = lbl_804C4694;
    pPowerBar->field_0x104 = lbl_804C4694;
    pPowerBar->field_0x188 = 0;
    pPowerBar->field_0x18C = 0;
    pPowerBar->field_0xFC = lbl_804C4694;
    pPowerBar->field_0x100 = lbl_804C4694;
    pPowerBar->field_0x14 = lbl_804C4698;
    pPowerBar->field_0xF8 = lbl_804C4694;
    pPowerBar->field_0x10 = lbl_804C4694;

    if (*(s32*)(lbl_804BF900 + 0x1C) != 3) {
        return;
    }

    pPowerBar->field_0x194 = lbl_804C4694;
    pPowerBar->field_0x198 = lbl_804C4694;
}

/**
 * @brief Sets the extended accelerometer parameters of every controller
 */
extern "C" void fn_802B4CB0() {
    for (int i = 0; i < 4; i++) {
        void* pController = fn_802A0CA8(lbl_804BF8D0 + i * 0xCC + 4);

        setExAccParam__19RPSysCoreControllerFiff(pController, 1, lbl_804C46C4,
                                                 lbl_804C480C);
        setExAccParam__19RPSysCoreControllerFiff(pController, 2, lbl_804C46C4,
                                                 lbl_804C4724);
        setExAccParam__19RPSysCoreControllerFiff(pController, 3, lbl_804C46C4,
                                                 lbl_804C4698);
    }
}

/**
 * @brief Returns the power bar's current gauge value
 *
 * @param flag Whether the gauge is being dragged
 */
extern "C" f32 fn_802B2A40(RPGolPowerBar* pPowerBar, s32 flag) {
    f32 value;

    switch (pPowerBar->field_0x1A4) {
    case 1:
        value = lbl_804C4694;
        break;
    case 2:
        value = pPowerBar->field_0x0C;
        break;
    case 3:
        value = pPowerBar->field_0x10;
        break;
    default:
        value = pPowerBar->field_0x10;
        break;
    }

    u16 arg = *reinterpret_cast<u16*>(
        *reinterpret_cast<u8**>(lbl_804BF8D0 + 0x334) + 0x6C);

    if (flag != 0 || pPowerBar->field_0x40 != 0) {
        return fn_802A7CD8(lbl_804BF900, arg, value);
    }

    return fn_802A8110(lbl_804BF900, arg, value);
}

/**
 * @brief Destroys the power bar object
 *
 * @param size Size passed to the deleting destructor
 */
extern "C" RPGolPowerBarObject* fn_802B4E04(RPGolPowerBarObject* pThis,
                                           s32 size) {
    if (pThis != NULL) {
        if (pThis != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pThis, 0);
        }

        if (size > 0) {
            __dl__FPv(pThis);
        }
    }

    return pThis;
}

/**
 * @brief Constructs the power bar object
 */
extern "C" RPGolPowerBarObject* fn_802B4D48(RPGolPowerBarObject* pThis) {
    __ct__15RP_DEBUG_STUB_1Fv(pThis);
    pThis->mpVtable = lbl_803C8108;

    (*(RPGolPowerBarArray* (*)(RPGolPowerBarArray*, s32))fn_802B4D90)(&pThis->array, 0x20);

    return pThis;
}
/**
 * @brief Constructs an array of TV mode ratios
 *
 * @param pArray Array to construct
 * @param count Number of elements
 * @return The array
 */
extern "C" RPGolPowerBarArray* fn_802B4D90(RPGolPowerBarArray* pArray,
                                           s32 count) {
    if (count > 0) {
        pArray->mpData = reinterpret_cast<RPGolPowerBarRatio*>(
            __construct_new_array(
                __nwa__FUl(count * sizeof(RPGolPowerBarRatio) + 0x10),
                reinterpret_cast<void*>(__ct__Q33EGG6Screen11TVModeRatioFv),
                NULL, sizeof(RPGolPowerBarRatio), count));
    }

    pArray->mCount = count;
    pArray->mIndex = 0;

    return pArray;
}

/**
 * @brief Resets the power bar for a new shot
 */
extern "C" void fn_802B2644(RPGolPowerBar* pPowerBar) {
    fn_802B4BAC(pPowerBar);
    fn_802B4A14(pPowerBar);

    pPowerBar->field_0x1A4 = 0;
    pPowerBar->field_0xBC = lbl_804C4694;
    pPowerBar->field_0xB8 = lbl_804C4694;
    pPowerBar->field_0xB4 = lbl_804C4694;
    pPowerBar->field_0xB0 = lbl_804C4694;
    pPowerBar->field_0xAC = lbl_804C4694;
    pPowerBar->field_0xC0 = lbl_804C4694;
    pPowerBar->field_0xC4 = lbl_804C4694;
    pPowerBar->field_0xC8 = lbl_804C4694;
    pPowerBar->field_0xCC = lbl_804C4694;
    pPowerBar->field_0xD0 = lbl_804C4694;
    pPowerBar->field_0xD4 = lbl_804C4694;
    pPowerBar->field_0xD8 = lbl_804C4694;
    pPowerBar->field_0xDC = lbl_804C4694;
    pPowerBar->field_0xE0 = lbl_804C4694;
    pPowerBar->field_0xE4 = lbl_804C4694;
    pPowerBar->field_0xE8 = lbl_804C4694;
    pPowerBar->field_0x194 = lbl_804C4694;
    pPowerBar->field_0x198 = lbl_804C4694;

    fn_802B499C(pPowerBar);

    for (u16 i = 0; i < 8; i++) {
        RPGolPowerBarEntry* pEntry =
            reinterpret_cast<RPGolPowerBarEntry*>(lbl_804A8E08 + i * 0x50);
        RPGolPowerBarPanel* pPanel = *reinterpret_cast<RPGolPowerBarPanel**>(
            pEntry->field_0x04 + 0x2C);

        pPanel->v54(lbl_804C4694, 2, 0);
    }

    pPowerBar->field_0x40 = 0;
    pPowerBar->field_0xC0 = lbl_804C4694;
    pPowerBar->field_0x04 = lbl_804C4694;
}

/**
 * @brief Resets the power bar and its panels
 */
extern "C" void fn_802B4AAC(RPGolPowerBar* pPowerBar, u8 arg) {
    pPowerBar->field_0xA8 = arg;
    fn_802B4BAC(pPowerBar);
    fn_802B4A14(pPowerBar);

    pPowerBar->field_0x1A4 = 0;
    pPowerBar->field_0xBC = lbl_804C4694;
    pPowerBar->field_0xB8 = lbl_804C4694;
    pPowerBar->field_0xB4 = lbl_804C4694;
    pPowerBar->field_0xB0 = lbl_804C4694;
    pPowerBar->field_0xAC = lbl_804C4694;
    pPowerBar->field_0xC0 = lbl_804C4694;
    pPowerBar->field_0xC4 = lbl_804C4694;
    pPowerBar->field_0xC8 = lbl_804C4694;
    pPowerBar->field_0xCC = lbl_804C4694;
    pPowerBar->field_0xD0 = lbl_804C4694;
    pPowerBar->field_0xD4 = lbl_804C4694;
    pPowerBar->field_0xD8 = lbl_804C4694;
    pPowerBar->field_0xDC = lbl_804C4694;
    pPowerBar->field_0xE0 = lbl_804C4694;
    pPowerBar->field_0xE4 = lbl_804C4694;
    pPowerBar->field_0xE8 = lbl_804C4694;
    pPowerBar->field_0x194 = lbl_804C4694;
    pPowerBar->field_0x198 = lbl_804C4694;

    fn_802B499C(pPowerBar);

    for (u16 i = 0; i < 8; i++) {
        RPGolPowerBarEntry* pEntry =
            reinterpret_cast<RPGolPowerBarEntry*>(lbl_804A8E08 + i * 0x50);
        RPGolPowerBarPanel* pPanel = *reinterpret_cast<RPGolPowerBarPanel**>(
            pEntry->field_0x04 + 0x2C);

        pPanel->v54(lbl_804C4694, 2, 0);
    }

    pPowerBar->field_0x40 = 0;
    pPowerBar->field_0xC0 = lbl_804C4694;
    pPowerBar->field_0x04 = lbl_804C4694;
}

/**
 * @brief Sets the power bar's gauge geometry for the current TV mode
 */
extern "C" void fn_802B4BAC(RPGolPowerBar* pPowerBar) {
    if (*(s32*)(lbl_804BF900 + 0x1C) == 3) {
        pPowerBar->field_0x48 = -0.17453292f;
        pPowerBar->field_0x4C = 0.7853982f;
        pPowerBar->field_0x58 = 0.1f;
        pPowerBar->field_0x60 = 0.1f;
        pPowerBar->field_0x5C = 0.8f;
        pPowerBar->field_0x54 = 1.5707964f;
        pPowerBar->field_0x68 = 0.5f;
        pPowerBar->field_0x6C = 0.0f;
        pPowerBar->field_0x70 = 0.001f;
        pPowerBar->field_0x74 = 0.0016f;
        pPowerBar->field_0x78 = 0.0007f;
        pPowerBar->field_0x7C = 0.5f;
        pPowerBar->field_0x80 = -0.013f;
        pPowerBar->field_0x84 = 0.388889f;
        pPowerBar->field_0x88 = 0.46f;
    } else {
        pPowerBar->field_0x48 = -0.34906584f;
        pPowerBar->field_0x4C = 4.712389f;
        pPowerBar->field_0x58 = 0.08f;
        pPowerBar->field_0x60 = 0.3f;
        pPowerBar->field_0x5C = 0.4f;
        pPowerBar->field_0x54 = 4.712389f;
        pPowerBar->field_0x68 = 0.7f;
        pPowerBar->field_0x6C = 0.5235988f;
        pPowerBar->field_0x70 = 0.005f;
        pPowerBar->field_0x74 = 0.0008f;
        pPowerBar->field_0x78 = 0.01f;
        pPowerBar->field_0x7C = 0.3f;
        pPowerBar->field_0x80 = -0.003f;
        pPowerBar->field_0x84 = 0.5f;
        pPowerBar->field_0x88 = 0.5f;
    }

    pPowerBar->field_0x50 = 0.5f * pPowerBar->field_0x4C;
}
