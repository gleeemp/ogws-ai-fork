#include <Pack/RPSports/RPSportsCommon/RPSports_8020B340.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <cstdio>

/**
 * @brief Message group/index pair of the ranking table
 */
struct Unk8020B368Pair {
    u32 group; // at 0x0
    u32 idx;   // at 0x4
};

extern "C" {
// Extern Data
const u32 lbl_8038A7A8[18] = {27101, 0, 27100, 0, 27102, 0, 27600, 0, 27001, 0, 27030, 0, 27010, 0, 27011, 0, 27031, 0};
const u32 lbl_8038A850[14] = {27021, 0, 27021, 1, 27021, 2, 27021, 3, 27021, 4, 27021, 5, 27021, 6};
const u32 lbl_8038A888[12] = {27250, 0, 27251, 0, 27252, 0, 27253, 0, 27254, 0, 27255, 0};
extern u8 lbl_8038A908[];
extern Unk8020B368Pair lbl_8038A7F0[];
DECL_SECTION(".sdata") extern u8 lbl_804BDD60[];
const u32 lbl_8038A8B8[20] = {27200, 0, 27200, 0, 27200, 0, 27601, 0, 27601, 0, 27601, 0, 27500, 0, 27500, 0, 27500, 0, 27500, 0};
}

extern "C" u32 lbl_803C3528[];


extern "C" void fn_8020B900(void) {}

extern "C" void fn_8020B89C(Unk8020B340* pObj) {
    void* pRes = RPSysResourceManager::GetMessageResource(
        (const char*)(lbl_8038A908 + 0x1E8));

    pObj->mpMessage = new RPSysMessage(pRes, NULL);
}

static inline void InitTextFive(Unk8020B340* pObj, RPSysLytTextBox** ppBox, const u32* pName, wchar_t* pBuf, int nameOfs) {
    for (int i = 0; i < 5; i++) {
        ppBox[i] = pObj->mpLayout->findTextBox((const char*)pName[nameOfs + i]);
        ppBox[i]->setText(pBuf, 0);
    }
}

// TODO(fork): 94.2589% registers: MWCC colors the name-table base r27 where retail has r30, so the
// box walker and text-pointer walker rotate one register, and retail materializes pName+16 before
// reading 0x0/0x14 where ours folds the offset into the load displacement; every other instruction
// is retail's
extern "C" void fn_8020B6DC(Unk8020B340* pObj) {
    u32* pName = lbl_803C3528;
    const u32* pMsg = lbl_8038A7A8;
    RPSysLytTextBox** ppBox = pObj->mpTextBoxes;

    for (int i = 0; i < 8; i++, ppBox++, pMsg += 2) {
        *ppBox = pObj->mpLayout->findTextBox((const char*)pName[i]);
        (*ppBox)->setMessage(pObj->mpMessage, pMsg[0], pMsg[1], 0);
    }

    const u32* pText = &pName[26];
    for (int i = 8; i < 15; i++) {
        pObj->mpTextBoxes[i] = pObj->mpLayout->findTextBox((const char*)pName[i]);
        pObj->mpTextBoxes[i]->setText((const wchar_t*)pText[i - 8], 0);
    }

    wchar_t buf[10] = {0};

    InitTextFive(pObj, &pObj->mpTextBoxes[15], pName, buf, 16);
    InitTextFive(pObj, &pObj->mpTextBoxes[20], pName, buf, 21);

    pName += 34;
    const u32* pMsg2 = lbl_8038A8B8;
    for (int i = 0; i < 10; i++, pName++, pMsg2 += 2) {
        pObj->mpTextBoxes[25 + i] = pObj->mpUnk94->findTextBox((const char*)*pName);
        pObj->mpTextBoxes[25 + i]->setMessage(pObj->mpMessage, pMsg2[0], pMsg2[1], 0);
    }
}

extern "C" void fn_8020B6CC(Unk8020B340* pObj, const wchar_t* pText) {
    pObj->mpTextBoxes[20]->setText(pText, 0);
}

extern "C" void fn_8020B69C(Unk8020B340* pObj, u32 idx) {
    pObj->mpTextBoxes[23]->setMessage(pObj->mpMessage, lbl_8038A850[idx * 2],
                                      lbl_8038A850[idx * 2 + 1], 0);
}

extern "C" void fn_8020B68C(Unk8020B340* pObj, const wchar_t* pText) {
    pObj->mpTextBoxes[22]->setText(pText, 0);
}

extern "C" void fn_8020B634(Unk8020B340* pObj, int value) {
    wchar_t buf[0x64];

    std::swprintf(buf, 0x64, (const wchar_t*)(lbl_804BDD60 + 0x38), value);
    pObj->mpTextBoxes[21]->setText(buf, 0);
}

// TODO(fork): R4 kept, typed indexing (mpTextBoxes[25 + i]) keeps every instruction but flips
// MWCC's callee-saved registers for the walking base and the message pair (r31/r30, 99.53%)
extern "C" void fn_8020B54C(Unk8020B340* pObj, int value1, int value2) {
    wchar_t buf1[0x64];
    wchar_t buf2[0x64];

    std::swprintf(buf1, 0x64, (const wchar_t*)(lbl_804BDD60 + 0x38), value1);
    std::swprintf(buf2, 0x64, (const wchar_t*)(lbl_804BDD60 + 0x38), value2);

    const u32* pEntry = lbl_8038A8B8 + 12;
    u8* pText = (u8*)pObj + 0x18;
    for (int i = 6; i < 9; i++, pEntry += 2, pText += 4) {
        (*(RPSysLytTextBox**)(pText + 0x64))->setMessage(pObj->mpMessage, pEntry[0],
                                                        pEntry[1], 1, buf1);
    }
    pObj->mpTextBoxes[34]->setMessage(pObj->mpMessage, lbl_8038A8B8[14], lbl_8038A8B8[15], 1, buf2);
}

extern "C" void fn_8020B524(Unk8020B340* pObj) {
    pObj->mpTextBoxes[24]->setMessage(pObj->mpMessage, lbl_8038A888[10], lbl_8038A888[11], 0);
}

extern "C" void fn_8020B368(Unk8020B340* pObj, int idx, int state) {
    int idxA = (idx + 0xB) % 12;
    int idxB = (idx + 0xA) % 12;
    wchar_t buf[10] = {0};

    for (int i = 0; i < 5; i++) {
        pObj->mpTextBoxes[15 + i]->setText(buf, 0);
    }

    if (state == 0) {
        pObj->mpTextBoxes[17]->setMessage(pObj->mpMessage, lbl_8038A7F0[idx].group,
                                          lbl_8038A7F0[idx].idx, 0);
        return;
    }
    if (state == 1) {
        pObj->mpTextBoxes[18]->setMessage(pObj->mpMessage, lbl_8038A7F0[idx].group,
                                          lbl_8038A7F0[idx].idx, 0);
        pObj->mpTextBoxes[16]->setMessage(pObj->mpMessage, lbl_8038A7F0[idxA].group,
                                          lbl_8038A7F0[idxA].idx, 0);
        return;
    }
    pObj->mpTextBoxes[19]->setMessage(pObj->mpMessage, lbl_8038A7F0[idx].group,
                                      lbl_8038A7F0[idx].idx, 0);
    pObj->mpTextBoxes[17]->setMessage(pObj->mpMessage, lbl_8038A7F0[idxA].group,
                                      lbl_8038A7F0[idxA].idx, 0);
    pObj->mpTextBoxes[15]->setMessage(pObj->mpMessage, lbl_8038A7F0[idxB].group,
                                      lbl_8038A7F0[idxB].idx, 0);
}

extern "C" void fn_8020B340(Unk8020B340* pObj) {
    pObj->mpTextBoxes[5]->setMessage(pObj->mpMessage, lbl_8038A7A8[16], lbl_8038A7A8[17], 0);
}
