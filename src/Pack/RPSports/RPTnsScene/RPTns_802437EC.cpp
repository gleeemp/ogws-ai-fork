#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802437EC.h>

#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

#include <cstring>

extern "C" void fn_801AF40C();
extern "C" Unk80244BF768* lbl_804BF768;

/**
 * @brief Constructor
 */
Unk803C4D00::Unk803C4D00() : mFlags(0) {
    s32 i = 3;
    do {
        mpIcon[i] = NULL;
    } while (--i >= 0);
}

/**
 * @brief Creates the scene's layout and animation objects
 */
void Unk803C4D00::v0() {
    s32 j;
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        RPUtlGameResourceMgr::instance()->getArchive(1), "vsScoreServer.arc", NULL);

    pAccessor->mountArchive(pFile, NULL);
    mpLayout =
        RPSysLayout::create(NULL, pAccessor, "vsScoreServer_00.brlyt");

    const char* anmNames[2] = {"vsScoreServer_00_blink_00.brlan",
                               "vsScoreServer_00_blink_01.brlan"};
    for (int i = 1; i >= 0; i--) {
        mpAnm[i] = mpLayout->createAnmObj(NULL, pAccessor, anmNames[i]);
    }

    const char* paneNames[9] = {
        "W_vsWindow_00",    "N_playerIconL_01", "N_playerIconR_01",
        "N_playerIconL_00", "N_playerIconR_00", "T_scoreL_00",
        "T_scoreR_00",      "T_scoreVsBar_00",  "T_scoreLR_00",
    };
    for (j = 8; j >= 0; j--) {
        mpPane[j] = mpLayout->findPane(paneNames[j]);
    }

    const char* boxNames[4] = {"T_scoreL_00", "T_scoreR_00", "T_scoreVsBar_00",
                               "T_scoreLR_00"};
    for (j = 3; j >= 0; j--) {
        mpTextBox[j] = mpLayout->findTextBox(boxNames[j]);
    }
}

// Defined after its callers, which keeps it out of line
extern "C" void fn_80243A14(Unk803C4D00* pObj);

/**
 * @brief Resets the scene's animation state
 */
void Unk803C4D00::v1() {
    mFlags = 4;
    mpLayout->startDynAnmOut(0);
    mUnk4C[0] = 0;
    mUnk4C[1] = 0;
    mUnk54[0] = -1;
    mUnk54[1] = -1;
    mpLayout->unbindAllAnmObj();
    fn_80243A14(this);
    RPSysLayout::bindAnmObjToPane(mpAnm[1], mpPane[7], true);
    RPSysLayout::bindAnmObjToPane(mpAnm[1], mpPane[5], true);
    RPSysLayout::bindAnmObjToPane(mpAnm[1], mpPane[6], true);

    RPSysLytAnmObj* pAnm = mpAnm[1];
    pAnm->play((s16)(s32)(pAnm->getFrameMax() - 1.0f));
}

/**
 * @brief Updates the scene's animation state
 */
void Unk803C4D00::v3() {
    u32 flags = mFlags;

    if (flags & 1) {
        if (!(flags & 2)) {
            mFlags = (flags | 2) & ~0x4;
            mpLayout->startDynAnmIn(0);
        } else if (mpLayout->isFinishedDynAnmIn()) {
            mFlags |= 4;
        } else {
            mFlags &= ~0x4;
        }
    } else {
        u32 flag2 = flags & 2;
        bool flag = !flag2 && (flags & 4);
        if (flag) {
            return;
        }

        if (flag2) {
            mFlags &= ~0x6;
            mpLayout->startDynAnmOut(0);
        } else if (mpLayout->isFinishedDynAnmOut()) {
            mFlags |= 4;
        } else {
            mFlags &= ~0x4;
        }
    }

    if (mFlags & 0x8) {
        if (mpAnm[0]->isFinished()) {
            fn_80243A14(this);
            mFlags &= ~0x8;
            RPSndAudioMgr::instance()->startSystemSe(0x27u);
        }
    }

    if ((mFlags & 0x10) && mpAnm[1]->isFinished()) {
        mFlags = (mFlags | 0x20) & ~0x10;
    }

    mpLayout->calc();
}

/**
 * @brief Sets the scene's messages
 *
 * @param pObj Object
 */
// TODO(fork): 99.47% registers: the ids base takes r21 where retail has r22
// (the pMsg base the other way round); every other instruction matches.
extern "C" void fn_80243A14(Unk803C4D00* pObj) {
    RPSysMessage* pMsg = lbl_804BF768->mpMessage;

    u32 ids[16] = {
        0x528A, 0, 0x528A, 1, 0x528A, 2, 0x528A, 3,
        0x528A, 4, 0x528B, 0, 0x528C, 0, 0x528C, 1,
    };
    int flag = 0;

    if (pObj->mUnk4C[0] == 3 && pObj->mUnk4C[1] == 3) {
        flag = true;
        pObj->mpTextBox[3]->setMessage(pMsg, ids[12], ids[13], 0);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[1], pObj->mpPane[8], true);
    } else if ((pObj->mUnk4C[0] == 5) | (pObj->mUnk4C[1] == 5)) {
        flag = true;
        pObj->mpTextBox[3]->setMessage(pMsg, ids[14], ids[15], 0);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[1], pObj->mpPane[8], true);
    } else {
        u32* pId0 = &ids[pObj->mUnk4C[0] * 2];
        pObj->mpTextBox[0]->setMessage(pMsg, pId0[0], pId0[1], 0);
        u32* pId1 = &ids[pObj->mUnk4C[1] * 2];
        pObj->mpTextBox[1]->setMessage(pMsg, pId1[0], pId1[1], 0);
        pObj->mpTextBox[2]->setMessage(pMsg, ids[10], ids[11], 0);

        if (pObj->mUnk4C[0] != pObj->mUnk54[0] && pObj->mUnk4C[0] != 0) {
            RPSysLayout::bindAnmObjToPane(pObj->mpAnm[1], pObj->mpPane[5], true);
        }
        if (pObj->mUnk4C[1] != pObj->mUnk54[1] && pObj->mUnk4C[1] != 0) {
            RPSysLayout::bindAnmObjToPane(pObj->mpAnm[1], pObj->mpPane[6], true);
        }
    }

    int visible = flag == 0;
    pObj->mpPane[5]->SetVisible(visible);
    pObj->mpPane[6]->SetVisible(visible);
    pObj->mpPane[7]->SetVisible(visible);
    pObj->mpPane[8]->SetVisible(flag);

    pObj->mUnk54[0] = pObj->mUnk4C[0];
    pObj->mUnk54[1] = pObj->mUnk4C[1];
    pObj->mpAnm[1]->restart();
    pObj->mFlags |= 0x10;
}

/**
 * @brief Draws the scene's layout and icons
 */
void Unk803C4D00::v4() {
    int flag = 0;
    u32 flags = mFlags;

    if (!(flags & 2)) {
        if (flags & 4) {
            flag = 1;
        }
    }

    if (flag) {
        return;
    }

    mpLayout->draw();

    for (int i = 3; i >= 0; i--) {
        RPSysLayout::drawKokeshiIcon(RPGrpRenderer::GetCurrentScreen(),
                                     mpPane[i + 1], mpIcon[i]);
    }

    fn_801AF40C();
}

/**
 * @brief Sets the lowest flag bit
 *
 * @param pObj Object
 */
extern "C" void fn_80243980(Unk803C4D00* pObj) {
    pObj->mFlags |= 1;
}

/**
 * @brief Clears the lowest flag bit
 *
 * @param pObj Object
 */
extern "C" void fn_80243970(Unk803C4D00* pObj) {
    pObj->mFlags &= ~1;
}

/**
 * @brief Stores one side's slot value
 *
 * @param pObj Object
 * @param index Side index
 * @param value Slot value
 */
extern "C" void fn_80243960(Unk803C4D00* pObj, s32 index, u32 value) {
    pObj->mUnk4C[index] = value;
}

/**
 * @brief Binds the scene's animation objects and updates its layout
 *
 * @param pObj Object
 */
extern "C" void fn_802437EC(Unk803C4D00* pObj) {
    pObj->mpAnm[0]->restart();
    pObj->mFlags = (pObj->mFlags | 8) & ~0x30;
    pObj->mpLayout->unbindAllAnmObj();

    if (pObj->mUnk4C[0] == 3 && pObj->mUnk4C[1] == 3) {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[5], true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[6], true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[7], true);
    } else if ((pObj->mUnk4C[0] == 5) | (pObj->mUnk4C[1] == 5)) {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[5], true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[6], true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[7], true);
    } else if (pObj->mUnk54[0] == 3 && pObj->mUnk54[1] == 3) {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[8], true);
    } else if (pObj->mUnk54[0] != pObj->mUnk4C[0]) {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[5], true);
    } else {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[6], true);
    }
}

/**
 * @brief Clears both sides of the VS score display and rewrites its messages
 *
 * @param pObj VS score display
 */
extern "C" void fn_802437DC(Unk803C4D00* pObj) {
    pObj->mUnk4C[0] = 0;
    pObj->mUnk4C[1] = 0;

    fn_80243A14(pObj);
}

/**
 * @brief Stores a Mii icon over the VS score rows of the object
 *
 * @param pObj VS score display
 * @param index Icon index
 * @param pIcon Mii icon
 */
extern "C" void fn_802437CC(Unk803C4D00* pObj, s32 index,
                            RPSysKokeshiIcon* pIcon) {
    pObj->mpIcon[index] = pIcon;
}
