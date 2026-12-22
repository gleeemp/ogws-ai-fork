#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxLytEx.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802C7924.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802F5A68.h>
#include <Pack/RPSports/RPBoxScene/RPBox_803001EC.h>

#include <egg/core.h>

// Extern Functions
extern "C" void* getNthController__Q23EGG17CoreControllerMgrFi(int index);
extern "C" void* getCoreStatus__Q23EGG14CoreControllerFi(void* pCtrl, int index);
extern "C" void startPatternRumble__Q23EGG14CoreControllerFPCcib(void* pCtrl, const char* pPattern, int arg2, bool arg3);
extern "C" int fn_802D98BC(void* pObj, int arg1);
extern "C" int fn_80304990(void* pObj, u8 arg1);
extern "C" void fn_80310078(void* pObj);
extern "C" void fn_80310350(void* pObj);
extern "C" void fn_80310E40(void* pObj);
extern "C" void fn_80310FA8(void* pObj);
extern "C" void* fn_802C9A24(void* pObj, int arg1, int arg2, u8 arg3);
extern "C" int fn_801F93FC(void* pObj);
extern "C" int fn_801F93C4(void* pObj, int arg1);
extern "C" void fn_802F59A0(f32 value) __attribute__((never_inline));
extern "C" void fn_802F5A30(s32 count);

// Extern Data
extern "C" Unk804BF958_Mgr* lbl_804BF958;
extern "C" u8* lbl_804BF740;
extern "C" u8* sInstance__Q23EGG17CoreControllerMgr;
extern "C" u32 lbl_804C5390;
extern "C" f32 lbl_804C539C;
extern "C" f32 lbl_804C53A4;
extern "C" f32 VEC3_ZERO__12RPUtlDohMath[];
extern "C" f32 AXIS_ZN__12RPUtlDohMath[];
extern "C" f32 AXIS_YP__12RPUtlDohMath[];
extern "C" f32 AXIS_YN__12RPUtlDohMath[];
extern "C" f32 lbl_80390D48[3];
extern "C" f32 lbl_80390D54[3];
extern "C" u8* lbl_80390D60[];
extern "C" u8 lbl_80390D74[];
extern "C" u8 lbl_803C9878[];

extern "C" u32 lbl_804BDC28;
extern "C" f32 lbl_804BDC2C;
extern "C" f32 lbl_804BDC30;
extern "C" f32 lbl_804BDC34;

/**
 * @brief Updates the gauge animation state
 *
 * @param pObj Object
 */
// TODO(fork): 99.80% registers: the final mUnk08 * value lands in f2, retail keeps it in f0.
extern "C" void fn_802F5818(Unk802F5A68Msg* pObj) {
    Unk804BF958_Mgr* pMgr = lbl_804BF958;

    if (pMgr->unkB0->unk1C == 1) {
        return;
    }

    f32 value = 1.0f;
    switch ((s32)pObj->mUnk0C) {
    case 0:
        pObj->mUnk08 = value;
        pObj->mUnk04 = value;
        break;
    case 1: {
        s16 max = (s16)pObj->mUnk14;
        if (max < 0) {
            break;
        }
        pObj->mUnk10++;
        if (pObj->mUnk10 < max) {
            break;
        }
        pObj->mUnk10 = 0;
        pObj->mUnk0C = 3;
        break;
    }
    case 2: {
        u16 max = pObj->mUnk12;
        if (max == 0 || ++pObj->mUnk10 >= max) {
            pObj->mUnk10 = 0;
            pObj->mUnk0C = 1;
        } else {
            value = (f32)pObj->mUnk10 / (f32)max;
        }
        break;
    }
    case 3: {
        u16 max = pObj->mUnk16;
        if (max == 0 || ++pObj->mUnk10 >= max) {
            pObj->mUnk10 = 0;
            pObj->mUnk0C = 0;
            value = 0.0f;
        } else {
            value = 1.0f - (f32)pObj->mUnk10 / (f32)max;
        }
        break;
    }
    }

    f32 next = pObj->mUnk08 * value;
    pObj->mUnk00 = pObj->mUnk04 * (1.0f - value) + next;
    fn_802F59A0(pObj->mUnk00);
}

/**
 * @brief Stores a scale value
 *
 * @param value Scale value
 */
extern "C" void fn_802F59A0(f32 value) {
    f32 recip;
    lbl_804BDC30 = value;
    if (value > 0.0000000000000000000001f) {
        f32 d = (f32)(f64)value;
        f32 one = 1.0f;
        recip = one / d;
    } else {
        recip = 10000000000000000000000.0f;
    }
    lbl_804BDC34 = recip;
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 */
extern "C" void fn_802F59CC(Unk802F5A68Msg* pObj) {
    f32 one = 1.0f;
    pObj->mUnk00 = one;
    void (*pfn)(s32) = fn_802F5A30;
    pfn(8);
    f32 value = pObj->mUnk00;
    one = 1.0f;
    pObj->mUnk0C = 2;
    pObj->mUnk10 = 0;
    pObj->mUnk04 = value;
    pObj->mUnk08 = one;
    pObj->mUnk12 = 0;
    pObj->mUnk14 = 0;
    pObj->mUnk16 = 0;
}

/**
 * @brief Sets the frame count and its reciprocal
 *
 * @param count Frame count
 */
extern "C" void fn_802F5A30(s32 count) {
    lbl_804BDC28 = count;
    lbl_804BDC2C = 1.0f / (f32)count;
}

/**
 * @brief Unused
 */
extern "C" void fn_802F5A68() {}

/**
 * @brief Forwards to the layout extension of the owned object
 *
 * @param pObj Object
 */
extern "C" void fn_802F5A6C(Unk80311040Owner* pObj) {
    fn_80310058(pObj->mpLytEx);
}

/**
 * @brief Forwards to the layout extension of the owned object
 *
 * @param pObj Object
 */
extern "C" void fn_802F5A74(Unk80311040Owner* pObj) {
    fn_80310068(pObj->mpLytEx);
}

/**
 * @brief Gets the current controller index
 *
 * @param pObj Object
 */
extern "C" s32 fn_802F5A7C(Unk80311040Owner* pObj) {
    if (pObj->unk14 == 0) {
        Unk80311040State* pState = pObj->mpState;
        if (!(pState->unk1E & 0x20)) {
            return pState->unk18;
        }
        return fn_801F93FC(lbl_804BF740);
    }
    return -1;
}

/**
 * @brief Gets the current controller index
 *
 * @param pObj Object
 */
extern "C" s32 fn_802F5AB0(Unk80311040Owner* pObj) {
    s32 index;

    if (pObj->unk14 == 0) {
        index = fn_802F5A7C(pObj);
        return (s8)fn_801F93C4(lbl_804BF740, index);
    }

    return -1;
}

/**
 * @brief Updates the strike zone display
 *
 * @param pObj Object
 */
// TODO(fork): 16.68% registers: the clamp logic was not taken past the first draft.
extern "C" void fn_802F5B1C(Unk80311040Owner* pObj) {
    // TODO(fork): the vectors are still reached by offset; the typed members
    // put the three loads in a different order (10.15% instead of 10.16%).
    u8* p = (u8*)pObj;
    f32 vec[3];
    f32 vec2[3];

    vec2[0] = VEC3_ZERO__12RPUtlDohMath[0];
    vec2[1] = VEC3_ZERO__12RPUtlDohMath[1];
    vec2[2] = VEC3_ZERO__12RPUtlDohMath[2];

    *(f32*)(p + 0xA4) = VEC3_ZERO__12RPUtlDohMath[0];
    *(f32*)(p + 0xA8) = VEC3_ZERO__12RPUtlDohMath[1];
    *(f32*)(p + 0xAC) = VEC3_ZERO__12RPUtlDohMath[2];

    vec[0] = *(f32*)(p + 0x84) - *(f32*)(p + 0x90);
    vec[1] = *(f32*)(p + 0x88) - *(f32*)(p + 0x94);
    vec[2] = *(f32*)(p + 0x8C) - *(f32*)(p + 0x98);
    PSVECMag((const Vec*)vec);
}

/**
 * @brief Updates the boxing scene
 *
 * @param pObj Object
 */
extern "C" void fn_802F5D84(Unk80311040Owner* pObj) __attribute__((never_inline));
extern "C" void fn_802F5D84(Unk80311040Owner* pObj) {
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
// TODO(fork): 94.57% registers: the inlined fn_802F5AB0 check uses a different branch layout.
extern "C" void fn_802F65E8(u8* pObj) {
    // TODO(fork): pObj is still untyped here; the rest of the function works on
    // offsets until its members are recovered.
    s32 mode = *(s32*)(pObj + 0x14);
    switch (mode) {
    case 0: {
    int index = fn_802F5AB0((Unk80311040Owner*)pObj);
    int i;

    if (index == -1) {
        return;
    }

    EGG::CoreController* pCtrl =
        EGG_GET_INSTANCE(EGG::CoreControllerMgr)->getNthController(index);
    for (i = 0; i < 2; i++) {
        u8* pPlayer = *(u8**)(pObj + 0x10) + i * 4;
        u8* pStatus = *(u8**)(pPlayer + 0xE8);
        if (*(u32*)(pStatus + 0x680) & 0x40) {
            if (*(u32*)(pStatus + 0x3E0) == 1 || *(u32*)(pStatus + 0x3E0) == 8) {
                pCtrl->startPatternRumble("******", 0);
            } else if (*(u32*)(pStatus + 0x3E0) == 7) {
                pCtrl->startPatternRumble("******--**-**", 0);
            } else {
                const char* sRumblePatterns[5] = {
                    "**",
                    "*****--***--**",
                    "*******--***--****",
                    "*********--****--*****",
                    "*********-******-***-**-*****",
                };
                pCtrl->startPatternRumble(
                    sRumblePatterns[*(u32*)(pStatus + 0x3E4)], 0);
            }
        }
    }

    if (fn_802D98BC(*(u8**)(pObj + 0x10), 0x23)) {
        pCtrl->startPatternRumble("*******", 0);
    }
    break;
    }
    default:
        return;
    }
}

/**
 * @brief Updates the scene and copies its state to the layout
 *
 * @param pObj Object
 */
// TODO(fork): 71.36% registers: the block copies still allocate different registers than retail.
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
        // TODO(fork): pObj stays untyped until the rest of this function is
        // recovered.
        fn_802F5D84((Unk80311040Owner*)pObj);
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
extern "C" void fn_802F6928(Unk80311040Owner* pObj) {
    s16 id = (s16)fn_80304990(
        (Unk80304A5C*)lbl_804BF958->unk9C->unk438,
        pObj->mpState->unkB8->unk28);

    if (id != -1) {
        pObj->mpLytEx->unk88 = id;
        pObj->mpLytEx->unk8C =
            ((Unk80304A5C*)lbl_804BF958->unk9C->unk438)->mUnk80;
    } else {
        pObj->mpLytEx->unk88 = 0xC;
        pObj->mpLytEx->unk8C =
            ((Unk80304A5C*)lbl_804BF958->unk9C->unk438)->mUnk80;
    }

    pObj->unk20 = 0;
    pObj->unkA4[0] = VEC3_ZERO__12RPUtlDohMath[0];
    pObj->unkA4[1] = VEC3_ZERO__12RPUtlDohMath[1];
    pObj->unkA4[2] = VEC3_ZERO__12RPUtlDohMath[2];
    fn_80310E40(pObj->mpLytEx);
}

/**
 * @brief Initializes the boxing scene
 *
 * @param pObj Object
 */
// TODO(fork): 95.97% registers: direct member indexing fixes the loop base; the block copy still uses float stores and the virtual calls load the vtable through a local.
extern "C" void fn_802F69F0(Unk80311040Owner* pObj) {
    int i;

    for (i = 0; i < 2; i++) {
        void** vt = (void**)pObj->unk18[i]->unk40;
        ((void (*)(void*))vt[0xC / 4])(pObj->unk18[i]);
        vt = (void**)pObj->unk18[i]->unk40;
        ((void (*)(void*))vt[0x14 / 4])(pObj->unk18[i]);
        pObj->unkB4[i] = 0;
        (&pObj->unk24)[i].unk0 = 0.0f;
        (&pObj->unk24)[i].unk4 = -1.0f;
        (&pObj->unk24)[i].unk8 = 0.0f;
        (&pObj->unk24)[i].unkC = 0;
        (&pObj->unk24)[i].unk14 = 0.0f;
        (&pObj->unk24)[i].unk10 = 0;
        (&pObj->unk54)[i].unk0 = (&pObj->unk24)[i].unk0;
        (&pObj->unk54)[i].unk4 = (&pObj->unk24)[i].unk4;
        (&pObj->unk54)[i].unk8 = (&pObj->unk24)[i].unk8;
        (&pObj->unk54)[i].unkC = (&pObj->unk24)[i].unkC;
        (&pObj->unk54)[i].unk10 = (&pObj->unk24)[i].unk10;
        (&pObj->unk54)[i].unk14 = (&pObj->unk24)[i].unk14;
        pObj->unk84[i][0] = 0.0f;
        pObj->unk84[i][1] = -1.0f;
        pObj->unk84[i][2] = 0.0f;
        pObj->unk9C[i] = 1.0f;
    }

    pObj->unk14 = 0;
    if (pObj->mpState->unk1C == 0) {
        if (pObj->mpState->unk14 == 2) {
            pObj->unk14 = 3;
        } else {
            pObj->unk14 = 1;
        }
    }

    fn_80310FA8(pObj->mpLytEx);
    s16 id = (s16)fn_80304990(*(u8**)(*(u8**)((u8*)lbl_804BF958 + 0x9C) + 0x438),
                             *(u8*)(*(u8**)((u8*)pObj->mpState + 0xB8) + 0x28));
    if (id != -1) {
        pObj->mpLytEx->unk88 = id;
        pObj->mpLytEx->unk8C = *(f32*)(*(u8**)(*(u8**)((u8*)lbl_804BF958 + 0x9C) + 0x438) + 0x80);
    } else {
        pObj->mpLytEx->unk88 = 0xC;
        pObj->mpLytEx->unk8C = *(f32*)(*(u8**)(*(u8**)((u8*)lbl_804BF958 + 0x9C) + 0x438) + 0x80);
    }

    pObj->unk20 = 0;
    pObj->unkA4[0] = VEC3_ZERO__12RPUtlDohMath[0];
    pObj->unkA4[1] = VEC3_ZERO__12RPUtlDohMath[1];
    pObj->unkA4[2] = VEC3_ZERO__12RPUtlDohMath[2];
    fn_80310E40(pObj->mpLytEx);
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
 * @param pState State object of the owner
 */
extern "C" Unk80311040Owner* fn_802F6C20(Unk80311040Owner* pObj,
                                         Unk80311040State* pState) {
    pObj->mpState = pState;
    // TODO(fork): the class is polymorphic in the binary (vtable lbl_803C9878 at
    // 0xC); its virtuals are free functions here until they become methods.
    pObj->mpVtbl = lbl_803C9878;
    pObj->unk14 = 0;

    u8* pBase = (u8*)pObj;
    for (int i = 0; i < 2; i++) {
        u8* pItem = (u8*)::operator new(0xA4);
        if (pItem != NULL) {
            pItem = (u8*)fn_802C9A24(pItem, 7, 0x190, i);
        }
        // TODO(fork): byte offset kept: the typed `pObj->unk18[i]` store folds
        // the offset into the base register and drops this function to 91.68%.
        *(u8**)(pBase + 0x18 + i * 4) = pItem;
    }

    Unk80311040* pLytEx = new Unk80311040;
    if (pLytEx != NULL) {
        pLytEx = fn_80311040(pLytEx, pObj);
    }
    pObj->mpLytEx = pLytEx;

    return pObj;
}

/**
 * @brief Always returns true
 */
extern "C" u32 fn_802F6CD0() {
    return 1;
}
