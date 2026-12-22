#include <types.h>

#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>

// Declarations of data defined in other units
extern "C" {
char lbl_80393410[];
char lbl_803934F8[];
char lbl_80393520[];
f32 lbl_803CAB88[];
f32 lbl_803CABF0[];
int sTVMode__Q23EGG6Screen;
}

/**
 * @brief One row of a menu layout: its own layout, panes and text boxes
 *
 * TODO(fork): placeholder name; no symbol in the binary names the type. The
 * strides come from fn_80350FF4 (0x40) and fn_80350F78 (0x2C0, eleven rows).
 */
struct Unk80350F78Row {
    RPSysLayout* mpLayout;           // at 0x0
    nw4r::lyt::Pane* mpPane;         // at 0x4
    nw4r::lyt::Pane* mpUnk8;         // at 0x8
    f32 mUnkC;                       // at 0xC
    f32 mUnk10;                      // at 0x10
    RPSysLytTextBox* mpTextBoxes[3]; // at 0x14
    RPSysLytTextBox* mpTextBox;      // at 0x20
    nw4r::lyt::Pane* mpPanes[3];     // at 0x24
    nw4r::lyt::Pane* mpUnkPanes[3];  // at 0x30
    u8 mAlpha;                       // at 0x3C
    char unk3D[0x40 - 0x3D];         // at 0x3D
};

/**
 * @brief Eleven rows of the menu layout
 */
struct Unk80350F78Group {
    Unk80350F78Row mRows[11]; // at 0x0
};

/**
 * @brief The rows of one group, seen from the group start
 *
 * fn_80350FF4 walks a pointer that begins at the object and steps 0x2C0 per
 * group, so every member of a row sits 0x14 above the pointer it holds.
 *
 * TODO(fork): R27 kept: the rows are 0x40 apart, so the 0x14 gap belongs to no
 * row - it is the last 0x14 bytes of the row before. Walking
 * Unk80350F78Group instead re-encodes every row access and costs fn_80350FF4
 * 0.3% of the match.
 */
struct Unk80350FF4Entry {
    char unk00[0x14];                // at 0x0
    RPSysLayout* mpLayout;           // at 0x14
    nw4r::lyt::Pane* mpPane;         // at 0x18
    nw4r::lyt::Pane* mpUnk8;         // at 0x1C
    f32 mUnkC;                       // at 0x20
    f32 mUnk10;                      // at 0x24
    RPSysLytTextBox* mpTextBoxes[3]; // at 0x28
    RPSysLytTextBox* mpTextBox;      // at 0x34
    nw4r::lyt::Pane* mpPanes[3];     // at 0x38
    nw4r::lyt::Pane* mpUnkPanes[3];  // at 0x44
    u8 mAlpha;                       // at 0x50
    char unk51[0x54 - 0x51];         // at 0x51
};

/**
 * @brief Object reset by fn_80350F78 and built by fn_80350FF4
 *
 * TODO(fork): placeholder name; the object has no symbol. The host I/O socket
 * base at 0xC comes from the deleting destructor fn_803513C8, which destroys
 * `this + 0xC`. fn_803512F8 stops at 0xBC8 and fn_80350F78 clears 0xBCC, so
 * one of the two ends the object.
 */
struct Unk80350F78 {
    // total size: 0xBD0
    char unk00[0xC];                 // at 0x0
    IRPSysHostIOSocket socket;       // at 0xC
    RPSysLayout* mpLayout;           // at 0x10
    Unk80350F78Group mGroups[4];     // at 0x14
    nw4r::lyt::Pane* mpRowPanes[10]; // at 0xB14
    nw4r::lyt::Pane* mpUnkB3C;       // at 0xB3C
    RPSysLytTextBox* mpRowTextBoxes[10]; // at 0xB40
    RPSysLytTextBox* mpUnkB68;       // at 0xB68
    RPSysLytPicture* mpPictures[4];  // at 0xB6C
    s32 mUnkB7C;                     // at 0xB7C
    RPSysKokeshiIcon* mpIcons[4];    // at 0xB80
    nw4r::lyt::Pane* mpIconPanes[4]; // at 0xB90
    u32 mUnkBA0;                     // at 0xBA0
    u32 mUnkBA4;                     // at 0xBA4
    u32 mUnkBA8;                     // at 0xBA8
    f32 mUnkBAC;                     // at 0xBAC
    f32 mUnkBB0;                     // at 0xBB0
    f32 mUnkBB4;                     // at 0xBB4
    nw4r::lyt::Pane* mpUnkBB8;       // at 0xBB8
    nw4r::lyt::Pane* mpUnkBBC;       // at 0xBBC
    f32 mUnkBC0;                     // at 0xBC0
    f32 mUnkBC4;                     // at 0xBC4
    u32 mUnkBC8;                     // at 0xBC8
    s32 mUnkBCC;                     // at 0xBCC
};

/**
 * @brief Creates the layouts, panes and text boxes of the object
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 * @param arg3 Value stored in the object state
 */
extern "C" void fn_80350FF4(Unk80350F78* pObj, RPSysLytResAccessor* pAccessor,
                            s32 arg3) {
    char buf[0x40];
    Unk80350FF4Entry* pEntry;
    nw4r::lyt::Pane* pPane;

    pObj->mUnkB7C = arg3;
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_80393410);
    for (int i = 0; i < 10; i++) {
        sprintf(buf, lbl_80393410 + 0xF, i + 1);
        pObj->mpRowPanes[i] = pObj->mpLayout->findPane(buf);
        sprintf(buf, lbl_80393410 + 0x20, i + 1);
        pObj->mpRowTextBoxes[i] = pObj->mpLayout->findTextBox(buf);
    }
    pObj->mpUnkB3C = pObj->mpLayout->findPane(lbl_80393410 + 0x2F);
    pObj->mpUnkB68 = pObj->mpLayout->findTextBox(lbl_80393410 + 0x3E);
    for (int i = 0; i < 4; i++) {
        sprintf(buf, lbl_80393410 + 0x4B, i);
        pObj->mpPictures[i] = pObj->mpLayout->findPicture(buf);
    }
    pPane = pObj->mpLayout->findPane(lbl_80393410 + 0x5B);
    pObj->mpUnkBB8 = pPane;
    pObj->mUnkBAC = pPane->GetTranslate().x;
    pObj->mUnkBB0 = pPane->GetTranslate().y;
    pObj->mUnkBB4 = pPane->GetTranslate().z;
    pObj->mpUnkBBC = pObj->mpLayout->findPane(lbl_80393410 + 0x6A);

    u8* pGroup = (u8*)pObj;
    for (int j = 0; j < 4; j++) {
        pEntry = (Unk80350FF4Entry*)pGroup;
        for (int k = 0; k < 11; k++) {
            if (k < 9) {
                pEntry->mpLayout = RPSysLayout::create(NULL, pAccessor,
                                                       lbl_80393410 + 0x73);
            } else {
                pEntry->mpLayout = RPSysLayout::create(NULL, pAccessor,
                                                       lbl_80393410 + 0x82);
            }
            pEntry->mpPane = pEntry->mpLayout->findPane(lbl_80393410 + 0x91);
            pEntry->mpUnk8 = pEntry->mpLayout->findPane(lbl_80393410 + 0x6A);
            pEntry->mAlpha = pEntry->mpPane->GetAlpha();
            pEntry->mUnkC = pObj->mpRowPanes[k]->GetTranslate().x;
            pEntry->mUnk10 = pObj->mpPictures[j]->GetTranslate().y;
            for (int m = 0; m < 3; m++) {
                sprintf(buf, lbl_80393410 + 0x9E, m + 1);
                pEntry->mpTextBoxes[m] = pEntry->mpLayout->findTextBox(buf);
                sprintf(buf, lbl_80393410 + 0xAB, m + 1);
                pEntry->mpPanes[m] = pEntry->mpLayout->findPane(buf);
                sprintf(buf, lbl_80393410 + 0xB9, m + 1);
                pEntry->mpUnkPanes[m] = pEntry->mpLayout->findPane(buf);
            }
            pEntry->mpTextBox =
                pEntry->mpLayout->findTextBox(lbl_80393410 + 0xC6);
            pEntry = (Unk80350FF4Entry*)((u8*)pEntry + 0x40);
        }
        pGroup += 0x2C0;
    }
    for (int i = 0; i < 4; i++) {
        sprintf(buf, lbl_80393410 + 0xD1, i);
        pObj->mpIconPanes[i] = pObj->mpLayout->findPane(buf);
        pObj->mpIcons[i]->LoadResource();
    }
    pObj->mUnkBCC = 0;
}
