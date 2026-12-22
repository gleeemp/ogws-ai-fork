#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsKokeshiLyt.h>

// Name strings of this unit's data block (format and fixed names)
extern "C" u8 lbl_80383C78[];
// Effect names, one per column
extern "C" const char* lbl_80383C58[];

extern "C" int sprintf(char* pBuf, const char* pFormat, ...);

/**
 * @brief Creates the layout, its panes, animations and effects
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 * @param pMessage Message holder
 */
extern "C" void fn_801CF808(RPSportsKokeshiLyt* pObj, RPSysLytResAccessor* pAccessor,
                           RPSysMessage* pMessage) {
    char name[0x40];
    const char* strings = (const char*)lbl_80383C78;

    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, strings + 0x5B);
    pObj->mpPane14 = pObj->mpLayout->findPane(strings + 0x74);

    for (s32 i = 0; i < 4; i++) {
        RPSportsKokeshiLytEntry* pEntry = &pObj->mEntries[i];

        sprintf(name, strings + 0x84, i);
        pEntry->mpPane00 = pObj->mpLayout->findPane(name);

        sprintf(name, strings + 0x95, i);
        pEntry->mpWindow04 = pObj->mpLayout->findWindow(name);

        sprintf(name, strings + 0xA8, i);
        pEntry->mpPane08 = pObj->mpLayout->findPane(name);

        sprintf(name, strings + 0xB4, i);
        pEntry->mpText0C = pObj->mpLayout->findTextBox(name);

        sprintf(name, strings + 0xC1, i);
        pEntry->mpText10 = pObj->mpLayout->findTextBox(name);

        sprintf(name, strings + 0xD0, i);
        pEntry->mpPane14 = pObj->mpLayout->findPane(name);

        sprintf(name, strings + 0xDE, i);
        RPSysLytTextBox* pText1 = pObj->mpLayout->findTextBox(name);

        sprintf(name, strings + 0xEC, i);
        RPSysLytTextBox* pText2 = pObj->mpLayout->findTextBox(name);

        pText1->setMessage(pMessage, 0x65A5, 0, 0);
        pText2->setMessage(pMessage, 0x65A5, 0, 0);

        sprintf(name, strings + 0xFC, i);
        pEntry->mpText28 = pObj->mpLayout->findTextBox(name);

        sprintf(name, strings + 0x10B, i);
        pEntry->mpText2C = pObj->mpLayout->findTextBox(name);

        sprintf(name, strings + 0x11C, i);
        pEntry->mpPane18 = pObj->mpLayout->findPane(name);

        pEntry->mpAnm20 = pObj->mpLayout->createAnmObj(NULL, pAccessor, strings + 0x12B);

        pObj->mpIcons[i]->LoadResource();

        pEntry->mpEffect24 = new RPSysEffect(lbl_80383C58[i], pObj->unk08, 0);

        sprintf(name, strings + 0x14C, i);
        pEntry->mpPane30 = pObj->mpLayout->findPane(name);

        pEntry->mpAnm34 = pObj->mpLayout->createAnmObj(NULL, pAccessor, strings + 0x158);
    }

    pObj->mpLayout->findTextBox(strings + 0x17E)->setMessage(pMessage, 0x65A4, 0, 0);

    for (s32 i = 0; i < 3; i++) {
        pObj->mpAnm120[i] = pObj->mpLayout->createAnmObj(NULL, pAccessor, strings + 0x189);
        pObj->mpAnm12C[i] = pObj->mpLayout->createAnmObj(NULL, pAccessor, strings + 0x1A8);
    }

    pObj->mpPane138 = pObj->mpLayout->findPane(strings + 0x1C8);
    pObj->mpPane13C = pObj->mpLayout->findPane(strings + 0x1D5);
    pObj->mpPane140 = pObj->mpLayout->findPane(strings + 0x74);
}
