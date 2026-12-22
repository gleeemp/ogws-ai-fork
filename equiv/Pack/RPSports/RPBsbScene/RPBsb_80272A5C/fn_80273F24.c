// Behaviour-equivalent tier: picks the message table entries for an id and starts the game text,
// written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>
#include <Pack/RPKernel/RPSysMessage.h>

// Message table entry at 0x804A7A98, as the unit's own struct declares it
struct Unk804A7A98Entry {
    s32 unk0; // at 0x0
    s32 unk4; // at 0x4
    s32 unk8; // at 0x8
    s32 unkC; // at 0xC
};

// Declarations of functions defined in other units
extern "C" void fn_802739E0(RPBsbGameTextLayout* pObj, RPBsbGameTextMsgArg* pArg,
                            void* argV);

// Declarations of data defined in other units
extern "C" Unk804A7A98Entry lbl_804A7A98[22];

/**
 * @brief Starts the game text entry whose table row matches an id
 *
 * @param pObj  Layout at 0x2C holding the message object
 * @param id    Id compared with the row's second field
 * @param argV  Third argument of fn_802739E0
 */
extern "C" void fn_80273F24(RPBsbGameTextLayout* pObj, s32 id, void* argV) {
    Unk804A7A98Entry* pFound = NULL;

    for (s32 i = 0; lbl_804A7A98[i].unk0 != 0; i++) {
        if (id == lbl_804A7A98[i].unk0) {
            pFound = &lbl_804A7A98[i];
            break;
        }
    }

    Unk804A7A98Entry* pEntry = NULL;

    for (s32 i = 0; lbl_804A7A98[i].unk0 != 0; i++) {
        if (id == lbl_804A7A98[i].unk0) {
            pEntry = &lbl_804A7A98[i];
            break;
        }
    }

    const wchar_t* pMsg = NULL;

    if (pEntry->unk8 != 0 || pEntry->unkC != 0) {
        pMsg = pObj->mpMessage->GetMsg(pEntry->unk8, pEntry->unkC);
    }

    if (pMsg != NULL) {
        fn_802739E0(pObj, (RPBsbGameTextMsgArg*)pFound, argV);
    }
}
