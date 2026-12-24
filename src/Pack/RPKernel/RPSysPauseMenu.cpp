#include <Pack/RPKernel.h>
#include <Pack/RPAudio.h>
#include <Pack/RPSystem.h>

extern const char lbl_80383078[];

/**
 * @brief Drawable view of the frame cursor
 *
 * @details RPUtlLytFrameCursor is not defined yet; draw() is its fourth
 * virtual function (vtable offset 0x14 in this build).
 */
class RPUtlLytFrameCursorDrawable {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void draw();
};

extern "C" void* fn_801C9C8C(void* pObj);
extern "C" void fn_801C9B40(void* pCursor, EGG::Archive* pArchive, EGG::Heap* pHeap);

extern "C" void fn_801C8A08(void* pCursor, RPSysLytBounding* pBounding);
extern "C" void fn_801C9778(void* pCursor, u8 flag);

static const char* sOffAnmNames[3] = {
    lbl_80383078 + 0x0,
    lbl_80383078 + 0x0,
    lbl_80383078 + 0x18,
};

static const char* sAnmObjNames[3] = {
    lbl_80383078 + 0x2F,
    lbl_80383078 + 0x2F,
    lbl_80383078 + 0x18,
};

static const char* sPaneNames[3] = {
    lbl_80383078 + 0x48,
    lbl_80383078 + 0x56,
    lbl_80383078 + 0x64,
};

static const char* sBoundingNames[3] = {
    lbl_80383078 + 0x72,
    lbl_80383078 + 0x80,
    lbl_80383078 + 0x8E,
};

static const char* sTextBoxNames[3] = {
    lbl_80383078 + 0x9C,
    lbl_80383078 + 0xAA,
    lbl_80383078 + 0xB8,
};

static const u32 sMsgParams[3][2] = {
    {0x2EE, 0},
    {0x2EF, 0},
    {0x2F0, 0},
};

extern "C" void fn_801A1DAC(RPSysPauseMenu* pMenu) {
    if (pMenu->mUNK_0x00 != NULL) {
        return;
    }

    EGG::Heap* pHeap = RPSysSystem::instance()->getResourceHeap();

    pMenu->mUNK_0x00 = RPSysLytResAccessor::create(pHeap);
    EGG::Archive* pArchive =
        RPSysResourceManager::instance()->GetStaticLocalArchive();
    void* pBinary = RPSysResourceManager::GetFileFromArchive(
        pArchive, lbl_80383078 + 0x1B7);
    pMenu->mUNK_0x00->mountArchive(pBinary);

    pMenu->mLayout = RPSysLayout::create(pHeap, pMenu->mUNK_0x00,
                                         lbl_80383078 + 0x1C1);
    pMenu->mUNK_0x14 = pMenu->mLayout->findPane(lbl_80383078 + 0x1D0);
    pMenu->mUNK_0x18 = pMenu->mLayout->findPane(lbl_80383078 + 0x1DC);

    const char** ppNull = sPaneNames;
    const char** ppBound = sBoundingNames;
    const char** ppText = sTextBoxNames;
    int nullIndex = 0;
    for (int i = 0; i < 3; i++, nullIndex++) {
        pMenu->mAnm[i].mPane = pMenu->mLayout->findPane(ppNull[nullIndex]);
        pMenu->mAnm[i].mBounding = RPSysLayout::castToBounding(
            pMenu->mLayout->findPane(ppBound[i]));
        pMenu->mAnm[i].mTextBox = pMenu->mLayout->findTextBox(ppText[i]);
    }

    pMenu->mUNK_0x08 = pMenu->mLayout->createAnmObj(
        pHeap, pMenu->mUNK_0x00, lbl_80383078 + 0x1E4);
    pMenu->mUNK_0x0C = pMenu->mLayout->createAnmObj(
        pHeap, pMenu->mUNK_0x00, lbl_80383078 + 0x1F9);
    pMenu->mUNK_0x0C->mFrameCtrl.mPlayMode = RPSysFrameCtrl::EPlayMode_OneTime;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            pMenu->mAnm[i].mAnmObj[j] = pMenu->mLayout->createAnmObj(
                pHeap, pMenu->mUNK_0x00, sAnmObjNames[j]);
            pMenu->mAnm[i].mAnmObj[j]->mFrameCtrl.mPlayMode =
                RPSysFrameCtrl::EPlayMode_OneTime;
        }
    }

    const void* pMessageBinary = RPSysResourceManager::GetMessageResource(
        lbl_80383078 + 0x20F);
    RPSysMessage* pMessage = new (pHeap) RPSysMessage(pMessageBinary, pHeap);

    int messageIndex = 0;
    for (int buttonIndex = 0; buttonIndex < 3;
         buttonIndex++, messageIndex++) {
        pMenu->mAnm[buttonIndex].mTextBox->setMessage(
            pMessage, sMsgParams[messageIndex][0], sMsgParams[messageIndex][1],
            0);
    }

    fn_801C9B40(pMenu->mUtlCursor, pArchive, pHeap);
}

extern "C" void* fn_801A0BE0(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

// TODO(fork): 98.1132% registers: instruction stream matches; the zero/one constants and loop registers are permuted (r28/r29).
extern "C" void fn_801A1A5C(RPSysPauseMenu* pMenu) {
    pMenu->mUNK_0x79 = 0;
    pMenu->mUNK_0x7B = 0;
    pMenu->mUNK_0x7C = 1;
    pMenu->mUNK_0x84 = 0;
    pMenu->mAnm[0].mUNK_0x00 = 0;
    pMenu->mAnm[0].mUNK_0x01 = 0;
    pMenu->mAnm[1].mUNK_0x00 = 0;
    pMenu->mAnm[1].mUNK_0x01 = 0;
    pMenu->mAnm[2].mUNK_0x00 = 0;
    pMenu->mAnm[2].mUNK_0x01 = 0;
    pMenu->mUNK_0x7D = 0;
    pMenu->mUNK_0x7E = 0;
    pMenu->mUNK_0x7F = 0;
    pMenu->mUNK_0x74 = 1;
    pMenu->mUNK_0x10 = pMenu->mUNK_0x08->getFrameCtrl().mEndFrame -
                       pMenu->mUNK_0x08->getFrameCtrl().mStartFrame;
    pMenu->mLayout->unbindAnmObj(pMenu->mUNK_0x08);
    pMenu->mUNK_0x08->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pMenu->mUNK_0x08->mFrameCtrl.restart();
    RPSysLayout::bindAnmObjToPane(pMenu->mUNK_0x08, pMenu->mUNK_0x14, true);

    if (RP_GET_INSTANCE(RPSysProjectLocal)->getPack() ==
        RPSysSceneCreator::EPackID_SportsPack) {
        pMenu->mUNK_0x18->SetVisible(true);
    } else if (RP_GET_INSTANCE(RPSysProjectLocal)->getPack() ==
               RPSysSceneCreator::EPackID_PartyPack) {
        pMenu->mUNK_0x18->SetVisible(false);
    }

    pMenu->mUNK_0x78 = true;
    reinterpret_cast<RPUtlLytFrameCursorDrawable*>(pMenu->mUtlCursor)->vfunc1();

    for (u8 i = 0; i < 3; i++) {
        RPSysPauseMenu::Anm& rAnm = pMenu->mAnm[i];
        rAnm.mUNK_0x00 = 0;
        rAnm.mUNK_0x01 = 0;
        pMenu->mLayout->unbindAnmObj(rAnm.mAnmObj[0]);
        rAnm.mAnmObj[0]->mFrameCtrl.reset();
        rAnm.mAnmObj[0]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
        rAnm.mAnmObj[0]->mFrameCtrl.restart();
        RPSysLayout::bindAnmObjToPane(rAnm.mAnmObj[0], rAnm.mPane, true);
    }

    fn_801C9778(pMenu->mUtlCursor, 0);

    pMenu->mUNK_0x7A = pMenu->mUNK_0x79;
    if (pMenu->mUNK_0x84 == 0) {
        EGG::Vector2f pos = RPSysCursorDrawMgr::instance()->getPlayerCursorPos(
            (RPSysCursorDrawMgr::EPlayer)pMenu->mUNK_0x80);
        bool found = false;
        for (u8 i = 0; i < 3; i++) {
            if (pMenu->mLayout->isInsideBounding(pMenu->mAnm[i].mBounding,
                                                 pos)) {
                pMenu->mUNK_0x7D = i;
                found = true;
                break;
            }
        }
        pMenu->mUNK_0x79 = found;
    } else {
        pMenu->mUNK_0x79 = pMenu->mUNK_0x7A;
    }

    bool pressed;
    if ((RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->getCursorHold() &
         (EGG::cCORE_BUTTON_UP | EGG::cCORE_FSSTICK_UP)) != 0) {
        pressed = true;
        pMenu->mUNK_0x7E = (pMenu->mUNK_0x7F + 2) % 3;
    } else if ((RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->getCursorHold() &
                (EGG::cCORE_BUTTON_DOWN | EGG::cCORE_FSSTICK_DOWN)) != 0) {
        pressed = true;
        pMenu->mUNK_0x7E = (pMenu->mUNK_0x7F + 4) % 3;
    } else if ((RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->getCursorHold() &
                (EGG::cCORE_BUTTON_LEFT | EGG::cCORE_FSSTICK_LEFT)) != 0) {
        pressed = true;
    } else {
        pressed = (RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->getCursorHold() &
                   (EGG::cCORE_BUTTON_RIGHT | EGG::cCORE_FSSTICK_RIGHT)) != 0;
    }
    pMenu->mUNK_0x7B = pressed;
}

// TODO(fork): 88.056% registers: instruction stream matches; ours allocates an extra callee-saved r28 for the hover loop in case 1, shifting the allocation.
extern "C" u8 fn_801A16BC(RPSysPauseMenu* pMenu) {
    if (pMenu->mUNK_0x78 != 0) {
        pMenu->mUNK_0x78 = false;
        RPSysCursorDrawMgr::instance()->startDpdCheck();
        RPSysCursorDrawMgr::instance()->createPlayerCursor(
            (RPSysCursorDrawMgr::EPlayer)pMenu->mUNK_0x80);
    }

    s32 result = 3;

    if (pMenu->mUNK_0x84 > 0) {
        --pMenu->mUNK_0x84;
    }

    switch (pMenu->mUNK_0x74) {
    case 1:
        if (pMenu->mUNK_0x10 != 0) {
            --pMenu->mUNK_0x10;
            break;
        }
        {
            pMenu->mUNK_0x74 = 2;
            pMenu->mUNK_0x7A = pMenu->mUNK_0x79;
            if (pMenu->mUNK_0x84 == 0) {
                EGG::Vector2f pos =
                    RPSysCursorDrawMgr::instance()->getPlayerCursorPos(
                        (RPSysCursorDrawMgr::EPlayer)pMenu->mUNK_0x80);
                u8 i = 0;
                u8 found = 0;
                for (; i < 3; i++) {
                    if (pMenu->mLayout->isInsideBounding(
                            pMenu->mAnm[i].mBounding, pos)) {
                        pMenu->mUNK_0x7D = i;
                        found = 1;
                        break;
                    }
                }
                pMenu->mUNK_0x79 = found;
            } else {
                pMenu->mUNK_0x79 = pMenu->mUNK_0x7A;
            }

            bool pressed;
            if ((RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->getCursorHold() &
                 (EGG::cCORE_BUTTON_UP | EGG::cCORE_FSSTICK_UP)) != 0) {
                pressed = true;
                pMenu->mUNK_0x7E = (pMenu->mUNK_0x7F + 2) % 3;
            } else if ((RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->getCursorHold() &
                        (EGG::cCORE_BUTTON_DOWN |
                         EGG::cCORE_FSSTICK_DOWN)) != 0) {
                pressed = true;
                pMenu->mUNK_0x7E = (pMenu->mUNK_0x7F + 4) % 3;
            } else if ((RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->getCursorHold() &
                        (EGG::cCORE_BUTTON_LEFT |
                         EGG::cCORE_FSSTICK_LEFT)) != 0) {
                pressed = true;
            } else {
                pressed =
                    (RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->getCursorHold() &
                     (EGG::cCORE_BUTTON_RIGHT |
                      EGG::cCORE_FSSTICK_RIGHT)) != 0;
            }
            pMenu->mUNK_0x7B = pressed;

            fn_801A0E30(pMenu);
            fn_801C9778(pMenu->mUtlCursor, pMenu->mUNK_0x7C);
        }
        break;
    case 2:
        fn_801A1130(pMenu);
        break;
    case 4:
        if (pMenu->mUNK_0x10 != 0) {
            --pMenu->mUNK_0x10;
            break;
        }
        {
            pMenu->mUNK_0x74 = 8;
            RPSysCursorDrawMgr::instance()->setPlayerCursorOutOfScreen(
                (RPSysCursorDrawMgr::EPlayer)pMenu->mUNK_0x80);
            RPSysCursorDrawMgr::instance()->finishDpdCheck();
            if (pMenu->mUNK_0x7F == 0 ||
                RP_GET_INSTANCE(RPSysProjectLocal)->getPack() !=
                    RPSysSceneCreator::EPackID_SportsPack) {
                pMenu->mLayout->unbindAnmObj(pMenu->mUNK_0x0C);
                pMenu->mUNK_0x0C->setPlayMode(
                    RPSysFrameCtrl::EPlayMode_OneTime);
                pMenu->mUNK_0x0C->mFrameCtrl.restart();
                RPSysLayout::bindAnmObjToPane(pMenu->mUNK_0x0C,
                                              pMenu->mUNK_0x14, true);
                pMenu->mUNK_0x10 = pMenu->mUNK_0x0C->getFrameCtrl().mEndFrame -
                                   pMenu->mUNK_0x0C->getFrameCtrl().mStartFrame;
            } else {
                pMenu->mUNK_0x10 = pMenu->mUNK_0x0C->getFrameCtrl().mEndFrame -
                                   pMenu->mUNK_0x0C->getFrameCtrl().mStartFrame;
            }
            fn_801A0CE0(pMenu);
        }
        break;
    case 8:
        if (pMenu->mUNK_0x10 == 0) {
            pMenu->mUNK_0x10 = -1;
            result = pMenu->mUNK_0x7F;
        } else if (pMenu->mUNK_0x10 < 0) {
            result = pMenu->mUNK_0x7F;
        } else {
            --pMenu->mUNK_0x10;
        }
        break;
    }

    pMenu->mLayout->calc();
    fn_801C8A08(pMenu->mUtlCursor, pMenu->mAnm[pMenu->mUNK_0x7F].mBounding);
    reinterpret_cast<RPUtlLytFrameCursorDrawable*>(pMenu->mUtlCursor)->vfunc2();
    return result;
}

void RPSysPauseMenu::draw() {
    if (!mUNK_0x78) {
        mLayout->draw();
        reinterpret_cast<RPUtlLytFrameCursorDrawable*>(mUtlCursor)->draw();
    }
}

// TODO(fork): 98.0448% registers: same instruction stream; retail re-materializes the hover-loop found flag in r0 (we hold it in r29) and keeps the anm object in r29 across getFrameMax (we reload it).
extern "C" void fn_801A1130(RPSysPauseMenu* pMenu) {
    pMenu->mUNK_0x7A = pMenu->mUNK_0x79;
    if (pMenu->mUNK_0x84 == 0) {
        EGG::Vector2f pos = RPSysCursorDrawMgr::instance()->getPlayerCursorPos(
            (RPSysCursorDrawMgr::EPlayer)pMenu->mUNK_0x80);
        u8 i = 0;
        bool found = false;
        for (; i < 3; i++) {
            if (pMenu->mLayout->isInsideBounding(pMenu->mAnm[i].mBounding,
                                                 pos)) {
                pMenu->mUNK_0x7D = i;
                found = true;
                break;
            }
        }
        pMenu->mUNK_0x79 = found;
    } else {
        pMenu->mUNK_0x79 = pMenu->mUNK_0x7A;
    }

    bool pressed;
    if ((RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->getCursorHold() &
         (EGG::cCORE_BUTTON_UP | EGG::cCORE_FSSTICK_UP)) != 0) {
        pressed = true;
        pMenu->mUNK_0x7E = (pMenu->mUNK_0x7F + 2) % 3;
    } else if ((RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->getCursorHold() &
                (EGG::cCORE_BUTTON_DOWN | EGG::cCORE_FSSTICK_DOWN)) != 0) {
        pressed = true;
        pMenu->mUNK_0x7E = (pMenu->mUNK_0x7F + 4) % 3;
    } else if ((RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->getCursorHold() &
                (EGG::cCORE_BUTTON_LEFT | EGG::cCORE_FSSTICK_LEFT)) != 0) {
        pressed = true;
    } else {
        pressed = (RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->getCursorHold() &
                   (EGG::cCORE_BUTTON_RIGHT | EGG::cCORE_FSSTICK_RIGHT)) != 0;
    }
    pMenu->mUNK_0x7B = pressed;

    fn_801A0E30(pMenu);

    if (RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->downTrigger(EGG::cCORE_BUTTON_A) &&
        !RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->downTrigger(
            EGG::cCORE_BUTTON_PLUS)) {
        if (pMenu->mUNK_0x79 != 0 || pMenu->mUNK_0x7C != 0) {
            pMenu->mUNK_0x74 = 4;
            RPSysPauseMenu::Anm& rAnm = pMenu->mAnm[pMenu->mUNK_0x7F];
            pMenu->mLayout->unbindAnmObj(rAnm.mAnmObj[2]);
            rAnm.mAnmObj[2]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
            rAnm.mAnmObj[2]->mFrameCtrl.restart();
            RPSysLayout::bindAnmObjToPane(rAnm.mAnmObj[2], rAnm.mPane, true);
            pMenu->mUNK_0x84 = rAnm.mAnmObj[2]->getFrameCtrl().mEndFrame -
                               rAnm.mAnmObj[2]->getFrameCtrl().mStartFrame;
            u8 idx = pMenu->mUNK_0x80;
            switch (pMenu->mUNK_0x7F) {
            case 0:
                RP_GET_INSTANCE(RPSndAudioMgr)->startPauseSe(
                    lbl_80383078 + 0xC6, lbl_80383078 + 0xE9, false,
                    idx);
                break;
            case 1:
                RP_GET_INSTANCE(RPSndAudioMgr)->startPauseSe(
                    lbl_80383078 + 0x10C, lbl_80383078 + 0x12F, false,
                    idx);
                RP_GET_INSTANCE(RPSndAudioMgr)->stopAllSoundOnPauseOff();
                break;
            case 2:
                RP_GET_INSTANCE(RPSndAudioMgr)->startPauseSe(
                    lbl_80383078 + 0x152, lbl_80383078 + 0x175, false,
                    idx);
                RP_GET_INSTANCE(RPSndAudioMgr)->stopAllSoundOnPauseOff();
                break;
            }
            pMenu->mUNK_0x7C = 0;
            pMenu->mUNK_0x10 =
                pMenu->mAnm[pMenu->mUNK_0x7F].mAnmObj[2]->getFrameCtrl().mEndFrame -
                pMenu->mAnm[pMenu->mUNK_0x7F].mAnmObj[2]->getFrameCtrl().mStartFrame;
        }
    }

    if (RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->downTrigger(
            EGG::cCORE_BUTTON_PLUS)) {
        if (pMenu->mUNK_0x7F != 0) {
            RPSysPauseMenu::Anm& rAnm = pMenu->mAnm[pMenu->mUNK_0x7F];
            pMenu->mLayout->unbindAnmObj(rAnm.mAnmObj[0]);
            rAnm.mAnmObj[0]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
            rAnm.mAnmObj[0]->play(
                (s16)(rAnm.mAnmObj[0]->getFrameMax() - 1.0f));
            RPSysLayout::bindAnmObjToPane(rAnm.mAnmObj[0], rAnm.mPane, true);
            pMenu->mUNK_0x84 = rAnm.mAnmObj[0]->getFrameCtrl().mEndFrame -
                               rAnm.mAnmObj[0]->getFrameCtrl().mStartFrame;
            pMenu->mUNK_0x7F = 0;
        }
        pMenu->mUNK_0x74 = 4;
        {
            RPSysPauseMenu::Anm& rAnm = pMenu->mAnm[pMenu->mUNK_0x7F];
            pMenu->mLayout->unbindAnmObj(rAnm.mAnmObj[2]);
            rAnm.mAnmObj[2]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
            rAnm.mAnmObj[2]->mFrameCtrl.restart();
            RPSysLayout::bindAnmObjToPane(rAnm.mAnmObj[2], rAnm.mPane, true);
            pMenu->mUNK_0x84 = rAnm.mAnmObj[2]->getFrameCtrl().mEndFrame -
                               rAnm.mAnmObj[2]->getFrameCtrl().mStartFrame;
        }
        u8 idx = pMenu->mUNK_0x80;
        switch (pMenu->mUNK_0x7F) {
        case 0:
            RP_GET_INSTANCE(RPSndAudioMgr)->startPauseSe(
                lbl_80383078 + 0xC6, lbl_80383078 + 0xE9, false,
                idx);
            break;
        case 1:
            RP_GET_INSTANCE(RPSndAudioMgr)->startPauseSe(
                lbl_80383078 + 0x10C, lbl_80383078 + 0x12F, false,
                idx);
            RP_GET_INSTANCE(RPSndAudioMgr)->stopAllSoundOnPauseOff();
            break;
        case 2:
            RP_GET_INSTANCE(RPSndAudioMgr)->startPauseSe(
                lbl_80383078 + 0x152, lbl_80383078 + 0x175, false,
                idx);
            RP_GET_INSTANCE(RPSndAudioMgr)->stopAllSoundOnPauseOff();
            break;
        }
        pMenu->mUNK_0x7C = 0;
        pMenu->mUNK_0x10 =
            pMenu->mAnm[pMenu->mUNK_0x7F].mAnmObj[2]->getFrameCtrl().mEndFrame -
            pMenu->mAnm[pMenu->mUNK_0x7F].mAnmObj[2]->getFrameCtrl().mStartFrame;
    }

    fn_801C8A08(pMenu->mUtlCursor, pMenu->mAnm[pMenu->mUNK_0x7F].mBounding);
    fn_801C9778(pMenu->mUtlCursor, pMenu->mUNK_0x7C);
}

// TODO(fork): 97.89% registers, layout: the animation loop keeps the Anm
// reference in r25 and recomputes the row base and cur offset into extra
// registers, while retail keeps the reference in r23 and the offset in r24.
extern "C" void fn_801A0E30(RPSysPauseMenu* pMenu) {
    pMenu->mAnm[0].mUNK_0x00 = 0;
    pMenu->mAnm[1].mUNK_0x00 = 0;
    pMenu->mAnm[2].mUNK_0x00 = 0;

    if (pMenu->mUNK_0x79 != 0) {
        pMenu->mUNK_0x7F = pMenu->mUNK_0x7D;
        pMenu->mAnm[pMenu->mUNK_0x7F].mUNK_0x00 = 1;
        if (pMenu->mAnm[pMenu->mUNK_0x7F].mUNK_0x01 != 1) {
            RP_GET_CORE_CTRL(pMenu->mUNK_0x80)
                ->rumble(RPSysCoreController::ERumblePattern_Cursor);
            const char* pName = lbl_80383078 + 0x198;
            RP_GET_INSTANCE(RPSndAudioMgr)->startSystemSe(pName);
        }
        pMenu->mUNK_0x7C = 0;
    } else if (pMenu->mUNK_0x7B != 0) {
        if (pMenu->mUNK_0x7C != 0) {
            if (pMenu->mUNK_0x7F != pMenu->mUNK_0x7E) {
                pMenu->mUNK_0x7F = pMenu->mUNK_0x7E;
                const char* pName = lbl_80383078 + 0x198;
                RP_GET_INSTANCE(RPSndAudioMgr)->startSystemSe(pName);
            }
        } else {
            pMenu->mUNK_0x7C = 1;
            const char* pName = lbl_80383078 + 0x198;
            RP_GET_INSTANCE(RPSndAudioMgr)->startSystemSe(pName);
        }
    }

    if (pMenu->mUNK_0x7C != 0) {
        pMenu->mAnm[pMenu->mUNK_0x7F].mUNK_0x00 = 1;
    }

    for (u8 i = 0; i < 3; i++) {
        u8 cur = pMenu->mAnm[i].mUNK_0x00;
        if (pMenu->mAnm[i].mUNK_0x01 != cur) {
            RPSysLytAnmObj*& rAnmObj = pMenu->mAnm[i].mAnmObj[cur];
            pMenu->mLayout->unbindAnmObj(rAnmObj);
            if (cur == 0) {
                rAnmObj->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
                RPSysLytAnmObj* pAnmObj = rAnmObj;
                pAnmObj->play((s16)(pAnmObj->getFrameMax() - 1.0f));
            } else {
                rAnmObj->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
                rAnmObj->mFrameCtrl.restart();
            }
            RPSysLayout::bindAnmObjToPane(pMenu->mAnm[i].mAnmObj[cur],
                                          pMenu->mAnm[i].mPane, true);
            pMenu->mUNK_0x84 =
                pMenu->mAnm[i].mAnmObj[cur]->getFrameCtrl().mEndFrame -
                pMenu->mAnm[i].mAnmObj[cur]->getFrameCtrl().mStartFrame;
        }
        pMenu->mAnm[i].mUNK_0x01 = pMenu->mAnm[i].mUNK_0x00;
    }
}

// TODO(fork): 98.8095% registers: all 84 instructions agree but the byte flag, the
// index and the row address take r23/r24/r25 in a different order than retail (byte in r25).
extern "C" void fn_801A0CE0(RPSysPauseMenu* pMenu) {
    for (u8 i = 0; i < 3; i++) {
        u8 isCurrent = (i == pMenu->mUNK_0x7F);
        pMenu->mAnm[i].mUNK_0x00 = isCurrent;

        pMenu->mLayout->unbindAnmObj(pMenu->mAnm[i].mAnmObj[isCurrent]);
        pMenu->mAnm[i].mAnmObj[isCurrent]->mFrameCtrl.reset();

        if (isCurrent == true) {
            pMenu->mAnm[i].mAnmObj[isCurrent]->setPlayMode(
                RPSysFrameCtrl::EPlayMode_OneTime);
            RPSysLytAnmObj* pAnmObj = pMenu->mAnm[i].mAnmObj[isCurrent];
            pAnmObj->play((s16)(pAnmObj->getFrameMax() - 1.0f));
            pMenu->mAnm[i].mAnmObj[isCurrent]->stop();
        } else {
            pMenu->mAnm[i].mAnmObj[isCurrent]->setPlayMode(
                RPSysFrameCtrl::EPlayMode_Reset);
            pMenu->mAnm[i].mAnmObj[isCurrent]->setFrame(0.0f);
            pMenu->mAnm[i].mAnmObj[isCurrent]->stop();
        }

        RPSysLayout::bindAnmObjToPane(pMenu->mAnm[i].mAnmObj[isCurrent],
                                      pMenu->mAnm[i].mPane, true);
    }
}

RPSysPauseMenu::RPSysPauseMenu() {
    mUNK_0x74 = 0;
    mUNK_0x00 = 0;
    mLayout = NULL;
    mUNK_0x14 = NULL;

    for (u8 i = 0; i < 3; i++) {
        mAnm[i].mPane = NULL;
        mAnm[i].mBounding = NULL;
        mAnm[i].mTextBox = NULL;

        for (u8 j = 0; j < 3; j++) {
            mAnm[i].mAnmObj[j] = NULL;
        }
    }

    void* pCursor = ::operator new(0x258);
    if (pCursor != NULL) {
        pCursor = fn_801C9C8C(pCursor);
    }
    mUtlCursor = pCursor;
}

RPSysPauseMenu::~RPSysPauseMenu() {}
