#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <Pack/RPUtility/RPUtlLytBase.h>
#include <Pack/RPUtility/RPUtlLytFrameCursor.h>

#include <egg/core.h>

static const char* sUnusedWindowAnimNames[] = {
    "systemWindow_00_Offon_00.brlan",
    "systemWindow_00_push_00.brlan",
};

extern "C" bool fn_801A20F4(RPSysSystemWinMgr* pWinMgr,
                            RPSysCursorDrawMgr::EPlayer player);
extern "C" void fn_801A21A4(RPSysSystemWinMgr* pWinMgr, s32 channel);
extern "C" void fn_801A2738(RPSysSystemWinMgr* pWinMgr);
extern "C" bool fn_801A28A8(RPSysSystemWinMgr* pWinMgr, u16 player);
extern "C" bool fn_801A29AC(RPSysSystemWinMgr* pWinMgr, u16 index);
extern "C" void fn_801A2AE0(RPSysSystemWinMgr* pWinMgr);
extern "C" void fn_801A2BB4(RPSysSystemWinMgr* pWinMgr);
extern "C" void fn_801A2D6C(RPSysSystemWinMgr* pWinMgr);
extern "C" void fn_801A2EA0(RPSysSystemWinMgr* pWinMgr);
extern "C" void fn_801A2EFC(RPSysSystemWinMgr* pWinMgr);
extern "C" void fn_801A3AAC(RPSysSystemWinMgr* pWinMgr);
extern "C" void fn_801A3AD8(RPSysSystemWinMgr* pWinMgr);
extern "C" void fn_801A3D64(RPSysSystemWinMgr* pWinMgr);
extern "C" void fn_801A3E0C(RPSysSystemWinMgr* pWinMgr);
extern "C" void fn_801A3F08(RPSysSystemWinMgr* pWinMgr);
extern "C" void fn_801A4014(RPSysSystemWinMgr* pWinMgr, s32 value);

/**
 * @brief Restarts the button-in animation bound to mpUnk48
 */
extern "C" void fn_801C9B40(void* pCursor, EGG::Archive* pArchive, EGG::Heap* pHeap);
extern "C" void fn_801C8A08(void* pCursor, RPSysLytBounding* pBounding);
extern "C" void fn_801C8330(nw4r::math::VEC2* pPos, void* pCursor);
extern "C" void fn_801C9778(void* pCursor, u8 flag);

static inline void initChoiceWindow(RPSysSystemWinMgr* pWinMgr, u8 i);

// Holds one button's highlight animation on its last frame.
static inline void Lyt_playLastFrame(RPSysLytAnmObj* pAnmObj) {
    pAnmObj->play(pAnmObj->getFrameMax() - 1.0f);
}

static inline void playLastFrame(RPSysLytAnmObj* pAnmObj) {
    pAnmObj->play((s16)(pAnmObj->getFrameMax() - 1.0f));
}

static inline void resetWindowAnims(RPSysSystemWinMgr* pWinMgr) {
    for (u8 i = 0; i < 2; i++) {
        pWinMgr->mWindow[i].mUnk19 = 0;
        if (pWinMgr->mWindow[i].mUnk18 != 0) {
            pWinMgr->mpLayout->unbindAnmObj(pWinMgr->mWindow[i].mAnmObj[0]);
            pWinMgr->mWindow[i].mAnmObj[0]->mFrameCtrl.reset();
            pWinMgr->mWindow[i].mAnmObj[0]->setPlayMode(
                RPSysFrameCtrl::EPlayMode_Reset);
            playLastFrame(pWinMgr->mWindow[i].mAnmObj[0]);
            RPSysLayout::bindAnmObjToPane(pWinMgr->mWindow[i].mAnmObj[0],
                                          pWinMgr->mWindow[i].mpPane, true);
            pWinMgr->mTimer =
                pWinMgr->mWindow[i].mAnmObj[0]->getFrameCtrl().mEndFrame -
                pWinMgr->mWindow[i].mAnmObj[0]->getFrameCtrl().mStartFrame;
            pWinMgr->mWindow[i].mUnk18 = 0;
        }
    }
}

static inline void restartInButtonAnm(RPSysSystemWinMgr* pWinMgr) {
    pWinMgr->mpLayout->unbindAnmObj(pWinMgr->mUnkAnmObj[0]);
    pWinMgr->mUnkAnmObj[0]->mFrameCtrl.reset();
    pWinMgr->mUnkAnmObj[0]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pWinMgr->mUnkAnmObj[0]->restart();
    RPSysLayout::bindAnmObjToPane(pWinMgr->mUnkAnmObj[0], pWinMgr->mpUnk48,
                                  true);
}

/**
 * @brief Applies the pending button animation change of one window
 */
static inline void updateWindowAnm(RPSysSystemWinMgr* pWinMgr,
                                   RPSysSystemWinMgr::Window& rWindow) {
    if (rWindow.mUnk18 == rWindow.mUnk19) {
        return;
    }

    pWinMgr->mUnkD4[2] = 1;

    if (rWindow.mUnk19 != 0) {
        if (rWindow.mUnk18 == 1) {
            return;
        }

        pWinMgr->mpLayout->unbindAnmObj(rWindow.mAnmObj[1]);
        rWindow.mAnmObj[1]->mFrameCtrl.reset();
        rWindow.mAnmObj[1]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
        rWindow.mAnmObj[1]->restart();
        RPSysLayout::bindAnmObjToPane(rWindow.mAnmObj[1], rWindow.mpPane,
                                      true);
        pWinMgr->mTimer = rWindow.mAnmObj[1]->getFrameCtrl().mEndFrame -
                          rWindow.mAnmObj[1]->getFrameCtrl().mStartFrame;
        rWindow.mUnk18 = 1;
    } else if (rWindow.mUnk18 != 0) {
        pWinMgr->mpLayout->unbindAnmObj(rWindow.mAnmObj[0]);
        rWindow.mAnmObj[0]->mFrameCtrl.reset();
        rWindow.mAnmObj[0]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
        RPSysLytAnmObj* pAnmObj = rWindow.mAnmObj[0];
        pAnmObj->play((s16)(pAnmObj->getFrameMax() - 1.0f));
        RPSysLayout::bindAnmObjToPane(rWindow.mAnmObj[0], rWindow.mpPane,
                                      true);
        pWinMgr->mTimer = rWindow.mAnmObj[0]->getFrameCtrl().mEndFrame -
                          rWindow.mAnmObj[0]->getFrameCtrl().mStartFrame;
        rWindow.mUnk18 = 0;
    }
}

static inline void updateWindowAnms(RPSysSystemWinMgr* pWinMgr) {
    for (u8 i = 0; i < 2; i++) {
        updateWindowAnm(pWinMgr, pWinMgr->mWindow[i]);
    }
}

RPSysSystemWinMgr* RPSysSystemWinMgr::spInstance = NULL;

RPSysSystemWinMgr* RPSysSystemWinMgr::CreateInstance(EGG::Heap* pHeap) {
    if (spInstance == NULL) {
        spInstance = new (pHeap) RPSysSystemWinMgr(pHeap);
        return spInstance;
    }
    return NULL;
}

void RPSysSystemWinMgr::setSystemWindow(E_WINDOW_TYPE type, u32 group,
                                        RPSysMessage* pMessage, int argc, ...) {
    va_list args;
    va_list args2;
    va_start(args, argc);
    va_start(args2, argc);

    mResult = RESULT_WAIT;
    mState = 1;
    mUnk94 = (u16)type;
    mUnkA0 = group;
    mUnk98 = 1;
    mUnkD4[0] = 0;
    mUnkD4[1] = 0;
    mUnkAF = 0;
    mUnkB0 = 0;
    mUnkAB[0] = 0;
    mUnkAB[1] = 0;
    mUnkAB[2] = 0;
    mUnkAB[3] = 0;

    // Each window type uses its own sound and text colour.
    switch (type) {
    case E_WINDOW_TYPE_TEXT:
        RPSndAudioMgr::instance()->startSystemSe("RP_COMMON_SE_MESS_10");
        mpLayout->changeFontColor(mpTextBoxes[0], 0);
        mpLayout->changeFontColor(mpTextBoxes[1], 0);
        mpLayout->changeFontColor(mpTextBoxes[2], 0);
        mpLayout->changeFontColor(mpTextBoxes[3], 0);
        break;
    case E_WINDOW_TYPE_ERROR:
        RPSndAudioMgr::instance()->startSystemSe("RP_COMMON_SE_MESS_20");
        mpLayout->changeFontColor(mpTextBoxes[0], 1);
        mpLayout->changeFontColor(mpTextBoxes[1], 1);
        mpLayout->changeFontColor(mpTextBoxes[2], 1);
        mpLayout->changeFontColor(mpTextBoxes[3], 1);
        break;
    }

    if (pMessage == NULL) {
        pMessage = mpMessage;
    }
    fn_801C9778(mpUtlCursor, 0);

    switch (pMessage->GetAttribute(group, 0)) {
    case 0x3E7:
        mpTextBoxes[2]->setMessage(pMessage, group, 0, argc, args);
        mpTextBoxes[3]->setMessage(pMessage, group, 0, argc, args2);
        mUnk96 = 0x3E7;
        mWindow[0].mpTextBox->setMessage(mpMessage, 0x2BC, 0, 0);
        mWindow[1].mpTextBox->setMessage(mpMessage, 0x2BD, 0, 0);
        break;
    case 0x3E6:
        mpTextBoxes[2]->setMessage(pMessage, group, 0, argc, args);
        mpTextBoxes[3]->setMessage(pMessage, group, 0, argc, args2);
        mUnk96 = 0x3E6;
        mWindow[0].mpTextBox->setMessage(mpMessage, 0x2BD, 0, 0);
        mWindow[1].mpTextBox->setMessage(mpMessage, 0x2BC, 0, 0);
        break;
    case 0:
        mpTextBoxes[2]->setMessage(pMessage, group, 0, argc, args);
        mpTextBoxes[3]->setMessage(pMessage, group, 0, argc, args2);
        mUnk96 = 0;
        break;
    case 2:
        mpTextBoxes[2]->setMessage(pMessage, group, 0, argc, args);
        mpTextBoxes[3]->setMessage(pMessage, group, 0, argc, args2);
        mUnk96 = 2;
        mWindow[0].mpTextBox->setMessage(pMessage, group, 1, 0);
        mWindow[1].mpTextBox->setMessage(pMessage, group, 2, 0);
        break;
    case 0x378:
        mpTextBoxes[0]->setMessage(pMessage, group, 0, argc, args);
        mpTextBoxes[1]->setMessage(pMessage, group, 0, argc, args2);
        mpTextBoxes[2]->setText(L"", 0);
        mpTextBoxes[3]->setText(L"", 0);
        mUnk96 = 0x378;
        break;
    default:
        break;
    }

    // Show only the panes that belong to the current window state.
    switch (mUnk96) {
    case 2:
    case 0x3E6:
    case 0x3E7:
        mpTextBoxes[0]->SetVisible(false);
        mpTextBoxes[1]->SetVisible(false);
        for (int i = 0; i < 2; i++) {
            mpTextBoxes[i + 2]->SetVisible(mUnk98 == i);
        }
        mWindow[0].mpPane->SetVisible(true);
        mWindow[1].mpPane->SetVisible(true);
        mpUnk48->SetVisible(false);
        break;
    case 0:
        mpTextBoxes[0]->SetVisible(false);
        mpTextBoxes[1]->SetVisible(false);
        for (int i = 0; i < 2; i++) {
            mpTextBoxes[i + 2]->SetVisible(mUnk98 == i);
        }
        mWindow[0].mpPane->SetVisible(false);
        mWindow[1].mpPane->SetVisible(false);
        mpUnk48->SetVisible(true);
        break;
    case 0x378:
        for (int i = 0; i < 2; i++) {
            mpTextBoxes[i]->SetVisible(mUnk98 == i);
        }
        mpTextBoxes[2]->SetVisible(false);
        mpTextBoxes[3]->SetVisible(false);
        mWindow[0].mpPane->SetVisible(false);
        mWindow[1].mpPane->SetVisible(false);
        mpUnk48->SetVisible(false);
        break;
    }

    fn_801A3D64(this);

    mFrameNum = mpUnk78->getFrameCtrl().mEndFrame -
                mpUnk78->getFrameCtrl().mStartFrame;
    mpLayout->unbindAnmObj(mpUnk78);
    mpUnk78->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    mpUnk78->mFrameCtrl.restart();
    RPSysLayout::bindAnmObjToPane(mpUnk78, mpPane, true);
    mState = 1;

    resetWindowAnims(this);
}

extern "C" void fn_801A4014(RPSysSystemWinMgr* pWinMgr, s32 value) {
    pWinMgr->mUnk98 = value;
    for (int i = 0; i < 2; i++) {
        switch (pWinMgr->mUnk96) {
        case 0x378:
            pWinMgr->mpTextBoxes[i]->SetVisible(pWinMgr->mUnk98 == i);
            break;
        default:
            pWinMgr->mpTextBoxes[i + 2]->SetVisible(pWinMgr->mUnk98 == i);
            break;
        }
    }
}

extern "C" void fn_801A3F08(RPSysSystemWinMgr* pWinMgr) {
    if (pWinMgr->mState == 0) {
        return;
    }

    pWinMgr->mState = 5;

    for (u8 i = 0; i < pWinMgr->mNumCursors; i++) {
        if (pWinMgr->mUnkB2 != 0) {
            RPSysCursorDrawMgr::instance()->fadeActiveCursor();
        } else {
            RPSysCursorDrawMgr::instance()->setPlayerCursorOutOfScreen(
                pWinMgr->mCursor[i].mPlayer);
        }
    }

    RPSysCursorDrawMgr::instance()->finishDpdCheck();

    pWinMgr->mpLayout->unbindAnmObj(pWinMgr->mpAnmObj);
    pWinMgr->mpAnmObj->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pWinMgr->mpAnmObj->restart();
    RPSysLayout::bindAnmObjToPane(pWinMgr->mpAnmObj, pWinMgr->mpPane, true);

    pWinMgr->mFrameNum = pWinMgr->mpAnmObj->getFrameCtrl().mEndFrame -
                         pWinMgr->mpAnmObj->getFrameCtrl().mStartFrame;

    fn_801A2738(pWinMgr);
}

extern "C" void fn_801A3E0C(RPSysSystemWinMgr* pWinMgr) {
    RPSysCursorDrawMgr::instance()->startDpdCheck();
    if (pWinMgr->mUnkB1 == 0) {
        pWinMgr->mUnkB1 = 1;
        pWinMgr->mUnkB2 = 1;
        pWinMgr->mCursor[0].mPlayer = RPSysCursorDrawMgr::EPlayer_Max;
        pWinMgr->mCursor[0].mChannel =
            RPSysCursorDrawMgr::instance()->getActiveCursorPlayer();
        pWinMgr->mNumCursors = 1;
    }

    for (u8 i = 0; i < pWinMgr->mNumCursors; i++) {
        if (pWinMgr->mUnkB2 != 0) {
            RPSysCursorDrawMgr::instance()->createActiveCursor();
            if (pWinMgr->mCursor[i].mChannel < 0) {
                pWinMgr->mUnkB1 = 1;
                pWinMgr->mUnkB2 = 1;
                pWinMgr->mCursor[0].mPlayer = RPSysCursorDrawMgr::EPlayer_Max;
                pWinMgr->mCursor[0].mChannel =
                    RPSysCursorDrawMgr::instance()->getActiveCursorPlayer();
                pWinMgr->mNumCursors = 1;
            }
        } else {
            RPSysCursorDrawMgr::instance()->createPlayerCursor(
                pWinMgr->mCursor[i].mPlayer);
            if (pWinMgr->mCursor[i].mChannel < 0) {
                pWinMgr->mCursor[i].mChannel =
                    RPSysCursorDrawMgr::instance()->getPlayerCursorChannel(
                        pWinMgr->mCursor[i].mPlayer);
            }
        }
    }
}

extern "C" void fn_801A3D64(RPSysSystemWinMgr* pWinMgr) {
    pWinMgr->mWindow[0].mUnk18 = 0;
    pWinMgr->mWindow[0].mUnk19 = 0;
    pWinMgr->mWindow[1].mUnk18 = 0;
    pWinMgr->mWindow[1].mUnk19 = 0;
    pWinMgr->mTimer = 0;
    pWinMgr->mUnk84 = 0;
    pWinMgr->mUnkB2 = 1;
    pWinMgr->mUnkB1 = 0;
    pWinMgr->mNumCursors = 0;
    pWinMgr->mpUtlCursor->reset();
    if (pWinMgr->mUnk96 != 0 && pWinMgr->mUnk96 != 0x378) {
        pWinMgr->mUnkAA = 1;
    } else {
        pWinMgr->mUnkAA = 0;
    }
    pWinMgr->mUnkD4[2] = 0;
    pWinMgr->mUnkD8 = 0.0f;
    pWinMgr->mUnkDC = 0.0f;
}

extern "C" void fn_801A3AD8(RPSysSystemWinMgr* pWinMgr) {
    if (pWinMgr->mpResAccessor != NULL) {
        return;
    }
    EGG::Heap* pHeap = RPSysSystem::instance()->getResourceHeap();

    pWinMgr->mpResAccessor = RPSysLytResAccessor::create(pHeap);
    EGG::Archive* pArchive =
        RPSysResourceManager::instance()->GetStaticLocalArchive();
    void* pBinary =
        RPSysResourceManager::GetFileFromArchive(pArchive, "messageWindow.arc");
    pWinMgr->mpResAccessor->mountArchive(pBinary);

    pWinMgr->mpLayout = RPSysLayout::create(pHeap, pWinMgr->mpResAccessor,
                                            "systemWindow_00.brlyt");
    pWinMgr->mpPane = pWinMgr->mpLayout->findPane("N_center_00");
    pWinMgr->mpTextBoxes[0] = pWinMgr->mpLayout->findTextBox("T_message_02");
    pWinMgr->mpTextBoxes[1] = pWinMgr->mpLayout->findTextBox("T_message_00");
    pWinMgr->mpTextBoxes[2] = pWinMgr->mpLayout->findTextBox("T_message_03");
    pWinMgr->mpTextBoxes[3] = pWinMgr->mpLayout->findTextBox("T_message_01");

    static const char* sButtonAnmNames[3] = {
        "systemWindow_00_activeButton_00.brlan",
        "systemWindow_00_activeButton_00.brlan",
        "systemWindow_00_pushButton_00.brlan",
    };
    static const char* sUnkAnmNames[2] = {
        "systemWindow_00_inAButton_00.brlan",
        "systemWindow_00_blinkAButton_00.brlan",
    };
    for (u8 i = 0; i < 2; i++) {
        initChoiceWindow(pWinMgr, i);
    }

    pWinMgr->mpUnk48 = pWinMgr->mpLayout->findPane("N_AButton_00");
    pWinMgr->mUnk4C = 0;
    pWinMgr->mUnk50 = 0;
    pWinMgr->mpUnk78 = pWinMgr->mpLayout->createAnmObj(
        pHeap, pWinMgr->mpResAccessor, "systemWindow_00_in_00.brlan");
    pWinMgr->mpAnmObj = pWinMgr->mpLayout->createAnmObj(
        pHeap, pWinMgr->mpResAccessor, "systemWindow_00_out_00.brlan");
    pWinMgr->mpAnmObj->mFrameCtrl.mPlayMode = RPSysFrameCtrl::EPlayMode_OneTime;

    for (u8 i = 0; i < 2; i++) {
        for (u8 j = 0; j < 3; j++) {
            pWinMgr->mWindow[i].mAnmObj[j] = pWinMgr->mpLayout->createAnmObj(
                pHeap, pWinMgr->mpResAccessor, sButtonAnmNames[j]);
            pWinMgr->mWindow[i].mAnmObj[j]->mFrameCtrl.mPlayMode = RPSysFrameCtrl::EPlayMode_OneTime;
            pWinMgr->mpLayout->bindAnmObjToPane(pWinMgr->mWindow[i].mAnmObj[j], pWinMgr->mWindow[i].mpPane, true);
        }
    }

    for (u8 i = 0; i < 2; i++) {
        pWinMgr->mUnkAnmObj[i] = pWinMgr->mpLayout->createAnmObj(
            pHeap, pWinMgr->mpResAccessor, sUnkAnmNames[i]);
        pWinMgr->mUnkAnmObj[i]->mFrameCtrl.mPlayMode = RPSysFrameCtrl::EPlayMode_OneTime;
        pWinMgr->mpLayout->bindAnmObjToPane(pWinMgr->mUnkAnmObj[i], pWinMgr->mpUnk48, true);
    }

    const void* pMessageBinary = RPSysResourceManager::GetMessageResource("common_message.bmg");
    void* pMemory = ::operator new(0x20, pHeap, 4);
    pWinMgr->mpMessage = new (pMemory) RPSysMessage(pMessageBinary, pHeap);
    fn_801C9B40(pWinMgr->mpUtlCursor, pArchive, pHeap);
}

extern "C" void fn_801A3AAC(RPSysSystemWinMgr* pWinMgr) {
    pWinMgr->mState = 0;
    pWinMgr->mFrameNum = 0;
    pWinMgr->mUnk96 = 0;
    pWinMgr->mResult = RPSysSystemWinMgr::RESULT_NONE;
    pWinMgr->mUnkA0 = 0;
    pWinMgr->mNumCursors = 0;
    pWinMgr->mUnkA8 = 0;
    pWinMgr->mUnkA9 = 0;
    pWinMgr->mUnkAA = 0;
    fn_801A3D64(pWinMgr);
}

extern "C" void fn_801A2EFC(RPSysSystemWinMgr* pWinMgr) {
    if (pWinMgr->mState == 0 || pWinMgr->mpResAccessor == NULL) {
        return;
    }

    pWinMgr->mResult = RPSysSystemWinMgr::RESULT_WAIT;

    if (pWinMgr->mTimer > 0 && pWinMgr->mUnk96 != 0) {
        pWinMgr->mTimer--;
    }

    if (pWinMgr->mFrameNum == 0) {
        switch (pWinMgr->mState) {
        case 1:
            if (pWinMgr->mUnk84 == 0) {
                pWinMgr->mState = 3;
                if (pWinMgr->mUnk96 == 0) {
                    restartInButtonAnm(pWinMgr);
                    pWinMgr->mTimer = 0;
                }
            } else {
                pWinMgr->mFrameNum = pWinMgr->mUnk84;
                pWinMgr->mState = 2;
            }

            if (pWinMgr->mUnk96 == 0x3E7 || pWinMgr->mUnk96 == 0x3E6 ||
                pWinMgr->mUnk96 == 2) {
                if (pWinMgr->mCursor[0].mChannel < 0) {
                    pWinMgr->mUnkB1 = 1;
                    pWinMgr->mUnkB2 = 1;
                    pWinMgr->mCursor[0].mPlayer =
                        RPSysCursorDrawMgr::EPlayer_Max;
                    pWinMgr->mCursor[0].mChannel =
                        RPSysCursorDrawMgr::instance()
                            ->getActiveCursorPlayer();
                    pWinMgr->mNumCursors = 1;
                }
            }
            break;
        case 2:
            pWinMgr->mState = 3;
            if (pWinMgr->mUnk96 == 0) {
                restartInButtonAnm(pWinMgr);
                pWinMgr->mTimer = 0;
            }
            break;
        case 3:
            switch (pWinMgr->mUnk96) {
            case 0x3E7:
                fn_801A2BB4(pWinMgr);
                updateWindowAnms(pWinMgr);
                fn_801A2AE0(pWinMgr);
                break;
            case 0x3E6:
                fn_801A2BB4(pWinMgr);
                updateWindowAnms(pWinMgr);
                fn_801A2AE0(pWinMgr);
                break;
            case 2:
                fn_801A2BB4(pWinMgr);
                updateWindowAnms(pWinMgr);
                fn_801A2AE0(pWinMgr);
                break;
            case 0:
                fn_801A2D6C(pWinMgr);
                break;
            case 0x378:
                break;
            default:
                break;
            }
            break;
        case 4:
            fn_801A3F08(pWinMgr);
            fn_801A2738(pWinMgr);
            break;
        case 5:
            switch (pWinMgr->mUnk96) {
            case 2:
                switch (pWinMgr->mUnkB0) {
                case 0:
                    pWinMgr->mResult = RPSysSystemWinMgr::RESULT_4;
                    break;
                case 1:
                    pWinMgr->mResult = RPSysSystemWinMgr::RESULT_5;
                    break;
                default:
                    pWinMgr->mResult = RPSysSystemWinMgr::RESULT_CONTINUE;
                    break;
                }
                break;
            case 0x3E7:
                switch (pWinMgr->mUnkB0) {
                case 0:
                    pWinMgr->mResult = RPSysSystemWinMgr::RESULT_YES;
                    break;
                case 1:
                    pWinMgr->mResult = RPSysSystemWinMgr::RESULT_NO;
                    break;
                default:
                    pWinMgr->mResult = RPSysSystemWinMgr::RESULT_CONTINUE;
                    break;
                }
                break;
            case 0x3E6:
                switch (pWinMgr->mUnkB0) {
                case 0:
                    pWinMgr->mResult = RPSysSystemWinMgr::RESULT_NO;
                    break;
                case 1:
                    pWinMgr->mResult = RPSysSystemWinMgr::RESULT_YES;
                    break;
                default:
                    pWinMgr->mResult = RPSysSystemWinMgr::RESULT_CONTINUE;
                    break;
                }
                break;
            case 0:
                pWinMgr->mResult = RPSysSystemWinMgr::RESULT_CONTINUE;
                break;
            case 0x378:
                pWinMgr->mResult = RPSysSystemWinMgr::RESULT_CONTINUE;
                break;
            default:
                break;
            }
            fn_801C9778(pWinMgr->mpUtlCursor, 0);
            pWinMgr->mState = 0;
            break;
        default:
            break;
        }
    } else {
        pWinMgr->mFrameNum--;
        if (pWinMgr->mUnk96 == 0 && pWinMgr->mState == 2 &&
            !pWinMgr->mpUnk48->IsVisible() &&
            pWinMgr->mFrameNum <=
                (pWinMgr->mUnkAnmObj[0]->getFrameCtrl().mEndFrame -
                 pWinMgr->mUnkAnmObj[0]->getFrameCtrl().mStartFrame)) {
            pWinMgr->mpLayout->unbindAnmObj(pWinMgr->mUnkAnmObj[0]);
            pWinMgr->mUnkAnmObj[0]->mFrameCtrl.reset();
            pWinMgr->mUnkAnmObj[0]->setPlayMode(
                RPSysFrameCtrl::EPlayMode_OneTime);
            pWinMgr->mUnkAnmObj[0]->restart();
            RPSysLayout::bindAnmObjToPane(pWinMgr->mUnkAnmObj[0],
                                          pWinMgr->mpUnk48, true);
        }
    }

    pWinMgr->mpLayout->calc();

    if (pWinMgr->mState == 1 && pWinMgr->mFrameNum == 3) {
        fn_801A3E0C(pWinMgr);
    }

    if (pWinMgr->mState == 1 && pWinMgr->mFrameNum == 0 &&
        (pWinMgr->mUnk96 == 0x3E7 || pWinMgr->mUnk96 == 0x3E6 ||
         pWinMgr->mUnk96 == 2)) {
        fn_801A2BB4(pWinMgr);
        updateWindowAnms(pWinMgr);
    }

    if (pWinMgr->mState >= 3) {
        fn_801C9778(pWinMgr->mpUtlCursor, pWinMgr->mUnkAA);
    }

    fn_801C8A08(pWinMgr->mpUtlCursor,
                pWinMgr->mWindow[pWinMgr->mUnkB0].mpBounding);
    pWinMgr->mpUtlCursor->calc();

    if (pWinMgr->mUnkD4[2] != 0) {
        if (pWinMgr->mUnkAA != 0) {
            nw4r::math::VEC2 pos;
            fn_801C8330(&pos, pWinMgr->mpUtlCursor);
            pWinMgr->mUnkD8 = pos.x;
            pWinMgr->mUnkDC = pos.y;
        }
        pWinMgr->mUnkD4[2] = 0;
        RPSndAudioMgr::instance()->startPointCursorSe(
            "RP_COMMON_SE_KEY_CURSOR_01", *(nw4r::math::VEC2*)&pWinMgr->mUnkD8,
            0.5f, 0);
    }
}

extern "C" void fn_801A2EA0(RPSysSystemWinMgr* pWinMgr) {
    if (pWinMgr->mState != 0 && pWinMgr->mpResAccessor != NULL) {
        pWinMgr->mpLayout->draw();
        pWinMgr->mpUtlCursor->draw();
    }
}

extern "C" void fn_801A2D6C(RPSysSystemWinMgr* pWinMgr) {
    if (pWinMgr->mTimer == 0) {
        pWinMgr->mpLayout->unbindAnmObj(pWinMgr->mUnkAnmObj[1]);
        RPSysLytAnmObj* anm = pWinMgr->mUnkAnmObj[1];
        anm->mFrameCtrl.mFrame = (f32)anm->getFrameCtrl().mStartFrame;
        anm->mFrameCtrl.mFlags = 0;
        anm = pWinMgr->mUnkAnmObj[1];
        anm->mFrameCtrl.mPlayMode = RPSysFrameCtrl::EPlayMode_OneTime;
        anm = pWinMgr->mUnkAnmObj[1];
        anm->mFrameCtrl.mFrame = (f32)anm->getFrameCtrl().mStartFrame;
        anm->mFrameCtrl.mFlags = 0;
        anm->mFrameCtrl.mIsEnabled = 1;
        RPSysLayout::bindAnmObjToPane(pWinMgr->mUnkAnmObj[1], pWinMgr->mpUnk48,
                                      true);
        anm = pWinMgr->mUnkAnmObj[1];
        pWinMgr->mTimer =
            anm->getFrameCtrl().mEndFrame - anm->getFrameCtrl().mStartFrame;
    } else {
        pWinMgr->mTimer -= 1;
    }

    for (u8 i = 0; i < pWinMgr->mNumCursors; i++) {
        s32 channel = pWinMgr->mCursor[i].mChannel;
        if (channel >= 0) {
            if (EGG::CoreControllerMgr::instance()
                    ->getNthController(channel)
                    ->getCoreStatus()
                    ->getTrigger() &
                EGG::cCORE_BUTTON_A) {
                fn_801A21A4(pWinMgr, pWinMgr->mCursor[i].mChannel);
            }
        }
    }
}

extern "C" void fn_801A2BB4(RPSysSystemWinMgr* pWinMgr) {
    if (pWinMgr->mTimer == 0) {
        pWinMgr->mUnkA8 = 0;
    }
    pWinMgr->mUnkA9 = 0;
    pWinMgr->mWindow[0].mUnk19 = 0;
    pWinMgr->mWindow[1].mUnk19 = 0;

    u8 i = 0;
    if (pWinMgr->mNumCursors != 0) {
        while (i < pWinMgr->mNumCursors) {
            if (pWinMgr->mTimer == 0) {
                pWinMgr->mUnkA8 =
                    (pWinMgr->mUnkA8 + fn_801A29AC(pWinMgr, i)) != 0;
            }
            pWinMgr->mUnkA9 =
                (pWinMgr->mUnkA9 + fn_801A28A8(pWinMgr, i)) != 0;
            i++;
        }
    }

    if (pWinMgr->mUnkA8 != 0) {
        pWinMgr->mUnkAA = 0;
        bool isFirst = true;
        for (u8 i = 0; i < pWinMgr->mNumCursors; i++) {
            if (pWinMgr->mUnkAB[i] != 2) {
                if (isFirst) {
                    isFirst = false;
                    pWinMgr->mUnkB0 = pWinMgr->mUnkAB[i];
                }
                pWinMgr->mWindow[pWinMgr->mUnkAB[i]].mUnk19 = 1;
            }
        }
    } else if (pWinMgr->mUnkA9 != 0) {
        if (pWinMgr->mUnkAA != 0) {
            pWinMgr->mWindow[pWinMgr->mUnkAF].mUnk19 = 1;
            pWinMgr->mUnkB0 = pWinMgr->mUnkAF;
        } else {
            pWinMgr->mWindow[pWinMgr->mUnkB0].mUnk19 = 1;
        }
        pWinMgr->mUnkAA = 1;
    } else if (pWinMgr->mUnkAA != 0) {
        pWinMgr->mWindow[pWinMgr->mUnkB0].mUnk19 = 1;
    }
}

static const char* sChoicePaneNames[2] = {"N_choicesL_00", "N_choicesR_00"};

static const char* sChoiceBoundingNames[2] = {"B_choicesL_00", "B_choicesR_00"};

static const char* sChoiceTextNames[2] = {"T_choicesL_00", "T_choicesR_00"};

static inline void initChoiceWindow(RPSysSystemWinMgr* pWinMgr, u8 i) {
    pWinMgr->mWindow[i].mpPane = pWinMgr->mpLayout->findPane(sChoicePaneNames[i]);
    pWinMgr->mWindow[i].mpBounding = pWinMgr->mpLayout->findBounding(sChoiceBoundingNames[i]);
    pWinMgr->mWindow[i].mpTextBox = pWinMgr->mpLayout->findTextBox(sChoiceTextNames[i]);
}

extern "C" void fn_801A2AE0(RPSysSystemWinMgr* pWinMgr) {
    for (u8 i = 0; i < pWinMgr->mNumCursors; i++) {
        if (pWinMgr->mCursor[i].mChannel < 0) {
            break;
        }
        if (!EGG::CoreControllerMgr::instance()
                 ->getNthController(pWinMgr->mCursor[i].mChannel)
                 ->downTrigger(EGG::cCORE_BUTTON_A)) {
            continue;
        }
        u8 state = pWinMgr->mUnkAB[i];
        if (state != 2) {
            pWinMgr->mUnkB0 = state;
            fn_801A21A4(pWinMgr, pWinMgr->mCursor[i].mChannel);
            break;
        }
        if (pWinMgr->mUnkAA != 0) {
            fn_801A21A4(pWinMgr, pWinMgr->mCursor[i].mChannel);
            fn_801C9778(pWinMgr->mpUtlCursor, 0);
            pWinMgr->mUnkAA = 0;
            break;
        }
    }
}

extern "C" bool fn_801A29AC(RPSysSystemWinMgr* pWinMgr, u16 index) {
    EGG::Vector2f pos;
    s32 player;
    if (pWinMgr->mUnkB2 != 0) {
        pos = RPSysCursorDrawMgr::instance()->getActiveCursorPos();
        player = RPSysCursorDrawMgr::instance()->getActiveCursorPlayer();
    } else {
        pos = RPSysCursorDrawMgr::instance()->getPlayerCursorPos(
            pWinMgr->mCursor[index].mPlayer);
        player = RPSysCursorDrawMgr::instance()->getPlayerCursorChannel(
            pWinMgr->mCursor[index].mPlayer);
    }
    if (player < 0) {
        return false;
    }
    for (u8 i = 0; i < 2; i++) {
        if (pWinMgr->mpLayout->isInsideBounding(pWinMgr->mWindow[i].mpBounding,
                                                pos)) {
            if (pWinMgr->mUnkAB[index] != i) {
                ((RPSysCoreController*)EGG::CoreControllerMgr::instance()
                     ->getNthController(player))
                    ->rumble(RPSysCoreController::ERumblePattern_Cursor);
                pWinMgr->mUnkD8 = pos.x;
                pWinMgr->mUnkDC = pos.y;
            }
            pWinMgr->mUnkAB[index] = i;
            return true;
        }
    }
    pWinMgr->mUnkAB[index] = 2;
    return false;
}

extern "C" bool fn_801A28A8(RPSysSystemWinMgr* pWinMgr, u16 player) {
    s32 controller = pWinMgr->mCursor[player].mChannel;
    if (controller < 0) {
        return false;
    }
    EGG::CoreController* pCtrl;
    pCtrl = EGG::CoreControllerMgr::instance()->getNthController(controller);
    if (pCtrl->getCoreStatus()->getTrigger() & EGG::cCORE_FSSTICK_LEFT |
        pCtrl->getCoreStatus()->getTrigger() & EGG::cCORE_BUTTON_LEFT) {
        if (pWinMgr->mUnkB0 != 0) {
            pWinMgr->mUnkAF = pWinMgr->mUnkB0 - 1;
        }
        return true;
    }
    pCtrl = EGG::CoreControllerMgr::instance()->getNthController(controller);
    if (pCtrl->getCoreStatus()->getTrigger() & EGG::cCORE_FSSTICK_RIGHT |
        pCtrl->getCoreStatus()->getTrigger() & EGG::cCORE_BUTTON_RIGHT) {
        if (pWinMgr->mUnkB0 < 1) {
            pWinMgr->mUnkAF = pWinMgr->mUnkB0 + 1;
        }
        return true;
    }
    pCtrl = EGG::CoreControllerMgr::instance()->getNthController(controller);
    if (pCtrl->getCoreStatus()->getTrigger() & EGG::cCORE_FSSTICK_UP |
        pCtrl->getCoreStatus()->getTrigger() & EGG::cCORE_BUTTON_UP) {
        return true;
    }
    pCtrl = EGG::CoreControllerMgr::instance()->getNthController(controller);
    return pCtrl->getCoreStatus()->getTrigger() & EGG::cCORE_FSSTICK_DOWN |
           pCtrl->getCoreStatus()->getTrigger() & EGG::cCORE_BUTTON_DOWN;
}

extern "C" void fn_801A2738(RPSysSystemWinMgr* pWinMgr) {
    for (u8 i = 0; i < 2; i++) {
        u8 sel;
        if (i == pWinMgr->mUnkB0) {
            pWinMgr->mWindow[i].mUnk19 = true;
            sel = 1;
        } else {
            pWinMgr->mWindow[i].mUnk19 = false;
            sel = 0;
        }

        pWinMgr->mpLayout->unbindAnmObj(pWinMgr->mWindow[i].mAnmObj[sel]);
        pWinMgr->mWindow[i].mAnmObj[sel]->resetFrame();
        if (sel == 1) {
            pWinMgr->mWindow[i].mAnmObj[sel]->setPlayMode(
                RPSysFrameCtrl::EPlayMode_OneTime);
            Lyt_playLastFrame(pWinMgr->mWindow[i].mAnmObj[sel]);
            pWinMgr->mWindow[i].mAnmObj[sel]->stop();
        } else {
            pWinMgr->mWindow[i].mAnmObj[sel]->setPlayMode(
                RPSysFrameCtrl::EPlayMode_Reset);
            pWinMgr->mWindow[i].mAnmObj[sel]->setFrame(0.0f);
            pWinMgr->mWindow[i].mAnmObj[sel]->stop();
        }
        RPSysLayout::bindAnmObjToPane(pWinMgr->mWindow[i].mAnmObj[sel],
                                      pWinMgr->mWindow[i].mpPane, true);
        pWinMgr->mWindow[i].mUnk18 = sel != 0;
    }
}

extern "C" void fn_801A21A4(RPSysSystemWinMgr* pWinMgr, s32 channel) {
    u32 remote;

    pWinMgr->mState = 4;
    switch (channel) {
    case 0:
        remote = 1;
        break;
    case 1:
        remote = 2;
        break;
    case 2:
        remote = 4;
        break;
    case 3:
        remote = 8;
        break;
    }

    if (pWinMgr->mUnk96 == 0) {
        pWinMgr->mUnkAnmObj[1]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
        switch (pWinMgr->mUnkD4[0]) {
        case 1:
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                "RP_COMMON_SE_KEY_BACK_01_CTSP", remote);
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                "RP_COMMON_SE_KEY_BACK_01_TVSP", remote);
            break;
        case 0:
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                "RP_COMMON_SE_KEY_A_04_CTSP", remote);
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                "RP_COMMON_SE_KEY_A_04_TVSP", remote);
            break;
        }
    } else {
        u8 sel = pWinMgr->mUnkB0;
        if (pWinMgr->mWindow[sel].mUnk18 != 2) {
            pWinMgr->mpLayout->unbindAnmObj(pWinMgr->mWindow[sel].mAnmObj[2]);
            pWinMgr->mWindow[sel].mAnmObj[2]->resetFrame();
            pWinMgr->mWindow[sel].mAnmObj[2]->setPlayMode(
                RPSysFrameCtrl::EPlayMode_OneTime);
            pWinMgr->mWindow[sel].mAnmObj[2]->restart();
            RPSysLayout::bindAnmObjToPane(pWinMgr->mWindow[sel].mAnmObj[2],
                                          pWinMgr->mWindow[sel].mpPane, true);
            pWinMgr->mTimer =
                pWinMgr->mWindow[sel].mAnmObj[2]->getFrameCtrl().getEndFrame() -
                pWinMgr->mWindow[sel].mAnmObj[2]->getFrameCtrl().getStartFrame();
            pWinMgr->mWindow[sel].mUnk18 = 1;
        }
        switch (pWinMgr->mUnkD4[pWinMgr->mUnkB0]) {
        case 1:
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                "RP_COMMON_SE_KEY_BACK_01_CTSP", remote);
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                "RP_COMMON_SE_KEY_BACK_01_TVSP", remote);
            break;
        case 0:
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                "RP_COMMON_SE_KEY_A_04_CTSP", remote);
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                "RP_COMMON_SE_KEY_A_04_TVSP", remote);
            break;
        }
    }

    pWinMgr->mFrameNum =
        pWinMgr->mWindow[pWinMgr->mUnkB0]
            .mAnmObj[2]
            ->getFrameCtrl()
            .getEndFrame() -
        pWinMgr->mWindow[pWinMgr->mUnkB0]
            .mAnmObj[2]
            ->getFrameCtrl()
            .getStartFrame();
}

bool RPSysSystemWinMgr::setCursors() {
    mUnkB1 = 1;
    mUnkB2 = 1;
    mCursor[0].mPlayer = RPSysCursorDrawMgr::EPlayer_Max;
    mCursor[0].mChannel =
        RPSysCursorDrawMgr::instance()->getActiveCursorPlayer();
    mNumCursors = 1;
    return true;
}

extern "C" bool fn_801A20F4(RPSysSystemWinMgr* pWinMgr,
                            RPSysCursorDrawMgr::EPlayer player) {
    pWinMgr->mUnkB1 = 1;
    pWinMgr->mUnkB2 = 0;
    pWinMgr->mCursor[0].mPlayer = player;
    pWinMgr->mCursor[0].mChannel =
        RPSysCursorDrawMgr::instance()->getPlayerCursorChannel(player);
    pWinMgr->mNumCursors = 1;
    return true;
}

RPSysSystemWinMgr::RPSysSystemWinMgr(EGG::Heap* pHeap)
    : mpParentHeap(pHeap) {
    mpResAccessor = NULL;
    mpMessage = NULL;
    mpLayout = NULL;
    mpUnk78 = NULL;
    mpAnmObj = NULL;
    mpPane = NULL;
    for (u8 i = 0; i < 2; i++) {
        Window& rWindow = mWindow[i];
        rWindow.mpPane = NULL;
        rWindow.mpBounding = NULL;
        rWindow.mpTextBox = NULL;
        for (u8 j = 0; j < 3; j++) {
            rWindow.mAnmObj[j] = NULL;
        }
        rWindow.mUnk19 = 0;
    }
    mpUnk48 = NULL;
    mUnk4C = 0;
    mUnk50 = 0;
    mUnkAnmObj[0] = NULL;
    mUnkAnmObj[1] = NULL;
    mUnk5C = 0;

    mpUtlCursor = new RPUtlLytFrameCursor();
}

RPSysSystemWinMgr::~RPSysSystemWinMgr() {}
