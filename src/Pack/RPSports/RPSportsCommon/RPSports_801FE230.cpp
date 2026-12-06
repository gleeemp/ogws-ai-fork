#include <Pack/types_pack.h>
#include <Pack/RPSystem.h>
#include <Pack/RPKernel.h>
#include <Pack/RPAudio.h>
#include <Pack/RPUtility/RPUtlRandom.h>

// Extern Functions
extern "C" void fn_801CFD64(void* pObj);
extern "C" void fn_801CFE90(void* pObj);
extern "C" void fn_801CFFE8(void* pObj);
extern "C" void fn_801CE228(void* pObj, void* pArg);
extern "C" void fn_801C9778(void* pObj, u32 arg);
extern "C" void* __nw(u32 size);
extern "C" void fn_801D0044(void* pObj, void* pArg, u32 arg);
extern "C" void* create__19RPSysLytResAccessorFPQ23EGG4Heap(void* pHeap);
extern "C" void fn_801D6E40(void* pLayout, u32 arg, u32 arg2, void* pMsg, u32 id, u32 id2, ...);
extern "C" void fn_801CE31C(void* pLayout, s32 idx, s32 mode, void* pArg);
extern "C" void* fn_801CE134(void* pLayout, s32 idx);
extern "C" void fn_801C8A08(void* pObj, void* pArg);
extern "C" void fn_801D6224(void* pLayout, s32, s32, void* pMsg, u32 id, u32 id2, ...);
extern "C" void fn_801FDDB0(void* pObj);
extern "C" void fn_801D715C(void* pObj);
extern "C" void fn_801CE28C(void* pLayout, Vec2 pos, void* pArg);
extern "C" s32 fn_801F93C4(void* pMgr, s32 index);
extern "C" s32 fn_801CFCD4(void* pObj);
extern "C" s32 fn_801CFCC4(void* pObj);
extern "C" void fn_801CFCE8(void* pObj);
extern "C" void fn_801CFEA8(void* pObj);
extern "C" void fn_80206AE8(void* pObj);
extern "C" void fn_80206A30(void* pObj, s32 freeFlag);
extern "C" void fn_801F90E0(void* pOut, void* pMgr, s32 index);
extern "C" void fn_80206370(void* pObj, void* pObj2, s32 count);
extern "C" void fn_802005BC(void* pIcon, const void* pBlock);
extern "C" void fn_801FFFBC(void* pIcon);
extern "C" void fn_801FDFB4(void* pObj, void* pLayout);
extern "C" void fn_801FDEA4(void* pObj, void* pLayout);
extern "C" void* findTextBox__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void* findPane__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(void* pTextBox, void* pMsg, u32 id, u32 id2, s32 arg, ...);
extern "C" void draw__11RPSysLayoutFv(void* pLayout);
extern "C" u32 fn_801F9390(void* pMgr, u32 id);
extern "C" void* fn_801F84B8(u32 arg);
extern "C" void fn_801AF40C();
extern "C" void fn_801F18E8(void* pObj);
extern "C" void drawKokeshiIcon__11RPSysLayoutFP11RPGrpScreenPQ34nw4r3lyt4PaneP16RPSysKokeshiIcon8_GXColor(
    void* pLayout, void* pPane, void* pIcon, struct UnkGXColor color);

/**
 * @brief Color, as seen by this unit
 */
struct UnkGXColor {
    u8 r; // at 0x0
    u8 g; // at 0x1
    u8 b; // at 0x2
    u8 a; // at 0x3
};

/**
 * @brief Sub-object with a flag byte, as seen by this unit
 */
struct UnkSub {
    u8 pad_00[0xB7];  // at 0x0
    u8 unkB7_1 : 7;   // at 0xB7
    u8 unkB7_0 : 1;   // at 0xB7
};

extern "C" void fn_801FF234(f32* pOut, void*, const f32* pIn) __attribute__((never_inline));
extern "C" Vec2* getActiveCursorPos__18RPSysCursorDrawMgrCFv(void* pMgr);

/**
 * @brief Icon parameter block, as seen by this unit
 */
struct UnkIconBody {
    u32 unk00; // at 0x0
    u32 unk04; // at 0x4
    u32 unk08; // at 0x8
    u32 unk0C; // at 0xC
    u32 unk10; // at 0x10
    u32 unk14; // at 0x14
    u32 unk18; // at 0x18
    u32 unk1C; // at 0x1C
};

/**
 * @brief Copies an icon's parameters onto the icon
 */
extern "C" void fn_802005BC(void* pIcon, const void* pBlock) {
    const UnkIconBody* pSrc = (const UnkIconBody*)((const u8*)pBlock + 0x4);
    *(UnkIconBody*)((u8*)pIcon + 0x44) = *pSrc;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_801FF948() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_801FFEBC() {}

/**
 * @brief Sets a byte of the object's sub-object
 */
extern "C" void fn_801FF94C(u8* pObj, u8 value) {
    *((u8*)(*(u32*)(pObj + 0x4)) + 0x21) = value;
}

/**
 * @brief Sets one of four flags, or a flag at an index
 */
extern "C" void fn_801FF958(u8* pObj, s32 index) {
    if (index < 0) {
        pObj[0xF] = 1;
        pObj[0xE] = 1;
        pObj[0xD] = 1;
        pObj[0xC] = 1;
    } else {
        pObj[index + 0xC] = 1;
    }
}

/**
 * @brief Clears four flags
 */
extern "C" void fn_801FF988(u8* pObj) {
    pObj[0xF] = 0;
    pObj[0xE] = 0;
    pObj[0xD] = 0;
    pObj[0xC] = 0;
}

/**
 * @brief Tests whether a field is zero
 */
extern "C" u32 fn_801FF9A0(u32* pObj) {
    return pObj[2] == 0;
}

/**
 * @brief Tests whether a field is zero or three
 */
extern "C" s32 fn_801FF9B0(s32* pObj) {
    s32 value = pObj[2];
    s32 result = 1;
    if (value != 0 && value != 3) {
        result = 0;
    }
    return result;
}

/**
 * @brief Sets the sub-object's position
 */
extern "C" void fn_801FEE6C(u8* pObj, const Vec2* pSrc) {
    u8* pDst = *(u8**)(pObj + 0xA4);
    f32 x = pSrc->x;
    f32 y = pSrc->y;
    *(f32*)(pDst + 0x2C) = x;
    *(f32*)(pDst + 0x30) = y;
    Vec v;
    v.x = x;
    v.y = y;
    v.z = 0.0f;
    *(f32*)(pDst + 0x34) = v.z;
}

/**
 * @brief Tests whether a field is three
 */
extern "C" s32 fn_801FEEA0(u32* pObj) {
    return pObj[1] == 3;
}

/**
 * @brief Tests whether a field is one
 */
extern "C" s32 fn_801FEEB4(u32* pObj) {
    return pObj[1] == 1;
}

/**
 * @brief Sets a float member
 */
extern "C" void fn_801FFCF8(u8* pObj, f32 value) {
    *(f32*)(pObj + 0x10) = value;
}

/**
 * @brief Sets a word member
 */
extern "C" void fn_801FFE88(u8* pObj, u32 value) {
    *(u32*)(pObj + 0x4) = value;
}

/**
 * @brief Sets a word member
 */
extern "C" void fn_801FFE90(u8* pObj, u32 value) {
    *(u32*)(pObj + 0x0) = value;
}

/**
 * @brief Initializes the members of a small struct
 */
extern "C" void fn_801FFE98(u8* pObj) {
    *(u32*)(pObj + 0x0) = 0;
    *(u32*)(pObj + 0x4) = 0;
    *(f32*)(pObj + 0xC) = 0.0f;
    *(f32*)(pObj + 0x10) = 1.0f;
    *(u32*)(pObj + 0x8) = 0;
}

/**
 * @brief Resets flags and a counter
 */
extern "C" void fn_801FFEC0(u8* pObj) {
    u32 flags = *(u32*)(pObj + 0x6C);
    *(u32*)(pObj + 0x18) = 0;
    *(u32*)(pObj + 0x6C) = flags | 1;
    *(u32*)(pObj + 0x84) = 0x3C;
}

/**
 * @brief Releases the sub-object and resets the state
 */
extern "C" void fn_801FFC74(u8* pObj) {
    fn_801CFFE8(*(void**)(pObj + 0x4));
    *(u32*)(pObj + 0x8) = 0;
}

/**
 * @brief Creates the sub-object
 */
extern "C" void fn_801FFCAC(u8* pObj, void* pArg) {
    void* pNew = __nw(0x24);
    *(void**)(pObj + 0x4) = pNew;
    fn_801D0044(pNew, pArg, 0);
}

/**
 * @brief Initializes the sub-object
 */
extern "C" void fn_801FF9D0(u8* pObj, u32, u32 value) {
    fn_801CFD64(*(void**)(pObj + 0x4));
    *(u32*)(pObj + 0x0) = value;
    *(u32*)(pObj + 0x8) = 1;
}

/**
 * @brief Draws the sub-object
 */
extern "C" void fn_801FFA18(u8* pObj) {
    fn_801CFE90(*(void**)(pObj + 0x4));
}

/**
 * @brief Clears the object's display state
 */
extern "C" void fn_801FEF64(u8* pObj) {
    u8* pSub = *(u8**)(pObj + 0xA4);
    pSub[0xB7] &= ~1;
    fn_801CE228(*(void**)(pObj + 0x24), *(void**)(pObj + 0xBC));
    fn_801CE228(*(void**)(pObj + 0x64), *(void**)(pObj + 0xBC));
    fn_801C9778(pObj + 0xC8, 0);
}

/**
 * @brief Initializes the layout accessor and the cursor state
 */
extern "C" void fn_801FF904(u8* pObj) {
    *(void**)(pObj + 0x320) = create__19RPSysLytResAccessorFPQ23EGG4Heap(NULL);
    *(u32*)(pObj + 0x90) = 0;
    *(u32*)(pObj + 0x94) = 0;
    *(u32*)(pObj + 0x88) = 0;
}

// Extern Data
extern u8* lbl_804BF708;
extern u32 lbl_80388F90[];
extern u32 lbl_80388FA8[];
extern u8* spActiveController__19RPSysCoreController;
extern u8* spInstance__18RPSysCursorDrawMgr;
extern void* lbl_803C3138[];
extern u32 lbl_80388F68[];
extern char lbl_80389028[];
extern u8* lbl_804BF720;
extern u32 lbl_803C34D8;
extern char lbl_803895C0[];
extern u8* spInstance__18RPSysCursorDrawMgr;
extern void* lbl_803C3138[];
extern u32 lbl_80388F68[];
extern char lbl_80389028[];
extern u8* lbl_804BF720;
extern u32 lbl_803C34D8;
extern char lbl_803895C0[];
extern void* lbl_804BF740;
extern void* spCurrentScreen__13RPGrpRenderer;
extern u8 lbl_804C218C;
extern u8 lbl_804C218D;
extern u8 lbl_804C218E;
extern s32 sTVMode__Q23EGG6Screen;
extern u16 sTVModeWidths__Q23EGG6Screen[2];
extern u16 sTVModeHeights__Q23EGG6Screen[2];

/**
 * @brief Starts the training menu
 */
extern "C" void fn_801FEFC0(u8* pObj) {
    fn_801FDDB0(pObj);
    if (*(s32*)(pObj + 0x33C) != -1) {
        *(s32*)(pObj + 0x20) = 3;
    } else {
        *(s32*)(pObj + 0x20) = 5;
    }
    *(u32*)(pObj + 0x4) = 2;

    u8* pAnm = *(u8**)(pObj + 0xC4);
    s32 height = *(s16*)(pAnm + 0xA) - *(s16*)(pAnm + 0x8);
    f32 scale = *(f32*)(pAnm + 0x10);
    *(s32*)(pObj + 0x84) = (s32)((f32)height / scale);
    *(f32*)(pAnm + 0x14) = (f32) * (s16*)(pAnm + 0x8);
    *(u8*)(pAnm + 0x5) = 0;
    *(u16*)(pAnm + 0x6) = 1;

    u8* pSub = *(u8**)(pObj + 0xA4);
    pSub[0xB7] = (pSub[0xB7] & 0xFE) | 1;
    fn_801D715C(*(void**)(pObj + 0xC0));
    fn_801D6E40(*(void**)(pObj + 0xC0), 0, 1, *(void**)(pObj + 0x324), lbl_80388F90[2],
                lbl_80388F90[3], 0);
}

/**
 * @brief Initializes the controller state from the global input data
 */
extern "C" void fn_801FF500(u8* pObj) {
    u8* pData = lbl_804BF708;
    s32 mode = *(s32*)(pData + 0x8);
    s32 state = *(s32*)(pData + 0x4);
    s32 offset = *(s32*)(pData + 0xC);

    *(s32*)(pObj + 0x33C) = -1;
    *(u8*)(pObj + 0x32C) = 1;
    *(u8*)(pObj + 0x32D) = 1;
    *(u8*)(pObj + 0x32E) = 1;
    *(u8*)(pObj + 0x32F) = 1;
    *(u8*)(pObj + 0x330) = 1;
    *(u8*)(pObj + 0x331) = 1;
    *(u8*)(pObj + 0x332) = 1;
    *(u8*)(pObj + 0x333) = 1;
    *(u8*)(pObj + 0x334) = 1;
    *(u8*)(pObj + 0x335) = 1;
    *(u8*)(pObj + 0x336) = 1;
    *(u8*)(pObj + 0x337) = 1;
    *(u8*)(pObj + 0x338) = 1;
    *(u8*)(pObj + 0x339) = 1;
    *(u8*)(pObj + 0x33A) = 1;

    switch (state) {
    case 0:
        state = 1;
        break;
    case 1:
        state = 0;
        break;
    case 2:
        state = 3;
        break;
    case 3:
        state = 4;
        break;
    case 4:
        state = 2;
        break;
    }

    if (mode == 2) {
        *(u32*)(pObj + 0x88) = 0;
        return;
    }
    *(u32*)(pObj + 0x88) = offset + state * 3;
}

/**
 * @brief Input data, as seen by this unit
 */
struct UnkInput {
    u32 words[0x21]; // at 0x0
};

/**
 * @brief Positions the layout's cursor
 */
extern "C" void fn_801FF1F4(u8* pObj, const Vec2* pPos) {
    fn_801CE28C(*(void**)(pObj + 0x24), *pPos, *(void**)(pObj + 0xBC));
}

/**
 * @brief Updates the cursor position
 */
extern "C" s32 fn_801FF2A8(u8* pObj) {
    UnkInput input = *(UnkInput*)(spActiveController__19RPSysCoreController + 0x14);

    *(f32*)(pObj + 0xA8) = -5000.0f;
    *(f32*)(pObj + 0xAC) = -5000.0f;
    if (((s8*)&input)[0x5E] > 0) {
        Vec2* pPos = getActiveCursorPos__18RPSysCursorDrawMgrCFv(spInstance__18RPSysCursorDrawMgr);
        *(Vec2*)(pObj + 0xA8) = *pPos;
        Vec2 src = *(Vec2*)(pObj + 0xA8);
        Vec2 dst;
        fn_801FF234((f32*)&dst, pObj, (const f32*)&src);
        *(f32*)(pObj + 0xB0) = dst.x;
        *(f32*)(pObj + 0xB4) = dst.y;
        return 1;
    }
    return 0;
}

/**
 * @brief Updates the training game availability and saves it
 */
extern "C" void fn_801FF36C(u8* pObj) {
    *(RPSysSaveDataMgr**)(pObj + 0x340) = NULL;
    *(RPSysSaveDataMgr**)(pObj + 0x340) = RPSysSaveDataMgr::instance();

    RPSportsSystemData data = (*(RPSysSaveDataMgr**)(pObj + 0x340))->getSportsSystemData();

    s32 selected = 0;
    for (s32 i = 0; i < 15; i++) {
        if (data.isGameOpen(i)) {
            if (i % 3 != 0) {
                selected = i;
            }
        }
    }

    if (data.isGameOpenDemo(selected) != 1) {
        if (selected % 3 != 0) {
            data.setGameOpenDemo(selected, true);
            *(s32*)(pObj + 0x33C) = selected;
        }
    } else {
        *(s32*)(pObj + 0x33C) = -1;
    }

    for (s32 row = 0; row < 5; row++) {
        for (s32 col = 0; col < 3; col++) {
            s32 idx = col + row * 3;
            if (col == 0) {
                *(u8*)(pObj + 0x32C + idx) = 1;
                data.setGameOpenDemo(idx, true);
            } else if (data.isGameOpenDemo(idx) == 1) {
                *(u8*)(pObj + 0x32C + idx) = 1;
            } else {
                *(u8*)(pObj + 0x32C + idx) = 0;
            }
        }
    }

    for (s32 i = 0; i < 15; i++) {
        data.setGameOpen(i, false);
    }

    (*(RPSysSaveDataMgr**)(pObj + 0x340))->setSportsSystemData(data);
    (*(RPSysSaveDataMgr**)(pObj + 0x340))->saveAsync();
}

/**
 * @brief Menu object, as seen by this unit
 */
struct UnkMenuObj {
    u8 pad_00[0xC];     // at 0x0
    void* textBoxes[5]; // at 0xC
};

/**
 * @brief Sub-object with virtual functions, as seen by this unit
 */
class UnkVirtual {
public:
    virtual void v0(void* pArg); // at 0x8
    virtual void v1();           // at 0xC
};

/**
 * @brief Creates the training menu layout and its resources
 */
extern "C" void fn_801FF6F0(u8* pObj, EGG::Archive* pArchive, void* arg,
                            EGG::Archive* pEffectArchive) {
    void* pFile = RPSysResourceManager::GetFileFromArchive(pArchive, lbl_80389028 + 0x4C3, NULL);
    (*(RPSysLytResAccessor**)(pObj + 0x320))->mountArchive(pFile, NULL);

    *(RPSysLayout**)(pObj + 0xBC) =
        RPSysLayout::create(NULL, *(RPSysLytResAccessor**)(pObj + 0x320), lbl_80389028 + 0x4D0);
    *(RPSysLytAnmObj**)(pObj + 0xC4) =
        (*(RPSysLayout**)(pObj + 0xBC))
            ->createAnmObj(NULL, *(RPSysLytResAccessor**)(pObj + 0x320), lbl_80389028 + 0x4E2);
    (*(u8**)(pObj + 0xC4))[0x4] = 0;
    (*(RPSysLayout**)(pObj + 0xBC))
        ->bindAnmObjToPane(*(RPSysLytAnmObj**)(pObj + 0xC4), lbl_80389028 + 0x3C8, true);

    u8* pAnmBytes = *(u8**)(pObj + 0xC4);
    s32 height = *(s16*)(pAnmBytes + 0xA) - *(s16*)(pAnmBytes + 0x8);
    f32 scale = *(f32*)(pAnmBytes + 0x10);
    *(s32*)(pObj + 0x84) = (s32)((f32)height / scale);

    ((UnkVirtual*)(pObj + 0xC8))->v0(arg);

    void* pMsgRes = RPSysResourceManager::GetMessageResource(lbl_80389028 + 0x4FF);
    *(RPSysMessage**)(pObj + 0x328) = new RPSysMessage(pMsgRes, NULL);

    fn_801FDFB4(pObj, *(void**)(pObj + 0xBC));

    void* pMsgRes2 = RPSysResourceManager::GetMessageResource(lbl_80389028 + 0x512);
    *(RPSysMessage**)(pObj + 0x324) = new RPSysMessage(pMsgRes2, NULL);

    void* pRes1 = RPSysResourceManager::GetFileFromArchive(pEffectArchive, lbl_80389028 + 0x525, NULL);
    void* pRes2 = RPSysResourceManager::GetFileFromArchive(pEffectArchive, lbl_80389028 + 0x542, NULL);
    RPSysEffectCreator* pCreator = *(RPSysEffectCreator**)(lbl_804BF720 + 0x34);
    pCreator->setEffectResource(pRes1, pRes2);

    if (sTVMode__Q23EGG6Screen == 1) {
        *(RPSysEffect**)(pObj + 0x344) = new RPSysEffect(lbl_80389028 + 0x55F, 2, 0);
    } else {
        *(RPSysEffect**)(pObj + 0x344) = new RPSysEffect(lbl_80389028 + 0x56E, 2, 0);
    }
}

/**
 * @brief Icon entry, as seen by this unit
 */
struct UnkIconEntry {
    u32 unk00;      // at 0x0
    u32 data[7];    // at 0x4
    s32 index;      // at 0x20
};

extern "C" void fn_801FF234(f32* pOut, void*, const f32* pIn)
    __attribute__((never_inline)) {
    pOut[0] = pIn[0] / (f32)(u16)((u32)sTVModeWidths__Q23EGG6Screen[sTVMode__Q23EGG6Screen] >> 1);
    pOut[1] = pIn[1] / (f32)(u16)((u32)sTVModeHeights__Q23EGG6Screen[sTVMode__Q23EGG6Screen] >> 1);
}

extern u32 lbl_80389610[10];

struct OffsetTable {
    s32 values[10];
};

extern "C" void ChangeExpression__19RPSysKokeshiManagerFP10RPGrpModel13RFLExpression(void* pModel, s32 expr);

