#include <Pack/RPSports/RPBoxScene.h>

#include <Pack/RPSports/RPBoxScene/RPBox_803073D0.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>

#include <nw4r/lyt.h>

// Extern Data
extern Unk803075A4* lbl_804BF990;

//! Message shown in a text box
struct MsgEntry {
    u32 group; // at 0x0
    u32 idx;   // at 0x4
};

//! Messages of the text boxes with a fixed text
static const MsgEntry sLabelMsgs[] = {
    {25010, 0}, {25011, 0}, {25030, 0}, {25030, 1}, {25030, 2}};

//! Names of the animations
static const char* sAnmNames[] = {
    "boxJudge_00_inJudge_00.brlan",
    "boxJudge_00_inPoint_00.brlan",
    "boxJudge_00_inPoint_00.brlan",
    "boxJudge_00_b_00.brlan",
    "boxJudge_00_b_00.brlan",
    "boxJudge_00_b_00.brlan",
    "boxJudge_00_r_00.brlan",
    "boxJudge_00_r_00.brlan",
    "boxJudge_00_r_00.brlan",
    "boxJudge_00_g_00.brlan",
    "boxJudge_00_g_00.brlan",
    "boxJudge_00_g_00.brlan",
    "boxJudge_00_g_00.brlan",
    "boxJudge_00_g_00.brlan",
    "boxJudge_00_g_00.brlan",
    "boxJudge_00_outJudge_00.brlan",
};

//! Names of the panes
static const char* sPaneNames[] = {
    "N_PJudge_00",
    "N_tPoint_00",
    "N_tPoint_01",
    "P_light_00",
    "P_light_02",
    "P_light_04",
    "P_light_01",
    "P_light_03",
    "P_light_05",
};

//! Names of the text boxes with a fixed text
static const char* sLabelNames[] = {
    "T_judgeBnr_00",
    "T_judgeBnr_01",
    "T_round_00",
    "T_round_01",
    "T_round_02",
};

//! Names of the text boxes
static const char* sTextBoxNames[] = {
    "T_pointL_00",
    "T_pointL_01",
    "T_pointR_00",
    "T_pointR_01",
};

void Unk803C9FA0::unk0C() {
    mppAnmObjs = new RPSysLytAnmObj*[16];
    mppPanes = new nw4r::lyt::Pane*[9];
    mppTextBoxes = new RPSysLytTextBox*[4];
}

void Unk803C9FA0::VF_0x14(const char* pName) {
    u16 i;

    mpLayout = RPSysLayout::create(NULL, lbl_804BF990->mp08, pName);

    for (i = 0; i < 0x10; i++) {
        mppAnmObjs[i] = mpLayout->createAnmObj(
            NULL, lbl_804BF990->mp08, sAnmNames[i]);
    }

    for (i = 0; i < 0x9; i++) {
        mppPanes[i] = mpLayout->findPane(sPaneNames[i]);
    }

    for (i = 0; i < 0x5; i++) {
        RPSysLytTextBox* pTextBox =
            mpLayout->findTextBox(sLabelNames[i]);
        pTextBox->setMessage(lbl_804BF990->mp0C, sLabelMsgs[i].group,
                             sLabelMsgs[i].idx, 0);
    }

    for (i = 0; i < 0x4; i++) {
        mppTextBoxes[i] = mpLayout->findTextBox(sTextBoxNames[i]);
        mppTextBoxes[i]->setText(L"", 0);
    }
}

void Unk803C9FA0::unk18() {
    mUnkF4 = 0;
    mppPanes[0]->SetVisible(false);
    mUnkE4 = 0;
    mUnkE8 = 0;
    mUnkEC = 0;
    mUnkF0 = 0;

    mUnk18 = 0;
    mpLayout->unbindAnmObj(mppAnmObjs[9]);
    mppAnmObjs[9]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    mppAnmObjs[9]->stop();
    RPSysLayout::forceBindAnmObjToPane(mppAnmObjs[9],
                                      mppPanes[3], true);

    mUnk18 = 0;
    mpLayout->unbindAnmObj(mppAnmObjs[10]);
    mppAnmObjs[10]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    mppAnmObjs[10]->stop();
    RPSysLayout::forceBindAnmObjToPane(mppAnmObjs[10],
                                      mppPanes[4], true);

    mUnk18 = 0;
    mpLayout->unbindAnmObj(mppAnmObjs[11]);
    mppAnmObjs[11]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    mppAnmObjs[11]->stop();
    RPSysLayout::forceBindAnmObjToPane(mppAnmObjs[11],
                                      mppPanes[5], true);

    mUnk18 = 0;
    mpLayout->unbindAnmObj(mppAnmObjs[12]);
    mppAnmObjs[12]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    mppAnmObjs[12]->stop();
    RPSysLayout::forceBindAnmObjToPane(mppAnmObjs[12],
                                      mppPanes[6], true);

    mUnk18 = 0;
    mpLayout->unbindAnmObj(mppAnmObjs[13]);
    mppAnmObjs[13]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    mppAnmObjs[13]->stop();
    RPSysLayout::forceBindAnmObjToPane(mppAnmObjs[13],
                                      mppPanes[7], true);

    mUnk18 = 0;
    mpLayout->unbindAnmObj(mppAnmObjs[14]);
    mppAnmObjs[14]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    mppAnmObjs[14]->stop();
    RPSysLayout::forceBindAnmObjToPane(mppAnmObjs[14],
                                      mppPanes[8], true);
}

void Unk803C9FA0::unk1C() {
    mpLayout->draw();
}

/**
 * @brief Updates the boxing judge HUD from the match result messages
 */
void Unk803C9FA0::unk20() {
    if (mUnkE4 == 0) {
        return;
    }

    if (mUnkE8 == 0) {
        switch (mUnkF4) {
        case 1:
            mUnkF4 = 2;
            break;
        case 3:
        case 4:
        case 5:
            switch ((&mMsg.m14)[mUnkE6]) {
            case 1:
                mUnkEC++;
                fn_80308778(this, mUnkE6 + 3, (s32)(mUnkE6 + 3));
                break;
            case 2:
                mUnkF0++;
                fn_80308778(this, mUnkE6 + 6, (s32)(mUnkE6 + 6));
                break;
            case 3:
                mUnkEC++;
                fn_80308778(this, mUnkE6 + 3, (s32)(mUnkE6 + 3));
                mUnkF0++;
                fn_80308778(this, mUnkE6 + 6, (s32)(mUnkE6 + 6));
                break;
            }

            if (mUnkE6 == 0) {
                if (mUnkEC > 0) {
                    mUnkF8 = 1;
                } else {
                    mUnkF8 = 0;
                }
            }

            mUnkE6++;
            if (mUnkE6 > mMsg.m20) {
                mUnkE8 = 0x1E;
            } else {
                mUnkE8 = 0x3C;
            }
            mUnkF4++;
            break;
        case 6:
            RPSysStringUtility::GetStringHalfSizeNumber(
                mUnkEC, mUnk1C, 0x40, false);
            mppPanes[1]->SetVisible(true);
            mppTextBoxes[0]->setText(mUnk1C, 0);
            mppTextBoxes[1]->setText(mUnk1C, 0);

            {
                RPSysFrameCtrl& rCtrl = mppAnmObjs[1]->mFrameCtrl;
                mUnk18 = rCtrl.mEndFrame - rCtrl.mStartFrame;
            }
            mpLayout->unbindAnmObj(mppAnmObjs[1]);
            mppAnmObjs[1]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
            mppAnmObjs[1]->setRate(1.0f);
            mppAnmObjs[1]->restart();
            RPSysLayout::forceBindAnmObjToPane(mppAnmObjs[1],
                                              mppPanes[1], true);

            RPSysStringUtility::GetStringHalfSizeNumber(
                mUnkF0, mUnk1C, 0x40, false);
            mppPanes[2]->SetVisible(true);
            mppTextBoxes[2]->setText(mUnk1C, 0);
            mppTextBoxes[3]->setText(mUnk1C, 0);

            {
                RPSysFrameCtrl& rCtrl = mppAnmObjs[2]->mFrameCtrl;
                mUnk18 = rCtrl.mEndFrame - rCtrl.mStartFrame;
            }
            mpLayout->unbindAnmObj(mppAnmObjs[2]);
            mppAnmObjs[2]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
            mppAnmObjs[2]->setRate(1.0f);
            mppAnmObjs[2]->restart();
            RPSysLayout::forceBindAnmObjToPane(mppAnmObjs[2],
                                              mppPanes[2], true);

            mUnkE8 = mUnk18;
            mUnkF4 = 7;
            break;
        case 7:
            mUnkF4 = 8;
            break;
        case 8:
            mUnkF4 = 0;
            mUnkE8 = -1;
            break;
        case 9:
            mUnkF4 = 0;
            mUnkE8 = -1;
            mUnkE4 = 0;
            break;
        }
    } else {
        mUnkE8 -= 1;
    }

    mpLayout->calc();
}

void Unk803C9FA0::unk24() {}

/**
 * @brief Resets the animations of the point and starts the score animation
 *
 * @param pPoint Object to update
 */
extern "C" void fn_80308A14(Unk803C9FA0* pPoint) {
    pPoint->mppPanes[0]->SetVisible(true);

    pPoint->mpLayout->unbindAllAnmObj();

    pPoint->mUnk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[9]);
    pPoint->mppAnmObjs[9]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[9]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[9],
                                      pPoint->mppPanes[3], true);

    pPoint->mUnk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[10]);
    pPoint->mppAnmObjs[10]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[10]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[10],
                                      pPoint->mppPanes[4], true);

    pPoint->mUnk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[11]);
    pPoint->mppAnmObjs[11]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[11]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[11],
                                      pPoint->mppPanes[5], true);

    pPoint->mUnk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[12]);
    pPoint->mppAnmObjs[12]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[12]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[12],
                                      pPoint->mppPanes[6], true);

    pPoint->mUnk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[13]);
    pPoint->mppAnmObjs[13]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[13]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[13],
                                      pPoint->mppPanes[7], true);

    pPoint->mUnk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[14]);
    pPoint->mppAnmObjs[14]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[14]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[14],
                                      pPoint->mppPanes[8], true);

    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[0]);
    pPoint->mppAnmObjs[0]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pPoint->mppAnmObjs[0]->setRate(1.0f);
    pPoint->mppAnmObjs[0]->restart();
    RPSysLayout::bindAnmObjToPane(pPoint->mppAnmObjs[0], pPoint->mppPanes[0],
                                 true);

    s32 frameNum = pPoint->mppAnmObjs[0]->getFrameCtrl().mEndFrame -
                   pPoint->mppAnmObjs[0]->getFrameCtrl().mStartFrame;

    pPoint->mUnkE4 = 1;
    pPoint->mUnk18 = frameNum;
    pPoint->mUnkEC = 0;
    pPoint->mUnkF0 = 0;
    pPoint->mUnkE6 = 0;
    pPoint->mUnkF4 = 1;
    pPoint->mUnkE8 = frameNum;

    pPoint->mppPanes[1]->SetVisible(false);
    pPoint->mppPanes[2]->SetVisible(false);
}

/**
 * @brief Copies the record into the layout point and resets its state
 *
 * @param pPoint Object to update
 * @param pSrc Message record to copy
 */
extern "C" void fn_80308938(Unk803C9FA0* pPoint, const Unk80306A48* pSrc) {
    pPoint->mUnkF4 = 3;
    pPoint->mMsg = *pSrc;
    pPoint->mUnkE6 = 0;
    pPoint->mUnkEC = 0;
    pPoint->mUnkF0 = 0;
    pPoint->mUnkE8 = 0x3C;
}

/**
 * @brief Resets the score animation and binds it to the score pane
 *
 * @param pPoint Object to update
 */
extern "C" void fn_80308810(Unk803C9FA0* pPoint) {
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[15]);
    pPoint->mppAnmObjs[15]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pPoint->mppAnmObjs[15]->setRate(1.0f);
    pPoint->mppAnmObjs[15]->restart();
    RPSysLayout::bindAnmObjToPane(pPoint->mppAnmObjs[15], pPoint->mppPanes[0],
                                 true);

    s32 frameNum = pPoint->mppAnmObjs[15]->getFrameCtrl().mEndFrame -
                   pPoint->mppAnmObjs[15]->getFrameCtrl().mStartFrame;

    pPoint->mUnkF4 = 9;
    pPoint->mUnk18 = frameNum;
    pPoint->mUnkE8 = frameNum;

    if (pPoint->mUnkF8) {
        pPoint->mUnk18 = 0;
        pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[3]);
        pPoint->mppAnmObjs[3]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
        pPoint->mppAnmObjs[3]->stop();
        RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[3],
                                          pPoint->mppPanes[3], true);
    }
}

extern "C" void fn_80308778(Unk803C9FA0* pPoint, u16 anmIdx, u16 paneIdx) {
    pPoint->mUnk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[paneIdx]);
    pPoint->mppAnmObjs[paneIdx]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[paneIdx]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[paneIdx],
                                      pPoint->mppPanes[anmIdx], true);
}

/**
 * @brief Sets the score text of the point and restarts its animation
 *
 * @param pPoint Object to update
 * @param paneIdx Pane index to show
 * @param value Number to display
 */
extern "C" void fn_803085EC(Unk803C9FA0* pPoint, s32 paneIdx, s32 value) {
    u16 anmIdx;

    RPSysStringUtility::GetStringHalfSizeNumber(value, pPoint->mUnk1C, 0x40,
                                                false);

    pPoint->mppPanes[paneIdx]->SetVisible(true);

    switch (paneIdx) {
    case 1:
        anmIdx = 1;
        pPoint->mppTextBoxes[0]->setText(pPoint->mUnk1C, 0);
        pPoint->mppTextBoxes[1]->setText(pPoint->mUnk1C, 0);
        break;
    case 2:
        anmIdx = 2;
        pPoint->mppTextBoxes[2]->setText(pPoint->mUnk1C, 0);
        pPoint->mppTextBoxes[3]->setText(pPoint->mUnk1C, 0);
        break;
    }

    {
        RPSysFrameCtrl& rCtrl = pPoint->mppAnmObjs[anmIdx]->mFrameCtrl;
        pPoint->mUnk18 = rCtrl.mEndFrame - rCtrl.mStartFrame;
    }
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[anmIdx]);
    pPoint->mppAnmObjs[anmIdx]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pPoint->mppAnmObjs[anmIdx]->setRate(1.0f);
    pPoint->mppAnmObjs[anmIdx]->restart();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[anmIdx],
                                      pPoint->mppPanes[(u16)paneIdx], true);
}
