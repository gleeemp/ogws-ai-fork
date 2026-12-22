// Behaviour-equivalent tier: builds the A+B press layout, binds its animations, and fills one entry per player
// with the panes, pictures, text boxes and animation objects it looks up by name. The names come from the unit's
// own string table at lbl_80384080, at the offsets its disassembly uses.
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <nw4r/lyt.h>

extern "C" int sprintf(char* pBuf, const char* pFormat, ...);

// Extern Data
extern u8 lbl_80384080[];

/** The name at `offset` of the unit's layout resource table */
static const char* Name(u32 offset) {
    return (const char*)(lbl_80384080 + offset);
}

/**
 * @brief One of the two animation pairs, followed by the pane stored after it
 */
struct Unk801D2204AnmSlot {
    RPSysLytAnmObj* pAnmIn;   // at 0x0
    RPSysLytAnmObj* pAnmOut;  // at 0x4
    nw4r::lyt::Pane* pPane;   // at 0x8
};

/**
 * @brief One player's group of panes, pictures, text box and animation objects
 */
struct Unk801D2204Entry {
    nw4r::lyt::Pane* pPane00;     // at 0x0
    RPSysLytPicture* pPic04;      // at 0x4
    RPSysLytPicture* pPic08;      // at 0x8
    RPSysLytAnmObj* pAnm0C[4];    // at 0xC
    nw4r::lyt::Pane* pPane1C;     // at 0x1C
    nw4r::lyt::Pane* pPane20;     // at 0x20
    RPSysLytAnmObj* pAnm24;       // at 0x24
    RPSysLytAnmObj* pAnm28;       // at 0x28
    nw4r::lyt::Pane* pPane2C[4];  // at 0x2C
    u8 pad_3C[0x8];              // at 0x3C
    RPSysLytTextBox* pTxt44;      // at 0x44
    RPSysLytAnmObj* pAnm48;       // at 0x48
};

/**
 * @brief Object built by fn_801D2204
 */
struct Unk801D2204 {
    u8 pad_00[0x8];                  // at 0x0
    RPSysLayout* pLayout;            // at 0x8
    RPSysMessage* pMessage;          // at 0xC
    u8 pad_10[0x8];                  // at 0x10
    Unk801D2204AnmSlot anmSlots[2];  // at 0x18
    Unk801D2204Entry entries[4];     // at 0x30
};

/**
 * @brief Builds the A+B press layout and looks up everything it binds
 *
 * @param pObj Object
 * @param pArchive Archive holding the layout resources
 * @param pMessage Message resource
 * @param createAnm48 Whether each entry creates its 0x48 animation object
 */
extern "C" void fn_801D2204(Unk801D2204* pObj, EGG::Archive* pArchive,
                            RPSysMessage* pMessage, s32 createAnm48) {
    char name[0x100];

    pObj->pMessage = pMessage;

    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);

    void* pFile = RPSysResourceManager::GetFileFromArchive(pArchive, Name(0x34), NULL);
    pAccessor->mountArchive(pFile, NULL);

    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, Name(0x40));

    for (s32 i = 0; i < 2; i++) {
        pObj->anmSlots[i].pAnmIn = pObj->pLayout->createAnmObj(NULL, pAccessor, Name(0x51));
        pObj->anmSlots[i].pAnmOut = pObj->pLayout->createAnmObj(NULL, pAccessor, Name(0x68));
    }

    pObj->anmSlots[0].pPane = pObj->pLayout->findPane(Name(0x80));
    pObj->anmSlots[1].pPane = pObj->pLayout->findPane(Name(0x88));

    for (s32 i = 0; i < 4; i++) {
        Unk801D2204Entry* pEntry = &pObj->entries[i];

        sprintf(name, Name(0x92), i);
        pEntry->pPane00 = pObj->pLayout->findPane(name);

        sprintf(name, Name(0xA0), i);
        pEntry->pPic04 = pObj->pLayout->findPicture(name);

        sprintf(name, Name(0xAF), i);
        pEntry->pPic08 = pObj->pLayout->findPicture(name);

        sprintf(name, Name(0xBE), i);
        pEntry->pPane1C = pObj->pLayout->findPane(name);

        for (s32 j = 0; j < 4; j++) {
            sprintf(name, Name(0xC9), j + 1, i);
            pEntry->pPane2C[j] = pObj->pLayout->findPane(name);
            pEntry->pAnm0C[j] = pObj->pLayout->createAnmObj(NULL, pAccessor, Name(0xD7));
        }

        sprintf(name, Name(0xEF), i);
        pEntry->pPane20 = pObj->pLayout->findPane(name);

        pEntry->pAnm24 = pObj->pLayout->createAnmObj(NULL, pAccessor, Name(0xF9));
        pEntry->pAnm28 = pObj->pLayout->createAnmObj(NULL, pAccessor, Name(0xF9));

        sprintf(name, Name(0x112), i);
        pEntry->pTxt44 = pObj->pLayout->findTextBox(name);

        if (createAnm48 == 0) {
            pEntry->pAnm48 = NULL;
        }

        sprintf(name, Name(0x11F), i);
        pObj->pLayout->findTextBox(name)->setMessage(pObj->pMessage, 0x367, 0, 0);
    }

    pObj->pLayout->findTextBox(Name(0x129))->setMessage(pObj->pMessage, 0x370, 0, 0);
}
