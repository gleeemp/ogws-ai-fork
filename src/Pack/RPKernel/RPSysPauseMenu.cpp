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

static inline void PlayPauseLastFrame(RPSysLytAnmObj* pAnmObj) {
    pAnmObj->play((s16)(pAnmObj->getFrameMax() - 1.0f));
}

static inline void StartPauseHighlightAnm(RPSysLayout* pLayout,
                                         RPSysLytAnmObj*& rAnmObj, u8 on) {
    pLayout->unbindAnmObj(rAnmObj);

    if (on == 0) {
        rAnmObj->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
        PlayPauseLastFrame(rAnmObj);
    } else {
        rAnmObj->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
        rAnmObj->mFrameCtrl.restart();
    }
}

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

/**
 * @brief Tests which button the pointer is on
 */
inline bool RPSysPauseMenu::isPointing() {
    EGG::Vector2f pos = RPSysCursorDrawMgr::instance()->getPlayerCursorPos(
        static_cast<RPSysCursorDrawMgr::EPlayer>(mUNK_0x80));

    for (u8 i = 0; i < 3; i++) {
        if (mLayout->isInsideBounding(mAnm[i].mBounding, pos)) {
            mUNK_0x7D = i;
            return true;
        }
    }

    return false;
}

/**
 * @brief Reads the pointer and the D-pad
 */
inline void RPSysPauseMenu::updateInput() {
    mUNK_0x7A = mUNK_0x79;

    if (mUNK_0x84 == 0) {
        mUNK_0x79 = isPointing();
    } else {
        mUNK_0x79 = mUNK_0x7A;
    }

    bool moved;
    if ((RP_GET_CORE_CTRL(mUNK_0x80)->getCursorHold() &
         (EGG::cCORE_BUTTON_UP | EGG::cCORE_FSSTICK_UP)) != 0) {
        mUNK_0x7E = (mUNK_0x7F + 2) % 3;
        moved = true;
    } else if ((RP_GET_CORE_CTRL(mUNK_0x80)->getCursorHold() &
                (EGG::cCORE_BUTTON_DOWN | EGG::cCORE_FSSTICK_DOWN)) != 0) {
        mUNK_0x7E = (mUNK_0x7F + 4) % 3;
        moved = true;
    } else if ((RP_GET_CORE_CTRL(mUNK_0x80)->getCursorHold() &
                (EGG::cCORE_BUTTON_LEFT | EGG::cCORE_FSSTICK_LEFT)) != 0) {
        moved = true;
    } else {
        moved = (RP_GET_CORE_CTRL(mUNK_0x80)->getCursorHold() &
                 (EGG::cCORE_BUTTON_RIGHT | EGG::cCORE_FSSTICK_RIGHT)) != 0;
    }
    mUNK_0x7B = moved;
}

/**
 * @brief Rewinds the highlight animations of all buttons
 */
inline void RPSysPauseMenu::resetAnmObjs() {
    for (u8 index = 0; index < 3; index++) {
        mAnm[index].mUNK_0x00 = 0;
        mAnm[index].mUNK_0x01 = 0;
        mLayout->unbindAnmObj(mAnm[index].mAnmObj[0]);
        mAnm[index].mAnmObj[0]->mFrameCtrl.reset();
        mAnm[index].mAnmObj[0]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
        mAnm[index].mAnmObj[0]->mFrameCtrl.restart();
        RPSysLayout::bindAnmObjToPane(mAnm[index].mAnmObj[0],
                                      mAnm[index].mPane, true);
    }
}

extern "C" void fn_801A1A5C(RPSysPauseMenu* pMenu) {
    u8 i;
    pMenu->mUNK_0x79 = 0;
    pMenu->mUNK_0x7B = 0;
    pMenu->mUNK_0x7C = 1;
    pMenu->mUNK_0x84 = 0;
    for (i = 0; i < 3; i++) {
        pMenu->mAnm[i].mUNK_0x00 = false;
        pMenu->mAnm[i].mUNK_0x01 = false;
    }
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

    pMenu->resetAnmObjs();

    fn_801C9778(pMenu->mUtlCursor, 0);

    pMenu->updateInput();
}

extern "C" u8 fn_801A16BC(RPSysPauseMenu* pMenu) {
    u8 i;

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
        if (pMenu->mUNK_0x10 == 0) {
            pMenu->mUNK_0x74 = 2;
            pMenu->mUNK_0x7A = pMenu->mUNK_0x79;
            if (pMenu->mUNK_0x84 == 0) {
                EGG::Vector2f pos =
                    RPSysCursorDrawMgr::instance()->getPlayerCursorPos(
                        (RPSysCursorDrawMgr::EPlayer)pMenu->mUNK_0x80);
                bool pointing;
                for (i = 0; i < 3; i++) {
                    if (pMenu->mLayout->isInsideBounding(
                            pMenu->mAnm[i].mBounding, pos)) {
                        pMenu->mUNK_0x7D = i;
                        pointing = true;
                        goto pointingDone;
                    }
                }
                pointing = false;
            pointingDone:
                pMenu->mUNK_0x79 = pointing;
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
        } else {
            --pMenu->mUNK_0x10;
        }
        break;
    case 2:
        fn_801A1130(pMenu);
        break;
    case 4:
        if (pMenu->mUNK_0x10 == 0) {
            pMenu->mUNK_0x74 = 8;
            RPSysCursorDrawMgr::instance()->setPlayerCursorOutOfScreen(
                (RPSysCursorDrawMgr::EPlayer)pMenu->mUNK_0x80);
            RPSysCursorDrawMgr::instance()->finishDpdCheck();
            if (pMenu->mUNK_0x7F != 0 &&
                RP_GET_INSTANCE(RPSysProjectLocal)->getPack() ==
                    RPSysSceneCreator::EPackID_SportsPack) {
                pMenu->mUNK_0x10 = pMenu->mUNK_0x0C->getFrameCtrl().mEndFrame -
                                   pMenu->mUNK_0x0C->getFrameCtrl().mStartFrame;
            } else {
                pMenu->mLayout->unbindAnmObj(pMenu->mUNK_0x0C);
                pMenu->mUNK_0x0C->setPlayMode(
                    RPSysFrameCtrl::EPlayMode_OneTime);
                pMenu->mUNK_0x0C->mFrameCtrl.restart();
                RPSysLayout::bindAnmObjToPane(pMenu->mUNK_0x0C,
                                              pMenu->mUNK_0x14, true);
                pMenu->mUNK_0x10 = pMenu->mUNK_0x0C->getFrameCtrl().mEndFrame -
                                   pMenu->mUNK_0x0C->getFrameCtrl().mStartFrame;
            }
            fn_801A0CE0(pMenu);
        } else {
            --pMenu->mUNK_0x10;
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

extern "C" void fn_801A1130(RPSysPauseMenu* pMenu) {
    {
        pMenu->mUNK_0x7A = pMenu->mUNK_0x79;

        if (pMenu->mUNK_0x84 == 0) {
            pMenu->mUNK_0x79 = pMenu->isPointing();
        } else {
            pMenu->mUNK_0x79 = pMenu->mUNK_0x7A;
        }

        bool moved;
        if ((RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->getCursorHold() &
             (EGG::cCORE_BUTTON_UP | EGG::cCORE_FSSTICK_UP)) != 0) {
            pMenu->mUNK_0x7E = (pMenu->mUNK_0x7F + 2) % 3;
            moved = true;
        } else if ((RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->getCursorHold() &
                    (EGG::cCORE_BUTTON_DOWN | EGG::cCORE_FSSTICK_DOWN)) != 0) {
            pMenu->mUNK_0x7E = (pMenu->mUNK_0x7F + 4) % 3;
            moved = true;
        } else if ((RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->getCursorHold() &
                    (EGG::cCORE_BUTTON_LEFT | EGG::cCORE_FSSTICK_LEFT)) != 0) {
            moved = true;
        } else {
            moved = (RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->getCursorHold() &
                     (EGG::cCORE_BUTTON_RIGHT | EGG::cCORE_FSSTICK_RIGHT)) != 0;
        }
        pMenu->mUNK_0x7B = moved;
    }
    fn_801A0E30(pMenu);

    if (RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->downTrigger(EGG::cCORE_BUTTON_A) &&
        !RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->downTrigger(
            EGG::cCORE_BUTTON_PLUS)) {
        if (pMenu->mUNK_0x79 || pMenu->mUNK_0x7C) {
            pMenu->mUNK_0x74 = 4;

            u8 sel = pMenu->mUNK_0x7F;
            pMenu->mLayout->unbindAnmObj(pMenu->mAnm[sel].mAnmObj[2]);
            pMenu->mAnm[sel].mAnmObj[2]->setPlayMode(
                RPSysFrameCtrl::EPlayMode_OneTime);
            pMenu->mAnm[sel].mAnmObj[2]->restart();
            RPSysLayout::bindAnmObjToPane(pMenu->mAnm[sel].mAnmObj[2],
                                          pMenu->mAnm[sel].mPane, true);
            pMenu->mUNK_0x84 =
                pMenu->mAnm[sel].mAnmObj[2]->getFrameCtrl().mEndFrame -
                pMenu->mAnm[sel].mAnmObj[2]->getFrameCtrl().mStartFrame;

            s32 player = pMenu->mUNK_0x80;
            switch (pMenu->mUNK_0x7F) {
            case 0:
                RP_GET_INSTANCE(RPSndAudioMgr)->startPauseSe(
                    lbl_80383078 + 0xC6, lbl_80383078 + 0xE9, false, player);
                break;
            case 1:
                RP_GET_INSTANCE(RPSndAudioMgr)->startPauseSe(
                    lbl_80383078 + 0x10C, lbl_80383078 + 0x12F, false, player);
                RP_GET_INSTANCE(RPSndAudioMgr)->stopAllSoundOnPauseOff();
                break;
            case 2:
                RP_GET_INSTANCE(RPSndAudioMgr)->startPauseSe(
                    lbl_80383078 + 0x152, lbl_80383078 + 0x175, false, player);
                RP_GET_INSTANCE(RPSndAudioMgr)->stopAllSoundOnPauseOff();
                break;
            }

            pMenu->mUNK_0x7C = false;
            pMenu->mUNK_0x10 =
                pMenu->mAnm[pMenu->mUNK_0x7F].mAnmObj[2]->getFrameCtrl().mEndFrame -
                pMenu->mAnm[pMenu->mUNK_0x7F].mAnmObj[2]->getFrameCtrl().mStartFrame;
        }
    }

    if (RP_GET_CORE_CTRL(pMenu->mUNK_0x80)->downTrigger(
            EGG::cCORE_BUTTON_PLUS)) {
        u8 sel = pMenu->mUNK_0x7F;
        if (sel != 0) {
            pMenu->mLayout->unbindAnmObj(pMenu->mAnm[sel].mAnmObj[0]);
            pMenu->mAnm[sel].mAnmObj[0]->setPlayMode(
                RPSysFrameCtrl::EPlayMode_Reset);
            PlayPauseLastFrame(pMenu->mAnm[sel].mAnmObj[0]);
            RPSysLayout::bindAnmObjToPane(pMenu->mAnm[sel].mAnmObj[0],
                                          pMenu->mAnm[sel].mPane, true);
            pMenu->mUNK_0x84 =
                pMenu->mAnm[sel].mAnmObj[0]->getFrameCtrl().mEndFrame -
                pMenu->mAnm[sel].mAnmObj[0]->getFrameCtrl().mStartFrame;
            pMenu->mUNK_0x7F = 0;
        }

        pMenu->mUNK_0x74 = 4;

        sel = pMenu->mUNK_0x7F;
        pMenu->mLayout->unbindAnmObj(pMenu->mAnm[sel].mAnmObj[2]);
        pMenu->mAnm[sel].mAnmObj[2]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_OneTime);
        pMenu->mAnm[sel].mAnmObj[2]->restart();
        RPSysLayout::bindAnmObjToPane(pMenu->mAnm[sel].mAnmObj[2],
                                      pMenu->mAnm[sel].mPane, true);
        pMenu->mUNK_0x84 =
            pMenu->mAnm[sel].mAnmObj[2]->getFrameCtrl().mEndFrame -
            pMenu->mAnm[sel].mAnmObj[2]->getFrameCtrl().mStartFrame;

        s32 player = pMenu->mUNK_0x80;
        switch (pMenu->mUNK_0x7F) {
        case 0:
            RP_GET_INSTANCE(RPSndAudioMgr)->startPauseSe(
                lbl_80383078 + 0xC6, lbl_80383078 + 0xE9, false, player);
            break;
        case 1:
            RP_GET_INSTANCE(RPSndAudioMgr)->startPauseSe(
                lbl_80383078 + 0x10C, lbl_80383078 + 0x12F, false, player);
            RP_GET_INSTANCE(RPSndAudioMgr)->stopAllSoundOnPauseOff();
            break;
        case 2:
            RP_GET_INSTANCE(RPSndAudioMgr)->startPauseSe(
                lbl_80383078 + 0x152, lbl_80383078 + 0x175, false, player);
            RP_GET_INSTANCE(RPSndAudioMgr)->stopAllSoundOnPauseOff();
            break;
        }

        pMenu->mUNK_0x7C = false;
        pMenu->mUNK_0x10 =
            pMenu->mAnm[pMenu->mUNK_0x7F].mAnmObj[2]->getFrameCtrl().mEndFrame -
            pMenu->mAnm[pMenu->mUNK_0x7F].mAnmObj[2]->getFrameCtrl().mStartFrame;
    }

    fn_801C8A08(pMenu->mUtlCursor, pMenu->mAnm[pMenu->mUNK_0x7F].mBounding);
    fn_801C9778(pMenu->mUtlCursor, pMenu->mUNK_0x7C);
}

extern "C" void fn_801A0E30(RPSysPauseMenu* pMenu) {
    for (int i = 0; i < 3; i++) {
        pMenu->mAnm[i].mUNK_0x00 = false;
    }

    if (pMenu->mUNK_0x79) {
        pMenu->mUNK_0x7F = pMenu->mUNK_0x7D;
        pMenu->mAnm[pMenu->mUNK_0x7F].mUNK_0x00 = true;

        if (pMenu->mAnm[pMenu->mUNK_0x7F].mUNK_0x01 != true) {
            RP_GET_CORE_CTRL(pMenu->mUNK_0x80)
                ->rumble(RPSysCoreController::ERumblePattern_Cursor);
            const char* pName = lbl_80383078 + 0x198;
            RP_GET_INSTANCE(RPSndAudioMgr)->startSystemSe(pName);
        }

        pMenu->mUNK_0x7C = false;
    } else if (pMenu->mUNK_0x7B) {
        if (pMenu->mUNK_0x7C) {
            if (pMenu->mUNK_0x7F != pMenu->mUNK_0x7E) {
                pMenu->mUNK_0x7F = pMenu->mUNK_0x7E;
                const char* pName = lbl_80383078 + 0x198;
                RP_GET_INSTANCE(RPSndAudioMgr)->startSystemSe(pName);
            }
        } else {
            pMenu->mUNK_0x7C = true;
            const char* pName = lbl_80383078 + 0x198;
            RP_GET_INSTANCE(RPSndAudioMgr)->startSystemSe(pName);
        }
    }

    if (pMenu->mUNK_0x7C) {
        pMenu->mAnm[pMenu->mUNK_0x7F].mUNK_0x00 = true;
    }

    for (u8 i = 0; i < 3; i++) {
        if (pMenu->mAnm[i].mUNK_0x01 != pMenu->mAnm[i].mUNK_0x00) {
            u8 on = pMenu->mAnm[i].mUNK_0x00;
            StartPauseHighlightAnm(pMenu->mLayout, pMenu->mAnm[i].mAnmObj[on],
                                   on);

            RPSysLayout::bindAnmObjToPane(pMenu->mAnm[i].mAnmObj[on],
                                          pMenu->mAnm[i].mPane, true);
            pMenu->mUNK_0x84 =
                pMenu->mAnm[i].mAnmObj[on]->getFrameCtrl().mEndFrame -
                pMenu->mAnm[i].mAnmObj[on]->getFrameCtrl().mStartFrame;
        }

        pMenu->mAnm[i].mUNK_0x01 = pMenu->mAnm[i].mUNK_0x00;
    }
}

extern "C" void fn_801A0CE0(RPSysPauseMenu* pMenu) {
    for (u8 i = 0; i < 3; i++) {
        u8 isCurrent = (i == pMenu->mUNK_0x7F);
        pMenu->mAnm[i].mUNK_0x00 = isCurrent;

        pMenu->mLayout->unbindAnmObj(pMenu->mAnm[i].mAnmObj[isCurrent]);
        pMenu->mAnm[i].mAnmObj[isCurrent]->mFrameCtrl.reset();

        if (isCurrent == true) {
            pMenu->mAnm[i].mAnmObj[isCurrent]->setPlayMode(
                RPSysFrameCtrl::EPlayMode_OneTime);
            PlayPauseLastFrame(pMenu->mAnm[i].mAnmObj[isCurrent]);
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
