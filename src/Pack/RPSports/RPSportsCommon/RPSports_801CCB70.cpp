#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPKernel/RPSysLayout.h>

#include <nw4r/lyt.h>

#include <cstdio>

extern "C" {
// Extern Functions
void fn_801FFC74(void* pArg);

// Extern Data
void* lbl_804BF730;

//! Layout resource and pane names loaded by this unit
const char lbl_803839A8[];
}

/**
 * @brief Entry of the table handled by fn_801CCB70 and neighbours
 */
struct Unk801CCB70Entry {
    u8 isValid;    // at 0x0
    u8 pad_01[3];  // at 0x1
    u32 value;     // at 0x4
};

/**
 * @brief Table of entries, indexed directly
 */
struct Unk801CCB70Table {
    // total size: 0x40
    Unk801CCB70Entry entries[8]; // at 0x0
};

/**
 * @brief Pair of animations of one player
 */
struct Unk801CCC00AnmPair {
    RPSysLytAnmObj* pOffAnmObj; // at 0x0
    RPSysLytAnmObj* pOnAnmObj;  // at 0x4
};

/**
 * @brief Object holding a layout, operated on by this unit
 */
struct Unk801CCC00 {
    // total size: 0x78
    u8 pad_00[0xC];                  // at 0x0
    RPSysLayout* pLayout;            // at 0xC
    RPSysLytAnmObj* pInAnmObj;       // at 0x10
    RPSysLytAnmObj* pOutAnmObj;      // at 0x14
    u32 state;                       // at 0x18
    nw4r::lyt::Pane* pPanes[4];      // at 0x1C
    nw4r::lyt::Pane* pStrapPane;     // at 0x2C
    Unk801CCC00AnmPair anmPairs[4];  // at 0x30
    s32 field_50;                    // at 0x50
    s32 field_54;                    // at 0x54
    s32 field_58;                    // at 0x58
    s32 field_5C;                    // at 0x5C
    RPSysLytTextBox* pNameTextBox;   // at 0x60
    u32 field_64;                    // at 0x64
    RPSysLytPicture* pBasePicture;   // at 0x68
    u8 field_6C;                     // at 0x6C
    u8 pad_6D[0x3];                  // at 0x6D
    u32 field_70;                    // at 0x70
    u8 field_74;                     // at 0x74
    u8 pad_75[0x3];                  // at 0x75
};

/**
 * @brief Object with a one-byte field set by fn_801CD374
 */
struct Unk801CD374 {
    u8 pad_00[0x4]; // at 0x0
    u8 field_04;    // at 0x4
};

/**
 * @brief Gets the value of the given table entry
 *
 * @param pTable Table of entries
 * @param idx Entry index
 * @return Entry value, or -1 when the entry is unused
 */
extern "C" s32 fn_801CCB70(Unk801CCB70Table* pTable, u32 idx) {
    if (!pTable->entries[idx].isValid) {
        return -1;
    }

    return pTable->entries[idx].value;
}

/**
 * @brief Tests whether the given table entry is used
 *
 * @param pTable Table of entries
 * @param idx Entry index
 */
extern "C" u8 fn_801CCB94(Unk801CCB70Table* pTable, u32 idx) {
    return pTable->entries[idx].isValid;
}

/**
 * @brief Sets the value of the given table entry
 *
 * @param pTable Table of entries
 * @param idx Entry index
 * @param value Value to store
 */
extern "C" void fn_801CCBA0(Unk801CCB70Table* pTable, u32 idx, u32 value) {
    pTable->entries[idx].isValid = TRUE;
    pTable->entries[idx].value = value;
}

/**
 * @brief Clears every entry of the table
 *
 * @param pTable Table of entries
 */
extern "C" void fn_801CCBB8(Unk801CCB70Table* pTable) {
    for (u32 i = 0; i < 8; i++) {
        pTable->entries[i].isValid = FALSE;
        pTable->entries[i].value = 0;
    }
}

/**
 * @brief Tests whether the object is in its idle state
 *
 * @param pObj Object to test
 */
extern "C" bool fn_801CCC00(Unk801CCC00* pObj) {
    return pObj->state == 0;
}

/**
 * @brief Draws the associated layout
 *
 * @param pObj Object holding the layout
 */
extern "C" void fn_801CCC10(Unk801CCC00* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Creates the layout of the object and finds its panes
 *
 * @param pObj Object to initialize
 * @param pAccessor Layout resource accessor
 * @param param Unknown value stored in the object
 */
extern "C" void fn_801CD248(Unk801CCC00* pObj, RPSysLytResAccessor* pAccessor,
                            u32 param) {
    char name[0x40];

    pObj->field_64 = param;
    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, lbl_803839A8 + 0x40);
    pObj->pInAnmObj = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                                  lbl_803839A8 + 0x5C);
    pObj->pOutAnmObj = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                                   lbl_803839A8 + 0x7E);
    pObj->pStrapPane = pObj->pLayout->findPane(lbl_803839A8 + 0xA1);

    for (s32 i = 0; i < 4; i++) {
        sprintf(name, lbl_803839A8 + 0xAC, i + 1);
        pObj->pPanes[i] = pObj->pLayout->findPane(name);
        pObj->anmPairs[i].pOffAnmObj =
            pObj->pLayout->createAnmObj(NULL, pAccessor, lbl_803839A8 + 0xB8);
        pObj->anmPairs[i].pOnAnmObj =
            pObj->pLayout->createAnmObj(NULL, pAccessor, lbl_803839A8 + 0xDE);
    }

    pObj->pBasePicture = pObj->pLayout->findPicture(lbl_803839A8 + 0x103);
    pObj->pNameTextBox = pObj->pLayout->findTextBox(lbl_803839A8 + 0x10D);
}

/**
 * @brief Resets the layout and the state of the object
 *
 * @param pObj Object to reset
 */
extern "C" void fn_801CD1D4(Unk801CCC00* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    pObj->state = 0;
    pObj->field_5C = -1;
    pObj->field_58 = -1;
    pObj->field_54 = -1;
    pObj->field_50 = -1;
    fn_801FFC74(*(void**)((u8*)lbl_804BF730 + 0x7C));
    pObj->field_6C = 0;
    pObj->field_70 = 0;
    pObj->field_74 = 0;
}

/**
 * @brief Unused
 */
extern "C" void fn_801CD368() {}

/**
 * @brief Unused
 */
extern "C" void fn_801CD36C() {}

/**
 * @brief Unused
 */
extern "C" void fn_801CD370() {}

/**
 * @brief Stores the given byte in the object
 *
 * @param pObj Object to update
 * @param value Value to store
 */
extern "C" void fn_801CD374(Unk801CD374* pObj, u8 value) {
    pObj->field_04 = value;
}

/**
 * @brief Always succeeds
 */
extern "C" bool fn_801CD37C() {
    return TRUE;
}
