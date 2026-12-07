#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysMessage.h>

/**
 * @brief Object operated on by this unit
 */
struct Unk80206A10 {
    // total size: 0xC
    RPSysLayout* pLayout; // offset 0x0, size 0x4
    u8 pad_04[0x8 - 0x4];  // offset 0x4, size 0x4
    u8 field_0x8;         // offset 0x8, size 0x1
};

/**
 * @brief Stores a value in an array
 */
extern "C" void fn_80206A10(u8* pObj, int index, u32 value) {
    *(u32*)(pObj + 0x10 + index * 4) = value;
}

/**
 * @brief Loads a value from an array
 */
extern "C" u32 fn_80206A20(u8* pObj, int index) {
    return *(u32*)(pObj + 0x10 + index * 4);
}

/**
 * @brief Clears a flag
 */
extern "C" void fn_80206B24(Unk80206A10* pObj) {
    pObj->field_0x8 = 0;
}

/**
 * @brief Sets a flag
 */
extern "C" void fn_80206B30(Unk80206A10* pObj) {
    pObj->field_0x8 = 1;
}

/**
 * @brief Draws the layout when the flag is set
 */
extern "C" void fn_80206B3C(Unk80206A10* pObj) {
    if (pObj->field_0x8) {
        pObj->pLayout->draw();
    }
}

/**
 * @brief Clears the first word of an object
 */
extern "C" void fn_80206C9C(u8* pObj) {
    *(u32*)pObj = 0;
}

/**
 * @brief Object constructed by this unit
 */
struct Unk80206A70 {
    // total size: 0x24
    u32 vt; // offset 0x0, size 0x4
    union {
        struct {
            u32 field_0x4;  // offset 0x4, size 0x4
            u32 field_0x8;  // offset 0x8, size 0x4
            u32 field_0xC;  // offset 0xC, size 0x4
            u32 field_0x10; // offset 0x10, size 0x4
            u32 field_0x14; // offset 0x14, size 0x4
            u32 field_0x18; // offset 0x18, size 0x4
            u32 field_0x1C; // offset 0x1C, size 0x4
            u32 field_0x20; // offset 0x20, size 0x4
        };
        struct {
            u32 field_0x4;  // offset 0x4, size 0x4
            u32 field_0x8;  // offset 0x8, size 0x4
            u32 field_0xC;  // offset 0xC, size 0x4
            u32 field_0x10; // offset 0x10, size 0x4
            u32 field_0x14; // offset 0x14, size 0x4
            u32 field_0x18; // offset 0x18, size 0x4
            u32 field_0x1C; // offset 0x1C, size 0x4
            u32 field_0x20; // offset 0x20, size 0x4
        } key;
    };
};

// Extern Data
extern "C" u32 lbl_803C34D8[];

/**
 * @brief Constructor
 */
extern "C" void fn_80206A70(Unk80206A70* pObj, u32 arg10, u32 arg14) {
    pObj->vt = (u32)lbl_803C34D8;
    pObj->field_0x4 = 5;
    pObj->field_0x8 = 3;
    pObj->field_0xC = 3;
    pObj->field_0x1C = 0;
    pObj->field_0x20 = 0;
    pObj->field_0x18 = 0;
    pObj->field_0x10 = arg10;
    pObj->field_0x14 = arg14;
}

/**
 * @brief Constructor
 */
extern "C" void fn_80206AAC(Unk80206A70* pObj, u32 arg10) {
    pObj->vt = (u32)lbl_803C34D8;
    pObj->field_0x4 = 5;
    pObj->field_0x8 = 3;
    pObj->field_0xC = 3;
    pObj->field_0x1C = 0;
    pObj->field_0x20 = 0;
    pObj->field_0x14 = 0;
    pObj->field_0x18 = 0;
    pObj->field_0x10 = arg10;
}

/**
 * @brief Constructor
 */
extern "C" void fn_80206AE8(Unk80206A70* pObj) {
    pObj->vt = (u32)lbl_803C34D8;
    pObj->field_0x4 = 5;
    pObj->field_0x8 = 3;
    pObj->field_0xC = 3;
    pObj->field_0x1C = 0;
    pObj->field_0x20 = 0;
    pObj->field_0x10 = 0;
    pObj->field_0x14 = 0;
    pObj->field_0x18 = 0;
}

/**
 * @brief Calculates the layout when the flag is set
 */
extern "C" void fn_80206B54(Unk80206A10* pObj) {
    if (pObj->field_0x8) {
        pObj->pLayout->calc();
    }
}

// Extern Data
extern "C" f32 lbl_804C21F8;

// Extern Functions

/**
 * @brief Tests whether a value is 6
 */
extern "C" bool fn_80205E84(u8* pObj) {
    return *(s32*)(pObj + 0x4) == 6;
}

/**
 * @brief Creates this object's resource accessor
 */
extern "C" void fn_80206318(u8* pObj) {
    *(RPSysLytResAccessor**)(pObj + 0x6C) = RPSysLytResAccessor::create(NULL);
}

/**
 * @brief Scales a value for the NTSC-U region
 */
extern "C" f32 fn_8020634C(f32 value) {
    RPSysProjectLocal* pLocal = RPSysProjectLocal::instance();
    if (pLocal == NULL) {
        return value;
    }
    if (pLocal->getRegion() != RPSysProjectLocal::ERegion_NTSC_U) {
        return value;
    }
    return lbl_804C21F8 * value;
}

/**
 * @brief Frees an object when the flag is set
 */
extern "C" void* fn_80206A30(void* pBlock, int freeFlag) {
    if (pBlock != NULL && freeFlag > 0) {
        ::operator delete(pBlock);
    }
    return pBlock;
}

// Extern Data
extern "C" u8 lbl_803C34A8[];
extern "C" u32 lbl_8038A2F0[];
extern "C" u8 lbl_8038A308[];
extern "C" const char* lbl_803C3490[];
extern "C" char* lbl_804BDD58;
extern "C" char* lbl_804BDD5C;

// Extern Functions
extern "C" void fn_801CB574(void* pObj, u32 value);
extern "C" void fn_801CB57C(void* pObj, s32 index, u32 value);
extern "C" void fn_801CBA0C(void* pObj, RPSysLayout* pLayout);
extern "C" void fn_801CE404(void* pObj, u32 key, void* pValue);
extern "C" void* fn_801CBB00(void* pObj);
extern "C" void* fn_801CE528(void* pObj);

/**
 * @brief Sets up a message on this object's text box
 */
// TODO(fork): 77.24% scheduling: retail defers the 0x20 store and the message load in the setMessage argument setup
extern "C" void fn_80206030(u8* pObj, u32 index) {
    RPSysLayout* pLayout = *(RPSysLayout**)(pObj + 0x64);
    RPSysLytTextBox* pTextBox =
        pLayout->findTextBox(*(const char**)(lbl_803C34A8 + 0xC));
    u32* pEntry = lbl_8038A2F0 + index * 2;
    *(RPSysLytTextBox**)(pObj + 0x20) = pTextBox;
    pTextBox->setMessage((RPSysMessage*)*(u32*)(pObj + 0x74), pEntry[0],
                         pEntry[1], 0);
}

/**
 * @brief Scene object referenced by this unit's object
 */
struct Unk801CBB00 {
    // total size: 0xBC
    u8 unk0[0x30 - 0x0];  // offset 0x0, size 0x30
    u32 field_0x30;       // offset 0x30, size 0x4
    u8 unk34[0xB4 - 0x34]; // offset 0x34, size 0x80
    u8 field_0xB4;        // offset 0xB4, size 0x1
    u8 field_0xB5;        // offset 0xB5, size 0x1
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80206190 {
    // total size: 0x68
    u8 unk0[0x4 - 0x0];   // offset 0x0, size 0x4
    u32 field_0x4;        // offset 0x4, size 0x4
    u8 unk8[0xC - 0x8];   // offset 0x8, size 0x4
    nw4r::lyt::Pane* field_0xC;      // offset 0xC, size 0x4
    RPSysLytAnmObj* field_0x10;     // offset 0x10, size 0x4
    u8 unk14[0x28 - 0x14]; // offset 0x14, size 0x14
    u32 field_0x28;       // offset 0x28, size 0x4
    u8 unk2C[0x30 - 0x2C]; // offset 0x2C, size 0x4
    void* field_0x30;     // offset 0x30, size 0x4
    Unk801CBB00* field_0x34; // offset 0x34, size 0x4
    u8 unk38[0x4C - 0x38]; // offset 0x38, size 0x14
    u8 field_0x4C;        // offset 0x4C, size 0x1
    u8 field_0x4D;        // offset 0x4D, size 0x1
    u8 unk4E[0x54 - 0x4E]; // offset 0x4E, size 0x6
    nw4r::lyt::Pane* field_0x54;     // offset 0x54, size 0x4
    u8 unk58[0x64 - 0x58]; // offset 0x58, size 0xC
    RPSysLayout* field_0x64; // offset 0x64, size 0x4
    RPSysLytAnmObj* field_0x68; // offset 0x68, size 0x4
    RPSysLytResAccessor* field_0x6C; // offset 0x6C, size 0x4
    RPSysMessage* field_0x70; // offset 0x70, size 0x4
    RPSysMessage* field_0x74; // offset 0x74, size 0x4
};

/**
 * @brief Binds this object's animation to its layout panes
 */
extern "C" void fn_802060A4(Unk80206190* pObj) {
    RPSysLayout* pLayout = pObj->field_0x64;
    nw4r::lyt::Pane* pPane =
        pLayout->findPane((const char*)(lbl_8038A308 + 0x97));
    fn_801CB574(pObj->field_0x34, (u32)pPane);
    pObj->field_0x34->field_0x30 = 0;
    pObj->field_0x34->field_0xB4 = 0;
    pObj->field_0x34->field_0xB5 = 0;
    fn_801CE404(pObj->field_0x30, 0, pObj->field_0x34);
    nw4r::lyt::Pane* pPane2 = pLayout->findPane(lbl_803C3490[4]);
    pObj->field_0xC = pPane2;
    RPSysLayout::bindAnmObjToPane(pObj->field_0x10, pPane2, true);
    pObj->field_0x28 = 0;
    pObj->field_0x4C = 1;
    pObj->field_0x4D = 0;
    pObj->field_0x54 =
        pObj->field_0x64->findPane((const char*)(lbl_8038A308 + 0xD8));
    pObj->field_0x4 = 3;
    fn_801CBA0C(pObj->field_0x34, pObj->field_0x64);
}

/**
 * @brief Creates this object's layout, table and scene
 */
extern "C" void fn_80206190(Unk80206190* pObj, EGG::Archive* pArchive) {
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, (const char*)(lbl_8038A308 + 0xE1), 0);
    pObj->field_0x6C->mountArchive(pFile, NULL);
    RPSysLayout* pLayout = RPSysLayout::create(
        NULL, pObj->field_0x6C, (const char*)(lbl_8038A308 + 0xEE));
    pObj->field_0x64 = pLayout;
    void* pTable = ::operator new(0x324);
    if (pTable != NULL) {
        pTable = fn_801CE528(pTable);
    }
    pObj->field_0x30 = pTable;
    void* pScene = ::operator new(0xBC);
    if (pScene != NULL) {
        pScene = fn_801CBB00(pScene);
    }
    pObj->field_0x34 = (Unk801CBB00*)pScene;
    RPSysLytAnmObj* pAnmObj =
        pLayout->createAnmObj(NULL, pObj->field_0x6C, lbl_804BDD58);
    fn_801CB57C(pObj->field_0x34, 3, (u32)pAnmObj);
    pAnmObj = pLayout->createAnmObj(NULL, pObj->field_0x6C, lbl_804BDD58);
    fn_801CB57C(pObj->field_0x34, 0, (u32)pAnmObj);
    pObj->field_0x10 =
        pLayout->createAnmObj(NULL, pObj->field_0x6C, lbl_804BDD5C);
    void* pRes = RPSysResourceManager::GetMessageResource(
        (const char*)(lbl_8038A308 + 0x100));
    pObj->field_0x74 = new RPSysMessage(pRes, NULL);
    pRes = RPSysResourceManager::GetMessageResource(
        (const char*)(lbl_8038A308 + 0x113));
    pObj->field_0x70 = new RPSysMessage(pRes, NULL);
    pObj->field_0x68 = pObj->field_0x64->createAnmObj(
        NULL, pObj->field_0x6C, (const char*)(lbl_8038A308 + 0x126));
}

// TODO(fork): 87.65% registers: prologue field loads and the false-branch copy frame differ
/**
 * @brief Compares an entry against another and writes the chosen one out
 */
extern "C" s32 fn_80206670(Unk80206A70* pA, Unk80206A70* pB,
                           Unk80206A70* pOut) {
    Unk80206A70 tmp = *pB;
    tmp.field_0x4 = pA->field_0x4;
    tmp.field_0x8 = pA->field_0x8;
    tmp.field_0xC = pA->field_0xC;
    s32 result = 0;
    switch ((s32)pA->field_0x4) {
    case 1:
    case 3:
    case 4:
        if ((s32)pA->field_0x10 < (s32)tmp.field_0x10) {
            result = 1;
        }
        break;
    case 0:
        if ((s32)pA->field_0x8 == 0 && (s32)pA->field_0xC == 0) {
            if ((s32)pA->field_0x10 < (s32)tmp.field_0x10) {
                result = 1;
            } else if ((s32)pA->field_0x10 == (s32)tmp.field_0x10 &&
                       (s32)pA->field_0x14 < (s32)tmp.field_0x14) {
                result = 1;
            }
        } else if ((s32)pA->field_0x10 < (s32)tmp.field_0x10) {
            result = 1;
        }
        break;
    case 2:
        if ((s32)pA->field_0x8 == 2 ||
            ((s32)pA->field_0x8 == 0 && (s32)pA->field_0xC == 1)) {
            if ((s32)pA->field_0x10 > (s32)tmp.field_0x10) {
                result = 1;
            }
        } else if ((s32)pA->field_0x8 == 0 && (s32)pA->field_0xC == 0) {
            if ((s32)pA->field_0x10 < (s32)tmp.field_0x10) {
                result = 1;
            } else if ((s32)pA->field_0x10 == (s32)tmp.field_0x10 &&
                       (s32)pA->field_0x14 < (s32)tmp.field_0x14) {
                result = 1;
            }
        } else if ((s32)pA->field_0x10 < (s32)tmp.field_0x10) {
            result = 1;
        }
        break;
    default:
        if ((s32)pA->field_0x10 < (s32)tmp.field_0x10) {
            result = 1;
        }
        break;
    }
    if (result != 0) {
        pOut->key = tmp.key;
    } else {
        Unk80206A70 a = *pA;
        pOut->key = a.key;
    }
    return result;
}

// TODO(fork): 76.66% registers: callee-saved allocation and frame differ; loop bodies match
/**
 * @brief Copies an entry array sorted by the comparison above
 */
extern "C" void fn_80206370(Unk80206A70* pSrc, Unk80206A70* pDst, s32 count) {
    Unk80206A70* pSrcEnt = pSrc;
    Unk80206A70* pDstEnt = pDst;
    s32 i = 0;
    do {
        pDstEnt->key = pSrcEnt->key;
        pSrcEnt++;
        pDstEnt++;
        i++;
    } while (i < count);
    if (count == 1) {
        return;
    }
    Unk80206A70 tmp;
    fn_80206AE8(&tmp);
    Unk80206A70* pCur = pDst;
    for (s32 j = 0; j < count - 1; j++) {
        Unk80206A70* pEntry = &pDst[j + 1];
        u32* pF4 = &pDst[j + 1].field_0x4;
        u32* pF8 = &pDst[j + 1].field_0x8;
        u32* pFC = &pDst[j + 1].field_0xC;
        u32* pF10 = &pDst[j + 1].field_0x10;
        u32* pF1C = &pDst[j + 1].field_0x1C;
        u32* pF20 = &pDst[j + 1].field_0x20;
        for (s32 k = j + 1; k < count; k++) {
            if (fn_80206670(pCur, pEntry, &tmp) == 0) {
                pEntry++;
                continue;
            }
            for (s32 m = k; m > j + 1; m--) {
                pDst[m].key = pDst[m - 1].key;
            }
            *pF4 = pCur->field_0x4;
            *pF8 = pCur->field_0x8;
            *pFC = pCur->field_0xC;
            pF10[0] = pCur->field_0x10;
            pF10[1] = pCur->field_0x14;
            pF10[2] = pCur->field_0x18;
            *pF1C = pCur->field_0x1C;
            *pF20 = pCur->field_0x20;
            pCur->key = tmp.key;
            pEntry++;
        }
        pCur++;
    }
    pDst[0].field_0x1C = 0;
    for (s32 n = 1; n < count; n++) {
        if (fn_80206670(&pDst[n], &pDst[n - 1], &tmp) != 0) {
            pDst[n].field_0x1C = n;
        } else {
            pDst[n].field_0x1C = pDst[n - 1].field_0x1C;
        }
    }
}

/**
 * @brief Binds this object's animation to the layout
 */
extern "C" void fn_80206B6C(u8* pObj) {
    (*(RPSysLayout**)pObj)->reset();
    (*(RPSysLayout**)pObj)->unbindAllAnmObj();
    (*(RPSysLayout**)pObj)->bindAnmObj(*(RPSysLytAnmObj**)(pObj + 0x4));
    RPSysLytAnmObj* pAnmObj = *(RPSysLytAnmObj**)(pObj + 0x4);
    *(f32*)((u8*)pAnmObj + 0x14) = (f32)*(s16*)((u8*)pAnmObj + 0x8);
    *(u8*)((u8*)pAnmObj + 0x5) = 0;
    *(u16*)((u8*)pAnmObj + 0x6) = 1;
    *(u8*)(pObj + 0x8) = 0;
}

// Extern Data
extern "C" u8 lbl_8038A450[];

/**
 * @brief Creates this object's layout and text box
 */
extern "C" void fn_80206BEC(u8* pObj, EGG::Archive* pArchive,
                           RPSysMessage* pMessage) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, (const char*)lbl_8038A450, NULL);
    pAccessor->mountArchive(pFile, NULL);
    *(RPSysLayout**)pObj = RPSysLayout::create(NULL, pAccessor,
                                              (const char*)(lbl_8038A450 + 0xB));
    *(RPSysLytAnmObj**)(pObj + 0x4) =
        (*(RPSysLayout**)pObj)
            ->createAnmObj(NULL, pAccessor, (const char*)(lbl_8038A450 + 0x1B));
    RPSysLytTextBox* pTextBox =
        (*(RPSysLayout**)pObj)->findTextBox((const char*)(lbl_8038A450 + 0x34));
    pTextBox->setMessage(pMessage, 0x65CC, 0, 0);
}
