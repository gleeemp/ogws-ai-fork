#include <types.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSports/RPBowScene/RPBowLane.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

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
    u8 mIsOpen;                  // at 0x4
    char unk05[0xC - 0x5];       // at 0x5
    RPSysLayout* mpLayout;       // at 0xC
    RPSysLytTextBox* mpTextBox1; // at 0x10
    RPSysLytTextBox* mpTextBox2; // at 0x14
    RPSysLytTextBox* mpTextBox3; // at 0x18
    RPSysLytTextBox* mpTextBox4; // at 0x1C
    RPSysMessage* mpMessage;     // at 0x20
    RPSysLytAnmObj* mpAnm1;      // at 0x24
    RPSysLytAnmObj* mpAnm2;      // at 0x28
    s32 mState;                 // at 0x2C
    nw4r::lyt::Pane* mpPane1;    // at 0x30
    nw4r::lyt::Pane* mpPane2;    // at 0x34
    RPSysLytTextBox* mpTextBox5; // at 0x38
    RPSysLytTextBox* mpTextBox6; // at 0x3C
    RPSysLytAnmObj* mpAnm3;      // at 0x40
    nw4r::lyt::Pane* mpPane3;    // at 0x44
    s32 mCounter;               // at 0x48
};

/**
 * @brief Unit-private view of an object whose layout sits at 0x10
 */
struct LytObjF {
    char unk00[0x10 - 0x0]; // at 0x0
    RPSysLayout* mpLayout;  // at 0x10
};


extern "C" void fn_8035320C(LytObjF* pObj) {
    pObj->mpLayout->draw();
}

extern "C" s32 fn_803531FC(LytObjE* pObj) {
    return pObj->mpAnm1 == NULL;
}

extern "C" void fn_80353150(LytObjE* pObj, RPSysLytResAccessor* pAccessor,
                           RPSysMessage* pMessage) {
    pObj->mpMessage = pMessage;
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, "bwgText_00.brlyt");
    pObj->mpAnm1 = pObj->mpLayout->createAnmObj(NULL, pAccessor, "bwgText_00_in_00.brlan");
    pObj->mpAnm2 = pObj->mpLayout->createAnmObj(NULL, pAccessor, "bwgText_00_out_00.brlan");
    pObj->mpPane1 = pObj->mpLayout->findPane("P_tutorial_01");
    pObj->mpTextBox1 = pObj->mpLayout->findTextBox("T_exp_00");
    pObj->mState = 0;
}

extern "C" void fn_80353108(LytObjE* pObj) {
    pObj->mpLayout->reset();
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mState = 0;
    pObj->unk28 = 1;
}

extern "C" void fn_80352ED8(LytObjE* pObj, RPBowSceneState* pArg) {
    if ((pObj->mState == 0 || pObj->mState == 3) && pObj->mIsOpen) {
        pObj->mpLayout->unbindAllAnmObj();
        pObj->mpLayout->bindAnmObj(pObj->mpAnm1);
        pObj->mpAnm1->restart();
        pObj->mState = 1;
    }
    if ((pObj->mState == 1 || pObj->mState == 2) && !pObj->mIsOpen) {
        pObj->mpLayout->unbindAllAnmObj();
        pObj->mpLayout->bindAnmObj(pObj->mpAnm2);
        pObj->mpAnm2->restart();
        pObj->mState = 3;
    }
    if (pObj->mState == 1 && pObj->mpAnm1->isFinished()) {
        pObj->mState = 2;
        pObj->unk28 = 1;
    }
    if (pObj->mState == 3 && pObj->mpAnm2->isFinished()) {
        pObj->mState = 0;
    }
    pObj->mpTextBox1->setMessage(pObj->mpMessage, 0x6590, 0, 0);
    pObj->mpPane1->SetVisible(pArg->unkC64);
    pObj->mpLayout->calc();
    if (pObj->mState == 2) {
        if (!pObj->unk28 && pArg->unkC64) {
            RPSndAudioMgr::instance()->startSystemSe(0x8Du);
        }
        pObj->unk28 = pArg->unkC64;
    }
}

extern "C" void fn_80352ED0(LytObjE* pObj) {
    pObj->mpLayout->draw();
}

extern "C" s32 fn_80352EC0(LytObjE* pObj) {
    return pObj->mState == 0;
}

extern "C" void fn_80352D94(LytObjG* pObj, RPSysLytResAccessor* pAccessor,
                           RPSysMessage* pMessage) {
    pObj->mpMessage = pMessage;
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, "bwgText_01.brlyt");
    pObj->mpTextBox1 = pObj->mpLayout->findTextBox("T_text_00");
    pObj->mpTextBox2 = pObj->mpLayout->findTextBox("T_text_01");
    pObj->mpTextBox3 = pObj->mpLayout->findTextBox("T_textS_00");
    pObj->mpTextBox4 = pObj->mpLayout->findTextBox("T_textS_01");
    pObj->mpAnm1 = pObj->mpLayout->createAnmObj(NULL, pAccessor, "bwgText_01_in_00.brlan");
    pObj->mpAnm2 = pObj->mpLayout->createAnmObj(NULL, pAccessor, "bwgText_01_in_00.brlan");
    pObj->mpPane1 = pObj->mpLayout->findPane("N_text_00");
    pObj->mpPane2 = pObj->mpLayout->findPane("N_textS_00");
    pObj->mpTextBox5 = pObj->mpLayout->findTextBox("T_double_00");
    pObj->mpTextBox6 = pObj->mpLayout->findTextBox("T_double_01");
    pObj->mpAnm3 = pObj->mpLayout->createAnmObj(NULL, pAccessor, "bwgText_01_in_00.brlan");
    pObj->mpPane3 = pObj->mpLayout->findPane("N_double_00");
}

extern "C" void fn_80352D48(LytObjE* pObj) {
    pObj->mpLayout->reset();
    pObj->mState2 = 0;
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mCounter = 0;
}

// TODO(fork): 98.79% registers: five instructions left in the anm1 restart block
// (retail keeps unkC55 in r0 and the start-frame in r3, ours swaps them and moves
// cmpwi one slot); the visible/hidden textbox pair is indexed by a flag whose two
// assignments are both 1, so its original source is unknown.
extern "C" void fn_80352A70(LytObjG* pObj, RPBowSceneState* pArg) {
    wchar_t buf[0x20];
    s32 id;
    s32 flag;

    if ((pObj->mState == 0 || pObj->mState == 3) && pObj->mIsOpen) {
        pObj->mpLayout->unbindAllAnmObj();
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm1, pObj->mpPane1, true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm2, pObj->mpPane2, true);
        u8 third = pArg->unkC55;
        RPSysLytAnmObj* pAnm = pObj->mpAnm1;
        pAnm->restart();
        pAnm = pObj->mpAnm2;
        pAnm->restart();
        if (third) {
            RPSysLayout::bindAnmObjToPane(pObj->mpAnm3, pObj->mpPane3, true);
            pObj->mpAnm3->restart();
            pObj->mpPane3->SetVisible(true);
        } else {
            pObj->mpPane3->SetVisible(false);
        }
        pObj->mState = 1;
        pObj->mCounter = 0;
    }
    if ((pObj->mState == 1 || pObj->mState == 2) && !pObj->mIsOpen) {
        pObj->mState = 0;
    }
    if (pObj->mState == 1 && pObj->mpAnm1->isFinished() &&
        pObj->mpAnm2->isFinished()) {
        pObj->mState = 2;
    }

    id = pArg->unkC3C;
    if (id == -1) {
        flag = 1;
        pObj->mpTextBox3->setMessage(pObj->mpMessage, 0x659C, 0, 0);
        pObj->mpTextBox4->setMessage(pObj->mpMessage, 0x659C, 0, 0);
    } else {
        flag = 1;
        s32 num = !RPSysStringUtility::IsSingular(id);
        RPSysStringUtility::GetStringHalfSizeNumber(id, buf, 0x20, false);
        pObj->mpTextBox3->setMessage(pObj->mpMessage, 0x659A, num + 2, 1,
                                     buf);
        pObj->mpTextBox4->setMessage(pObj->mpMessage, 0x659A, num + 2, 1,
                                     buf);
    }

    RPSysLytTextBox** pOn = &pObj->mpTextBox1 + flag * 2;
    RPSysLytTextBox** pOff = &pObj->mpTextBox1 + (1 - flag) * 2;
    pOn[0]->SetVisible(true);
    pOn[1]->SetVisible(true);
    pOff[0]->SetVisible(false);
    pOff[1]->SetVisible(false);
    pObj->mCounter++;
    pObj->mpLayout->calc();
}

extern "C" void fn_80352A68(LytObjD* pObj) {
    pObj->mpLayout->draw();
}

extern "C" s32 fn_80352A58(LytObjD* pObj) {
    return pObj->mState2 == 0;
}

extern "C" void fn_803529E8(LytObjD* pObj, RPSysLytResAccessor* pAccessor,
                           RPSysMessage* pMessage) {
    pObj->mpMessage = pMessage;
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, "bwgText_02.brlyt");
    pObj->mState = 0;
    pObj->mpTextBox1 = pObj->mpLayout->findTextBox("T_stage_00");
    pObj->mpTextBox2 = pObj->mpLayout->findTextBox("T_stage_01");
}

extern "C" void fn_803529A8(LytObjD* pObj) {
    pObj->mpLayout->reset();
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mState = 0;
}

extern "C" void fn_80352868(LytObjC* pObj, RPBowSceneState* pArg) {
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

    RPSysStringUtility::GetStringHalfSizeNumber(pArg->unkC38 + 1, buf, 0x20,
                                               false);
    // @bug Third text box passed where a message is expected
    pObj->mpTextBox1->setMessage((RPSysMessage*)pObj->mpTextBox3, 0x65F4, 0, 1, buf);
    pObj->mpTextBox2->setMessage((RPSysMessage*)pObj->mpTextBox3, 0x65F4, 0, 1, buf);
    pObj->mpLayout->calc();
}

extern "C" void fn_80352860(LytObjC* pObj) {
    pObj->mpLayout->draw();
}

extern "C" s32 fn_80352850(LytObjC* pObj) {
    return pObj->mState == 0;
}

extern "C" void fn_803527C0(LytObjC* pObj, RPSysLytResAccessor* pAccessor,
                           RPSysMessage* pMessage) {
    pObj->mpMessage = pMessage;
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, "bwgText_03.brlyt");
    pObj->mState = 0;
    pObj->mpTextBox1 = pObj->mpLayout->findTextBox("T_stage_00");
    pObj->mpTextBox2 = pObj->mpLayout->findTextBox("T_stage_01");
    pObj->mpTextBox3 = pObj->mpLayout->findTextBox("T_pin_00");
    pObj->mpTextBox4 = pObj->mpLayout->findTextBox("T_pin_01");
}

extern "C" void fn_80352780(LytObjC* pObj) {
    pObj->mpLayout->reset();
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mState = 0;
}

extern "C" void fn_803524E8(LytObjC* pObj, RPBowSceneState* pArg) {
    wchar_t buf1[0x20];
    wchar_t buf2[0x20];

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

    RPSysStringUtility::GetStringHalfSizeNumber(pArg->unkC38 + 1, buf1,
                                                0x20, false);
    pObj->mpTextBox1->setMessage(pObj->mpMessage, 0x65F6, 0, 1, buf1);
    pObj->mpTextBox2->setMessage(pObj->mpMessage, 0x65F6, 0, 1, buf1);

    {
        s32 sum = 0;
        for (s32 i = 0; i <= pArg->unkC38 + 4; i++) {
            sum += i;
        }
        RPSysStringUtility::GetStringHalfSizeNumber(sum, buf2, 0x20, false);
    }
    pObj->mpTextBox3->setMessage(pObj->mpMessage, 0x65F5, 0, 1, buf2);
    pObj->mpTextBox4->setMessage(pObj->mpMessage, 0x65F5, 0, 1, buf2);
    pObj->mpLayout->calc();
}

extern "C" void fn_803524E0(LytObj* pObj) {
    pObj->mpLayout->draw();
}

extern "C" s32 fn_803524D0(LytObj* pObj) {
    return pObj->mState == 0;
}

extern "C" void fn_803523FC(LytObj* pObj, RPSysLytResAccessor* pAccessor,
                           RPSysMessage* pMessage) {
    RPSysLytTextBox* pTextBox1;
    RPSysLytTextBox* pTextBox2;

    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, "bwgText_04.brlyt");
    pObj->mpAnm = pObj->mpLayout->createAnmObj(NULL, pAccessor, "bwgText_04_inOut_00.brlan");
    pTextBox1 = pObj->mpLayout->findTextBox("T_game_00");
    pTextBox2 = pObj->mpLayout->findTextBox("T_game_01");
    pTextBox1->setMessage(pMessage, 0x65C2, 0, 0);
    pTextBox2->setMessage(pMessage, 0x65C2, 0, 0);
    pObj->mState = 0;
}

extern "C" void fn_803523BC(LytObj* pObj) {
    pObj->mpLayout->reset();
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mState = 0;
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

extern "C" void fn_803522F0(LytObj* pObj) {
    pObj->mpLayout->draw();
}

extern "C" s32 fn_803522E0(LytObj* pObj) {
    return pObj->mState == 0;
}

extern "C" void fn_8035224C(LytObj* pObj, RPSysLytResAccessor* pAccessor,
                           RPSysMessage* pMessage) {
    pObj->mpMessage = pMessage;
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, "bwgStrike_00.brlyt");
    pObj->mpAnm = pObj->mpLayout->createAnmObj(NULL, pAccessor, "bwgStrike_00_inOut_00.brlan");
    pObj->mpTextBox1 = pObj->mpLayout->findTextBox("T_strike_00");
    pObj->mpTextBox2 = pObj->mpLayout->findTextBox("T_strike_01");
    pObj->mState = 0;
}

extern "C" void fn_8035220C(LytObj* pObj) {
    pObj->mpLayout->reset();
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mState = 0;
}

extern "C" void fn_803520F0(LytObj* pObj, const RPBowSceneState* pArg) {
    if (pArg->unkC58 >= 2) {
        if (pObj->mState == 0 && pObj->mIsOpen) {
            pObj->mpLayout->unbindAllAnmObj();
            pObj->mpLayout->bindAnmObj(pObj->mpAnm);
            pObj->mpAnm->restart();
            pObj->mState = 1;
        }
        if (pObj->mState == 1 && pObj->mpAnm->isFinished()) {
            pObj->mpLayout->unbindAllAnmObj();
            pObj->mState = 0;
        }
        s32 num = pArg->unkC58 - 2;
        pObj->mpTextBox1->setMessage(pObj->mpMessage, 0x659B, num, 0);
        pObj->mpTextBox2->setMessage(pObj->mpMessage, 0x659B, num, 0);
        pObj->mpLayout->calc();
    }
}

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

extern "C" void fn_801D0044(UnkButtonA* pButton, EGG::Archive* pArchive,
                           void* pHeap);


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
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, "bwgTutorial_00.brlyt");
    pObj->mpAnmObj_0x14 =
        pObj->mpLayout->createAnmObj(NULL, pAccessor, "bwgTutorial_00_in_00.brlan");
    pObj->mpAnmObj_0x18 =
        pObj->mpLayout->createAnmObj(NULL, pAccessor, "bwgTutorial_00_out_00.brlan");
    pObj->mpAnmObj_0x1C =
        pObj->mpLayout->createAnmObj(NULL, pAccessor, "bwgTutorial_00_loop_00.brlan");
    pObj->mpPane = pObj->mpLayout->findPane("N_AButton_00");
    pObj->mpPane2 = pObj->mpLayout->findPane("N_tutorial_01");
    pTextBox = pObj->mpLayout->findTextBox("T_tutorial_00");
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
        fn_801CFD64(pObj->mpButton, pObj->mpPane, 0.0f,
                    0.0f);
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
        pObj->mpAnmObj_0x1C->setRate(1.0f);
    } else {
        pObj->mpAnmObj_0x1C->setRate(0.0f);
    }
    pObj->mpLayout->calc();
    fn_801CFEA8(pObj->mpButton);
}
