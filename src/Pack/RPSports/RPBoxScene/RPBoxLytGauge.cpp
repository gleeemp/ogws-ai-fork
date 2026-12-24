#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>

#include <Pack/RPSports/RPBoxScene/RPBox_803073D0.h>

// Extern Functions
extern "C" RPGrpScreen* fn_801CEFC4();

// Extern Data

extern Unk803075A4* lbl_804BF990;



//! First frame of each digit in the count animation
static const u16 sDigitFrames[] = {0, 11, 21, 31, 41, 51, 61, 71, 81, 91};

//! Names of the animations
static const char* sAnmNames[] = {
    "boxGauge_00_in_00.brlan",
    "boxGauge_00_roundOn_00.brlan",
    "boxGauge_00_roundOn_00.brlan",
    "boxGauge_00_roundOn_00.brlan",
    "boxGauge_00_roundOff_00.brlan",
    "boxGauge_00_roundOff_00.brlan",
    "boxGauge_00_roundOff_00.brlan",
    "boxGauge_00_count_00.brlan",
    "boxGauge_00_count_00.brlan",
    "boxGauge_00_count_00.brlan",
    "boxGauge_00_player2p_00.brlan",
    "boxGauge_00_playerCpu_00.brlan",
    "boxGauge_00_out_00.brlan",
};

//! Names of the panes
static const char* sPaneNames[] = {
    "N_box_gauge_00",
    "P_count_02",
    "P_count_01",
    "P_count_00",
    "P_round_00",
    "P_round_01",
    "P_round_02",
    "N_player00_00",
    "N_player01_00",
    "N_frame00_01",
};

//! Names of the text boxes
static const char* sTextBoxNames[] = {
    "T_name_00",
    "T_name_01",
};

/**
 * @brief Starts an animation on a pane and keeps its length
 *
 * @param anm Index of the animation
 * @param pane Index of the pane
 */
inline void Unk803CA028::startAnm(u16 anm, u16 pane) {
    mUnk18 = mppAnmObjs[anm]->getFrameCtrl().mEndFrame -
             mppAnmObjs[anm]->getFrameCtrl().mStartFrame;

    mpLayout->unbindAnmObj(mppAnmObjs[anm]);

    mppAnmObjs[anm]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    mppAnmObjs[anm]->setRate(1.0f);
    mppAnmObjs[anm]->restart();

    RPSysLayout::forceBindAnmObjToPane(mppAnmObjs[anm], mppPanes[pane], true);
}

/**
 * @brief Starts the animations of the three round marks
 */
inline void Unk803CA028::startRounds() {
    for (u8 i = 0; i < 3; i++) {
        startAnm(i + 4, i + 4);
    }
}

/**
 * @brief Keeps a mode and starts the animations that belong to it
 *
 * @param mode Mode to show, or a negative value
 */
inline void Unk803CA028::startMode(s32 mode) {
    mUnk28 = mode;

    startRounds();

    if (mode >= 0 && mode < 3) {
        startAnm(mode + 1, mode + 4);
    }
}

/**
 * @brief Shows a digit of the clock
 *
 * @param anm Index of the count animation
 * @param pane Index of the pane of the digit
 * @param frame Frame that shows the digit
 */
inline void Unk803CA028::setDigit(u16 anm, u16 pane, u16 frame) {
    mUnk18 = 0;

    mpLayout->unbindAnmObj(mppAnmObjs[anm]);
    RPSysLayout::bindAnmObjToPane(mppAnmObjs[anm], mppPanes[pane], true);

    mppAnmObjs[anm]->resetFrame();
    mppAnmObjs[anm]->init(frame, frame, RPSysFrameCtrl::EPlayMode_OneTime);
    RPSysLayout::forceBindAnmObjToPane(mppAnmObjs[anm], mppPanes[pane], true);
}

/**
 * @brief Allocates the buffers of the object
 */
void Unk803CA028::unk0C() {
    mppAnmObjs = new RPSysLytAnmObj*[13];
    mppPanes = new nw4r::lyt::Pane*[10];
    mppTextBoxes = new RPSysLytTextBox*[2];
}

/**
 * @brief Creates the layout, its animation objects, panes and text boxes
 *
 * @param pName Name of the layout resource
 */
void Unk803CA028::VF_0x14(const char* pName) {
    mpLayout = RPSysLayout::create(NULL, lbl_804BF990->mp08, pName);

    for (u16 i = 0; i < 13; i++) {
        mppAnmObjs[i] =
            mpLayout->createAnmObj(NULL, lbl_804BF990->mp08,
                                      sAnmNames[i]);
    }

    for (u16 i = 0; i < 10; i++) {
        mppPanes[i] = mpLayout->findPane(sPaneNames[i]);
    }

    for (u16 i = 0; i < 2; i++) {
        mppTextBoxes[i] = mpLayout->findTextBox(sTextBoxNames[i]);
    }
}

/**
 * @brief Resets the animation objects of the object
 */
void Unk803CA028::unk18() {
    mppPanes[0]->SetVisible(false);

    mUnk1C = 0;
    mUnk20 = 0;
    mUnk24 = 0;
    mUnk28 = 3;

    startRounds();

    setDigit(7, 1, sDigitFrames[0]);
    setDigit(8, 2, sDigitFrames[0]);
    setDigit(9, 3, sDigitFrames[0]);

    mUnk14 = 0;
    mUnk2E = 10;
    mUnk2C = 10;
    mUnk2A = 10;
}

/**
 * @brief Draws the layout and the Mii icons of the object
 */
void Unk803CA028::unk1C() {
    if (mUnk14 == 0) {
        return;
    }

    mpLayout->draw();

    if (mUnk1C != NULL && mUnk14 != 0) {
        RPSysLayout::drawKokeshiIcon(fn_801CEFC4(), mppPanes[7],
                                     mUnk1C);
    }

    if (mUnk20 != NULL && mUnk14 != 0) {
        RPSysLayout::drawKokeshiIcon(fn_801CEFC4(), mppPanes[8],
                                     mUnk20);
    }
}

/**
 * @brief Updates the layout of the object
 */
void Unk803CA028::unk20() {
    if (!mUnk14) {
        return;
    }

    mUnk30 = lbl_804BF990->m6C;

    if (mUnk24 > 0) {
        if (--mUnk24 == 0) {
            mUnk14 = 0;
        }
    }

    mpLayout->calc();
}

/**
 * @brief Empty virtual function
 */
void Unk803CA028::unk24() {}

/**
 * @brief Rebinds every animation object of the object
 *
 * @param pObj Object to update
 * @param reset Whether to reset the layout state
 */
extern "C" void fn_80309B84(Unk803CA028* pObj, s32 reset) {
    pObj->startMode(pObj->mUnk28);

    pObj->setDigit(7, 1, sDigitFrames[pObj->mUnk2A]);
    pObj->setDigit(8, 2, sDigitFrames[pObj->mUnk2C]);
    pObj->setDigit(9, 3, sDigitFrames[pObj->mUnk2E]);

    if (reset != 0) {
        pObj->mppPanes[0]->SetVisible(true);

        pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[0]);
        pObj->mppAnmObjs[0]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_OneTime);
        pObj->mppAnmObjs[0]->setRate(1.0f);
        pObj->mppAnmObjs[0]->restart();

        RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[0],
                                      pObj->mppPanes[0],
                                      true);

        pObj->mUnk18 = pObj->mppAnmObjs[0]->getFrameCtrl().mEndFrame -
                      pObj->mppAnmObjs[0]->getFrameCtrl().mStartFrame;

        pObj->startMode(pObj->mUnk28);

        pObj->mUnk14 = 1;
        return;
    }

    pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[12]);
    pObj->mppAnmObjs[12]->setPlayMode(
        RPSysFrameCtrl::EPlayMode_OneTime);
    pObj->mppAnmObjs[12]->setRate(1.0f);
    pObj->mppAnmObjs[12]->restart();

    RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[12],
                                  pObj->mppPanes[0], true);

    pObj->mUnk18 = pObj->mppAnmObjs[12]->getFrameCtrl().mEndFrame -
                  pObj->mppAnmObjs[12]->getFrameCtrl().mStartFrame;
    pObj->mUnk24 = pObj->mUnk18;
}

/**
 * @brief Binds the three animation objects of the mode to their panes
 *
 * @param pObj Object to update
 * @param mode Mode to bind, or a negative value
 */
extern "C" void fn_803099C8(Unk803CA028* pObj, s32 mode) {
    pObj->startMode(mode);
}

/**
 * @brief Binds one of the two animation objects of the mode to a pane
 *
 * @param pObj Object to update
 * @param pArg Object the animation objects belong to
 */
extern "C" void fn_80309884(Unk803CA028* pObj, const Unk80306A48* pArg) {
    pObj->mUnk1C = pArg->m30;
    pObj->mUnk20 = pArg->m34;

    if (pArg->m44 == 2) {
        pObj->mUnk18 = 0;
        pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[11]);

        pObj->mppAnmObjs[11]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_Reset);
        pObj->mppAnmObjs[11]->setFrame(0.0f);
        pObj->mppAnmObjs[11]->stop();

        RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[11],
                                      pObj->mppPanes[9],
                                      true);
    } else {
        pObj->mUnk18 = 0;
        pObj->mpLayout->unbindAnmObj(pObj->mppAnmObjs[10]);

        pObj->mppAnmObjs[10]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_Reset);
        pObj->mppAnmObjs[10]->setFrame(0.0f);
        pObj->mppAnmObjs[10]->stop();

        RPSysLayout::bindAnmObjToPane(pObj->mppAnmObjs[10],
                                      pObj->mppPanes[9],
                                      true);
    }

    for (u8 i = 0; i < 2; i++) {
        pObj->mppTextBoxes[i]->setText(pArg->mText[i], 0);
    }
}

/**
 * @brief Updates the time display of the object
 *
 * @param pObj Object to update
 * @param time Time value to display
 */
extern "C" void fn_803095AC(Unk803CA028* pObj, s32 time) {
    if (time != 0 && time != 0xE10) {
        time += 0x14;
    }

    u16 total = (s32)((f32)time * 0.05f);
    u16 min = (s32)((f32)total / 60.0f);
    s32 rem = total - min * 0x3C;
    u16 sec = (s32)((f32)rem / 10.0f);
    u16 frame = rem - sec * 0xA;

    if (min != pObj->mUnk2A) {
        pObj->setDigit(7, 1, sDigitFrames[min]);
    }

    if (sec != pObj->mUnk2C) {
        pObj->setDigit(8, 2, sDigitFrames[sec]);
    }

    if (frame != pObj->mUnk2E) {
        pObj->setDigit(9, 3, sDigitFrames[frame]);
    }

    pObj->mUnk2A = min;
    pObj->mUnk2C = sec;
    pObj->mUnk2E = frame;
}
