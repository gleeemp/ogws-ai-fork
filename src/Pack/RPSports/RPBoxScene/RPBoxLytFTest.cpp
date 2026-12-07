#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>

#include <nw4r/lyt/lyt_pane.h>

// Extern Functions
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int free);
extern "C" RPGrpScreen* fn_801CEFC4();

// Extern Data
extern GXColor lbl_804C5878;

/**
 * @brief Global object holding the layout resource accessor of this scene
 */
struct Unk804BF990 {
    u8 pad00[0x8];              // at 0x00
    RPSysLytResAccessor* unk08; // at 0x08
    u32 unk0C;                 // at 0x0C
    u8 pad10[0x30];            // at 0x10
    u32 unk40;                 // at 0x40
};

extern Unk804BF990* lbl_804BF990;

//! Number of animation objects created by fn_80308454
static const int ANM_OBJ_COUNT = 7;
//! Number of panes found by fn_80308454
static const int PANE_COUNT = 16;
//! Number of textboxes found by fn_80308454
static const int TEXT_BOX_COUNT = 10;

/**
 * @brief Object of the functions of this unit
 */
struct Unk803082DC {
    u8 pad00[0x4];              // at 0x00
    RPSysLayout* unk04;         // at 0x04
    RPSysLytAnmObj** unk08;     // at 0x08
    nw4r::lyt::Pane** unk0C;    // at 0x0C
    RPSysLytTextBox** unk10;    // at 0x10
    u8 unk14;                   // at 0x14
    u8 pad15[0x3];              // at 0x15
    s32 unk18;                  // at 0x18
    f32 unk1C;                  // at 0x1C
    u8 unk20;                   // at 0x20
    u8 pad21[0x3];              // at 0x21
    RPSysKokeshiIcon* unk24;    // at 0x24
    s32 unk28;                  // at 0x28
    wchar_t unk2C[0x40];        // at 0x2C
    s32 unkAC;                  // at 0xAC
    s32 unkB0;                  // at 0xB0
    s32 unkB4;                  // at 0xB4
};

/**
 * @brief Allocates the buffers of the object
 */
extern "C" void fn_803082D8() {}

/**
 * @brief Updates the layout of the object
 *
 * @param pObj Object to update
 */
extern "C" void fn_803082DC(Unk803082DC* pObj) {
    if (!pObj->unk14) {
        return;
    }

    if (pObj->unkAC > 0) {
        pObj->unkAC--;
    }

    if (pObj->unkAC == 0) {
        pObj->unk14 = 0;
        pObj->unkAC = -1;
    }

    pObj->unk04->calc();
}

/**
 * @brief Allocates the buffers of the object
 *
 * @param pObj Object to set up
 */
extern "C" void fn_80308544(Unk803082DC* pObj) {
    pObj->unk08 = (RPSysLytAnmObj**)::operator new[](0x1C);
    pObj->unk0C = (nw4r::lyt::Pane**)::operator new[](0x40);
    pObj->unk10 = (RPSysLytTextBox**)::operator new[](0x28);
}

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_80308590(RP_DEBUG_STUB_1* pObj, int size) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }
        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

// ---- retry T1967 ----
extern GXColor lbl_804C5878;

/**
 * @brief Draws the layout and the Kokeshi icons of the object
 *
 * @param pObj Object to draw
 */
extern "C" void fn_80308324(Unk803082DC* pObj) {
    if (!pObj->unk14) {
        return;
    }

    pObj->unk04->draw();

    if (pObj->unk24 == NULL) {
        return;
    }

    RPSysLayout::drawKokeshiIcon(fn_801CEFC4(), pObj->unk0C[7], pObj->unk24,
                                 lbl_804C5878);
    RPSysLayout::drawKokeshiIcon(fn_801CEFC4(), pObj->unk0C[6], pObj->unk24);
}

// ---- retry T2122 ----
extern const f32 lbl_804C58D0;

/**
 * @brief Shows the first pane and hides the others
 *
 * @param pObj Object to update
 */
extern "C" void fn_803083B8(Unk803082DC* pObj) {
    pObj->unk0C[0]->SetAlpha(0xFF);
    pObj->unk0C[1]->SetVisible(false);
    pObj->unk0C[8]->SetVisible(false);
    pObj->unk0C[11]->SetVisible(false);
    pObj->unk0C[13]->SetVisible(false);
    pObj->unk0C[14]->SetVisible(false);

    pObj->unk24 = NULL;
    pObj->unkAC = -1;
    pObj->unk20 = 1;
    pObj->unk1C = lbl_804C58D0;
    pObj->unk14 = 0;
}

// ---- retry T2081 ----
extern const f32 lbl_804C5888;

//! Message table entry used by fn_80307C6C
struct MsgEntry {
    u32 group; // at 0x0
    u32 idx;   // at 0x4
};

extern MsgEntry lbl_80391988[];

/**
 * @brief Updates the number text and animation of the object
 *
 * @param pObj Object to update
 * @param index Number to display
 * @param flag Whether the layout is displayed
 */
extern "C" void fn_80307C6C(Unk803082DC* pObj, s32 index, bool flag) {
    bool singular = RPSysStringUtility::IsSingular(index);
    bool plusSign = index != 0 && (pObj->unk28 == 1 || pObj->unk28 == 2);

    RPSysStringUtility::GetStringFullSizeNumber(index, pObj->unk2C, 0x40,
                                                plusSign);

    int textIdx;
    int msgIdx;
    u32 paneIdx;
    u32 anmIdx = 4;

    switch (pObj->unk28) {
    case 1:
        if (!flag) {
            textIdx = 0;
            msgIdx = 2;
            paneIdx = 3;
        } else {
            textIdx = 1;
            msgIdx = 3;
            paneIdx = 5;
            anmIdx = 5;
        }
        break;
    case 2:
        if (!flag) {
            textIdx = 4;
            msgIdx = 6;
            paneIdx = 9;
        } else {
            textIdx = 5;
            msgIdx = 7;
            anmIdx = 5;
            paneIdx = 10;
        }
        break;
    case 3:
        textIdx = 8;
        msgIdx = 9;
        paneIdx = 12;
        break;
    case 0:
        return;
    }

    pObj->unk10[textIdx]->setText(pObj->unk2C, 0);
    pObj->unk10[msgIdx]->setMessage((RPSysMessage*)lbl_804BF990->unk0C,
                                    lbl_80391988[singular].group,
                                    lbl_80391988[singular].idx, 0);

    if (pObj->unkB0 != index && !flag) {
        pObj->unk04->unbindAnmObj(pObj->unk08[(u16)anmIdx]);
        pObj->unk08[(u16)anmIdx]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
        pObj->unk08[(u16)anmIdx]->setRate(lbl_804C5888);
        pObj->unk08[(u16)anmIdx]->restart();
        RPSysLayout::bindAnmObjToPane(pObj->unk08[(u16)anmIdx],
                                      pObj->unk0C[(u16)paneIdx], true);
        pObj->unk18 = *(s16*)((u8*)pObj->unk08[(u16)anmIdx] + 0xA) -
                      *(s16*)((u8*)pObj->unk08[(u16)anmIdx] + 0x8);
        pObj->unkB0 = index;
    }

    if (pObj->unkB4 != index && flag) {
        pObj->unk04->unbindAnmObj(pObj->unk08[(u16)anmIdx]);
        pObj->unk08[(u16)anmIdx]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
        pObj->unk08[(u16)anmIdx]->setRate(lbl_804C5888);
        pObj->unk08[(u16)anmIdx]->restart();
        RPSysLayout::bindAnmObjToPane(pObj->unk08[(u16)anmIdx],
                                      pObj->unk0C[(u16)paneIdx], true);
        pObj->unk18 = *(s16*)((u8*)pObj->unk08[(u16)anmIdx] + 0xA) -
                      *(s16*)((u8*)pObj->unk08[(u16)anmIdx] + 0x8);
        pObj->unkB4 = index;
    }
}

// ---- retry T2122: fn_80308454 ----
extern "C" const char* lbl_803C9E40[];
extern "C" const wchar_t lbl_804BE938[];

/**
 * @brief Creates the layout, its animations, its panes and its textboxes
 *
 * @param pObj Object to set up
 * @param pName Name of the layout resource
 */
extern "C" void fn_80308454(Unk803082DC* pObj, const char* pName) {
    const char** pNames = lbl_803C9E40;

    pObj->unk04 = RPSysLayout::create(NULL, lbl_804BF990->unk08, pName);

    for (u16 i = 0; i < ANM_OBJ_COUNT; i++) {
        pObj->unk08[i] =
            pObj->unk04->createAnmObj(NULL, lbl_804BF990->unk08, pNames[i]);
    }

    pNames += ANM_OBJ_COUNT + 1;

    for (u16 i = 0; i < PANE_COUNT; i++) {
        pObj->unk0C[i] = pObj->unk04->findPane(pNames[i]);
    }

    pNames += PANE_COUNT;

    for (u16 i = 0; i < TEXT_BOX_COUNT; i++) {
        pObj->unk10[i] = pObj->unk04->findTextBox(pNames[i]);
        pObj->unk10[i]->setText(lbl_804BE938, 0);
    }
}
