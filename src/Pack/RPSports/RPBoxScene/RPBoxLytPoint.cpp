#include <Pack/RPSports/RPBoxScene.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>

#include <nw4r/lyt.h>

// Extern Data
extern const f32 lbl_804C58D8;
extern "C" char* lbl_803C9EF0[];
extern "C" u32 lbl_80391B38[];
extern "C" wchar_t lbl_804BE940[];
extern void* lbl_804BF990;

extern "C" {
// Extern Functions
void __dl__FPv(void* pBlock);
void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pStub, int flags);
void* __nwa__FUl(u32 size);
}

/**
 * @brief Layout point state, as seen by this unit
 */
struct Unk803085EC {
    u8 pad_00[0x4];              // at 0x0
    RPSysLayout* pLayout;        // at 0x4
    RPSysLytAnmObj** ppAnm;      // at 0x8
    nw4r::lyt::Pane** ppPane;    // at 0xC
    RPSysLytTextBox** ppTextBox; // at 0x10
    u8 pad_14[0x4];              // at 0x14
    s32 unk18;                   // at 0x18
    wchar_t wBuffer[0x40];       // at 0x1C
    u8 pad_9C[0x14];             // at 0x9C
    s32 unkB0[3];                // at 0xB0
    s32 unkBC;                   // at 0xBC
    u8 pad_C0[0x24];             // at 0xC0
    u8 unkE4;                    // at 0xE4
    u8 pad_E5[0x1];              // at 0xE5
    u16 unkE6;                   // at 0xE6
    s32 unkE8;                   // at 0xE8
    s32 unkEC;                   // at 0xEC
    s32 unkF0;                   // at 0xF0
    s32 unkF4;                   // at 0xF4
    u8 unkF8;                    // at 0xF8
    u8 pad_F9[0x3];              // at 0xF9
};

extern "C" void fn_80308778(Unk803085EC* pPoint, u16 anmIdx, u16 paneIdx) {
    pPoint->unk18 = 0;
    pPoint->pLayout->unbindAnmObj(pPoint->ppAnm[paneIdx]);
    ((u8*)pPoint->ppAnm[paneIdx])[4] = 1;
    ((s16*)pPoint->ppAnm[paneIdx])[3] = 0;
    RPSysLayout::forceBindAnmObjToPane(pPoint->ppAnm[paneIdx],
                                      pPoint->ppPane[anmIdx], true);
}

extern "C" void fn_80308CDC(void) {}

extern "C" void fn_803091BC(Unk803085EC* pPoint) {
    pPoint->pLayout->draw();
}

extern "C" void fn_80309504(Unk803085EC* pPoint) {
    pPoint->ppAnm = (RPSysLytAnmObj**)__nwa__FUl(0x40);
    pPoint->ppPane = (nw4r::lyt::Pane**)__nwa__FUl(0x24);
    pPoint->ppTextBox = (RPSysLytTextBox**)__nwa__FUl(0x10);
}

extern "C" Unk803085EC* fn_80309550(Unk803085EC* pPoint, int flags) {
    if (pPoint != NULL) {
        if (pPoint != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pPoint, 0);
        }
        if (flags > 0) {
            __dl__FPv(pPoint);
        }
    }
    return pPoint;
}

/**
 * @brief Copies the record into the layout point and resets its state
 */
//! Source record copied into the layout point
struct Src80308938 {
    void* unk00; // at 0x00
    u8 unk04;    // at 0x04
    u32 unk08;   // at 0x08
    u32 unk0C;   // at 0x0C
    u32 unk10;   // at 0x10
    u32 unk14;   // at 0x14
    u32 unk18;   // at 0x18
    u32 unk1C;   // at 0x1C
    u32 unk20;   // at 0x20
    f32 unk24;   // at 0x24
    u32 unk28;   // at 0x28
    u32 unk2C;   // at 0x2C
    u32 unk30;   // at 0x30
    u32 unk34;   // at 0x34
    u32 unk38;   // at 0x38
    u32 unk3C;   // at 0x3C
    u32 unk40;   // at 0x40
    u32 unk44;   // at 0x44
};

/**
 * @brief Copies the record into the layout point and resets its state
 */
extern "C" void fn_80308938(u8* pPoint, const Src80308938* pSrc) {
    *(u32*)(pPoint + 0xF4) = 3;
    *(Src80308938*)(pPoint + 0x9C) = *pSrc;
    *(u16*)(pPoint + 0xE6) = 0;
    *(u32*)(pPoint + 0xEC) = 0;
    *(u32*)(pPoint + 0xF0) = 0;
    *(u32*)(pPoint + 0xE8) = 0x3C;
}

/**
 * @brief Resets the animations of the point and starts the score animation
 *
 * @param pPoint Object to update
 */
extern "C" void fn_80308A14(Unk803085EC* pPoint) {
    ((u8*)pPoint->ppPane[0])[0xB7] =
        (((u8*)pPoint->ppPane[0])[0xB7] & 0xFE) | 1;

    pPoint->pLayout->unbindAllAnmObj();

    pPoint->unk18 = 0;
    pPoint->pLayout->unbindAnmObj(pPoint->ppAnm[9]);
    pPoint->ppAnm[9]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->ppAnm[9]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->ppAnm[9], pPoint->ppPane[3],
                                      true);

    pPoint->unk18 = 0;
    pPoint->pLayout->unbindAnmObj(pPoint->ppAnm[10]);
    pPoint->ppAnm[10]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->ppAnm[10]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->ppAnm[10], pPoint->ppPane[4],
                                      true);

    pPoint->unk18 = 0;
    pPoint->pLayout->unbindAnmObj(pPoint->ppAnm[11]);
    pPoint->ppAnm[11]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->ppAnm[11]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->ppAnm[11], pPoint->ppPane[5],
                                      true);

    pPoint->unk18 = 0;
    pPoint->pLayout->unbindAnmObj(pPoint->ppAnm[12]);
    pPoint->ppAnm[12]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->ppAnm[12]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->ppAnm[12], pPoint->ppPane[6],
                                      true);

    pPoint->unk18 = 0;
    pPoint->pLayout->unbindAnmObj(pPoint->ppAnm[13]);
    pPoint->ppAnm[13]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->ppAnm[13]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->ppAnm[13], pPoint->ppPane[7],
                                      true);

    pPoint->unk18 = 0;
    pPoint->pLayout->unbindAnmObj(pPoint->ppAnm[14]);
    pPoint->ppAnm[14]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->ppAnm[14]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->ppAnm[14], pPoint->ppPane[8],
                                      true);

    pPoint->pLayout->unbindAnmObj(pPoint->ppAnm[0]);
    pPoint->ppAnm[0]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pPoint->ppAnm[0]->setRate(lbl_804C58D8);
    pPoint->ppAnm[0]->restart();
    RPSysLayout::bindAnmObjToPane(pPoint->ppAnm[0], pPoint->ppPane[0], true);

    s32 frameNum = ((s16*)pPoint->ppAnm[0])[5] - ((s16*)pPoint->ppAnm[0])[4];

    pPoint->unkE4 = 1;
    pPoint->unk18 = frameNum;
    pPoint->unkEC = 0;
    pPoint->unkF0 = 0;
    pPoint->unkE6 = 0;
    pPoint->unkF4 = 1;
    pPoint->unkE8 = frameNum;

    ((u8*)pPoint->ppPane[1])[0xB7] &= 0xFE;
    ((u8*)pPoint->ppPane[2])[0xB7] &= 0xFE;
}

extern "C" void fn_803091C4(Unk803085EC* pPoint) {
    pPoint->unkF4 = 0;
    ((u8*)pPoint->ppPane[0])[0xB7] &= 0xFE;
    pPoint->unkE4 = 0;
    pPoint->unkE8 = 0;
    pPoint->unkEC = 0;
    pPoint->unkF0 = 0;

    pPoint->unk18 = 0;
    pPoint->pLayout->unbindAnmObj(pPoint->ppAnm[9]);
    pPoint->ppAnm[9]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->ppAnm[9]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->ppAnm[9], pPoint->ppPane[3],
                                      true);

    pPoint->unk18 = 0;
    pPoint->pLayout->unbindAnmObj(pPoint->ppAnm[10]);
    pPoint->ppAnm[10]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->ppAnm[10]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->ppAnm[10], pPoint->ppPane[4],
                                      true);

    pPoint->unk18 = 0;
    pPoint->pLayout->unbindAnmObj(pPoint->ppAnm[11]);
    pPoint->ppAnm[11]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->ppAnm[11]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->ppAnm[11], pPoint->ppPane[5],
                                      true);

    pPoint->unk18 = 0;
    pPoint->pLayout->unbindAnmObj(pPoint->ppAnm[12]);
    pPoint->ppAnm[12]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->ppAnm[12]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->ppAnm[12], pPoint->ppPane[6],
                                      true);

    pPoint->unk18 = 0;
    pPoint->pLayout->unbindAnmObj(pPoint->ppAnm[13]);
    pPoint->ppAnm[13]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->ppAnm[13]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->ppAnm[13], pPoint->ppPane[7],
                                      true);

    pPoint->unk18 = 0;
    pPoint->pLayout->unbindAnmObj(pPoint->ppAnm[14]);
    pPoint->ppAnm[14]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->ppAnm[14]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->ppAnm[14], pPoint->ppPane[8],
                                      true);
}

extern "C" void fn_803093C4(Unk803085EC* pPoint, const char* pName) {
    u16 i;
    char** pNames = lbl_803C9EF0;
    char** pLoopNames;

    pPoint->pLayout = RPSysLayout::create(
        NULL, *(RPSysLytResAccessor**)((char*)lbl_804BF990 + 8), pName);

    for (i = 0; i < 0x10; i++) {
        pPoint->ppAnm[i] = pPoint->pLayout->createAnmObj(
            NULL, *(RPSysLytResAccessor**)((char*)lbl_804BF990 + 8),
            pNames[i]);
    }

    pLoopNames = pNames + 0x10;
    for (i = 0; i < 0x9; i++) {
        pPoint->ppPane[i] = pPoint->pLayout->findPane(pLoopNames[i]);
    }

    pLoopNames = pNames + 0x19;
    for (i = 0; i < 0x5; i++) {
        pPoint->pLayout->findTextBox(pLoopNames[i])
            ->setMessage(*(RPSysMessage**)((char*)lbl_804BF990 + 0xC),
                         lbl_80391B38[i * 2], lbl_80391B38[i * 2 + 1], 0);
    }

    pLoopNames = pNames + 0x1E;
    for (i = 0; i < 0x4; i++) {
        pPoint->ppTextBox[i] = pPoint->pLayout->findTextBox(pLoopNames[i]);
        pPoint->ppTextBox[i]->setText(lbl_804BE940, 0);
    }
}

