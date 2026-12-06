#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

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
    u32 vt;         // offset 0x0, size 0x4
    u32 field_0x4;  // offset 0x4, size 0x4
    u32 field_0x8;  // offset 0x8, size 0x4
    u32 field_0xC;  // offset 0xC, size 0x4
    u32 field_0x10; // offset 0x10, size 0x4
    u32 field_0x14; // offset 0x14, size 0x4
    u32 field_0x18; // offset 0x18, size 0x4
    u32 field_0x1C; // offset 0x1C, size 0x4
    u32 field_0x20; // offset 0x20, size 0x4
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
