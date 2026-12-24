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
 * @brief Settings object fn_80351444 and fn_80351830 read
 *
 * TODO(fork): placeholder name; this is the scene object, not one of the menu
 * objects, and only the members the two updates read are typed.
 */
struct Unk80351444Arg {
    // total size: 0xC48
    char unk00[0x34];           // at 0x0
    u8 mUnk34;                  // at 0x34
    char unk35[0xC1C - 0x35];   // at 0x35
    u8 mUnkC1C;                 // at 0xC1C
    char unkC1D[0xC20 - 0xC1D]; // at 0xC1D
    u32 mMask[5];               // at 0xC20
    u8 mUnkC34;                 // at 0xC34
    char unkC35[0xC38 - 0xC35]; // at 0xC38
    s32 mUnkC38;                // at 0xC38
    char unkC3C[0xC44 - 0xC3C]; // at 0xC3C
    u8 mUnkC44;                 // at 0xC44
};

/**
 * @brief Object driven by fn_80351444 and built by fn_8035170C
 *
 * TODO(fork): placeholder name; the object has no symbol. The host I/O socket
 * base at 0xC comes from the deleting destructor fn_803517B4.
 */
struct Unk8035170C {
    // total size: 0x44
    char unk00[0x4];             // at 0x0
    u8 mUnk4;                    // at 0x4
    char unk05[0xC - 0x5];       // at 0x5
    IRPSysHostIOSocket socket;   // at 0xC
    RPSysLayout* mpLayout;       // at 0x10
    s32 mState;                  // at 0x14
    nw4r::lyt::Pane* mpPane;     // at 0x18
    nw4r::lyt::Pane* mPanes[10]; // at 0x1C
};

/**
 * @brief One animation entry of Unk80351B70
 *
 * TODO(fork): placeholder name. fn_80351B70 stores two panes and one animation
 * object in each entry, fn_80351830 reads the panes in pairs.
 */
struct Unk80351B70Entry {
    // total size: 0xC
    nw4r::lyt::Pane* mpPane;  // at 0x0
    nw4r::lyt::Pane* mpPane2; // at 0x4
    RPSysLytAnmObj* mpAnmObj; // at 0x8
};

/**
 * @brief Object driven by fn_80351830 and built by fn_80351B70
 *
 * TODO(fork): placeholder name; the object has no symbol. The host I/O socket
 * base at 0xC comes from the deleting destructor fn_80351CAC.
 */
struct Unk80351B70 {
    // total size: 0x200
    char unk00[0x4];               // at 0x0
    u8 mUnk4;                      // at 0x4
    char unk05[0xC - 0x5];         // at 0x5
    IRPSysHostIOSocket socket;     // at 0xC
    RPSysLayout* mpLayout;         // at 0x10
    s32 mState;                    // at 0x14
    nw4r::lyt::Pane* mpPane;       // at 0x18
    Unk80351B70Entry mEntries[10]; // at 0x1C
    nw4r::lyt::Pane* mPanes[0x5B]; // at 0x94
};

/**
 * @brief Object drawn by fn_80351D20
 *
 * TODO(fork): placeholder name; the object has no symbol and its layout sits at
 * 0xC, not 0x10 like the other menu objects of this unit.
 */
struct Unk80351D20 {
    // total size: 0x2C
    char unk00[0xC];         // at 0x0
    RPSysLayout* mpLayout;   // at 0xC
    char unk10[0x28 - 0x10]; // at 0x10
    UnkButtonA* mpButton;    // at 0x28
};

/**
 * @brief Creates the icon objects and sets the icon offsets
 *
 * @param pObj Object
 */
extern "C" void fn_803512F8(Unk80350F78* pObj) {
    for (int i = 0; i < 4; i++) {
        RPSysKokeshiGenInfo info;
        GXColor bgColor = {0, 0, 0, 0};

        info.SetGenType(RPSysKokeshiManager::GenType_Player);
        info.SetPlayerNo(i);
        info.SetIconWidth(0x30);
        info.SetIconHeight(0x30);
        info.SetIconBGType(static_cast<RFLIconBGType>(1));
        info.SetIconBGColor(bgColor);
        info.SetIconMipMap(true);
        pObj->mpIcons[i] = new RPSysKokeshiIcon(&info);
    }

    pObj->mUnkBC0 = 50.0f;
    pObj->mUnkBC4 = -50.0f;
}

// Declarations of functions defined in other units
//
// TODO(fork): R13 kept for the socket destructor: `p->~T()` passes the free
// flag -1 where retail passes 0, so the mangled name stays.
extern "C" void __dt__18IRPSysHostIOSocketFv(void* pObj, int freeFlag);
extern "C" void fn_801CFE90(UnkButtonA* pButton);
extern "C" int sprintf(char* pBuf, const char* pFormat, ...);

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_803513C8(void* pObj,
                             int freeFlag) __attribute__((never_inline)) {
    if (pObj != NULL) {
        __dt__18IRPSysHostIOSocketFv((u8*)pObj + 0xC, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Adjusts the object pointer and forwards it to the destructor
 *
 * @param pObj Object
 * @param freeFlag Whether the object should be freed
 */
extern "C" void fn_80351424(void* pObj, int freeFlag) {
    fn_803513C8((u8*)pObj - 0xC, freeFlag);
}

/**
 * @brief Tests whether the object state is idle
 *
 * @param pObj Object
 */
extern "C" int fn_8035142C(Unk8035170C* pObj) {
    return pObj->mState == 0;
}

/**
 * @brief Draws the layout of the specified object
 *
 * @param pObj Object
 */
extern "C" void fn_8035143C(Unk8035170C* pObj) {
    pObj->mpLayout->draw();
}

/**
 * @brief Drives the layout animation state and the per-pane visibility
 *
 * @param pObj Object
 * @param pArg Settings object
 */
// TODO(fork): 99.69% registers: the mask loop hands the mask base r4 and pObj
// r3 where retail hands them r3 and r4; nothing else differs. An inline bit
// test, a pointer to the pane array, a `const` mask, an inverted `if`, a named
// bound and a local loop counter all leave the pair alone, so the cause is the
// allocator, not the spelling (fn_80351830 shows the same swap).
extern "C" void fn_80351444(Unk8035170C* pObj,
                            const Unk80351444Arg* pArg) {

    int r31 = pArg->mUnkC1C;
    s32 animFrame;

    if (pArg->mUnkC44 != 0) {
        r31 = 0;
    }
    bool reverse = r31 == 0 || pArg->mUnk34 != 0;

    animFrame = -pArg->mUnkC34;
    pObj->mpLayout->reverseAnmHDirection(reverse);

    if ((pObj->mState == 0 || pObj->mState == 3) && pObj->mUnk4 != 0) {
        pObj->mpLayout->startDynAnmIn(animFrame);
        pObj->mState = 1;
    }
    if ((pObj->mState == 1 || pObj->mState == 2) && pObj->mUnk4 == 0) {
        pObj->mpLayout->startDynAnmOut(animFrame);
        pObj->mState = 3;
    }
    if (pObj->mState == 1 && pObj->mpLayout->isFinishedDynAnmIn()) {
        pObj->mState = 2;
    }
    if (pObj->mState == 3 && pObj->mpLayout->isFinishedDynAnmOut()) {
        pObj->mState = 0;
    }

    const u32* pMask = pArg->mMask;

    for (int i = 0; i < 10; i++) {
        if ((pMask[i / 30] & (1 << (i % 30))) != 0) {
            pObj->mPanes[i]->SetVisible(true);
        } else {
            pObj->mPanes[i]->SetVisible(false);
        }
    }

    f32* pTable = lbl_803CAB88 + (sTVMode__Q23EGG6Screen != 0) * 4;
    nw4r::lyt::Pane* pPane = pObj->mpPane;

    f32 y;
    f32 x;

    x = pTable[r31 * 2];
    y = pTable[r31 * 2 + 1];
    pPane->SetTranslate(nw4r::math::VEC2(x, y));

    pObj->mpLayout->calc();
}

/**
 * @brief Resets the layout and the object state
 *
 * @param pObj Object
 */
extern "C" void fn_803516D4(Unk8035170C* pObj) {
    pObj->mpLayout->reset();
    pObj->mState = 0;
}

/**
 * @brief Creates the layout and finds its panes
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 */
extern "C" void fn_8035170C(Unk8035170C* pObj, RPSysLytResAccessor* pAccessor) {
    char buf[0x48];

    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_803934F8);
    pObj->mpPane = pObj->mpLayout->findPane(lbl_803934F8 + 0xD);

    for (int i = 0; i < 10; i++) {
        sprintf(buf, lbl_803934F8 + 0x16, i + 1);
        pObj->mPanes[i] = pObj->mpLayout->findPane(buf);
    }

    pObj->mState = 0;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_803517B4(void* pObj,
                             int freeFlag) __attribute__((never_inline)) {
    if (pObj != NULL) {
        __dt__18IRPSysHostIOSocketFv((u8*)pObj + 0xC, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Adjusts the object pointer and forwards it to the destructor
 *
 * @param pObj Object
 * @param freeFlag Whether the object should be freed
 */
extern "C" void fn_80351810(void* pObj, int freeFlag) {
    fn_803517B4((u8*)pObj - 0xC, freeFlag);
}

/**
 * @brief Tests whether the object state is idle
 *
 * @param pObj Object
 */
extern "C" int fn_80351818(Unk8035170C* pObj) {
    return pObj->mState == 0;
}

/**
 * @brief Draws the layout of the specified object
 *
 * @param pObj Object
 */
extern "C" void fn_80351828(Unk8035170C* pObj) {
    pObj->mpLayout->draw();
}

/**
 * @brief Drives the layout animation state and the per-pane visibility
 *
 * @param pObj Object
 * @param pArg Settings object
 */
// TODO(fork): 99.82% registers: the 0x5B mask loop hands the mask base r4 and
// pObj r3 where retail hands them r3 and r4; the dead VEC2 at the end now
// loads and stores in retail's f1/f0 order. Same swap as fn_80351444, and the
// same six spellings leave it alone.
extern "C" void fn_80351830(Unk80351B70* pObj, Unk80351444Arg* pArg) {

    if ((pObj->mState == 0 || pObj->mState == 3) && pObj->mUnk4 != 0) {
        pObj->mpLayout->startDynAnmIn(0);
        pObj->mState = 1;
        pObj->mpLayout->unbindAllAnmObj();

        pObj->mpLayout->bindAnmObj(pObj->mEntries[pArg->mUnkC38].mpAnmObj);
        pObj->mEntries[pArg->mUnkC38].mpAnmObj->mFrameCtrl.restart();
    }
    if ((pObj->mState == 1 || pObj->mState == 2) && pObj->mUnk4 == 0) {
        pObj->mpLayout->startDynAnmOut(0);
        pObj->mState = 3;
    }
    if (pObj->mState == 1 && pObj->mpLayout->isFinishedDynAnmIn()) {
        pObj->mState = 2;
    }
    if (pObj->mState == 3 && pObj->mpLayout->isFinishedDynAnmOut()) {
        pObj->mState = 0;
    }

    for (int i = 0; i < 10; i++) {
        if (pObj->mEntries[i].mpPane != NULL) {
            pObj->mEntries[i].mpPane->SetVisible(pArg->mUnkC38 >= i);
        }
        if (pObj->mEntries[i].mpPane2 != NULL) {
            pObj->mEntries[i].mpPane2->SetVisible(pArg->mUnkC38 >= i);
        }
    }

    const u32* pMask = pArg->mMask;

    for (int i = 0; i < 0x5B; i++) {
        if ((pMask[i / 30] & (1 << (i % 30))) != 0) {
            pObj->mPanes[i]->SetVisible(true);
        } else {
            pObj->mPanes[i]->SetVisible(false);
        }
    }

    f32* pTable = lbl_803CABF0 + (sTVMode__Q23EGG6Screen != 0) * 4;
    f32 y;
    f32 x;

    x = pTable[pArg->mUnkC1C * 2];
    y = pTable[pArg->mUnkC1C * 2 + 1];

    nw4r::math::VEC2 v(x, y);
    pObj->mpLayout->calc();
}

/**
 * @brief Resets the layout, unbinds its animations and clears the state
 *
 * @param pObj Object
 */
extern "C" void fn_80351B30(Unk8035170C* pObj) {
    pObj->mpLayout->reset();
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mState = 0;
}

/**
 * @brief Creates the layout, its panes and its animations
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 */
extern "C" void fn_80351B70(Unk80351B70* pObj, RPSysLytResAccessor* pAccessor) {
    char buf[0x100];
    int i;

    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_80393520);
    pObj->mpPane = pObj->mpLayout->findPane(lbl_80393520 + 0xD);
    for (i = 0; i < 10; i++) {
        Unk80351B70Entry* pEntry = &pObj->mEntries[i];

        pEntry->mpPane2 = NULL;
        pEntry->mpPane = NULL;
        if (i != 0) {
            sprintf(buf, lbl_80393520 + 0x16, i + 4);
            pEntry->mpPane = pObj->mpLayout->findPane(buf);
            sprintf(buf, lbl_80393520 + 0x26, i + 4);
            pEntry->mpPane2 = pObj->mpLayout->findPane(buf);
        }
        sprintf(buf, lbl_80393520 + 0x34, i);
        pEntry->mpAnmObj = pObj->mpLayout->createAnmObj(NULL, pAccessor, buf);
    }
    for (int j = 0; j < 0x5B; j++) {
        sprintf(buf, lbl_80393520 + 0x4C, j);
        pObj->mPanes[j] = pObj->mpLayout->findPane(buf);
    }
    pObj->mState = 0;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80351CAC(void* pObj,
                             int freeFlag) __attribute__((never_inline)) {
    if (pObj != NULL) {
        __dt__18IRPSysHostIOSocketFv((u8*)pObj + 0xC, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Adjusts the object pointer and forwards it to the destructor
 *
 * @param pObj Object
 * @param freeFlag Whether the object should be freed
 */
extern "C" void fn_80351D08(void* pObj, int freeFlag) {
    fn_80351CAC((u8*)pObj - 0xC, freeFlag);
}

/**
 * @brief Tests whether the layout of the object is missing
 *
 * @param pObj Object
 */
extern "C" int fn_80351D10(Unk8035170C* pObj) {
    return pObj->mpLayout == NULL;
}

/**
 * @brief Draws the layout of the specified object and its button
 *
 * @param pObj Object
 */
extern "C" void fn_80351D20(Unk80351D20* pObj) {
    pObj->mpLayout->draw();
    fn_801CFE90(pObj->mpButton);
}

/**
 * @brief Resets every layout of the object and clears its fields
 *
 * @param pObj Object
 */
extern "C" void fn_80350F78(Unk80350F78* pObj) {
    pObj->mpLayout->reset();

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 10; j++) {
            pObj->mGroups[i].mRows[j].mpLayout->reset();
        }
    }

    pObj->mUnkBA4 = 0;
    pObj->mUnkBA0 = 0;
    pObj->mUnkBA8 = 0;
    pObj->mUnkBCC = 0;
}

/**
 * @brief Creates the layouts, panes and text boxes of the object
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 * @param arg3 Value stored in the object state
 */
// TODO(fork): 98.81% registers and layout: the nested-loop pointers sit one
// callee-saved register apart from retail (pGroup r24 against r28, the entry
// walker r25 against r26, the text box walker r26 against r25, the m-loop
// walker r27 against r24). Walking `pObj->mGroups[j].mRows[k]` instead removes
// the named locals and gives retail's five registers, but MWCC then folds the
// group's 0x14 offset into the base register where retail keeps it in every
// access, and the function drops to 98.53%.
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
