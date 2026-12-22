#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <Pack/RPUtility/RPUtlLytBase.h>

#include <egg/core.h>

RP_SINGLETON_IMPL_EX(RPSysSystemWinMgr);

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

bool RPSysSystemWinMgr::setCursors() {
    mUnkB1 = 1;
    mUnkB2 = 1;
    mCursor[0].mPlayer = RPSysCursorDrawMgr::EPlayer_Max;
    mCursor[0].mChannel =
        RPSysCursorDrawMgr::instance()->getActiveCursorPlayer();
    mNumCursors = 1;
    return true;
}

extern "C" void fn_801A3D64(RPSysSystemWinMgr* pWinMgr);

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

extern "C" void fn_801A2EA0(RPSysSystemWinMgr* pWinMgr) {
    if (pWinMgr->mState != 0 && pWinMgr->mpResAccessor != NULL) {
        pWinMgr->mpLayout->draw();
        pWinMgr->mpUtlCursor->draw();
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

extern "C" void fn_801A2738(RPSysSystemWinMgr* pWinMgr);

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

    pWinMgr->mFrameNum = pWinMgr->mpAnmObj->mFrameCtrl.mEndFrame -
                         pWinMgr->mpAnmObj->mFrameCtrl.mStartFrame;

    fn_801A2738(pWinMgr);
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

RPSysSystemWinMgr::~RPSysSystemWinMgr() {}

extern "C" void* fn_801C9C8C(void* pObj);

RPSysSystemWinMgr::RPSysSystemWinMgr(EGG::Heap* pHeap)
    : mpParentHeap(pHeap) {
    mpResAccessor = NULL;
    mpLayout = NULL;
    for (u8 i = 0; i < 2; i++) {
        Window& rWindow = mWindow[i];
        rWindow.mpPane = NULL;
        rWindow.mpBounding = NULL;
        rWindow.mpTextBox = NULL;
        rWindow.mAnmObj[0] = NULL;
        rWindow.mAnmObj[1] = NULL;
        rWindow.mAnmObj[2] = NULL;
        rWindow.mUnk19 = 0;
    }
    mpUnk48 = NULL;
    mUnk4C = 0;
    mUnk50 = 0;
    mUnkAnmObj[0] = NULL;
    mUnkAnmObj[1] = NULL;
    mUnk5C = 0;
    mpPane = NULL;
    mpUnk78 = NULL;
    mpAnmObj = NULL;
    mpMessage = NULL;

    void* pCursor = ::operator new(0x258);
    if (pCursor != NULL) {
        pCursor = fn_801C9C8C(pCursor);
    }
    mpUtlCursor = (RPUtlLytBase*)pCursor;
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

extern "C" void fn_801A21A4(RPSysSystemWinMgr* pWinMgr, s32 channel);

extern "C" void fn_801A2D6C(RPSysSystemWinMgr* pWinMgr) {
    if (pWinMgr->mTimer == 0) {
        pWinMgr->mpLayout->unbindAnmObj(pWinMgr->mUnkAnmObj[1]);
        RPSysLytAnmObj* anm = pWinMgr->mUnkAnmObj[1];
        anm->mFrameCtrl.mFrame = (f32)anm->mFrameCtrl.mStartFrame;
        anm->mFrameCtrl.mFlags = 0;
        anm = pWinMgr->mUnkAnmObj[1];
        anm->mFrameCtrl.mPlayMode = RPSysFrameCtrl::EPlayMode_OneTime;
        anm = pWinMgr->mUnkAnmObj[1];
        anm->mFrameCtrl.mFrame = (f32)anm->mFrameCtrl.mStartFrame;
        anm->mFrameCtrl.mFlags = 0;
        anm->mFrameCtrl.mIsEnabled = 1;
        RPSysLayout::bindAnmObjToPane(pWinMgr->mUnkAnmObj[1], pWinMgr->mpUnk48,
                                      true);
        anm = pWinMgr->mUnkAnmObj[1];
        pWinMgr->mTimer =
            anm->mFrameCtrl.mEndFrame - anm->mFrameCtrl.mStartFrame;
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

extern "C" void fn_801C9778(void* pCursor, u8 flag);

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

extern "C" void fn_801A4014(RPSysSystemWinMgr* pWinMgr, s32 value) {
    pWinMgr->mUnk98 = value;
    if (pWinMgr->mUnk96 == 0x378) {
        pWinMgr->mpUnk68->SetVisible(value == 0);
    } else {
        pWinMgr->mpUnk70->SetVisible(value == 0);
    }
    if (pWinMgr->mUnk96 == 0x378) {
        pWinMgr->mpUnk6C->SetVisible(pWinMgr->mUnk98 == 1);
    } else {
        pWinMgr->mpUnk74->SetVisible(pWinMgr->mUnk98 == 1);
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

extern "C" void fn_801A2738(RPSysSystemWinMgr* pWinMgr) {
    for (u8 i = 0; i < 2; i++) {
        RPSysSystemWinMgr::Window& rWindow = pWinMgr->mWindow[i];
        bool isSelected = (i == pWinMgr->mUnkB0);
        rWindow.mUnk19 = isSelected ? 1 : 0;

        RPSysLytAnmObj* pAnmObj = rWindow.mAnmObj[isSelected ? 1 : 0];
        pWinMgr->mpLayout->unbindAnmObj(pAnmObj);
        pAnmObj->mFrameCtrl.mFrame = (f32)pAnmObj->mFrameCtrl.mStartFrame;
        pAnmObj->mFrameCtrl.mFlags = 0;
        if (!isSelected) {
            pAnmObj->mFrameCtrl.mPlayMode = RPSysFrameCtrl::EPlayMode_OneTime;
            pAnmObj->play((s16)(pAnmObj->getFrameMax() - 1.0f));
        } else {
            pAnmObj->mFrameCtrl.mPlayMode = RPSysFrameCtrl::EPlayMode_Reset;
            pAnmObj->mFrameCtrl.mFrame = 0.0f;
        }
        pAnmObj->mFrameCtrl.mIsEnabled = 0;
        pWinMgr->mpLayout->bindAnmObjToPane(pAnmObj, rWindow.mpPane, true);
        rWindow.mUnk18 = isSelected ? 1 : 0;
    }
}

extern "C" void fn_801A2BB4(RPSysSystemWinMgr* pWinMgr) {
    if (pWinMgr->mTimer == 0) {
        pWinMgr->mUnkA8 = 0;
    }
    pWinMgr->mUnkA9 = 0;
    pWinMgr->mWindow[0].mUnk19 = 0;
    pWinMgr->mWindow[1].mUnk19 = 0;

    for (u8 i = 0; i < pWinMgr->mNumCursors; i++) {
        if (pWinMgr->mTimer == 0) {
            pWinMgr->mUnkA8 = (pWinMgr->mUnkA8 + fn_801A29AC(pWinMgr, i)) != 0;
        }
        pWinMgr->mUnkA9 = (pWinMgr->mUnkA9 + fn_801A28A8(pWinMgr, i)) != 0;
    }

    if (pWinMgr->mUnkA8 != 0) {
        pWinMgr->mUnkAA = 0;
        bool isFirst = true;
        for (u8 i = 0; i < pWinMgr->mNumCursors; i++) {
            u8 state = pWinMgr->mUnkAB[i];
            if (state != 2) {
                if (isFirst) {
                    isFirst = false;
                    pWinMgr->mUnkB0 = state;
                }
                pWinMgr->mWindow[state].mUnk19 = 1;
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

extern "C" void fn_801C9B40(void* pCursor, EGG::Archive* pArchive, EGG::Heap* pHeap);

extern "C" void fn_801A3AD8(RPSysSystemWinMgr* pWinMgr) {
    if (pWinMgr->mpResAccessor != NULL) {
        return;
    }
    EGG::Heap* pHeap = RPSysSystem::instance()->getResourceHeap();
    EGG::Archive* pStaticArchive = RPSysResourceManager::instance()->GetStaticLocalArchive();

    pWinMgr->mpResAccessor = RPSysLytResAccessor::create(pHeap);
    void* pBinary = RPSysResourceManager::GetFileFromArchive(
        pStaticArchive, "messageWindow.arc");
    pWinMgr->mpResAccessor->mountArchive(pBinary);

    pWinMgr->mpLayout = RPSysLayout::create(pHeap, pWinMgr->mpResAccessor,
                                            "systemWindow_00.brlyt");
    pWinMgr->mpPane = pWinMgr->mpLayout->findPane("N_center_00");
    pWinMgr->mpUnk68 = pWinMgr->mpLayout->findTextBox("T_message_02");
    pWinMgr->mpUnk6C = pWinMgr->mpLayout->findTextBox("T_message_00");
    pWinMgr->mpUnk70 = pWinMgr->mpLayout->findTextBox("T_message_03");
    pWinMgr->mpUnk74 = pWinMgr->mpLayout->findTextBox("T_message_01");

    static const char* const sChoicePaneNames[2] = {"N_choicesL_00", "N_choicesR_00"};
    static const char* const sChoiceBoundingNames[2] = {"B_choicesL_00", "B_choicesR_00"};
    static const char* const sChoiceTextNames[2] = {"T_choicesL_00", "T_choicesR_00"};
    static const char* const sButtonAnmNames[3] = {
        "systemWindow_00_activeButton_00.brlan",
        "systemWindow_00_activeButton_00.brlan",
        "systemWindow_00_pushButton_00.brlan",
    };
    static const char* const sUnkAnmNames[2] = {
        "systemWindow_00_inAButton_00.brlan",
        "systemWindow_00_blinkAButton_00.brlan",
    };

    for (u8 i = 0; i < 2; i++) {
        RPSysSystemWinMgr::Window& rWindow = pWinMgr->mWindow[i];
        rWindow.mpPane = pWinMgr->mpLayout->findPane(sChoicePaneNames[i]);
        rWindow.mpBounding = pWinMgr->mpLayout->findBounding(sChoiceBoundingNames[i]);
        rWindow.mpTextBox = pWinMgr->mpLayout->findTextBox(sChoiceTextNames[i]);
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
        RPSysSystemWinMgr::Window& rWindow = pWinMgr->mWindow[i];
        for (u8 j = 0; j < 3; j++) {
            rWindow.mAnmObj[j] = pWinMgr->mpLayout->createAnmObj(
                pHeap, pWinMgr->mpResAccessor, sButtonAnmNames[j]);
            rWindow.mAnmObj[j]->mFrameCtrl.mPlayMode = RPSysFrameCtrl::EPlayMode_OneTime;
            pWinMgr->mpLayout->bindAnmObjToPane(rWindow.mAnmObj[j], rWindow.mpPane, true);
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
    if (pMemory != NULL) {
        pWinMgr->mpMessage = new (pMemory) RPSysMessage(pMessageBinary, pHeap);
    }
    fn_801C9B40(pWinMgr->mpUtlCursor, pStaticArchive, pHeap);
}

// Plays one menu sound and, when it starts, sets the remote for the players in playerFlag.
static void playWindowSound(const char* pLabel, u32 playerFlag) {
    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
    u32 id = pMgr->changeNameToIdRP(pLabel);
    if (pMgr->startSound(pMgr->getWaveSoundHandle(), id)) {
        pMgr->setRemote(playerFlag);
    }
}

extern "C" void fn_801A21A4(RPSysSystemWinMgr* pWinMgr, s32 mode) {
    u32 playerFlag = 0;
    if (mode == 0) {
        playerFlag = 1;
    } else if (mode == 1) {
        playerFlag = 2;
    } else if (mode == 2) {
        playerFlag = 4;
    } else if (mode == 3) {
        playerFlag = 8;
    }

    pWinMgr->mState = 4;
    u8 soundIndex;
    if (pWinMgr->mUnk96 == 0) {
        pWinMgr->mUnkAnmObj[1]->mFrameCtrl.mPlayMode = RPSysFrameCtrl::EPlayMode_OneTime;
        soundIndex = pWinMgr->mUnkD4[0];
    } else {
        RPSysSystemWinMgr::Window& rWindow = pWinMgr->mWindow[pWinMgr->mUnkB0];
        if (rWindow.mUnk18 != 2) {
            RPSysLytAnmObj* pAnmObj = rWindow.mAnmObj[2];
            pWinMgr->mpLayout->unbindAnmObj(pAnmObj);
            pAnmObj->mFrameCtrl.mFrame = (f32)pAnmObj->mFrameCtrl.mStartFrame;
            pAnmObj->mFrameCtrl.mFlags = 0;
            pAnmObj->mFrameCtrl.mPlayMode = RPSysFrameCtrl::EPlayMode_OneTime;
            pAnmObj->mFrameCtrl.mFrame = (f32)pAnmObj->mFrameCtrl.mStartFrame;
            pAnmObj->mFrameCtrl.mFlags = 0;
            pAnmObj->mFrameCtrl.mIsEnabled = 1;
            pWinMgr->mpLayout->bindAnmObjToPane(pAnmObj, rWindow.mpPane, true);
            pWinMgr->mTimer = pAnmObj->mFrameCtrl.mEndFrame - pAnmObj->mFrameCtrl.mStartFrame;
            rWindow.mUnk18 = 1;
        }
        soundIndex = pWinMgr->mUnkD4[pWinMgr->mUnkB0];
    }

    if (soundIndex == 1) {
        playWindowSound("RP_COMMON_SE_KEY_BACK_01_CTSP", playerFlag);
        playWindowSound("RP_COMMON_SE_KEY_BACK_01_TVSP", playerFlag);
    } else if (soundIndex == 0) {
        playWindowSound("RP_COMMON_SE_KEY_A_04_CTSP", playerFlag);
        playWindowSound("RP_COMMON_SE_KEY_A_04_TVSP", playerFlag);
    }

    RPSysLytAnmObj* pAnmObj = pWinMgr->mWindow[pWinMgr->mUnkB0].mAnmObj[2];
    pWinMgr->mFrameNum = pAnmObj->mFrameCtrl.mEndFrame - pAnmObj->mFrameCtrl.mStartFrame;
}

void RPSysSystemWinMgr::setSystemWindow(E_WINDOW_TYPE type, u32 group,
                                        RPSysMessage* pMessage, int argc, ...) {
    va_list args;
    va_start(args, argc);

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
        RPSndAudioMgr::instance()->startSystemSe("RP_COMMON_SE_MESS_20");
        mpLayout->changeFontColor(mpUnk68, 0);
        mpLayout->changeFontColor(mpUnk6C, 0);
        mpLayout->changeFontColor(mpUnk70, 0);
        mpLayout->changeFontColor(mpUnk74, 0);
        break;
    case E_WINDOW_TYPE_ERROR:
        RPSndAudioMgr::instance()->startSystemSe("RP_COMMON_SE_MESS_10");
        mpLayout->changeFontColor(mpUnk68, 1);
        mpLayout->changeFontColor(mpUnk6C, 1);
        mpLayout->changeFontColor(mpUnk70, 1);
        mpLayout->changeFontColor(mpUnk74, 1);
        break;
    }

    if (pMessage == NULL) {
        pMessage = mpMessage;
    }
    fn_801C9778(mpUtlCursor, 0);

    switch (pMessage->GetAttribute(group, 0)) {
    case 0x3E7:
        mpUnk70->setMessage(pMessage, group, 0, argc, args);
        mpUnk74->setMessage(pMessage, group, 0, argc, args);
        mUnk96 = 0x3E7;
        mWindow[0].mpTextBox->setMessage(mpMessage, 0x2BC, 0, 0);
        mWindow[1].mpTextBox->setMessage(mpMessage, 0x2BD, 0, 0);
        break;
    case 0x3E6:
        mpUnk70->setMessage(pMessage, group, 0, argc, args);
        mpUnk74->setMessage(pMessage, group, 0, argc, args);
        mUnk96 = 0x3E6;
        mWindow[0].mpTextBox->setMessage(mpMessage, 0x2BD, 0, 0);
        mWindow[1].mpTextBox->setMessage(mpMessage, 0x2BC, 0, 0);
        break;
    case 0:
        mpUnk70->setMessage(pMessage, group, 0, argc, args);
        mpUnk74->setMessage(pMessage, group, 0, argc, args);
        mUnk96 = 0;
        mWindow[0].mpTextBox->setMessage(mpMessage, group, 1, 0);
        mWindow[1].mpTextBox->setMessage(mpMessage, group, 2, 0);
        break;
    case 2:
        mpUnk70->setMessage(pMessage, group, 0, argc, args);
        mpUnk74->setMessage(pMessage, group, 0, argc, args);
        mUnk96 = 2;
        mWindow[0].mpTextBox->setMessage(mpMessage, group, 1, 0);
        mWindow[1].mpTextBox->setMessage(mpMessage, group, 2, 0);
        break;
    case 0x378:
        mpUnk68->setMessage(pMessage, group, 0, argc, args);
        mpUnk6C->setMessage(pMessage, group, 0, argc, args);
        mpUnk70->setText(L"", 0);
        mpUnk74->setText(L"", 0);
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
        mpUnk68->SetVisible(false);
        mpUnk6C->SetVisible(false);
        mpUnk70->SetVisible(mUnk98 == 0);
        mpUnk74->SetVisible(mUnk98 == 1);
        mWindow[0].mpPane->SetVisible(true);
        mWindow[1].mpPane->SetVisible(true);
        mpUnk48->SetVisible(false);
        break;
    case 0:
        mpUnk68->SetVisible(false);
        mpUnk6C->SetVisible(false);
        mpUnk70->SetVisible(mUnk98 == 0);
        mpUnk74->SetVisible(mUnk98 == 1);
        mWindow[0].mpPane->SetVisible(false);
        mWindow[1].mpPane->SetVisible(false);
        mpUnk48->SetVisible(true);
        break;
    case 0x378:
        mpUnk68->SetVisible(mUnk98 == 0);
        mpUnk6C->SetVisible(mUnk98 == 1);
        mpUnk70->SetVisible(false);
        mpUnk74->SetVisible(false);
        mWindow[0].mpPane->SetVisible(false);
        mWindow[1].mpPane->SetVisible(false);
        mpUnk48->SetVisible(false);
        break;
    }

    fn_801A3D64(this);

    mFrameNum = mpUnk78->mFrameCtrl.mEndFrame -
                mpUnk78->mFrameCtrl.mStartFrame;
    mpLayout->unbindAnmObj(mpUnk78);
    mpUnk78->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    mpUnk78->mFrameCtrl.restart();
    RPSysLayout::bindAnmObjToPane(mpUnk78, mpPane, true);
    mState = 1;

    for (u8 i = 0; i < 2; i++) {
        Window& rWindow = mWindow[i];
        rWindow.mUnk19 = 0;
        if (rWindow.mUnk18 != 0) {
            RPSysLytAnmObj* pAnmObj = rWindow.mAnmObj[0];
            mpLayout->unbindAnmObj(pAnmObj);
            pAnmObj->mFrameCtrl.reset();
            pAnmObj->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
            pAnmObj->play((s16)(pAnmObj->getFrameMax() - 1.0f));
            RPSysLayout::bindAnmObjToPane(pAnmObj, rWindow.mpPane, true);
            mTimer =
                pAnmObj->mFrameCtrl.mEndFrame - pAnmObj->mFrameCtrl.mStartFrame;
            rWindow.mUnk18 = 0;
        }
    }
}

// Per-frame update of the window manager, driven by mState.
// TODO(fork): the case bodies are reconstructed from the calls the asm makes
// (animation bind/unbind, cursor checks, fn_801C9778 on the cursor); the exact
// branch conditions on mUnk96 and the window index are not verified.
extern "C" void fn_801A2EFC(RPSysSystemWinMgr* pWinMgr) {
    if (pWinMgr->mState == 0 || pWinMgr->mpResAccessor == NULL) {
        return;
    }

    switch (pWinMgr->mState) {
    case 1:
        fn_801A2BB4(pWinMgr);
        fn_801A2AE0(pWinMgr);
        if (pWinMgr->mTimer == 0) {
            pWinMgr->mState = 2;
        }
        break;
    case 2:
        fn_801A2D6C(pWinMgr);
        fn_801A3F08(pWinMgr);
        fn_801A2738(pWinMgr);
        break;
    case 3:
        fn_801A3E0C(pWinMgr);
        fn_801A2BB4(pWinMgr);
        break;
    case 4:
        fn_801A2AE0(pWinMgr);
        fn_801A2738(pWinMgr);
        break;
    case 5:
        fn_801C9778(pWinMgr->mpUtlCursor, 0);
        break;
    default:
        break;
    }

    pWinMgr->mpLayout->calc();
}
