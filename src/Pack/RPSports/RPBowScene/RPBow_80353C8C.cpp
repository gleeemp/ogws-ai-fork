#include <Pack/RPSports/RPSportsCommon.h>

// Declarations of functions defined in other units
extern "C" void __dt__18IRPSysHostIOSocketFv(IRPSysHostIOSocket* pSocket,
                                             int freeFlag);

/**
 * @brief Object operated on by this unit
 */
struct Unk80353C8C {
    // total size: 0x74
    u8 pad_00[0x4];                 // offset 0x0, size 0x4
    u8 field_0x4;                   // offset 0x4, size 0x1
    u8 pad_05[0x7];                 // offset 0x5, size 0x7
    IRPSysHostIOSocket socket;      // offset 0xC, size 0x4
    RPSysLayout* pLayout;           // offset 0x10, size 0x4
    s32 field_0x14;                 // offset 0x14, size 0x4
    nw4r::lyt::Pane* pPane_0x18;    // offset 0x18, size 0x4
    RPSysLytAnmObj* pAnmObj_0x1C;   // offset 0x1C, size 0x4
    nw4r::lyt::Pane* pPane_0x20;    // offset 0x20, size 0x4
    RPSysLytTextBox* pText_0x24;    // offset 0x24, size 0x4
    RPSysLytTextBox* pText_0x28;    // offset 0x28, size 0x4
    RPSysLytTextBox* pText_0x2C;    // offset 0x2C, size 0x4
    RPSysLytTextBox* pText_0x30;    // offset 0x30, size 0x4
    RPSysMessage* pMessage;         // offset 0x34, size 0x4
    u32 field_0x38;                 // offset 0x38, size 0x4
    u32 field_0x3C;                 // offset 0x3C, size 0x4
    u32 field_0x40;                 // offset 0x40, size 0x4
    s32 field_0x44;                 // offset 0x44, size 0x4
    RPSysLytAnmObj* pAnmObj_0x48[2]; // offset 0x48, size 0x8
    nw4r::lyt::Pane* pPane_0x50[2];  // offset 0x50, size 0x8
    RPSysLytAnmObj* pAnmObjs[2][2]; // offset 0x58, size 0x10
    nw4r::lyt::Pane* pPane_0x68[2];  // offset 0x68, size 0x8
    s32 field_0x70;                 // offset 0x70, size 0x4
};

// Declarations of data defined in this unit

/**
 * @brief Scene state read by the update
 */
struct Unk80353CA4Arg {
    u8 pad_0x0[0x4];             // at 0x0
    s32 field_0x4;              // at 0x4
    u8 pad_0x8[0xC1C - 0x8];     // at 0x8
    u8 field_0xC1C;            // at 0xC1C
    u8 pad_0xC1D[0xC34 - 0xC1D]; // at 0xC1D
    u8 field_0xC34;            // at 0xC34
    u8 pad_0xC35[0xC54 - 0xC35]; // at 0xC35
    u8 field_0xC54;            // at 0xC54
    u8 pad_0xC55[0xC5D - 0xC55]; // at 0xC55
    u8 field_0xC5D;            // at 0xC5D
};

extern "C" s32 sTVMode__Q23EGG6Screen;
extern "C" f32 lbl_803CAE40[2][4];
extern "C" f32 lbl_804BFA08[2];

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" Unk80353C8C* fn_80354340(Unk80353C8C* pObj,
                                      int freeFlag) DECOMP_DONT_INLINE;

/**
 * @brief Unused stub
 */
extern "C" void fn_803543A4() {}

/**
 * @brief Destroys the object owning the specified socket
 *
 * @param pSocket Socket held by the owning object
 * @param freeFlag Whether the object should be freed
 */
extern "C" Unk80353C8C* fn_8035439C(IRPSysHostIOSocket* pSocket, int freeFlag) {
    return fn_80354340((Unk80353C8C*)((u8*)pSocket - 0xC), freeFlag);
}

extern "C" Unk80353C8C* fn_80354340(Unk80353C8C* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__18IRPSysHostIOSocketFv(&pObj->socket, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Creates the layout of this object and looks up its panes
 *
 * @param pObj Unknown object
 * @param pAccessor Layout resource accessor
 * @param pMessage Message holder used by the textboxes
 */
extern "C" void fn_80354138(Unk80353C8C* pObj, RPSysLytResAccessor* pAccessor,
                            RPSysMessage* pMessage) {
    int i;

    pObj->pMessage = pMessage;
    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, "bwgMoveExp_00.brlyt");
    pObj->pPane_0x18 = pObj->pLayout->findPane("RootPane");
    pObj->pAnmObj_0x1C =
        pObj->pLayout->createAnmObj(NULL, pAccessor, "bwgMoveExp_00_blink_00.brlan");
    pObj->pPane_0x20 = pObj->pLayout->findPane("N_plusButton_00");
    pObj->pText_0x24 = pObj->pLayout->findTextBox("T_plusText_00");
    pObj->pText_0x28 = pObj->pLayout->findTextBox("T_plusText_01");
    pObj->pText_0x2C = pObj->pLayout->findTextBox("T_aText_00");
    pObj->pText_0x30 = pObj->pLayout->findTextBox("T_aText_01");

    pObj->pText_0x2C->setMessage(pObj->pMessage, 0x65B9, 0, 0);
    pObj->pText_0x30->setMessage(pObj->pMessage, 0x65B9, 0, 0);

    pObj->pAnmObj_0x48[0] =
        pObj->pLayout->createAnmObj(NULL, pAccessor, "bwgMoveExp_00_change_00.brlan");
    pObj->pAnmObj_0x48[1] =
        pObj->pLayout->createAnmObj(NULL, pAccessor, "bwgMoveExp_00_change_00.brlan");
    pObj->pPane_0x50[0] = pObj->pLayout->findPane("N_aButton_00");
    pObj->pPane_0x50[1] = pObj->pLayout->findPane("N_plusText_00");

    for (i = 0; i < 2; i++) {
        pObj->pAnmObjs[0][i] =
            pObj->pLayout->createAnmObj(NULL, pAccessor, "bwgMoveExp_00_on_00.brlan");
        pObj->pAnmObjs[1][i] =
            pObj->pLayout->createAnmObj(NULL, pAccessor, "bwgMoveExp_00_off_00.brlan");
    }

    pObj->pPane_0x68[0] = pObj->pLayout->findPane("N_plusButton_01");
    pObj->pPane_0x68[1] = pObj->pLayout->findPane("N_plusText_01");
    pObj->pLayout->findTextBox("T_plusText_02")
        ->setMessage(pMessage, 0x65BA, 0, 0);
    pObj->pLayout->findTextBox("T_plusText_03")
        ->setMessage(pMessage, 0x65BA, 0, 0);
    pObj->field_0x14 = 0;
}

/**
 * @brief Resets the layout and the state of this object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_803540EC(Unk80353C8C* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    pObj->field_0x14 = 0;
    pObj->field_0x44 = 0;
    pObj->field_0x3C = 0;
    pObj->field_0x40 = 0;
}

// TODO(fork): 99.85% registers: six instructions differ, all of them the registers of `frame`
// and of this loop's counter (they hold each other's) plus the multiply-add of the pane
// offset, whose product it takes the other way round. The compiler's colouring trace explains
// the loop: the counter's zero is a value the inlining creates, so it carries the function's
// highest virtual register and takes r31, where retail's counter is the lowest of its group.
// The loop written in the body swaps the two back and loses the walkers' r30/r29 instead.
static inline void StartAnmObjects(Unk80353C8C* pObj) {  // fabricated
    for (int i = 0; i < 2; i++) {
        RPSysLayout::bindAnmObjToPane(pObj->pAnmObjs[pObj->field_0x70][i],
                                      pObj->pPane_0x68[i], true);

        RPSysLytAnmObj* pAnmObj = pObj->pAnmObjs[pObj->field_0x70][i];
        pAnmObj->play(pAnmObj->getFrameMax() - 1.0f);
    }
}

extern "C" void fn_80353CA4(Unk80353C8C* pObj, Unk80353CA4Arg* pArg) {
    if (pArg->field_0xC54 != 0) {
        pObj->field_0x38 = 0;
    } else {
        pObj->field_0x38 = 1;
    }

    int frame = -pArg->field_0xC34;

    if ((pObj->field_0x14 == 0 || pObj->field_0x14 == 3) && pObj->field_0x4) {
        pObj->pLayout->unbindAllAnmObj();
        RPSysLayout::bindAnmObjToPane(pObj->pAnmObj_0x1C, pObj->pPane_0x20,
                                      true);
        pObj->pAnmObj_0x1C->restart();
        pObj->field_0x70 = 1;

        StartAnmObjects(pObj);

        pObj->pLayout->startDynAnmIn(frame);
        pObj->field_0x14 = 1;
        pObj->field_0x38 = 0;
        pObj->field_0x44 = 99999;
        pObj->field_0x3C = -1;
        pObj->field_0x40 = 0;
    }

    if ((pObj->field_0x14 == 1 || pObj->field_0x14 == 2) && !pObj->field_0x4) {
        pObj->pLayout->startDynAnmOut(0);
        pObj->field_0x14 = 3;
    }

    if (pObj->field_0x14 == 1 && pObj->pLayout->isFinishedDynAnmIn()) {
        pObj->field_0x14 = 2;
    }

    if (pObj->field_0x14 == 3 && pObj->pLayout->isFinishedDynAnmOut()) {
        pObj->field_0x14 = 0;
    }

    if (pObj->field_0x40 != pObj->field_0x38) {
        for (int i = 0; i < 2; i++) {
            RPSysLayout::unbindAnmObjToPane(pObj->pAnmObj_0x48[i],
                                            pObj->pPane_0x50[i], true);
            RPSysLayout::bindAnmObjToPane(pObj->pAnmObj_0x48[i],
                                          pObj->pPane_0x50[i], true);
            pObj->pAnmObj_0x48[i]->restart();
        }

        pObj->field_0x40 = pObj->field_0x38;
    }

    if (pObj->field_0x38 != pObj->field_0x3C) {
        pObj->field_0x44++;

        if (pObj->field_0x44 >= 4) {
            pObj->pText_0x24->setMessage(pObj->pMessage, 0x65B8,
                                         pObj->field_0x38, 0);
            pObj->pText_0x28->setMessage(pObj->pMessage, 0x65B8,
                                         pObj->field_0x38, 0);
            pObj->field_0x3C = pObj->field_0x38;
            pObj->field_0x44 = 0;
        }
    }

    s32 index = (pArg->field_0xC5D == 0);
    if (pObj->field_0x70 != index) {
        RPSysLayout::unbindAnmObjToPane(pObj->pAnmObjs[0][0],
                                        pObj->pPane_0x68[0], true);
        RPSysLayout::unbindAnmObjToPane(pObj->pAnmObjs[0][1],
                                        pObj->pPane_0x68[1], true);
        RPSysLayout::unbindAnmObjToPane(pObj->pAnmObjs[1][0],
                                        pObj->pPane_0x68[0], true);
        RPSysLayout::unbindAnmObjToPane(pObj->pAnmObjs[1][1],
                                        pObj->pPane_0x68[1], true);

        for (int i = 0; i < 2; i++) {
            RPSysLayout::bindAnmObjToPane(pObj->pAnmObjs[index][i],
                                          pObj->pPane_0x68[i], true);
            pObj->pAnmObjs[index][i]->restart();
        }

        pObj->field_0x70 = index;
    }

    s32 tv = sTVMode__Q23EGG6Screen != 0;
    f32 x = lbl_803CAE40[tv][pArg->field_0xC1C * 2];
    f32 y = lbl_804BFA08[tv] * (pArg->field_0x4 - 1) +
            lbl_803CAE40[tv][pArg->field_0xC1C * 2 + 1];

    pObj->pPane_0x18->SetTranslate(nw4r::math::VEC2(x, y));

    pObj->pLayout->calc();
}

/**
 * @brief Draws the layout of this object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80353C9C(Unk80353C8C* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Tests whether a flag of this object is clear
 *
 * @param pObj Unknown object
 */
extern "C" bool fn_80353C8C(Unk80353C8C* pObj) {
    return pObj->field_0x14 == 0;
}
