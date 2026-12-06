#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <cstdio>

/**
 * @brief Sports common object, as seen by this unit
 */
struct Unk8020B340 {
    u8 pad_00[0x14];        // at 0x0
    RPSysLytTextBox* p14;    // at 0x14
    u8 pad_18[0x24];        // at 0x18
    RPSysLytTextBox* pBox[5]; // at 0x3C
    RPSysLytTextBox* p50;    // at 0x50
    RPSysLytTextBox* p54;    // at 0x54
    RPSysLytTextBox* p58;    // at 0x58
    RPSysLytTextBox* p5C;    // at 0x5C
    RPSysLytTextBox* p60;    // at 0x60
    u8 pad_64[0x18];        // at 0x64
    u8 pad_7C[0xC];         // at 0x7C
    RPSysLytTextBox* p88;   // at 0x88
    RPSysMessage* p8C;      // at 0x8C
    u8 pad_90[0x8];         // at 0x90
};

/**
 * @brief Message group/index pair of the ranking table
 */
struct Unk8020B368Pair {
    u32 group; // at 0x0
    u32 idx;   // at 0x4
};

extern "C" {
// Extern Functions
void* __nw__FUl(u32 size);
void* __ct__12RPSysMessageFPCvPQ23EGG4Heap(void* pMsg, void* pRes,
                                           void* pHeap);

// Extern Data
extern u32 lbl_8038A7A8[];
extern u32 lbl_8038A850[];
extern u32 lbl_8038A888[];
extern u8 lbl_8038A908[];
extern Unk8020B368Pair lbl_8038A7F0[];
DECL_SECTION(".sdata") extern u8 lbl_804BDD60[];
extern u32 lbl_8038A8B8[];
}

extern "C" void fn_8020B340(Unk8020B340* pObj) {
    pObj->p14->setMessage(pObj->p8C, lbl_8038A7A8[16], lbl_8038A7A8[17], 0);
}

extern "C" void fn_8020B368(Unk8020B340* pObj, int idx, int state) {
    int idxA = (idx + 0xB) % 12;
    int idxB = (idx + 0xA) % 12;
    wchar_t buf[10] = {0};

    for (int i = 0; i < 5; i++) {
        pObj->pBox[i]->setText(buf, 0);
    }

    if (state == 0) {
        pObj->pBox[2]->setMessage(pObj->p8C, lbl_8038A7F0[idx].group,
                                  lbl_8038A7F0[idx].idx, 0);
        return;
    }
    if (state == 1) {
        pObj->pBox[3]->setMessage(pObj->p8C, lbl_8038A7F0[idx].group,
                                  lbl_8038A7F0[idx].idx, 0);
        pObj->pBox[1]->setMessage(pObj->p8C, lbl_8038A7F0[idxA].group,
                                  lbl_8038A7F0[idxA].idx, 0);
        return;
    }
    pObj->pBox[4]->setMessage(pObj->p8C, lbl_8038A7F0[idx].group,
                              lbl_8038A7F0[idx].idx, 0);
    pObj->pBox[2]->setMessage(pObj->p8C, lbl_8038A7F0[idxA].group,
                              lbl_8038A7F0[idxA].idx, 0);
    pObj->pBox[0]->setMessage(pObj->p8C, lbl_8038A7F0[idxB].group,
                              lbl_8038A7F0[idxB].idx, 0);
}

extern "C" void fn_8020B524(Unk8020B340* pObj) {
    pObj->p60->setMessage(pObj->p8C, lbl_8038A888[10], lbl_8038A888[11], 0);
}

extern "C" void fn_8020B68C(Unk8020B340* pObj, const wchar_t* pText) {
    pObj->p58->setText(pText, 0);
}

extern "C" void fn_8020B69C(Unk8020B340* pObj, u32 idx) {
    pObj->p5C->setMessage(pObj->p8C, lbl_8038A850[idx * 2],
                          lbl_8038A850[idx * 2 + 1], 0);
}

extern "C" void fn_8020B6CC(Unk8020B340* pObj, const wchar_t* pText) {
    pObj->p50->setText(pText, 0);
}

extern "C" void fn_8020B54C(Unk8020B340* pObj, int value1, int value2) {
    wchar_t buf1[0x64];
    wchar_t buf2[0x64];

    std::swprintf(buf1, 0x64, (const wchar_t*)(lbl_804BDD60 + 0x38), value1);
    std::swprintf(buf2, 0x64, (const wchar_t*)(lbl_804BDD60 + 0x38), value2);

    u32* pEntry = lbl_8038A8B8 + 12;
    u8* pText = (u8*)pObj + 0x18;
    for (int i = 6; i < 9; i++, pEntry += 2, pText += 4) {
        (*(RPSysLytTextBox**)(pText + 0x64))->setMessage(pObj->p8C, pEntry[0],
                                                        pEntry[1], 1, buf1);
    }
    pObj->p88->setMessage(pObj->p8C, lbl_8038A8B8[14], lbl_8038A8B8[15], 1, buf2);
}

extern "C" void fn_8020B634(Unk8020B340* pObj, int value) {
    wchar_t buf[0x64];

    std::swprintf(buf, 0x64, (const wchar_t*)(lbl_804BDD60 + 0x38), value);
    pObj->p54->setText(buf, 0);
}

static inline RPSysMessage* NewMessage(void* pRes) {
    RPSysMessage* pMsg = (RPSysMessage*)__nw__FUl(0x20);

    if (pMsg != NULL) {
        pMsg = (RPSysMessage*)__ct__12RPSysMessageFPCvPQ23EGG4Heap(
            pMsg, pRes, NULL);
    }
    return pMsg;
}

extern "C" void fn_8020B89C(Unk8020B340* pObj) {
    void* pRes = RPSysResourceManager::GetMessageResource(
        (const char*)(lbl_8038A908 + 0x1E8));

    pObj->p8C = NewMessage(pRes);
}

extern "C" void fn_8020B900(void) {}
