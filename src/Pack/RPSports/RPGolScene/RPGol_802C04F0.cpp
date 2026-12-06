#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

extern "C" int sprintf(char* pBuf, const char* pFormat, ...);

// Extern Data
extern const char lbl_8038F4A0[];

// Forward declarations
struct Unk802C04F0;

/**
 * @brief One layout slot of the object handled by this unit
 */
struct Unk802C04F0Entry {
    RPSysLayout* pLayout;    // at 0x0
    RPSysLytTextBox* pTxt[3]; // at 0x4
    RPSysLytAnmObj* pAnm;     // at 0x10
};

/**
 * @brief Object handled by this unit
 */
struct Unk802C04F0 {
    u8 pad0[0xC];               // at 0x0
    Unk802C04F0Entry entries[4]; // at 0xC
    void* mpUnk5C;              // at 0x5C
    RPSysMessage* pMessage;     // at 0x60
    s32 mIndex;                 // at 0x64
};

/**
 * @brief Tests whether the pointer at 0x5C of the object is null
 *
 * @param pObj Object
 */
extern "C" BOOL fn_802C04F0(Unk802C04F0* pObj) {
    return pObj->mpUnk5C == NULL;
}

/**
 * @brief Draws the layout selected by the object's index
 *
 * @param pObj Object
 */
extern "C" void fn_802C0500(Unk802C04F0* pObj) {
    RPSysLayout* pLayout =
        *(RPSysLayout**)((u8*)pObj + 0xC + pObj->mIndex * 0x14);

    pLayout->draw();
}

/**
 * @brief Unused
 */
extern "C" void fn_802C0514() {}

/**
 * @brief Resets every layout slot and clears the object's state
 *
 * @param pObj Object
 */
extern "C" void fn_802C0810(Unk802C04F0* pObj) {
    Unk802C04F0Entry* pEntry = pObj->entries;

    for (s32 i = 0; i < 4; i++, pEntry++) {
        pEntry->pLayout->reset();
        pEntry->pLayout->unbindAllAnmObj();
    }

    pObj->mpUnk5C = NULL;
    pObj->mIndex = 0;
}

