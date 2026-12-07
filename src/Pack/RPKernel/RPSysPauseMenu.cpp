#include <Pack/RPKernel.h>
#include <Pack/RPAudio.h>
#include <Pack/RPSystem.h>

extern const char lbl_80383078[];

extern "C" void* fn_801A0BE0(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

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

void RPSysPauseMenu::draw() {
    if (!mUNK_0x78) {
        mLayout->draw();
        reinterpret_cast<RPUtlLytFrameCursorDrawable*>(mUtlCursor)->draw();
    }
}

RPSysPauseMenu::~RPSysPauseMenu() {}

extern "C" void* fn_801C9C8C(void* pObj);

// fabricated: file-local helper for the six-word Anm clear in the constructor
static void ClearAnm(RPSysPauseMenu::Anm& rAnm) {
    rAnm.mPane = NULL;
    rAnm.mBounding = NULL;
    rAnm.mTextBox = NULL;
    rAnm.mAnmObj[0] = NULL;
    rAnm.mAnmObj[1] = NULL;
    rAnm.mUNK_0x18 = NULL;
}

// TODO(fork): 74.7292% registers: mwcc unrolls the Anm-clearing loop and folds the
// per-entry mulli index arithmetic retail keeps; the cursor allocation already matches.
RPSysPauseMenu::RPSysPauseMenu() {
    mUNK_0x74 = 0;
    mUNK_0x00 = 0;
    mLayout = NULL;
    mUNK_0x14 = 0;

    for (int i = 0; i < 3; i++) {
        ClearAnm(mAnm[i]);
    }

    void* pCursor = ::operator new(0x258);
    if (pCursor != NULL) {
        pCursor = fn_801C9C8C(pCursor);
    }
    mUtlCursor = pCursor;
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

extern "C" void fn_801C8A08(void* pCursor, RPSysLytBounding* pBounding);
extern "C" void fn_801C9778(void* pCursor, u8 flag);

// TODO(fork): 97.375% registers: retail keeps the &mAnmObj[cur] address in r23 across calls (frame 0x60, _savegpr_23); ours rematerializes it per statement.
extern "C" void fn_801A0E30(RPSysPauseMenu* pMenu) {
    u8 flag79 = pMenu->mUNK_0x79;
    pMenu->mAnm[0].mUNK_0x00 = 0;
    pMenu->mAnm[1].mUNK_0x00 = 0;
    pMenu->mAnm[2].mUNK_0x00 = 0;

    if (flag79 != 0) {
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
        if (cur != pMenu->mAnm[i].mUNK_0x01) {
            pMenu->mLayout->unbindAnmObj(pMenu->mAnm[i].mAnmObj[cur]);
            if (cur == 0) {
                pMenu->mAnm[i].mAnmObj[cur]->setPlayMode(
                    RPSysFrameCtrl::EPlayMode_Reset);
                pMenu->mAnm[i].mAnmObj[cur]->play(
                    (s16)(pMenu->mAnm[i].mAnmObj[cur]->getFrameMax() - 1.0f));
            } else {
                pMenu->mAnm[i].mAnmObj[cur]->setPlayMode(
                    RPSysFrameCtrl::EPlayMode_OneTime);
                pMenu->mAnm[i].mAnmObj[cur]->mFrameCtrl.restart();
            }
            RPSysLayout::bindAnmObjToPane(pMenu->mAnm[i].mAnmObj[cur],
                                          pMenu->mAnm[i].mPane, true);
            pMenu->mUNK_0x84 =
                pMenu->mAnm[i].mAnmObj[cur]->mFrameCtrl.mEndFrame -
                pMenu->mAnm[i].mAnmObj[cur]->mFrameCtrl.mStartFrame;
        }
        pMenu->mAnm[i].mUNK_0x01 = pMenu->mAnm[i].mUNK_0x00;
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
            pMenu->mLayout->unbindAnmObj(rAnm.mUNK_0x18);
            rAnm.mUNK_0x18->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
            rAnm.mUNK_0x18->mFrameCtrl.restart();
            RPSysLayout::bindAnmObjToPane(rAnm.mUNK_0x18, rAnm.mPane, true);
            pMenu->mUNK_0x84 = rAnm.mUNK_0x18->mFrameCtrl.mEndFrame -
                               rAnm.mUNK_0x18->mFrameCtrl.mStartFrame;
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
                pMenu->mAnm[pMenu->mUNK_0x7F].mUNK_0x18->mFrameCtrl.mEndFrame -
                pMenu->mAnm[pMenu->mUNK_0x7F].mUNK_0x18->mFrameCtrl.mStartFrame;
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
            pMenu->mUNK_0x84 = rAnm.mAnmObj[0]->mFrameCtrl.mEndFrame -
                               rAnm.mAnmObj[0]->mFrameCtrl.mStartFrame;
            pMenu->mUNK_0x7F = 0;
        }
        pMenu->mUNK_0x74 = 4;
        {
            RPSysPauseMenu::Anm& rAnm = pMenu->mAnm[pMenu->mUNK_0x7F];
            pMenu->mLayout->unbindAnmObj(rAnm.mUNK_0x18);
            rAnm.mUNK_0x18->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
            rAnm.mUNK_0x18->mFrameCtrl.restart();
            RPSysLayout::bindAnmObjToPane(rAnm.mUNK_0x18, rAnm.mPane, true);
            pMenu->mUNK_0x84 = rAnm.mUNK_0x18->mFrameCtrl.mEndFrame -
                               rAnm.mUNK_0x18->mFrameCtrl.mStartFrame;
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
            pMenu->mAnm[pMenu->mUNK_0x7F].mUNK_0x18->mFrameCtrl.mEndFrame -
            pMenu->mAnm[pMenu->mUNK_0x7F].mUNK_0x18->mFrameCtrl.mStartFrame;
    }

    fn_801C8A08(pMenu->mUtlCursor, pMenu->mAnm[pMenu->mUNK_0x7F].mBounding);
    fn_801C9778(pMenu->mUtlCursor, pMenu->mUNK_0x7C);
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
                pMenu->mUNK_0x10 = pMenu->mUNK_0x0C->mFrameCtrl.mEndFrame -
                                   pMenu->mUNK_0x0C->mFrameCtrl.mStartFrame;
            } else {
                pMenu->mUNK_0x10 = pMenu->mUNK_0x0C->mFrameCtrl.mEndFrame -
                                   pMenu->mUNK_0x0C->mFrameCtrl.mStartFrame;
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
    pMenu->mUNK_0x10 = pMenu->mUNK_0x08->mFrameCtrl.mEndFrame -
                       pMenu->mUNK_0x08->mFrameCtrl.mStartFrame;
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
