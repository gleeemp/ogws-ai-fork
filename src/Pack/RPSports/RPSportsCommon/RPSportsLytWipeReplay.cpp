#include <types.h>

// Declarations of functions defined in other units
extern "C" void fn_801F3314();
extern "C" void Capture__19RPGrpCaptureTextureFi(void* pTexture, s32 format);

// Declarations of data defined in other units
extern "C" {
}

/**
 * @brief Interface of the object linked from a wipe object at 0x48
 */
class WipeModel { // fabricated: the real class is not identified
public:
    virtual void vf08() = 0;                   // at 0x8
    virtual void vf0C() = 0;                   // at 0xC
    virtual void vf10() = 0;                   // at 0x10
    virtual void vf14() = 0;                   // at 0x14
    virtual void vf18() = 0;                   // at 0x18
    virtual void vf1C() = 0;                   // at 0x1C
    virtual void SetVisible(bool visible) = 0; // at 0x20
};

/**
 * @brief Common members of the wipe layout objects
 */
struct WipeObj {
    // total size: 0x5C
    u8 pad_0x00[0x4];   // offset 0x0, size 0x4
    s32 field_0x04;    // offset 0x4, size 0x4
    s32 field_0x08;    // offset 0x8, size 0x4
    s32 field_0x0C;    // offset 0xC, size 0x4
    s32 field_0x10;    // offset 0x10, size 0x4
    f32 field_0x14;    // offset 0x14, size 0x4
    f32 field_0x18;    // offset 0x18, size 0x4
    s32 field_0x1C;    // offset 0x1C, size 0x4
    u8 pad_0x20[0x4];   // offset 0x20, size 0x4
    s16 field_0x24;    // offset 0x24, size 0x2
    s8 field_0x26;     // offset 0x26, size 0x1
    u8 pad_0x27[0x5];   // offset 0x27, size 0x5
    void* field_0x2C;   // offset 0x2C, size 0x4
    f32 field_0x30;    // offset 0x30, size 0x4
    f32 field_0x34;    // offset 0x34, size 0x4
    u8 pad_0x38[0x6];   // offset 0x38, size 0x6
    u8 field_0x3E;     // offset 0x3E, size 0x1
    u8 pad_0x3F[0x1];   // offset 0x3F, size 0x1
    u8 field_0x40;     // offset 0x40, size 0x1
    u8 pad_0x41[0x3];   // offset 0x41, size 0x3
    s32 field_0x44;    // offset 0x44, size 0x4
    WipeModel* field_0x48; // offset 0x48, size 0x4
    u8 pad_0x4C[0x8];   // offset 0x4C, size 0x8
    f32 field_0x54;    // offset 0x54, size 0x4
    s32 field_0x58;    // offset 0x58, size 0x4
};

/**
 * @brief Entry of the wipe layout table
 */
struct WipeEntry {
    u8 pad_0x00[0x4];  // at 0x0
    void* field_0x04;  // at 0x4
    u8 field_0x08;    // at 0x8
    u8 pad_0x09[0xF];  // at 0x9
};

/**
 * @brief Fields captured by the wipe layout, as two groups of two
 */
struct WipeCapture {
    u8 pad_0x00[0x3F];   // at 0x0
    s8 field_0x3F[1];    // at 0x3F
    u8 pad_0x40[0x4];    // at 0x40
    void* field_0x44[1]; // at 0x44
};

/**
 * @brief Object linked from a wipe object at 0x2C
 */
struct WipeTarget {
    u8 pad_0x00[0x8]; // at 0x0
    u16 field_0x08;  // at 0x8
};

// Extern Data
extern "C" void* spCurrentView__13RPGrpRenderer;

extern s32 lbl_804BDC0C;
extern u8 lbl_804BF615;
extern u8 lbl_804C2044;
extern u8 lbl_804C2045;
extern u8 lbl_804C2046;
extern u8 lbl_804C2047;
extern f32 lbl_804C204C;

/**
 * @brief Updates the wipe target flags for the current entry
 *
 * @param pObj Object
 */
extern "C" void fn_801F4070(WipeObj* pObj) {
    WipeTarget* pTarget;
    s32 index;
    s32 flag;

    if (pObj->field_0x04 != 1) {
        return;
    }
    if (lbl_804BDC0C != 1) {
        return;
    }

    pTarget = *(WipeTarget**)((u8*)pObj + 0x38 + pObj->field_0x26 * 4);
    if ((pTarget->field_0x08 & 2) == 0) {
        return;
    }

    index = pObj->field_0x24;
    if (index >= 0) {
        WipeEntry* pEntry = (WipeEntry*)*(u8**)pObj + index;
        flag = pEntry->field_0x08 == lbl_804BF615;
    } else {
        flag = 0;
    }
    if (flag != 0) {
        pTarget->field_0x08 |= 1;
        return;
    }
    pTarget->field_0x08 &= ~1;
}

extern "C" void fn_801F3780(WipeObj* pObj);

/**
 * @brief Refreshes the wipe state and runs the layout update when enabled
 *
 * @param pObj Object
 * @param arg Flag
 */
extern "C" void fn_801F3A34(WipeObj* pObj, s32 arg) {
    if (arg == 0 && pObj->field_0x26 == 1) {
        pObj->field_0x3E = 0;
    }
    if (pObj->field_0x3E == 0) {
        return;
    }
    fn_801F3780(pObj);
}

extern "C" void fn_801F3274(WipeObj* pObj) {
    s32 found;
    WipeTarget* pTarget = *(WipeTarget**)((u8*)pObj + 0x2C);
    s16 index;
    u32 entry;

    if (pTarget == NULL) {
        return;
    }
    if ((pTarget->field_0x08 & 2) == 0) {
        return;
    }

    index = *(s16*)((u8*)pObj + 0x24);
    found = 0;
    if (index != -1) {
        entry = (u32)((WipeEntry*)*(u8**)pObj)[index].field_0x04;
    } else {
        entry = 0;
    }
    if (entry != 0) {
        if (index != -1) {
            entry = (u32)((WipeEntry*)*(u8**)pObj)[index].field_0x04;
        } else {
            entry = 0;
        }
        if ((u32)spCurrentView__13RPGrpRenderer == entry) {
            found = 1;
        }
    }
    if (found != 0) {
        pTarget->field_0x08 |= 1;
        return;
    }
    pTarget->field_0x08 &= ~1;
}

extern "C" void* fn_801F26E4(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_801F2724(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_801F2764(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void fn_801F27A4() {
    fn_801F3314();
}

/**
 * @brief Resets the wipe object's state
 *
 * @param pObj Wipe object
 */
extern "C" void fn_801F23E8(WipeObj* pObj) {
    pObj->field_0x10 = -1;
    pObj->field_0x0C = -1;
    pObj->field_0x18 = 0.0f;
    pObj->field_0x14 = 0.0f;
    pObj->field_0x1C = 0;
    pObj->field_0x08 = 0;
    pObj->field_0x04 = 0;
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    pObj->field_0x34 = 0.0f;
    pObj->field_0x30 = 0.0f;
    pObj->field_0x40 = 0;
    pObj->field_0x58 = 0;
    pObj->field_0x54 = 0.0f;
}

extern "C" void fn_801F27A8(WipeObj* pObj) {
    pObj->field_0x10 = -1;
    pObj->field_0x0C = -1;
    pObj->field_0x18 = 0.0f;
    pObj->field_0x14 = 0.0f;
    pObj->field_0x1C = 0;
    pObj->field_0x08 = 0;
    pObj->field_0x04 = 0;
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    pObj->field_0x34 = 0.0f;
    pObj->field_0x30 = 0.0f;
    pObj->field_0x40 = 0;
}

extern "C" s32 fn_801F2B1C(WipeObj* pObj) {
    return pObj->field_0x44 - 3 == 0;
}

extern s32 sTVMode__Q23EGG6Screen;
extern u16 sTVModeWidths__Q23EGG6Screen;
extern f32 lbl_804C2050;
extern f32 lbl_804C2060;
extern f32 lbl_804C2064;
extern f32 lbl_804C2068;

/**
 * @brief Gets the entry the wipe object currently points at
 *
 * @param pObj Object
 */
static inline void* GetWipeEntry(WipeObj* pObj) {
    s32 index = pObj->field_0x24;

    if (index == -1) {
        return NULL;
    }
    return ((WipeEntry*)*(void**)pObj)[index].field_0x04;
}

// TODO(fork): 77.66% registers: the instruction sequence matches retail; only the local
// register assignment (index vs found) differs.
extern "C" void fn_801F29E8(WipeObj* pObj) {
    WipeTarget* pTarget = (WipeTarget*)pObj->field_0x2C;
    s32 found;

    if (pTarget != NULL && (pTarget->field_0x08 & 2) != 0) {
        found = 0;
        if (GetWipeEntry(pObj) != NULL &&
            spCurrentView__13RPGrpRenderer == GetWipeEntry(pObj)) {
            found = 1;
        }
        if (found != 0) {
            pTarget->field_0x08 |= 1;
        } else {
            pTarget->field_0x08 &= ~1;
        }
    }
    if (pObj->field_0x04 == 1 && pObj->field_0x44 == 0) {
        found = 0;
        if (GetWipeEntry(pObj) != NULL &&
            spCurrentView__13RPGrpRenderer == GetWipeEntry(pObj)) {
            found = 1;
        }
        pObj->field_0x48->SetVisible(found == 0);
    }
}

// TODO(fork): 95.98% registers: retail loads the 1.0f constant twice, once for the outer
// product before the sTVMode load and once for the blend, so the source read it once early;
// that body matches byte for byte after the sTVMode load and gets f6/f4/f5 for the three
// hoisted constants when 1.0f is declared after 22.0f and tvRatio, but the compiler then
// schedules the sTVMode load first. One load came out of asking for it only in the blend.
extern "C" f32 fn_801F2B30(WipeObj* pObj) {
    f32 scale = lbl_804C2060;
    f32 tvRatio;
    f32 ratio;
    u16 width;
    s32 index;
    u8* pPane;
    u8* pScale;
    f32 value;

    if (sTVMode__Q23EGG6Screen == 1) {
        tvRatio = lbl_804C2064;
    } else {
        tvRatio = lbl_804C2068;
    }

    width = (&sTVModeWidths__Q23EGG6Screen)[sTVMode__Q23EGG6Screen];

    index = pObj->field_0x24;
    if (index != -1) {
        pPane = (u8*)((WipeEntry*)*(u8**)pObj)[index].field_0x04;
    } else {
        pPane = NULL;
    }

    pScale = *(u8**)(pPane + 0x10);
    value = *(f32*)(pScale + 0x08);
    ratio = (f32)(u16)value / (f32)width;

    return lbl_804C2050 * (scale * (tvRatio * (lbl_804C2050 - ratio) + lbl_804C2050 * ratio));
}

extern "C" void fn_801F2F74(WipeObj* pObj) {
    pObj->field_0x10 = -1;
    pObj->field_0x0C = -1;
    pObj->field_0x18 = 0.0f;
    pObj->field_0x14 = 0.0f;
    pObj->field_0x1C = 0;
    pObj->field_0x08 = 0;
    pObj->field_0x04 = 0;
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    pObj->field_0x34 = 0.0f;
    pObj->field_0x30 = 0.0f;
    pObj->field_0x40 = 0;
}

extern "C" s32 fn_801F3638() {
    return 0;
}

extern "C" void fn_801F3640(WipeObj* pObj) {
    pObj->field_0x10 = -1;
    pObj->field_0x0C = -1;
    pObj->field_0x18 = 0.0f;
    pObj->field_0x14 = 0.0f;
    pObj->field_0x1C = 0;
    pObj->field_0x08 = 0;
    pObj->field_0x04 = 0;
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    pObj->field_0x34 = 0.0f;
    pObj->field_0x30 = 0.0f;
    pObj->field_0x40 = 0;
}

extern "C" void* fn_801F4030(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Runs the capture pass of this wipe layout
 *
 * @param pObj Object
 */
extern "C" void fn_801F3680(WipeObj* pObj) {
    WipeTarget* pTarget;
    s32 index;
    s32 flag;
    s32 i;

    if (pObj->field_0x04 == 0 && pObj->field_0x3E == 0) {
        return;
    }

    if (lbl_804BDC0C == 1) {
        index = pObj->field_0x24;
        if (index >= 0) {
            WipeEntry* pEntry = (WipeEntry*)*(u8**)pObj + index;
            flag = pEntry->field_0x08 == lbl_804BF615;
        } else {
            flag = 0;
        }
        pTarget = *(WipeTarget**)((u8*)pObj + 0x38);
        if (flag != 0) {
            pTarget->field_0x08 |= 1;
            return;
        }
        pTarget->field_0x08 &= ~1;
        return;
    }
    if (lbl_804BDC0C == 3) {
        for (i = 0; i < 2; i++) {
            WipeCapture* pCapture = (WipeCapture*)pObj;
            s32 flag2 = pCapture->field_0x3F[i];

            if (flag2 == lbl_804BF615) {
                Capture__19RPGrpCaptureTextureFi(pCapture->field_0x44[i], -1);
            }
        }
    }
}

/**
 * @brief 4-byte wipe id
 */
struct WipeId { // fabricated: 4-byte id copied from the sdata2 bytes
    u8 data[4]; // at 0x0
};

/**
 * @brief Resets the fields of this wipe layout
 *
 * @param pObj Object
 */
extern "C" void fn_801F444C(WipeObj* pObj) {
    WipeId id;

    pObj->field_0x10 = -1;
    pObj->field_0x0C = -1;
    pObj->field_0x18 = 0.0f;
    pObj->field_0x14 = 0.0f;
    pObj->field_0x1C = 0;
    pObj->field_0x08 = 0;
    pObj->field_0x04 = 0;
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    *(s16*)((u8*)pObj + 0x2C) = 0;
    id.data[0] = lbl_804C2044;
    id.data[1] = lbl_804C2045;
    id.data[2] = lbl_804C2046;
    id.data[3] = lbl_804C2047;
    *(WipeId*)((u8*)pObj + 0x2E) = id;
    pObj->field_0x34 = 0.0f;
    *(u8*)((u8*)pObj + 0x44) = 0;
}

// ---------------------------------------------------------------------------
// fn_801F2430 / fn_801F27E8: wipe model setup (attempts, not matched yet)
// ---------------------------------------------------------------------------

extern "C" {
extern void* spInstance__20RPSysResourceManager;
extern void* spCurrent__20RPGrpModelResManager;

extern void* lbl_804BDCD8[];
extern void** lbl_804BDCE0[];
extern char* lbl_804BDCE8[];
extern char* lbl_804BDCF0;
extern char* lbl_804BDCF8[];

extern u16 lbl_804C2048[];
extern u32 lbl_80387E88[];

extern u8 lbl_803C2AC0[];
extern u8 lbl_803C2B10[];
extern u8 lbl_803C2BA8[];
extern u8 lbl_803C2BCC[];
extern u8 lbl_803C2CF0[];
extern u8 lbl_803C2D08[];

extern char lbl_80387EA0[];

extern void* GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
    void* pArchive, const char* pName, u32* pSize);
extern u32 CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(
    void* pSelf, s32 type, void* pBinary, u32 arg);
extern void* Construct__10RPGrpModelFUsPCcUcUlUl(u16 handle, const char* pName,
                                                 u8 viewNo, u32 typeOption,
                                                 u32 bufferOption);
extern void CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(void* pAnm,
                                                                  s32 anm, u16 num);
extern bool HasFile__20RPGrpModelResManagerCFQ220RPGrpModelResManager4TypeUsPCc(
    void* pSelf, u32 type, u16 handle, const char* pName);
}

// TODO(fork): 74.52% registers: init stores and model loop are in place; the vtable
// call arguments and the register allocation still differ.
extern "C" void* fn_801F27E8(WipeObj* pObj, void* arg1, s32 mode) {
    u8* p = (u8*)pObj;
    void* pFile;
    void* pModel;
    void* pAnm;
    u32 handle;
    s32 i;
    s32 j;

    *(void**)p = arg1;
    *(void**)(p + 0x20) = lbl_803C2D08;
    *(s32*)(p + 0x08) = -1;
    *(s32*)(p + 0x10) = -1;
    *(s32*)(p + 0x0C) = -1;
    *(s32*)(p + 0x04) = -1;
    *(f32*)(p + 0x18) = lbl_804C204C;
    *(f32*)(p + 0x14) = lbl_804C204C;
    *(s32*)(p + 0x1C) = 0;
    *(s16*)(p + 0x24) = -1;
    *(s8*)(p + 0x26) = -1;
    *(void**)(p + 0x2C) = NULL;
    *(s32*)(p + 0x3C) = 0;
    *(u8*)(p + 0x40) = 0;
    *(void**)(p + 0x28) = lbl_803C2BCC;
    *(s32*)(p + 0x44) = mode;
    *(void**)(p + 0x48) = NULL;

    if (lbl_804BDCD8[mode] == NULL) {
        return pObj;
    }

    *(void**)(p + 0x48) = new u8[lbl_804C2048[mode] * 4];
    pFile = GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
        *(void**)((u8*)spInstance__20RPSysResourceManager + 0x30),
        (const char*)lbl_804BDCD8[mode], NULL);
    handle = CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(
        spCurrent__20RPGrpModelResManager, 0xC, pFile, 0);

    for (i = 0; i < lbl_804C2048[*(s32*)(p + 0x44)]; i++) {
        pModel = Construct__10RPGrpModelFUsPCcUcUlUl(
            (u16)handle, (const char*)lbl_804BDCE0[mode][i], 3, 0, 0);
        ((void**)*(void**)(p + 0x48))[i] = pModel;
        *(u8*)((u8*)pModel + 1) = 7;
        pAnm = *(void**)((u8*)pModel + 0x2C);
        for (j = 0; j <= 5; j++) {
            if (HasFile__20RPGrpModelResManagerCFQ220RPGrpModelResManager4TypeUsPCc(
                    spCurrent__20RPGrpModelResManager, lbl_80387E88[j],
                    (u16)handle, lbl_804BDCE8[mode])) {
                CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(pAnm, j, 1);
                void** ppVtbl = (void**)*(void**)pAnm;
                (*(void (*)(void*, s32, s32, u16, char*, s32))(ppVtbl[4]))(
                    pAnm, j, 0, (u16)handle, lbl_804BDCE8[mode], 0);
                s32 n = (*(s32(*)(void*, s32, s32))(ppVtbl[0x13]))(pAnm, j, 0);
                if (*(s32*)(p + 0x3C) > n) {
                    n = *(s32*)(p + 0x3C);
                }
                *(s32*)(p + 0x3C) = n;
            }
        }
    }
    return pObj;
}

// TODO(fork): 78.92% registers: init stores and the 2x10x8 model loops are in place;
// the register allocation still differs.
extern "C" void* fn_801F2430(WipeObj* pObj, void* arg1) {
    u8* p = (u8*)pObj;
    void* pFile;
    void* pModel;
    void* pAnm;
    void** ppVtbl;
    u32 handle;
    s32 outer;
    s32 mid;
    s32 inner;
    s32 i;
    u8 anmIdx;

    *(void**)(p + 0x28) = lbl_803C2CF0;
    *(void**)p = arg1;
    *(void**)(p + 0x20) = lbl_803C2D08;
    *(s32*)(p + 0x08) = -1;
    *(s32*)(p + 0x10) = -1;
    *(s32*)(p + 0x0C) = -1;
    *(s32*)(p + 0x04) = -1;
    *(f32*)(p + 0x18) = lbl_804C204C;
    *(f32*)(p + 0x14) = lbl_804C204C;
    *(s32*)(p + 0x1C) = 0;
    *(s16*)(p + 0x24) = -1;
    *(s8*)(p + 0x26) = -1;
    *(void**)(p + 0x2C) = NULL;
    *(s32*)(p + 0x3C) = 0;
    *(u8*)(p + 0x40) = 0;
    *(void**)(p + 0x28) = lbl_803C2BA8;
    *(u8*)(p + 0x41) = 0;

    pFile = GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
        *(void**)((u8*)spInstance__20RPSysResourceManager + 0x30), lbl_804BDCF0,
        NULL);
    handle = CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(
        spCurrent__20RPGrpModelResManager, 0xC, pFile, 0);
    pModel = Construct__10RPGrpModelFUsPCcUcUlUl(
        (u16)handle, lbl_80387EA0 + 0x52A, 3, 0, 0);
    *(void**)(p + 0x2C) = pModel;
    *(u8*)((u8*)pModel + 1) = 7;
    pAnm = *(void**)((u8*)pModel + 0x2C);
    CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(pAnm, 0, 2);
    for (anmIdx = 0; anmIdx < 2; anmIdx++) {
        ppVtbl = (void**)*(void**)pAnm;
        (*(void (*)(void*, s32, u8, u16, char*, s32))(ppVtbl[4]))(
            pAnm, 0, anmIdx, (u16)handle, lbl_804BDCF8[anmIdx], 0);
    }
    CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(pAnm, 1, 1);
    ppVtbl = (void**)*(void**)pAnm;
    (*(void (*)(void*, s32, s32, u16, char*, s32))(ppVtbl[4]))(
        pAnm, 1, 0, (u16)handle, lbl_80387EA0 + 0x52A, 0);

    for (outer = 0; outer < 2; outer++) {
        for (mid = 0; mid < 10; mid++) {
            for (inner = 0; inner < 8; inner++) {
                pModel = Construct__10RPGrpModelFUsPCcUcUlUl(
                    (u16)handle, ((char**)lbl_803C2AC0)[outer * 10 + mid], 3, 0,
                    0x108);
                *(void**)(p + 0x5C + outer * 0x140 + mid * 0x20 + inner * 4) =
                    pModel;
                *(u8*)((u8*)pModel + 1) = 7;
                pAnm = *(void**)((u8*)pModel + 0x2C);
                CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(pAnm, 1,
                                                                     3);
                for (i = 0; i < 3; i++) {
                    ppVtbl = (void**)*(void**)pAnm;
                    (*(void (*)(void*, s32, u8, u16, char*, s32))(
                        ppVtbl[4]))(pAnm, 1, (u8)i, (u16)handle,
                                   ((char**)lbl_803C2B10)[i], 0);
                    s32 n = (*(s32(*)(void*, s32, u8))(ppVtbl[0x13]))(
                        pAnm, 1, (u8)i);
                    if (*(s32*)(p + 0x3C) > n) {
                        n = *(s32*)(p + 0x3C);
                    }
                    *(s32*)(p + 0x3C) = n;
                }
            }
        }
    }
    *(s32*)(p + 0x3C) = 0x50;
    return pObj;
}
