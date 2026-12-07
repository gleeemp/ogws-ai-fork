#include <types.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysStringUtility.h>

// Declarations of data defined in other units
extern "C" {
char lbl_80393578[];
}

/**
 * @brief Unit-private view of a layout-owning object with one animation and two text boxes
 */
struct LytObj {
    char unk00[0x4 - 0x0];       // at 0x0
    u8 mIsOpen;                  // at 0x4
    char unk05[0xC - 0x5];       // at 0x5
    RPSysLayout* mpLayout;       // at 0xC
    s32 mState;                  // at 0x10
    RPSysLytAnmObj* mpAnm;       // at 0x14
    RPSysLytTextBox* mpTextBox1; // at 0x18
    RPSysLytTextBox* mpTextBox2; // at 0x1C
    RPSysMessage* mpMessage;     // at 0x20
};

/**
 * @brief Unit-private view of a layout-owning object with four text boxes
 */
struct LytObjC {
    char unk00[0x4 - 0x0];       // at 0x0
    u8 mIsOpen;                  // at 0x4
    char unk05[0xC - 0x5];       // at 0x5
    RPSysLayout* mpLayout;       // at 0xC
    s32 mState;                  // at 0x10
    RPSysLytTextBox* mpTextBox1; // at 0x14
    RPSysLytTextBox* mpTextBox2; // at 0x18
    RPSysLytTextBox* mpTextBox3; // at 0x1C
    RPSysLytTextBox* mpTextBox4; // at 0x20
    RPSysMessage* mpMessage;     // at 0x24
};

/**
 * @brief Unit-private view of a layout-owning object with five text boxes, three animations and
 * three panes
 */
struct LytObjD {
    char unk00[0x4 - 0x0];       // at 0x0
    u8 mIsOpen;                  // at 0x4
    char unk05[0xC - 0x5];       // at 0x5
    RPSysLayout* mpLayout;       // at 0xC
    s32 mState;                  // at 0x10
    RPSysLytTextBox* mpTextBox1; // at 0x14
    RPSysLytTextBox* mpTextBox2; // at 0x18
    RPSysMessage* mpMessage;     // at 0x1C
    RPSysLytTextBox* mpTextBox3; // at 0x20
    RPSysLytAnmObj* mpAnm1;      // at 0x24
    RPSysLytAnmObj* mpAnm2;      // at 0x28
    s32 mState2;                 // at 0x2C
    nw4r::lyt::Pane* mpPane1;    // at 0x30
    nw4r::lyt::Pane* mpPane2;    // at 0x34
    RPSysLytTextBox* mpTextBox4; // at 0x38
    RPSysLytTextBox* mpTextBox5; // at 0x3C
    RPSysLytAnmObj* mpAnm3;      // at 0x40
    nw4r::lyt::Pane* mpPane3;    // at 0x44
    s32 mCounter;                // at 0x48
};

/**
 * @brief Unit-private view of a layout-owning object with two animations, one text box and one
 * pane
 */
struct LytObjE {
    char unk00[0x4 - 0x0];       // at 0x0
    u8 mIsOpen;                  // at 0x4
    char unk05[0xC - 0x5];       // at 0x5
    RPSysLayout* mpLayout;       // at 0xC
    s32 mState;                  // at 0x10
    RPSysLytAnmObj* mpAnm1;      // at 0x14
    RPSysLytAnmObj* mpAnm2;      // at 0x18
    RPSysMessage* mpMessage;     // at 0x1C
    RPSysLytTextBox* mpTextBox1; // at 0x20
    nw4r::lyt::Pane* mpPane1;    // at 0x24
    u8 unk28;                    // at 0x28
    char unk29[0x2C - 0x29];     // at 0x29
    s32 mState2;                 // at 0x2C
    char unk30[0x48 - 0x30];     // at 0x30
    s32 mCounter;                // at 0x48
};

/**
 * @brief Unit-private view of a layout-owning object with four text boxes, three animations and
 * three panes
 */
struct LytObjG {
    char unk00[0x4 - 0x0];       // at 0x0
    u8 unk04;                    // at 0x4
    char unk05[0xC - 0x5];       // at 0x5
    RPSysLayout* mpLayout;       // at 0xC
    RPSysLytTextBox* mpTextBox1; // at 0x10
    RPSysLytTextBox* mpTextBox2; // at 0x14
    RPSysLytTextBox* mpTextBox3; // at 0x18
    RPSysLytTextBox* mpTextBox4; // at 0x1C
    RPSysMessage* mpMessage;     // at 0x20
    RPSysLytAnmObj* mpAnm1;      // at 0x24
    RPSysLytAnmObj* mpAnm2;      // at 0x28
    char unk2C[0x30 - 0x2C];     // at 0x2C
    nw4r::lyt::Pane* mpPane1;    // at 0x30
    nw4r::lyt::Pane* mpPane2;    // at 0x34
    RPSysLytTextBox* mpTextBox5; // at 0x38
    RPSysLytTextBox* mpTextBox6; // at 0x3C
    RPSysLytAnmObj* mpAnm3;      // at 0x40
    nw4r::lyt::Pane* mpPane3;    // at 0x44
};

/**
 * @brief Unit-private view of an object whose layout sits at 0x10
 */
struct LytObjF {
    char unk00[0x10 - 0x0]; // at 0x0
    RPSysLayout* mpLayout;  // at 0x10
};

/**
 * @brief Second argument of the update functions that read field 0xC38
 */
struct UpdateArgB {
    char unk00[0xC38 - 0x0]; // at 0x0
    s32 field_0xC38;         // at 0xC38
};

extern "C" void fn_8035220C(LytObj* pObj) {
    pObj->mpLayout->reset();
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mState = 0;
}

extern "C" void fn_8035224C(LytObj* pObj, RPSysLytResAccessor* pAccessor,
                           RPSysMessage* pMessage) {
    pObj->mpMessage = pMessage;
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_80393578 + 0x92);
    pObj->mpAnm = pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_80393578 + 0xA5);
    pObj->mpTextBox1 = pObj->mpLayout->findTextBox(lbl_80393578 + 0xC1);
    pObj->mpTextBox2 = pObj->mpLayout->findTextBox(lbl_80393578 + 0xCD);
    pObj->mState = 0;
}

extern "C" s32 fn_803522E0(LytObj* pObj) {
    return pObj->mState == 0;
}

extern "C" void fn_803522F0(LytObj* pObj) {
    pObj->mpLayout->draw();
}

extern "C" void fn_803522F8(LytObj* pObj) {
    RPSysLytAnmObj* pAnm;

    if (pObj->mState == 0 && pObj->mIsOpen) {
        pObj->mpLayout->unbindAllAnmObj();
        pObj->mpLayout->bindAnmObj(pObj->mpAnm);
        pAnm = pObj->mpAnm;
        pAnm->restart();
        pObj->mState = 1;
    }
    if (pObj->mState == 1 && pObj->mpAnm->isFinished()) {
        pObj->mpLayout->unbindAllAnmObj();
        pObj->mState = 0;
    }
    pObj->mpLayout->calc();
}

extern "C" void fn_803523BC(LytObj* pObj) {
    pObj->mpLayout->reset();
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mState = 0;
}

extern "C" void fn_803523FC(LytObj* pObj, RPSysLytResAccessor* pAccessor,
                           RPSysMessage* pMessage) {
    RPSysLytTextBox* pTextBox1;
    RPSysLytTextBox* pTextBox2;

    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_80393578 + 0xD9);
    pObj->mpAnm = pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_80393578 + 0xEA);
    pTextBox1 = pObj->mpLayout->findTextBox(lbl_80393578 + 0x104);
    pTextBox2 = pObj->mpLayout->findTextBox(lbl_80393578 + 0x10E);
    pTextBox1->setMessage(pMessage, 0x65C2, 0, 0);
    pTextBox2->setMessage(pMessage, 0x65C2, 0, 0);
    pObj->mState = 0;
}

extern "C" s32 fn_803524D0(LytObj* pObj) {
    return pObj->mState == 0;
}

extern "C" void fn_803524E0(LytObj* pObj) {
    pObj->mpLayout->draw();
}

extern "C" void fn_80352780(LytObjC* pObj) {
    pObj->mpLayout->reset();
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mState = 0;
}

extern "C" void fn_803527C0(LytObjC* pObj, RPSysLytResAccessor* pAccessor,
                           RPSysMessage* pMessage) {
    pObj->mpMessage = pMessage;
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_80393578 + 0x118);
    pObj->mState = 0;
    pObj->mpTextBox1 = pObj->mpLayout->findTextBox(lbl_80393578 + 0x129);
    pObj->mpTextBox2 = pObj->mpLayout->findTextBox(lbl_80393578 + 0x134);
    pObj->mpTextBox3 = pObj->mpLayout->findTextBox(lbl_80393578 + 0x13F);
    pObj->mpTextBox4 = pObj->mpLayout->findTextBox(lbl_80393578 + 0x148);
}

extern "C" s32 fn_80352850(LytObjC* pObj) {
    return pObj->mState == 0;
}

extern "C" void fn_80352860(LytObjC* pObj) {
    pObj->mpLayout->draw();
}

extern "C" void fn_80352868(LytObjC* pObj, UpdateArgB* pArg) {
    wchar_t buf[0x20];

    if ((pObj->mState == 0 || pObj->mState == 3) && pObj->mIsOpen) {
        pObj->mpLayout->startDynAnmIn(0);
        pObj->mState = 1;
    }
    if ((pObj->mState == 1 || pObj->mState == 2) && !pObj->mIsOpen) {
        pObj->mpLayout->startDynAnmOut(0);
        pObj->mState = 3;
    }
    if (pObj->mState == 1 && pObj->mpLayout->isFinishedDynAnmIn()) {
        pObj->mState = 2;
    }
    if (pObj->mState == 3 && pObj->mpLayout->isFinishedDynAnmOut()) {
        pObj->mState = 0;
    }

    RPSysStringUtility::GetStringHalfSizeNumber(pArg->field_0xC38 + 1, buf, 0x20,
                                               false);
    // @bug Third text box passed where a message is expected
    pObj->mpTextBox1->setMessage((RPSysMessage*)pObj->mpTextBox3, 0x65F4, 0, 1, buf);
    pObj->mpTextBox2->setMessage((RPSysMessage*)pObj->mpTextBox3, 0x65F4, 0, 1, buf);
    pObj->mpLayout->calc();
}

extern "C" void fn_803529A8(LytObjD* pObj) {
    pObj->mpLayout->reset();
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mState = 0;
}

extern "C" void fn_803529E8(LytObjD* pObj, RPSysLytResAccessor* pAccessor,
                           RPSysMessage* pMessage) {
    pObj->mpMessage = pMessage;
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_80393578 + 0x151);
    pObj->mState = 0;
    pObj->mpTextBox1 = pObj->mpLayout->findTextBox(lbl_80393578 + 0x129);
    pObj->mpTextBox2 = pObj->mpLayout->findTextBox(lbl_80393578 + 0x134);
}

extern "C" s32 fn_80352A58(LytObjD* pObj) {
    return pObj->mState2 == 0;
}

extern "C" void fn_80352A68(LytObjD* pObj) {
    pObj->mpLayout->draw();
}

extern "C" void fn_80352D48(LytObjE* pObj) {
    pObj->mpLayout->reset();
    pObj->mState2 = 0;
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mCounter = 0;
}

extern "C" void fn_80352D94(LytObjG* pObj, RPSysLytResAccessor* pAccessor,
                           RPSysMessage* pMessage) {
    pObj->mpMessage = pMessage;
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_80393578 + 0x162);
    pObj->mpTextBox1 = pObj->mpLayout->findTextBox(lbl_80393578 + 0x173);
    pObj->mpTextBox2 = pObj->mpLayout->findTextBox(lbl_80393578 + 0x17D);
    pObj->mpTextBox3 = pObj->mpLayout->findTextBox(lbl_80393578 + 0x187);
    pObj->mpTextBox4 = pObj->mpLayout->findTextBox(lbl_80393578 + 0x192);
    pObj->mpAnm1 = pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_80393578 + 0x19D);
    pObj->mpAnm2 = pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_80393578 + 0x19D);
    pObj->mpPane1 = pObj->mpLayout->findPane(lbl_80393578 + 0x1B4);
    pObj->mpPane2 = pObj->mpLayout->findPane(lbl_80393578 + 0x1BE);
    pObj->mpTextBox5 = pObj->mpLayout->findTextBox(lbl_80393578 + 0x1C9);
    pObj->mpTextBox6 = pObj->mpLayout->findTextBox(lbl_80393578 + 0x1D5);
    pObj->mpAnm3 = pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_80393578 + 0x19D);
    pObj->mpPane3 = pObj->mpLayout->findPane(lbl_80393578 + 0x1E1);
}

extern "C" s32 fn_80352EC0(LytObjE* pObj) {
    return pObj->mState == 0;
}

extern "C" void fn_80352ED0(LytObjE* pObj) {
    pObj->mpLayout->draw();
}

extern "C" void fn_80353108(LytObjE* pObj) {
    pObj->mpLayout->reset();
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mState = 0;
    pObj->unk28 = 1;
}

extern "C" void fn_80353150(LytObjE* pObj, RPSysLytResAccessor* pAccessor,
                           RPSysMessage* pMessage) {
    pObj->mpMessage = pMessage;
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_80393578 + 0x1ED);
    pObj->mpAnm1 = pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_80393578 + 0x1FE);
    pObj->mpAnm2 = pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_80393578 + 0x215);
    pObj->mpPane1 = pObj->mpLayout->findPane(lbl_80393578 + 0x22D);
    pObj->mpTextBox1 = pObj->mpLayout->findTextBox(lbl_80393578 + 0x23B);
    pObj->mState = 0;
}

extern "C" s32 fn_803531FC(LytObjE* pObj) {
    return pObj->mpAnm1 == NULL;
}

extern "C" void fn_8035320C(LytObjF* pObj) {
    pObj->mpLayout->draw();
}
