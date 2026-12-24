#include <Pack/types_pack.h>

#include <math.h>

#include <Pack/RPSports/RPBoxScene/RPBoxScene.h>
#include <Pack/RPSports/RPBoxScene/RPBox_803073D0.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>

#include <nw4r/lyt/lyt_pane.h>

// Extern Functions
extern "C" RPGrpScreen* fn_801CEFC4();
extern "C" void fn_802ED628(void* p, s32 arg);
extern RPBoxScene* lbl_804BF958;

// Extern Data
extern Unk803075A4* lbl_804BF990;

//! Number of animation objects created by fn_80308454
static const int ANM_OBJ_COUNT = 7;
//! Number of panes found by fn_80308454
static const int PANE_COUNT = 16;
//! Number of textboxes found by fn_80308454
static const int TEXT_BOX_COUNT = 10;



//! Message table entry used by fn_80307C6C
struct MsgEntry {
    u32 group; // at 0x0
    u32 idx;   // at 0x4
};

//! Color of the screen behind the layout
static const GXColor sTextShadowColor = {0, 0, 0, 100};

//! Messages for several points and for one point
static const MsgEntry sPointMsgs[] = {{25040, 1}, {25040, 0}};

//! Names of the animations
static const char* sAnmNames[] = {
    "boxFTest_00_in_00.brlan",
    "boxFTest_00_in_00.brlan",
    "boxFTest_00_count_00.brlan",
    "boxFTest_00_count_00.brlan",
    "boxFTest_00_point_00.brlan",
    "boxFTest_00_point_01.brlan",
    "boxFTest_00_out_00.brlan",
};

//! Names of the panes
static const char* sPaneNames[] = {
    "N_box_00",
    "N_FTest_00",
    "N_score_00",
    "N_tScore_00",
    "N_score_01",
    "N_tScore_01",
    "N_trainer_00",
    "N_trainer_01",
    "N_FTest_01",
    "N_tScore_02",
    "N_tScore_04",
    "N_FTest_02",
    "N_tScore_03",
    "N_timeWBase_00",
    "N_timeBase_00",
    "N_hand_00",
};

//! Names of the text boxes
static const char* sTextBoxNames[] = {
    "T_point_00",
    "T_point_02",
    "T_pt_00",
    "T_pt_02",
    "T_point_04",
    "T_point_08",
    "T_pt_04",
    "T_pt_08",
    "T_point_06",
    "T_pt_06",
};

/**
 * @brief Allocates the buffers of the object
 */
void Unk803C9EC8::unk0C() {
    mppAnmObjs = new RPSysLytAnmObj*[ANM_OBJ_COUNT];
    mppPanes = new nw4r::lyt::Pane*[PANE_COUNT];
    mppTextBoxes = new RPSysLytTextBox*[TEXT_BOX_COUNT];
}

/**
 * @brief Creates the layout, its animations, its panes and its textboxes
 *
 * @param pName Name of the layout resource
 */
void Unk803C9EC8::VF_0x14(const char* pName) {
    u16 i;
    mpLayout = RPSysLayout::create(NULL, lbl_804BF990->mp08, pName);

    for (i = 0; i < ANM_OBJ_COUNT; i++) {
        mppAnmObjs[i] =
            mpLayout->createAnmObj(NULL, lbl_804BF990->mp08, sAnmNames[i]);
    }

    for (i = 0; i < PANE_COUNT; i++) {
        mppPanes[i] = mpLayout->findPane(sPaneNames[i]);
    }

    for (i = 0; i < TEXT_BOX_COUNT; i++) {
        mppTextBoxes[i] = mpLayout->findTextBox(sTextBoxNames[i]);
        mppTextBoxes[i]->setText(L"", 0);
    }
}

/**
 * @brief Shows the first pane and hides the others
 */
void Unk803C9EC8::unk18() {
    mppPanes[0]->SetAlpha(0xFF);
    mppPanes[1]->SetVisible(false);
    mppPanes[8]->SetVisible(false);
    mppPanes[11]->SetVisible(false);
    mppPanes[13]->SetVisible(false);
    mppPanes[14]->SetVisible(false);

    mUnk24 = NULL;
    mUnkAC = -1;
    mUnk20 = 1;
    mUnk1C = 360.0f;
    mUnk14 = 0;
}

/**
 * @brief Draws the layout and the Kokeshi icons of the object
 */
void Unk803C9EC8::unk1C() {
    if (!mUnk14) {
        return;
    }

    mpLayout->draw();

    if (mUnk24 == NULL) {
        return;
    }

    RPSysLayout::drawKokeshiIcon(fn_801CEFC4(), mppPanes[7], mUnk24,
                                 sTextShadowColor);
    RPSysLayout::drawKokeshiIcon(fn_801CEFC4(), mppPanes[6], mUnk24);
}

/**
 * @brief Updates the layout of the object
 */
void Unk803C9EC8::unk20() {
    if (!mUnk14) {
        return;
    }

    if (mUnkAC > 0) {
        mUnkAC--;
    }

    if (mUnkAC == 0) {
        mUnk14 = 0;
        mUnkAC = -1;
    }

    mpLayout->calc();
}

/**
 * @brief Allocates the buffers of the object
 */
void Unk803C9EC8::unk24() {}

// TODO(fork): 99.42% registers: the animation and array pointers get r5/r6
// swapped
/**
 * @brief Sets up the layout animation of the object for the specified mode
 *
 * @param pObj Object to set up
 * @param type Animation mode
 */
extern "C" void fn_80308024(Unk803C9EC8* pObj, int type) {
    pObj->mUnk14 = true;
    pObj->mUnk28 = type;
    pObj->mUnk18 = 0;

    pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[6]);
    pObj->mppAnmObjs[6]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pObj->mppAnmObjs[6]->stop();
    RPSysLayout::forceBindAnmObjToPane(pObj->mppAnmObjs[6], pObj->mppPanes[0], true);

    u32 paneIdx;
    switch (type) {
    case 1:
        pObj->mUnk24 = lbl_804BF990->mMsg.m30;
        paneIdx = 1;
        break;
    case 2:
        paneIdx = 8;
        break;
    case 3:
        paneIdx = 11;
        break;
    }

    pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[1]);
    pObj->mppAnmObjs[1]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pObj->mppAnmObjs[1]->setRate(1.0f);
    pObj->mppAnmObjs[1]->restart();
    RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[1], pObj->mppPanes[0], true);
    pObj->mUnk18 = pObj->mppAnmObjs[1]->getFrameCtrl().mEndFrame -
                  pObj->mppAnmObjs[1]->getFrameCtrl().mStartFrame;

    pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[0]);
    pObj->mppAnmObjs[0]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pObj->mppAnmObjs[0]->setRate(1.0f);
    pObj->mppAnmObjs[0]->restart();
    RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[0], pObj->mppPanes[(u16)paneIdx],
                                  true);
    pObj->mUnk18 = pObj->mppAnmObjs[0]->getFrameCtrl().mEndFrame -
                  pObj->mppAnmObjs[0]->getFrameCtrl().mStartFrame;
    pObj->mUnk20 = 1;
    pObj->mUnk1C = 360.0f;

    pObj->mppPanes[1]->SetVisible(false);
    pObj->mppPanes[8]->SetVisible(false);
    pObj->mppPanes[11]->SetVisible(false);
    pObj->mppPanes[13]->SetVisible(false);
    pObj->mppPanes[14]->SetVisible(false);
    pObj->mppPanes[paneIdx]->SetVisible(true);
    pObj->mppPanes[13]->SetVisible(true);
    pObj->mppPanes[14]->SetVisible(true);

    pObj->mUnkB0 = 0;
    pObj->mUnkB4 = 0;
}

/**
 * @brief Restarts the pane animation of the object
 *
 * @param pObj Object to update
 */
extern "C" void fn_80307F54(Unk803C9EC8* pObj, int) {
    pObj->mUnk28 = 0;
    pObj->mUnk18 = pObj->mppAnmObjs[6]->getFrameCtrl().mEndFrame -
                  pObj->mppAnmObjs[6]->getFrameCtrl().mStartFrame;

    pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[6]);

    pObj->mppAnmObjs[6]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pObj->mppAnmObjs[6]->setRate(1.0f);
    pObj->mppAnmObjs[6]->restart();

    RPSysLayout::forceBindAnmObjToPane(pObj->mppAnmObjs[6], pObj->mppPanes[0], true);

    pObj->mUnkAC = pObj->mUnk18;
}

/**
 * @brief Updates the number text and animation of the object
 *
 * @param pObj Object to update
 * @param index Number to display
 * @param flag Whether the layout is displayed
 */
extern "C" void fn_80307C6C(Unk803C9EC8* pObj, s32 index, bool flag) {
    bool singular = RPSysStringUtility::IsSingular(index);
    bool plusSign = index != 0 && (pObj->mUnk28 == 1 || pObj->mUnk28 == 2);

    RPSysStringUtility::GetStringFullSizeNumber(index, pObj->mUnk2C, 0x40,
                                                plusSign);

    int textIdx;
    int msgIdx;
    u32 paneIdx;
    u32 anmIdx = 4;

    switch (pObj->mUnk28) {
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

    pObj->mppTextBoxes[textIdx]->setText(pObj->mUnk2C, 0);
    pObj->mppTextBoxes[msgIdx]->setMessage(lbl_804BF990->mp0C,
                                    sPointMsgs[singular].group,
                                    sPointMsgs[singular].idx, 0);

    if (pObj->mUnkB0 != index && !flag) {
        pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[(u16)anmIdx]);
        pObj->mppAnmObjs[(u16)anmIdx]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
        pObj->mppAnmObjs[(u16)anmIdx]->setRate(1.0f);
        pObj->mppAnmObjs[(u16)anmIdx]->restart();
        RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[(u16)anmIdx],
                                      pObj->mppPanes[(u16)paneIdx], true);
        pObj->mUnk18 = pObj->mppAnmObjs[(u16)anmIdx]->getFrameCtrl().mEndFrame -
                      pObj->mppAnmObjs[(u16)anmIdx]->getFrameCtrl().mStartFrame;
        pObj->mUnkB0 = index;
    }

    if (pObj->mUnkB4 != index && flag) {
        pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[(u16)anmIdx]);
        pObj->mppAnmObjs[(u16)anmIdx]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
        pObj->mppAnmObjs[(u16)anmIdx]->setRate(1.0f);
        pObj->mppAnmObjs[(u16)anmIdx]->restart();
        RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[(u16)anmIdx],
                                      pObj->mppPanes[(u16)paneIdx], true);
        pObj->mUnk18 = pObj->mppAnmObjs[(u16)anmIdx]->getFrameCtrl().mEndFrame -
                      pObj->mppAnmObjs[(u16)anmIdx]->getFrameCtrl().mStartFrame;
        pObj->mUnkB4 = index;
    }
}

/**
 * @brief Updates the test animation rotation and state from the frame input
 *
 * @param pObj Object to update
 * @param frame Animation input
 */
extern "C" void fn_80307610(Unk803C9EC8* pObj, f32 frame) {
    f32 step;
    f32 value = 359.0f * frame;

    if (value <= 60.0f && value != 0.0f) {
        if (pObj->mUnk20) {
            pObj->mUnk20 = 0;
            switch (pObj->mUnk28) {
            case 1:
                pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[2]);
                pObj->mppAnmObjs[2]->setRate(1.0f);
                pObj->mppAnmObjs[2]->setPlayMode(RPSysFrameCtrl::EPlayMode_Loop);
                pObj->mppAnmObjs[2]->restart();
                RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[2],
                                              pObj->mppPanes[13], true);
                pObj->mUnk18 = pObj->mppAnmObjs[2]->getFrameCtrl().mEndFrame -
                              pObj->mppAnmObjs[2]->getFrameCtrl().mStartFrame;
                break;
            case 2:
                pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[2]);
                pObj->mppAnmObjs[2]->setRate(0.85714287f);
                pObj->mppAnmObjs[2]->setPlayMode(RPSysFrameCtrl::EPlayMode_Loop);
                pObj->mppAnmObjs[2]->restart();
                RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[2],
                                              pObj->mppPanes[13], true);
                pObj->mUnk18 = pObj->mppAnmObjs[2]->getFrameCtrl().mEndFrame -
                              pObj->mppAnmObjs[2]->getFrameCtrl().mStartFrame;
                break;
            case 3:
                pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[2]);
                pObj->mppAnmObjs[2]->setRate(1.0f);
                pObj->mppAnmObjs[2]->setPlayMode(RPSysFrameCtrl::EPlayMode_Loop);
                pObj->mppAnmObjs[2]->restart();
                RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[2],
                                              pObj->mppPanes[13], true);
                pObj->mUnk18 = pObj->mppAnmObjs[2]->getFrameCtrl().mEndFrame -
                              pObj->mppAnmObjs[2]->getFrameCtrl().mStartFrame;
                break;
            }
        }
    } else {
        if (!pObj->mUnk20) {
            pObj->mUnk18 = 0;
            pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[2]);
            pObj->mppAnmObjs[2]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
            pObj->mppAnmObjs[2]->setFrame(
                (f32)pObj->mppAnmObjs[2]->getFrameCtrl().mEndFrame);
            pObj->mppAnmObjs[2]->setRate(1.0f);
            pObj->mppAnmObjs[2]->restart();
            RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[2],
                                          pObj->mppPanes[13], true);
        }
        pObj->mUnk20 = 1;
    }

    step = (f32)floor(value / 6.0f);
    if (value != 0.0f) {
        step += 1.0f;
    }
    if (value != 0.0f) {
        f32 third = (f32)floor(value / 3.0f);
        value = 0.5f * third + 0.5f;
    }

    if (value == 30.0f || value == 20.0f || value == 15.0f ||
        value == 10.0f || value == 9.0f || value == 8.0f ||
        value == 7.0f || value == 6.0f || value == 5.0f ||
        value == 4.0f || value == 3.0f || value == 2.0f ||
        value == 1.0f) {
        if (pObj->mUnk1C > value) {
            pObj->mUnk1C = value;
            if (value == 5.0f && value != 0.0f) {
                switch (pObj->mUnk28) {
                case 1:
                    pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[2]);
                    pObj->mppAnmObjs[2]->setRate(2.0f);
                    pObj->mppAnmObjs[2]->setPlayMode(
                        RPSysFrameCtrl::EPlayMode_Loop);
                    pObj->mppAnmObjs[2]->restart();
                    RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[2],
                                                  pObj->mppPanes[13], true);
                    pObj->mUnk18 = pObj->mppAnmObjs[2]->getFrameCtrl().mEndFrame -
                                  pObj->mppAnmObjs[2]->getFrameCtrl().mStartFrame;
                    break;
                case 2:
                    pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[2]);
                    pObj->mppAnmObjs[2]->setRate(1.7142857f);
                    pObj->mppAnmObjs[2]->setPlayMode(
                        RPSysFrameCtrl::EPlayMode_Loop);
                    pObj->mppAnmObjs[2]->restart();
                    RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[2],
                                                  pObj->mppPanes[13], true);
                    pObj->mUnk18 = pObj->mppAnmObjs[2]->getFrameCtrl().mEndFrame -
                                  pObj->mppAnmObjs[2]->getFrameCtrl().mStartFrame;
                    break;
                case 3:
                    pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[2]);
                    pObj->mppAnmObjs[2]->setRate(2.0f);
                    pObj->mppAnmObjs[2]->setPlayMode(
                        RPSysFrameCtrl::EPlayMode_Loop);
                    pObj->mppAnmObjs[2]->restart();
                    RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[2],
                                                  pObj->mppPanes[13], true);
                    pObj->mUnk18 = pObj->mppAnmObjs[2]->getFrameCtrl().mEndFrame -
                                  pObj->mppAnmObjs[2]->getFrameCtrl().mStartFrame;
                    break;
                }
            }
            fn_802ED628(lbl_804BF958->mpA4, 3);
        }
    }

    pObj->mppPanes[15]->SetRotate(nw4r::math::VEC3(0.0f, 0.0f, 6.0f * step));
}
