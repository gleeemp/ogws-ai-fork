#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>

/**
 * @brief Unnamed bowling layout object
 */
struct UnkBowLytObj {
    u8 unk0[0x4];                  // at 0x0
    u8 mUnk4;                      // at 0x4
    u8 unk5[0x7];                  // at 0x5
    RPSysLayout* mpLayout;         // at 0xC
    s32 mState;                    // at 0x10
    RPSysLytAnmObj* mpAnmObj_0x14; // at 0x14
    RPSysLytAnmObj* mpAnmObj_0x18; // at 0x18
    RPSysLytAnmObj* mpAnmObj_0x1C; // at 0x1C
    RPSysMessage* mpMessage;       // at 0x20
    nw4r::lyt::Pane* mpPane;       // at 0x24
    UnkButtonA* mpButton;          // at 0x28
    nw4r::lyt::Pane* mpPane2;      // at 0x2C
};

extern "C" void fn_801CFFE8(UnkButtonA* pButton);
extern "C" void fn_801CFD64(UnkButtonA* pButton, nw4r::lyt::Pane* pPane,
                           f32 f1, f32 f2);
extern "C" bool fn_801CFCD4(UnkButtonA* pButton);
extern "C" void fn_801CFCE8(UnkButtonA* pButton);
extern "C" bool fn_801CFCC4(UnkButtonA* pButton);
extern "C" void fn_801CFEA8(UnkButtonA* pButton);
extern f32 lbl_804C6968;
extern f32 lbl_804C696C;

extern "C" void fn_801D0044(UnkButtonA* pButton, EGG::Archive* pArchive,
                           void* pHeap);
extern "C" {
char lbl_80393578[];
}


/**
 * @brief Draws the object's layout
 */
extern "C" void fn_803520E8(UnkBowLytObj* pObj) {
    pObj->mpLayout->draw();
}

/**
 * @brief Tests whether the object is idle
 */
extern "C" bool fn_803520D8(UnkBowLytObj* pObj) {
    return pObj->mState == 0;
}

/**
 * @brief Creates the layout, animations, panes and message for the object
 */
extern "C" void fn_80351FC8(UnkBowLytObj* pObj, RPSysLytResAccessor* pAccessor,
                           RPSysMessage* pMessage) {
    RPSysLytTextBox* pTextBox;

    pObj->mpMessage = pMessage;
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_80393578);
    pObj->mpAnmObj_0x14 =
        pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_80393578 + 0x15);
    pObj->mpAnmObj_0x18 =
        pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_80393578 + 0x30);
    pObj->mpAnmObj_0x1C =
        pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_80393578 + 0x4C);
    pObj->mpPane = pObj->mpLayout->findPane(lbl_80393578 + 0x69);
    pObj->mpPane2 = pObj->mpLayout->findPane(lbl_80393578 + 0x76);
    pTextBox = pObj->mpLayout->findTextBox(lbl_80393578 + 0x84);
    pTextBox->setMessage(pMessage, 0x6592, 0, 0);
    pObj->mState = 0;
    pObj->mpButton = (UnkButtonA*)::operator new(0x24);
    fn_801D0044(pObj->mpButton,
                RPSysResourceManager::instance()->mpStaticLocalArchive, 0);
}

/**
 * @brief Unbinds the layout animations and resets the object
 */
extern "C" void fn_80351F80(UnkBowLytObj* pObj) {
    pObj->mpLayout->reset();
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mState = 0;
    fn_801CFFE8(pObj->mpButton);
}

/**
 * @brief Updates the layout state machine
 */
extern "C" void fn_80351D58(UnkBowLytObj* pObj) {
    RPSysLytAnmObj* pAnm;

    if ((pObj->mState == 0 || pObj->mState == 3) && pObj->mUnk4) {
        pObj->mpLayout->reset();
        pObj->mpLayout->unbindAllAnmObj();
        pObj->mpLayout->bindAnmObj(pObj->mpAnmObj_0x14);
        pAnm = pObj->mpAnmObj_0x14;
        pAnm->restart();
        pObj->mState = 1;
        RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj_0x1C, pObj->mpPane2,
                                      true);
        pAnm = pObj->mpAnmObj_0x1C;
        pAnm->restart();
        fn_801CFFE8(pObj->mpButton);
        fn_801CFD64(pObj->mpButton, pObj->mpPane, lbl_804C6968,
                    lbl_804C6968);
    }
    if ((u32)(pObj->mState - 1) <= 1 && !pObj->mUnk4) {
        if (fn_801CFCD4(pObj->mpButton)) {
            pObj->mpLayout->unbindAllAnmObj();
            pObj->mpLayout->bindAnmObj(pObj->mpAnmObj_0x18);
            pAnm = pObj->mpAnmObj_0x18;
            pAnm->restart();
            pObj->mState = 3;
            fn_801CFCE8(pObj->mpButton);
        }
    }
    if (pObj->mState == 1 && pObj->mpAnmObj_0x14->isFinished()) {
        pObj->mState = 2;
    }
    if (pObj->mState == 3 && pObj->mpAnmObj_0x18->isFinished()) {
        if (fn_801CFCC4(pObj->mpButton)) {
            pObj->mState = 0;
        }
    }
    if (pObj->mState == 2) {
        pObj->mpAnmObj_0x1C->setRate(lbl_804C696C);
    } else {
        pObj->mpAnmObj_0x1C->setRate(lbl_804C6968);
    }
    pObj->mpLayout->calc();
    fn_801CFEA8(pObj->mpButton);
}
