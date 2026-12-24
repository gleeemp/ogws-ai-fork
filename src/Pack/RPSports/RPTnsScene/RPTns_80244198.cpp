#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>
#include <Pack/RPSports/RPTnsScene/RPTnsScene.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysLytBounding.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytWindow.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

#include <egg/core/eggController.h>
#include <egg/gfxe/eggScreen.h>

/**
 * @brief System object of the sports pack, as this unit sees it
 */
struct Unk804BF730 {
    //! Gets the message file of the sports
    RPSysMessage* GetMessage() const {
        return mpMessage;
    }
    //! Gets the message file of the captions
    RPSysMessage* GetMessage64() const {
        return mpMessage64;
    }

    char unk00[0x60];          // at 0x0
    RPSysMessage* mpMessage;   // at 0x60
    RPSysMessage* mpMessage64; // at 0x64
};

extern "C" {
void fn_80220C08(void* pObj, s32 index, s32 index2);
void fn_80220BDC(void* pObj, s32 index, s32 value);
s32 fn_8021CB1C(void* pObj);
void fn_8023191C(void* pScreen, const EGG::Vector3f* pSrc, EGG::Vector3f* pDst);
void fn_8023198C(void* pScreen, s32 index, const EGG::Vector3f* pSrc,
                 EGG::Vector3f* pDst);
void fn_8023EF1C(void* pObj, s32 value);
void fn_80240008(Unk8023F968* pObj);
void fn_8024002C(Unk8023F968* pObj);
void fn_80240074(Unk8023F968* pObj);
void fn_80240090(Unk8023F968* pObj);
u32 fn_80248CE0(void* pObj);
s32 fn_80248CE8(f32 value);

extern Unk804BF730* lbl_804BF730;
extern Unk80244BF768* lbl_804BF768;
extern Unk803C38C8* lbl_804BF770;
extern s32 lbl_804A6000[6];
}

/**
 * @brief Constructor
 */
Unk80244D28::Unk80244D28() : mFlags(0) {
    for (s32 i = 3; i >= 0; i--) {
        mpWidget[i] = new Unk80244D70(i);
        mpMarker[i] = new Unk80244D4C(i);
    }
}

/**
 * @brief Creates the layout of the selection screen
 */
void Unk80244D28::v0() {
     s32 i;
   RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    pAccessor->mountArchive(
        RPSysResourceManager::GetFileFromArchive(
            RPUtlGameResourceMgr::instance()->getArchive(1), "tennis.arc"),
        NULL);
    mpLayout = RPSysLayout::create(NULL, pAccessor, "posSelect_00.brlyt");

    const char* paneNames[8] = {
        "N_button_00", "N_button_01", "N_button_02", "N_backButton_00",
        "B_button_00", "B_button_01", "B_button_02", "B_backButton_01",
    };
    for (s32 i = 7; i >= 0; i--) {
        mpPane[i] = mpLayout->findPane(paneNames[i]);
    }

    const char* textNames[11] = {
        "T_exp_00",    "T_button_00", "T_button_01", "T_button_02",
        "T_button_03", "T_button_04", "T_button_05", "T_button_06",
        "T_button_07", "T_button_08", "T_caption_01",
    };
    for (i = 10; i >= 0; i--) {
        mpTextBox[i] = mpLayout->findTextBox(textNames[i]);
    }

    RPSysMessage* pMessage = lbl_804BF730->GetMessage();
    RPSysMessage* pCaption = lbl_804BF730->GetMessage64();
    mpTextBox[0]->setMessage(pMessage, 0x52D0, 0, 0);
    mpTextBox[1]->setMessage(pMessage, 0x52DA, 0, 0);
    mpTextBox[2]->setMessage(pMessage, 0x52DA, 0, 0);
    mpTextBox[4]->setMessage(pMessage, 0x52DB, 0, 0);
    mpTextBox[5]->setMessage(pMessage, 0x52DB, 0, 0);
    mpTextBox[7]->setMessage(pMessage, 0x52DC, 0, 0);
    mpTextBox[8]->setMessage(pMessage, 0x52DC, 0, 0);
    mpTextBox[3]->setMessage(pMessage, 0x52E4, 0, 0);
    mpTextBox[6]->setMessage(pMessage, 0x52E4, 0, 0);
    mpTextBox[9]->setMessage(pMessage, 0x52E4, 0, 0);
    mpTextBox[10]->setMessage(pCaption, 0x1C2, 1, 0);

    mTarget[0].SetNeighbours(&mTarget[3], &mTarget[3], &mTarget[2], &mTarget[4]);
    mTarget[1].SetNeighbours(&mTarget[7], &mTarget[2], &mTarget[5], &mTarget[3]);
    mTarget[2].SetNeighbours(&mTarget[1], &mTarget[7], &mTarget[4], &mTarget[0]);
    mTarget[3].SetNeighbours(&mTarget[0], &mTarget[0], &mTarget[1], &mTarget[5]);
    mTarget[4].SetNeighbours(&mTarget[5], &mTarget[6], &mTarget[0], &mTarget[2]);
    mTarget[5].SetNeighbours(&mTarget[6], &mTarget[4], &mTarget[3], &mTarget[1]);
    mTarget[6].SetNeighbours(&mTarget[4], &mTarget[5], &mTarget[3], &mTarget[1]);
    mTarget[7].SetNeighbours(&mTarget[2], &mTarget[1], &mTarget[4], &mTarget[4]);

    const char* pActiveBackName;
    const char* pPushBackName;
    const char* pActiveName = "posSelect_00_activeButton_00.brlan";
    const char* pPushName = "posSelect_00_pushButton_00.brlan";
    i = 2;
    do {
        Unk80244D28Target* pTarget = &mTarget[i + 4];
        pTarget->mpAnm[1] = mpLayout->createAnmObj(NULL, pAccessor, pActiveName);
        pTarget->mpAnm[0] = mpLayout->createAnmObj(NULL, pAccessor, pActiveName);
        pTarget->mpAnm[2] = mpLayout->createAnmObj(NULL, pAccessor, pPushName);
    } while (--i >= 0);

    pActiveBackName = "posSelect_00_activeBack_00.brlan";
    pPushBackName = "posSelect_00_pushBack_00.brlan";
    mTarget[7].mpAnm[1] = mpLayout->createAnmObj(
        NULL, pAccessor, pActiveBackName);
    mTarget[7].mpAnm[0] = mpLayout->createAnmObj(
        NULL, pAccessor, pActiveBackName);
    mTarget[7].mpAnm[2] = mpLayout->createAnmObj(
        NULL, pAccessor, pPushBackName);

    for (i = 3; i >= 0; i--) {
        fn_80240090(mpWidget[i]);
        fn_80240090(mpMarker[i]);
    }
}

/**
 * @brief Creates the layout of a player's record
 */
void Unk80244D70::v0() {
    s32 i;
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    pAccessor->mountArchive(
        RPSysResourceManager::GetFileFromArchive(
            RPUtlGameResourceMgr::instance()->getArchive(1), "tennis.arc"),
        NULL);
    mpLayout = RPSysLayout::create(NULL, pAccessor, "posSelect_01.brlyt");

    const char* anmNames[5] = {
        "posSelect_01_offIndi_00.brlan",   "posSelect_01_onIndi_00.brlan",
        "posSelect_01_out_00.brlan",       "posSelect_01_icoCPU_00.brlan",
        "posSelect_01_icoPlayer_00.brlan",
    };
    for (s32 i = 4; i >= 0; i--) {
        mpAnm[i] = mpLayout->createAnmObj(NULL, pAccessor, anmNames[i]);
    }

    const char* paneNames[9] = {
        "N_skillRoot_00", "P_indi_00", "P_indi_01", "P_indi_02", "P_indi_03",
        "N_skill_00",     "W_name_01", "W_name_02", "N_indiRoot_00",
    };
    for (i = 8; i >= 0; i--) {
        mpPane[i] = mpLayout->findPane(paneNames[i]);
    }

    const char* textNames[2] = {"T_name_00", "T_name_01"};
    for (i = 1; i >= 0; i--) {
        mpTextBox[i] = mpLayout->findTextBox(textNames[i]);
    }

    mpWindow = mpLayout->findWindow("W_name_03");
}

/**
 * @brief Creates the layout of a player's marker
 */
void Unk80244D4C::v0() {
    s32 i;
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    pAccessor->mountArchive(
        RPSysResourceManager::GetFileFromArchive(
            RPUtlGameResourceMgr::instance()->getArchive(1), "tennis.arc"),
        NULL);
    mpLayout = RPSysLayout::create(NULL, pAccessor, "posSelect_02.brlyt");

    const char* anmNames[2] = {"posSelect_02_wait_00.brlan",
                               "posSelect_02_out_00.brlan"};
    for (s32 i = 1; i >= 0; i--) {
        mpAnm[i] = mpLayout->createAnmObj(NULL, pAccessor, anmNames[i]);
    }

    const char* paneNames[2] = {"N_question_00", "N_question_01"};
    for (i = 1; i >= 0; i--) {
        mpPane[i] = mpLayout->findPane(paneNames[i]);
    }
}

/**
 * @brief Resets the screen: every cursor rests on the button chosen last
 */
void Unk80244D28::v1() {
    mFlags = 4;
    mpLayout->startDynAnmOut(0);
    mpLayout->unbindAllAnmObj();

    Unk80244D28Target* pTarget = &mTarget[lbl_804A6000[4] + 4];
    s32 i = 3;
    do {
        mEntry[i].mState = 1;
        mEntry[i].mpTarget = pTarget;
        mEntry[i].mPadIndex = i;
        mEntry[i].mPos = lbl_804BF670;
        mEntry[i].mStartPos = lbl_804BF670;
        mEntry[i].mDrawPos = lbl_804BF670;
        mEntry[i].mBlend = 1.0f;
        mEntry[i].mTimer = 0;
        mEntry[i].mpHover = NULL;
        mEntry[i].mIsValid = 0;
    } while (--i >= 0);

    mNumEntries = lbl_804BF770->mNumPlayers;

    i = 7;
    do {
        mTarget[i].mPos = lbl_804BF670;
        mTarget[i].mState = 0;
        mTarget[i].mIsForced = 0;
    } while (--i >= 0);

    i = 3;
    do {
        mPlayerPos[i] = lbl_804BF670;
    } while (--i >= 0);

    mDecided = -1;
    mSelected = -1;

    for (s32 i = 3; i >= 0; i--) {
        fn_80240074(mpWidget[i]);
        fn_80240074(mpMarker[i]);
    }
}

/**
 * @brief Resets a player's record
 */
void Unk80244D70::v1() {
    mFlags = 0;
    mpLayout->unbindAllAnmObj();
    mpAnm[0]->restart();
    mpAnm[1]->restart();
    mpAnm[2]->setRate(0.0f);
    mpAnm[2]->restart();
    mpAnm[3]->restart();
    mpAnm[4]->restart();
    mPos = lbl_804BF670;
}

/**
 * @brief Resets a player's marker, hidden
 */
void Unk80244D4C::v1() {
    mpLayout->unbindAllAnmObj();
    mPos = lbl_804BF670;
    mIsVisible = 0;
    mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(mpAnm[1], mpPane[1], true);

    RPSysLytAnmObj* pAnm = mpAnm[1];
    pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
}

// The cursor and target updates come after their caller, which keeps them out
// of line.
extern "C" {
void fn_80244D94(Unk80244D28* pObj);
void fn_802449E8(Unk80244D28* pObj);
void fn_8024471C(Unk80244D28* pObj);
s32 fn_80244270(Unk80244D28Target* pTarget, s32 isHover, s32 isPush);
void fn_802445D8(Unk80244D28* pObj, s32 index, s32 padIndex, s32 isMatch);
}

/**
 * @brief Moves the cursors and plays the sound of each one that reaches another
 * target
 */
void Unk80244D28::v2() {
    if (IsHidden()) {
        return;
    }

    Unk80244D28Target* prevHover[4];
    s32 i = mNumEntries - 1;
    do {
        prevHover[i] = mEntry[i].mpHover;
        mEntry[i].mpHover = NULL;
    } while (--i >= 0);

    fn_80244D94(this);
    fn_802449E8(this);
    fn_8024471C(this);

    if (mFlags & 8) {
        return;
    }

    i = mNumEntries - 1;
    do {
        if (mEntry[i].mpHover != NULL && mEntry[i].mpHover != prevHover[i]) {
            RP_GET_CORE_CTRL(mEntry[i].mPadIndex)
                ->rumble(RPSysCoreController::ERumblePattern_Cursor);
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                0x11, 1 << mEntry[i].mPadIndex);
            RPSndAudioMgr::instance()->startSystemSeWithRemote(0x12, 0xF);
        }
    } while (--i >= 0);
}

/**
 * @brief Opens or closes the layout and updates the widgets
 */
// TODO(fork): 99.80% registers: the first loop's lbl_804BF768 and player
// pointers pick r7 and r8 swapped.
void Unk80244D28::v3() {
    if (mFlags & 1) {
        if (!(mFlags & 2)) {
            mFlags = (mFlags | 0x32) & ~4;
            mpLayout->startDynAnmIn(0);

            for (s32 i = 3; i >= 0; i--) {
                Unk80244D94Player* pPlayer = lbl_804BF768->GetMatchPlayers()->mpPlayer[i];
                EGG::Vector3f pos = pPlayer->mUnk74;
                pos.x += 6.5f * pPlayer->mUnk5C.x;
                pos.y += 6.5f * pPlayer->mUnk5C.y;
                pos.z += 6.5f * pPlayer->mUnk5C.z;

                EGG::Vector3f screenPos;
                fn_8023198C(lbl_804BF768->mpUnk14, 0, &pos, &screenPos);
                nw4r::math::VEC2 playerPos(screenPos.x, screenPos.y);
                mPlayerPos[i] = playerPos;
            }

            s32 i = 3;
            do {
                nw4r::math::VEC2 pos = mPlayerPos[i];
                pos.y += -40.0f;
                mpWidget[i]->mPos = pos;

                nw4r::math::VEC2 markerPos = mPlayerPos[i];
                markerPos.x += (i & 1) == 0 ? 10.0f : -10.0f;
                markerPos.y += -35.0f;
                mpMarker[i]->mPos = markerPos;
            } while (--i >= 0);
        } else if (mpLayout->isFinishedDynAnmIn()) {
            mFlags |= 4;
        } else {
            mFlags &= ~4;
        }
    } else {
        bool isHidden = !(mFlags & 2) && (mFlags & 4) && !(mFlags & 0x20);
        if (isHidden) {
            return;
        }

        if (mFlags & 2) {
            mFlags &= ~6;
            mpLayout->startDynAnmOut(0);
        } else if (mpLayout->isFinishedDynAnmOut()) {
            mFlags |= 4;
        } else {
            mFlags &= ~4;
        }
    }

    mpLayout->calc();

    mTarget[4].mPos.x = mpPane[0]->GetGlobalMtx()._03;
    mTarget[4].mPos.y = mpPane[0]->GetGlobalMtx()._13;
    mTarget[5].mPos.x = mpPane[1]->GetGlobalMtx()._03;
    mTarget[5].mPos.y = mpPane[1]->GetGlobalMtx()._13;
    mTarget[6].mPos.x = mpPane[2]->GetGlobalMtx()._03;
    mTarget[6].mPos.y = mpPane[2]->GetGlobalMtx()._13;
    mTarget[0].mPos = mPlayerPos[0];
    mTarget[1].mPos = mPlayerPos[1];
    mTarget[2].mPos = mPlayerPos[2];
    mTarget[3].mPos = mPlayerPos[3];
    mTarget[7].mPos.x = mpPane[3]->GetGlobalMtx()._03;
    mTarget[7].mPos.y = mpPane[3]->GetGlobalMtx()._13;

    for (s32 i = 3; i >= 0; i--) {
        if (!(mFlags & 0x10)) {
            mpWidget[i]->StartOut();
        }

        fn_8024002C(mpWidget[i]);
        fn_8024002C(mpMarker[i]);

        if (mpWidget[i]->IsFinishedOut()) {
            mFlags &= ~0x20;
        }
    }
}

// fabricated: inline getter hypothesis for the match player table
static inline Unk80244D94Player* GetPlayer(s32 index) { return lbl_804BF768->GetMatchPlayers()->mpPlayer[index]; }

/**
 * @brief Writes the record of the player and places it on the screen
 */
void Unk80244D70::v3() {
    Unk80244D94Player* pPlayer = GetPlayer(mIndex);
    s32 isShown = pPlayer->mUnk2C != 0;
    mpPane[0]->SetVisible(isShown);

    EGG::Vector3f pos;
    pos.x = mPos.x;
    pos.y = mPos.y;
    pos.z = 0.0f;
    fn_8023191C(lbl_804BF768->mpUnk14, &pos, &pos);
    mpPane[0]->SetTranslate(pos);

    RPSysStringUtility::GetStringHalfSizeNumber(
        fn_80248CE8(pPlayer->mpRecord->mSkill), mText, LENGTHOF(mText), false);

    RPSysMessage* pMessage = lbl_804BF768->GetMessage();
    wchar_t* pName = pPlayer->mpRecord->mpName;
    u32 skill = fn_80248CE0(pPlayer->mpRecord);
    mpTextBox[0]->setMessage(pMessage, 0x52EE, 0, 3, pName, skill, mText);
    pName = pPlayer->mpRecord->mpName;
    skill = fn_80248CE0(pPlayer->mpRecord);
    mpTextBox[1]->setMessage(pMessage, 0x52EE, 0, 3, pName, skill, mText);

    s32 padIndex = pPlayer->mpRecord->mPadIndex;
    mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(mpAnm[2], mpPane[5], true);

    if (padIndex < 0) {
        RPSysLayout::bindAnmObjToPane(mpAnm[3], mpPane[6], true);
        RPSysLayout::bindAnmObjToPane(mpAnm[3], mpPane[7], true);
        RPSysLayout::bindAnmObjToPane(mpAnm[3], mpPane[8], true);
    } else {
        RPSysLayout::bindAnmObjToPane(mpAnm[4], mpPane[6], true);
        RPSysLayout::bindAnmObjToPane(mpAnm[4], mpPane[7], true);
        RPSysLayout::bindAnmObjToPane(mpAnm[4], mpPane[8], true);

        for (s32 i = 3; i >= 0; i--) {
            if (i == RP_GET_CORE_CTRL(padIndex)->getChannelID()) {
                RPSysLayout::bindAnmObjToPane(mpAnm[1], mpPane[i + 1], true);
            } else {
                RPSysLayout::bindAnmObjToPane(mpAnm[0], mpPane[i + 1], true);
            }
        }
    }

    if (padIndex >= 0) {
        mpWindow->applyPlayerColor(padIndex, true);
    } else {
        mpWindow->applyCpuColor(true);
    }

    mpLayout->calc();
}

/**
 * @brief Shows or hides the marker and places it on the screen
 */
void Unk80244D4C::v3() {
    s32 isVisible = lbl_804BF768->GetMatchPlayers()->mpPlayer[mIndex]->mUnk2C == 0;

    if (!mIsVisible && isVisible) {
        mpLayout->unbindAllAnmObj();
        RPSysLayout::bindAnmObjToPane(mpAnm[0], mpPane[1], true);
        mpAnm[0]->restart();
    } else if (mIsVisible && !isVisible) {
        mpLayout->unbindAllAnmObj();
        RPSysLayout::bindAnmObjToPane(mpAnm[1], mpPane[1], true);
        mpAnm[1]->restart();
    }

    mIsVisible = isVisible;

    EGG::Vector3f pos;
    pos.x = mPos.x;
    pos.y = mPos.y;
    pos.z = 0.0f;
    fn_8023191C(lbl_804BF768->mpUnk14, &pos, &pos);
    mpPane[0]->SetTranslate(pos);
    mpLayout->calc();
}

/**
 * @brief Lets every cursor that points at the screen follow its pointer
 *
 * @param pArg Does nothing unless this is NULL
 */
void Unk80244D28::v5(void* pArg) {
    if (pArg != NULL) {
        return;
    }

    s32 i = mNumEntries - 1;
    do {
        Unk80244D28Entry* pEntry = &mEntry[i];

        if (RP_GET_CORE_CTRL(pEntry->mPadIndex)
                ->getCoreStatus()
                ->getDPDValidFlag() > 0) {
            pEntry->mState = 1;
            pEntry->mStartPos = RP_GET_CORE_CTRL(pEntry->mPadIndex)
                                    ->getCoreStatus()
                                    ->getDpdPos();
            pEntry->mPos = pEntry->mStartPos;
            pEntry->mBlend = 1.0f;
        }
    } while (--i >= 0);
}

/**
 * @brief Gets where a controller points, in screen units
 */
static inline void GetPointer(nw4r::math::VEC2& rPos, s32 padIndex) {
    rPos = RP_GET_CORE_CTRL(padIndex)->getCoreStatus()->getDpdPos();
    rPos.x *= 0.5f * EGG::Screen::GetSizeXMax();
    rPos.y *= 0.5f * -EGG::Screen::GetSizeYMax();
}

/**
 * @brief Tests the held cursor buttons of a controller
 */
static inline bool IsCursorHold(s32 padIndex, u32 buttons) {
    return RP_GET_CORE_CTRL(padIndex)->getCursorHold() & buttons;
}

/**
 * @brief Moves the cursors with the direction buttons or the pointer
 *
 * @param pObj Selection screen
 */
extern "C" void fn_80244D94(Unk80244D28* pObj) {
    s32 i = pObj->mNumEntries - 1;
    do {
        Unk80244D28Entry* pEntry = &pObj->mEntry[i];

        switch (pEntry->mState) {
        case 0:
            if (IsCursorHold(pEntry->mPadIndex, EGG::cCORE_BUTTON_RIGHT |
                                                    EGG::cCORE_FSSTICK_RIGHT)) {
                pEntry->MoveTo(pEntry->mpTarget->mpRight);
            } else if (IsCursorHold(pEntry->mPadIndex,
                                    EGG::cCORE_BUTTON_LEFT |
                                        EGG::cCORE_FSSTICK_LEFT)) {
                pEntry->MoveTo(pEntry->mpTarget->mpLeft);
            }

            if (IsCursorHold(pEntry->mPadIndex,
                             EGG::cCORE_BUTTON_UP | EGG::cCORE_FSSTICK_UP)) {
                pEntry->MoveTo(pEntry->mpTarget->mpUp);
            } else if (IsCursorHold(pEntry->mPadIndex,
                                    EGG::cCORE_BUTTON_DOWN |
                                        EGG::cCORE_FSSTICK_DOWN)) {
                pEntry->MoveTo(pEntry->mpTarget->mpDown);
            }

            if (RP_GET_CORE_CTRL(pEntry->mPadIndex)->down(0xF0F)) {
                pEntry->mTimer = 90;
            }

            pEntry->mPos = pEntry->mpTarget->mPos;

            if (--pEntry->mTimer <= 0) {
                pEntry->mTimer = 0;

                if (RP_GET_CORE_CTRL(pEntry->mPadIndex)
                        ->getCoreStatus()
                        ->getDPDValidFlag() > 0) {
                    pEntry->mState = 1;
                    GetPointer(pEntry->mStartPos, pEntry->mPadIndex);
                    pEntry->mPos = pEntry->mStartPos;
                    pEntry->mBlend = 0.0f;
                }
            }
            break;

        case 1:
            if (IsCursorHold(pEntry->mPadIndex, EGG::cCORE_BUTTON_RIGHT |
                                                    EGG::cCORE_FSSTICK_RIGHT) ||
                IsCursorHold(pEntry->mPadIndex, EGG::cCORE_BUTTON_LEFT |
                                                    EGG::cCORE_FSSTICK_LEFT) ||
                IsCursorHold(pEntry->mPadIndex, EGG::cCORE_BUTTON_UP |
                                                    EGG::cCORE_FSSTICK_UP) ||
                IsCursorHold(pEntry->mPadIndex, EGG::cCORE_BUTTON_DOWN |
                                                    EGG::cCORE_FSSTICK_DOWN)) {
                pEntry->mState = 0;
                pEntry->mTimer = 90;
                pEntry->mStartPos = pEntry->mpTarget->mPos;
                pEntry->mBlend = 0.0f;
                pEntry->mPos = pEntry->mpTarget->mPos;
            } else {
                GetPointer(pEntry->mPos, pEntry->mPadIndex);
            }
            break;
        }

        if (pEntry->mState == 0) {
            nw4r::math::VEC2 pos = pEntry->mPos;
            pos.x += 10.0f * pEntry->mPadIndex;

            pEntry->mBlend += 0.2f;
            if (pEntry->mBlend > 1.0f) {
                pEntry->mBlend = 1.0f;
            }

            pEntry->mDrawPos.x =
                pEntry->mBlend * (pos.x - pEntry->mStartPos.x) + pEntry->mStartPos.x;
            pEntry->mDrawPos.y =
                pEntry->mBlend * (pos.y - pEntry->mStartPos.y) + pEntry->mStartPos.y;

            RPSysCursorDrawMgr::instance()->setPlayerCursorPos(
                EGG::Vector2f(pEntry->mDrawPos.x, pEntry->mDrawPos.y),
                static_cast<RPSysCursorDrawMgr::EPlayer>(pEntry->mPadIndex),
                true);
            pEntry->mIsValid = 1;
        } else {
            pEntry->mIsValid = RP_GET_CORE_CTRL(pEntry->mPadIndex)
                                   ->getCoreStatus()
                                   ->getDPDValidFlag() > 0;
        }
    } while (--i >= 0);
}

/**
 * @brief Updates the four buttons from the cursors that rest on them
 *
 * @param pObj Selection screen
 */
extern "C" void fn_802449E8(Unk80244D28* pObj) {
    for (s32 i = 3; i >= 0; i--) {
        s32 isCancel = i == 3;
        Unk80244D28Target* pTarget = &pObj->mTarget[i + 4];
        RPSysLytBounding* pBounding =
            RPSysLayout::castToBounding(pObj->mpPane[i + 4]);

        s32 isHover = 0;
        s32 isPush = 0;

        s32 j = pObj->mNumEntries - 1;
        do {
            Unk80244D28Entry* pEntry = &pObj->mEntry[j];
            EGG::Vector2f pos;
            pos.x = pEntry->mPos.x;
            pos.y = pEntry->mPos.y;

            if (pTarget->mIsForced ||
                (pObj->mpLayout->isInsideBounding(pBounding, pos) &&
                 pEntry->mIsValid)) {
                pEntry->mpHover = pTarget;
                isHover = 1;

                RPSysCoreController* pCtrl = RP_GET_CORE_CTRL(pEntry->mPadIndex);
                if (pTarget->mIsForced ||
                    pCtrl->downTrigger(EGG::cCORE_BUTTON_A)) {
                    if (!isPush && !(pObj->mFlags & 8)) {
                        if (isCancel) {
                            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                                "SE_TR_Common_Sports_Cancel",
                                1 << pEntry->mPadIndex);
                            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                                "SE_TR_Common_Sports_Cancel_TVSP", 0xF);
                        } else {
                            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                                0x17, 1 << pEntry->mPadIndex);
                            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                                0x18, 0xF);

                            for (s32 k = 3; k >= 0; k--) {
                                fn_8023EF1C(lbl_804BF768->GetPlayerMark(k), 0);
                            }
                        }
                    }
                    isPush = 1;
                }
            }
        } while (--j >= 0);

        if (pObj->mFlags & 8) {
            isPush = 0;
            isHover = 0;
        }

        switch (fn_80244270(pTarget, isHover, isPush)) {
        case 1:
            if (isHover && isPush) {
                pObj->mFlags |= 8;
            }
            if (pObj->mSelected < 0) {
                pObj->mSelected = i + 4;
                if (!isCancel) {
                    lbl_804A6000[4] = i;
                }
            }
            break;
        case 2:
            pObj->mDecided = i + 4;
            break;
        }

        for (s32 j = 2; j >= 0; j--) {
            RPSysLayout::unbindAnmObjToPane(pObj->mTarget[i + 4].mpAnm[j],
                                            pObj->mpPane[i], true);
        }
        RPSysLayout::bindAnmObjToPane(pTarget->mpAnm[pTarget->mState],
                                      pObj->mpPane[i], true);
    }
}

/**
 * @brief Pushes the target at the given index without a cursor
 *
 * @param pObj Selection screen
 * @param index Index of the target
 */
extern "C" void fn_802449D4(Unk80244D28* pObj, s32 index) {
    pObj->mTarget[index].mIsForced = 1;
}

/**
 * @brief Updates the four players from the cursors that rest on them
 *
 * @param pObj Selection screen
 */
extern "C" void fn_8024471C(Unk80244D28* pObj) {
    if (pObj->mFlags & 8) {
        return;
    }

    s32 i = 3;
    do {
        Unk80244D28Target* pTarget = &pObj->mTarget[i];
        f32 radius;
        if (pTarget->mState == 1) {
            radius = 85.0f;
        } else {
            radius = 75.0f;
        }
        radius *= radius;
        s32 isHover = 0;

        s32 j = pObj->mNumEntries - 1;
        do {
            Unk80244D28Entry* pEntry = &pObj->mEntry[j];

            if (pEntry->mpHover == NULL && pEntry->mIsValid) {
                EGG::Vector2f diff;
                diff.x = pEntry->mPos.x - pTarget->mPos.x;
                diff.y = pEntry->mPos.y - pTarget->mPos.y;

                if (diff.squaredLength() <= radius) {
                    pEntry->mpHover = pTarget;
                    isHover = 1;

                    Unk80244D94Players* pPlayers =
                        lbl_804BF768->GetMatchPlayers();
                    Unk80244D94Record* pRecord =
                        pPlayers->mpPlayer[i]->mpRecord;

                    if (RP_GET_CORE_CTRL(pEntry->mPadIndex)
                            ->downTrigger(EGG::cCORE_BUTTON_A)) {
                        if (pEntry->mPadIndex == pRecord->mPadIndex) {
                            fn_80220C08(pPlayers, i, 0);
                            fn_80220BDC(pPlayers, i, 0);

                            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                                0x15, 1 << pEntry->mPadIndex);
                            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                                0x16, 0xF);

                            fn_802445D8(pObj, i, pEntry->mPadIndex, 1);
                        } else {
                            fn_80220C08(pPlayers, i, j + 1);
                            fn_80220BDC(pPlayers, i, 1);

                            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                                0x13, 1 << pEntry->mPadIndex);
                            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                                0x14, 0xF);

                            fn_802445D8(pObj, i, pEntry->mPadIndex, 0);
                        }
                    }
                }
            }
        } while (--j >= 0);

        fn_8023EF1C(lbl_804BF768->GetPlayerMark(i), isHover);
        if (isHover) {
            pTarget->mState = 1;
        } else {
            pTarget->mState = 0;
        }
    } while (--i >= 0);
}

/**
 * @brief Spawns the effect shown when a player is taken or released
 *
 * @param pObj Selection screen
 * @param index Index of the player's target
 * @param padIndex Controller of the cursor, negative for none
 * @param isCancel Whether the player is released
 */
extern "C" void fn_802445D8(Unk80244D28* pObj, s32 index, s32 padIndex,
                            s32 isCancel) {
    Unk80244D28Target* pTarget = &pObj->mTarget[index];
    f32 offset = fn_8021CB1C(lbl_804BF768->GetMatchPlayers()->mpPlayer[index]) == 0
                     ? 10.0f
                     : -10.0f;

    nw4r::math::VEC3 pos;
    pos.x = pTarget->mPos.x + offset;
    pos.y = pTarget->mPos.y;
    pos.z = 0.0f;

    const char* names[2][4] = {
        {"Tns_choice_blue", "Tns_choice_red", "Tns_choice_green",
         "Tns_choice_yellow"},
        {"Tns_ply_cancel_blue", "Tns_ply_cancel_red", "Tns_ply_cancel_green",
         "Tns_ply_cancel_yellow"},
    };
    const char* cpuNames[2] = {"Tns_choice_cpu", "Tns_choice_cpu"};

    const char* pName;
    if (padIndex >= 0) {
        pName = names[isCancel][padIndex];
    } else {
        pName = cpuNames[isCancel];
    }

    RPSysEffect effect(pName, 0, 0);
    effect.create();
    effect.setPos(pos);
    effect.update();
}

/**
 * @brief Starts the animation of a target's state, backwards when it returns to
 * the off state
 */
static inline void StartAnm(Unk80244D28Target* pTarget) {
    if (pTarget->mState == 0) {
        RPSysLytAnmObj* pAnm = pTarget->mpAnm[pTarget->mState];
        pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
        pTarget->mpAnm[pTarget->mState]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_Reset);
        pTarget->mpAnm[pTarget->mState]->setRate(-1.0f);
    } else {
        pTarget->mpAnm[pTarget->mState]->restart();
        pTarget->mpAnm[pTarget->mState]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_OneTime);
        pTarget->mpAnm[pTarget->mState]->setRate(1.0f);
    }
}

/**
 * @brief Advances the state of a button
 *
 * @param pTarget Button
 * @param isHover Whether a cursor rests on it
 * @param isPush Whether it was pushed
 * @return 1 when the push starts or runs, 2 when it has ended
 */
extern "C" s32 fn_80244270(Unk80244D28Target* pTarget, s32 isHover, s32 isPush) {
    s32 result = 0;

    switch (pTarget->mState) {
    case 0:
        if (isHover) {
            if (isPush) {
                pTarget->mState = 2;
                StartAnm(pTarget);
                result = 1;
            } else {
                pTarget->mState = 1;
                StartAnm(pTarget);
            }
        }
        break;
    case 1:
        if (isHover) {
            if (isPush) {
                pTarget->mState = 2;
                StartAnm(pTarget);
                result = 1;
            }
        } else {
            pTarget->mState = 0;
            StartAnm(pTarget);
        }
        break;
    case 2:
        result = pTarget->mpAnm[2]->isFinished() + 1;
        break;
    }

    return result;
}

/**
 * @brief Draws the screen and the widgets it owns
 */
void Unk80244D28::v4() {
    if (IsHidden()) {
        return;
    }

    mpLayout->draw();

    for (s32 i = 3; i >= 0; i--) {
        fn_80240008(mpWidget[i]);
        fn_80240008(mpMarker[i]);
    }
}

/**
 * @brief Draws a player's record
 */
void Unk80244D70::v4() {
    mpLayout->draw();
}

/**
 * @brief Draws a player's marker
 */
void Unk80244D4C::v4() {
    mpLayout->draw();
}

/**
 * @brief Opens the screen
 *
 * @param pObj Selection screen
 */
extern "C" void fn_802441B8(Unk80244D28* pObj) {
    pObj->mFlags |= 1;
}

/**
 * @brief Closes the screen
 *
 * @param pObj Selection screen
 */
extern "C" void fn_802441A8(Unk80244D28* pObj) {
    pObj->mFlags &= ~1;
}

/**
 * @brief Lets the players' records close
 *
 * @param pObj Selection screen
 */
extern "C" void fn_80244198(Unk80244D28* pObj) {
    pObj->mFlags &= ~0x10;
}
