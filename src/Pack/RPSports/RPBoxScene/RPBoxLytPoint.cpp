#include <Pack/RPSports/RPBoxScene.h>

#include <Pack/RPSports/RPBoxScene/RPBox_803073D0.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>

#include <nw4r/lyt.h>

// Extern Data
extern const f32 lbl_804C58D8;
extern "C" char* lbl_803C9EF0[];
const u32 lbl_80391B38[10] = {25010, 0, 25011, 0, 25030, 0, 25030, 1, 25030, 2};
DECL_SECTION(".sdata") extern wchar_t lbl_804BE940[];
extern Unk803075A4* lbl_804BF990;

// Extern Functions
extern "C" void fn_80308778(Unk803C9FA0* pPoint, u16 anmIdx, u16 paneIdx);

/**
 * @brief Destroys and optionally frees the layout point
 *
 * @param pPoint Object to destroy
 * @param flags Whether the object should be freed
 * @return Destroyed object
 */
extern "C" Unk803C9FA0* fn_80309550(Unk803C9FA0* pPoint, int flags) {
    if (pPoint != NULL) {
        pPoint->Unk803C9FA0::~Unk803C9FA0();
        if (flags > 0) {
            ::operator delete(pPoint);
        }
    }
    return pPoint;
}

extern "C" void fn_80309504(Unk803C9FA0* pPoint) {
    pPoint->mppAnmObjs = (RPSysLytAnmObj**)::operator new[](0x40);
    pPoint->mppPanes = (nw4r::lyt::Pane**)::operator new[](0x24);
    pPoint->mppTextBoxes = (RPSysLytTextBox**)::operator new[](0x10);
}

extern "C" void fn_803093C4(Unk803C9FA0* pPoint, const char* pName) {
    u16 i;
    char** pNames = lbl_803C9EF0;
    char** pLoopNames = pNames;

    pPoint->mpLayout = RPSysLayout::create(NULL, lbl_804BF990->mp08, pName);

    for (i = 0; i < 0x10; i++) {
        pPoint->mppAnmObjs[i] = pPoint->mpLayout->createAnmObj(
            NULL, lbl_804BF990->mp08, pLoopNames[i]);
    }

    pLoopNames = pNames + 0x10;
    for (i = 0; i < 0x9; i++) {
        pPoint->mppPanes[i] = pPoint->mpLayout->findPane(pLoopNames[i]);
    }

    pLoopNames = pNames + 0x19;
    for (i = 0; i < 0x5; i++) {
        pPoint->mpLayout->findTextBox(pLoopNames[i])
            ->setMessage(lbl_804BF990->mp0C, lbl_80391B38[i * 2],
                         lbl_80391B38[i * 2 + 1], 0);
    }

    pLoopNames = pNames + 0x1E;
    for (i = 0; i < 0x4; i++) {
        pPoint->mppTextBoxes[i] = pPoint->mpLayout->findTextBox(pLoopNames[i]);
        pPoint->mppTextBoxes[i]->setText(lbl_804BE940, 0);
    }
}

extern "C" void fn_803091C4(Unk803C9FA0* pPoint) {
    pPoint->unkF4 = 0;
    pPoint->mppPanes[0]->SetVisible(false);
    pPoint->unkE4 = 0;
    pPoint->unkE8 = 0;
    pPoint->unkEC = 0;
    pPoint->unkF0 = 0;

    pPoint->unk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[9]);
    pPoint->mppAnmObjs[9]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[9]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[9],
                                      pPoint->mppPanes[3], true);

    pPoint->unk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[10]);
    pPoint->mppAnmObjs[10]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[10]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[10],
                                      pPoint->mppPanes[4], true);

    pPoint->unk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[11]);
    pPoint->mppAnmObjs[11]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[11]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[11],
                                      pPoint->mppPanes[5], true);

    pPoint->unk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[12]);
    pPoint->mppAnmObjs[12]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[12]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[12],
                                      pPoint->mppPanes[6], true);

    pPoint->unk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[13]);
    pPoint->mppAnmObjs[13]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[13]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[13],
                                      pPoint->mppPanes[7], true);

    pPoint->unk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[14]);
    pPoint->mppAnmObjs[14]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[14]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[14],
                                      pPoint->mppPanes[8], true);
}

extern "C" void fn_803091BC(Unk803C9FA0* pPoint) {
    pPoint->mpLayout->draw();
}

/**
 * @brief Updates the boxing judge HUD from the match result messages
 *
 * @param pPoint Object to update
 */
extern "C" void fn_80308CE0(Unk803C9FA0* pPoint) {
    if (pPoint->unkE4 == 0) {
        return;
    }

    if (pPoint->unkE8 == 0) {
        switch (pPoint->unkF4) {
        case 1:
            pPoint->unkF4 = 2;
            break;
        case 3:
        case 4:
        case 5:
            switch ((&pPoint->mMsg.m14)[pPoint->unkE6]) {
            case 1:
                pPoint->unkEC++;
                fn_80308778(pPoint, pPoint->unkE6 + 3, (s32)(pPoint->unkE6 + 3));
                break;
            case 2:
                pPoint->unkF0++;
                fn_80308778(pPoint, pPoint->unkE6 + 6, (s32)(pPoint->unkE6 + 6));
                break;
            case 3:
                pPoint->unkEC++;
                fn_80308778(pPoint, pPoint->unkE6 + 3, (s32)(pPoint->unkE6 + 3));
                pPoint->unkF0++;
                fn_80308778(pPoint, pPoint->unkE6 + 6, (s32)(pPoint->unkE6 + 6));
                break;
            }

            if (pPoint->unkE6 == 0) {
                if (pPoint->unkEC > 0) {
                    pPoint->unkF8 = 1;
                } else {
                    pPoint->unkF8 = 0;
                }
            }

            pPoint->unkE6++;
            if (pPoint->unkE6 > pPoint->mMsg.m20) {
                pPoint->unkE8 = 0x1E;
            } else {
                pPoint->unkE8 = 0x3C;
            }
            pPoint->unkF4++;
            break;
        case 6:
            RPSysStringUtility::GetStringHalfSizeNumber(
                pPoint->unkEC, pPoint->unk1C, 0x40, false);
            pPoint->mppPanes[1]->SetVisible(true);
            pPoint->mppTextBoxes[0]->setText(pPoint->unk1C, 0);
            pPoint->mppTextBoxes[1]->setText(pPoint->unk1C, 0);

            {
                RPSysFrameCtrl& rCtrl = pPoint->mppAnmObjs[1]->mFrameCtrl;
                pPoint->unk18 = rCtrl.mEndFrame - rCtrl.mStartFrame;
            }
            pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[1]);
            pPoint->mppAnmObjs[1]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
            pPoint->mppAnmObjs[1]->setRate(lbl_804C58D8);
            pPoint->mppAnmObjs[1]->restart();
            RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[1],
                                              pPoint->mppPanes[1], true);

            RPSysStringUtility::GetStringHalfSizeNumber(
                pPoint->unkF0, pPoint->unk1C, 0x40, false);
            pPoint->mppPanes[2]->SetVisible(true);
            pPoint->mppTextBoxes[2]->setText(pPoint->unk1C, 0);
            pPoint->mppTextBoxes[3]->setText(pPoint->unk1C, 0);

            {
                RPSysFrameCtrl& rCtrl = pPoint->mppAnmObjs[2]->mFrameCtrl;
                pPoint->unk18 = rCtrl.mEndFrame - rCtrl.mStartFrame;
            }
            pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[2]);
            pPoint->mppAnmObjs[2]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
            pPoint->mppAnmObjs[2]->setRate(lbl_804C58D8);
            pPoint->mppAnmObjs[2]->restart();
            RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[2],
                                              pPoint->mppPanes[2], true);

            pPoint->unkE8 = pPoint->unk18;
            pPoint->unkF4 = 7;
            break;
        case 7:
            pPoint->unkF4 = 8;
            break;
        case 8:
            pPoint->unkF4 = 0;
            pPoint->unkE8 = -1;
            break;
        case 9:
            pPoint->unkF4 = 0;
            pPoint->unkE8 = -1;
            pPoint->unkE4 = 0;
            break;
        }
    } else {
        pPoint->unkE8 -= 1;
    }

    pPoint->mpLayout->calc();
}

extern "C" void fn_80308CDC(void) {}

/**
 * @brief Resets the animations of the point and starts the score animation
 *
 * @param pPoint Object to update
 */
extern "C" void fn_80308A14(Unk803C9FA0* pPoint) {
    pPoint->mppPanes[0]->SetVisible(true);

    pPoint->mpLayout->unbindAllAnmObj();

    pPoint->unk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[9]);
    pPoint->mppAnmObjs[9]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[9]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[9],
                                      pPoint->mppPanes[3], true);

    pPoint->unk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[10]);
    pPoint->mppAnmObjs[10]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[10]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[10],
                                      pPoint->mppPanes[4], true);

    pPoint->unk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[11]);
    pPoint->mppAnmObjs[11]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[11]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[11],
                                      pPoint->mppPanes[5], true);

    pPoint->unk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[12]);
    pPoint->mppAnmObjs[12]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[12]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[12],
                                      pPoint->mppPanes[6], true);

    pPoint->unk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[13]);
    pPoint->mppAnmObjs[13]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[13]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[13],
                                      pPoint->mppPanes[7], true);

    pPoint->unk18 = 0;
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[14]);
    pPoint->mppAnmObjs[14]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pPoint->mppAnmObjs[14]->stop();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[14],
                                      pPoint->mppPanes[8], true);

    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[0]);
    pPoint->mppAnmObjs[0]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pPoint->mppAnmObjs[0]->setRate(lbl_804C58D8);
    pPoint->mppAnmObjs[0]->restart();
    RPSysLayout::bindAnmObjToPane(pPoint->mppAnmObjs[0], pPoint->mppPanes[0],
                                 true);

    s32 frameNum = pPoint->mppAnmObjs[0]->getFrameCtrl().mEndFrame -
                   pPoint->mppAnmObjs[0]->getFrameCtrl().mStartFrame;

    pPoint->unkE4 = 1;
    pPoint->unk18 = frameNum;
    pPoint->unkEC = 0;
    pPoint->unkF0 = 0;
    pPoint->unkE6 = 0;
    pPoint->unkF4 = 1;
    pPoint->unkE8 = frameNum;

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
    pPoint->unkF4 = 3;
    pPoint->mMsg = *pSrc;
    pPoint->unkE6 = 0;
    pPoint->unkEC = 0;
    pPoint->unkF0 = 0;
    pPoint->unkE8 = 0x3C;
}

/**
 * @brief Resets the score animation and binds it to the score pane
 *
 * @param pPoint Object to update
 */
extern "C" void fn_80308810(Unk803C9FA0* pPoint) {
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[15]);
    pPoint->mppAnmObjs[15]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pPoint->mppAnmObjs[15]->setRate(lbl_804C58D8);
    pPoint->mppAnmObjs[15]->restart();
    RPSysLayout::bindAnmObjToPane(pPoint->mppAnmObjs[15], pPoint->mppPanes[0],
                                 true);

    s32 frameNum = pPoint->mppAnmObjs[15]->getFrameCtrl().mEndFrame -
                   pPoint->mppAnmObjs[15]->getFrameCtrl().mStartFrame;

    pPoint->unkF4 = 9;
    pPoint->unk18 = frameNum;
    pPoint->unkE8 = frameNum;

    if (pPoint->unkF8) {
        pPoint->unk18 = 0;
        pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[3]);
        pPoint->mppAnmObjs[3]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
        pPoint->mppAnmObjs[3]->stop();
        RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[3],
                                          pPoint->mppPanes[3], true);
    }
}

extern "C" void fn_80308778(Unk803C9FA0* pPoint, u16 anmIdx, u16 paneIdx) {
    pPoint->unk18 = 0;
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

    RPSysStringUtility::GetStringHalfSizeNumber(value, pPoint->unk1C, 0x40,
                                                false);

    pPoint->mppPanes[paneIdx]->SetVisible(true);

    switch (paneIdx) {
    case 1:
        anmIdx = 1;
        pPoint->mppTextBoxes[0]->setText(pPoint->unk1C, 0);
        pPoint->mppTextBoxes[1]->setText(pPoint->unk1C, 0);
        break;
    case 2:
        anmIdx = 2;
        pPoint->mppTextBoxes[2]->setText(pPoint->unk1C, 0);
        pPoint->mppTextBoxes[3]->setText(pPoint->unk1C, 0);
        break;
    }

    {
        RPSysFrameCtrl& rCtrl = pPoint->mppAnmObjs[anmIdx]->mFrameCtrl;
        pPoint->unk18 = rCtrl.mEndFrame - rCtrl.mStartFrame;
    }
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[anmIdx]);
    pPoint->mppAnmObjs[anmIdx]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pPoint->mppAnmObjs[anmIdx]->setRate(lbl_804C58D8);
    pPoint->mppAnmObjs[anmIdx]->restart();
    RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[anmIdx],
                                      pPoint->mppPanes[(u16)paneIdx], true);
}
