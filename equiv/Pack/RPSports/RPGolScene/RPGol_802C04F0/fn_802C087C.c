#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

extern "C" int sprintf(char* pBuf, const char* pFormat, ...);

extern "C" const char lbl_8038F4A0[]; // Resource and pane names

/**
 * @brief One layout slot of the object handled by this unit
 */
struct Unk802C04F0Entry {
    RPSysLayout* pLayout;     // at 0x0
    RPSysLytTextBox* pTxt[3]; // at 0x4
    RPSysLytAnmObj* pAnm;     // at 0x10
};

/**
 * @brief Object handled by this unit
 */
struct Unk802C04F0 {
    u8 pad0[0xC];                // at 0x0
    Unk802C04F0Entry entries[4]; // at 0xC
    void* mpUnk5C;               // at 0x5C
    RPSysMessage* pMessage;      // at 0x60
    s32 mIndex;                  // at 0x64
};

/**
 * @brief Creates the four layouts of this unit's object with their textboxes
 * and animation objects
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 * @param pMessage Message resource
 */
extern "C" void fn_802C087C(Unk802C04F0* pObj,
                            RPSysLytResAccessor* pAccessor,
                            RPSysMessage* pMessage) {
    char buf[0x40];

    pObj->pMessage = pMessage;

    for (s32 i = 0; i < 4; i++) {
        Unk802C04F0Entry* pEntry = &pObj->entries[i];

        sprintf(buf, lbl_8038F4A0 + 0x292, i);
        pEntry->pLayout = RPSysLayout::create(NULL, pAccessor, buf);

        for (s32 j = 0; j < 3; j++) {
            sprintf(buf, lbl_8038F4A0 + 0x2AC, j);
            pEntry->pTxt[j] = pEntry->pLayout->findTextBox(buf);
        }

        sprintf(buf, lbl_8038F4A0 + 0x2BB, i);
        pEntry->pAnm = pEntry->pLayout->createAnmObj(NULL, pAccessor, buf);
    }

    pObj->mpUnk5C = NULL;
}
