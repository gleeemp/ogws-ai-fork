#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>
#include <Pack/RPSports/RPTnsScene/RPTnsScene.h>

#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

extern "C" Unk80244BF768* lbl_804BF768;
extern "C" Unk803C38C8* lbl_804BF770;

/**
 * @brief Constructor
 */
Unk80244DC0::Unk80244DC0() : mFlags(0) {}

/**
 * @brief Creates the layout of the display
 */
void Unk80244DC0::v0() {
    s32 i;
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    pAccessor->mountArchive(
        RPSysResourceManager::GetFileFromArchive(
            RPUtlGameResourceMgr::instance()->getArchive(1), "tennis.arc"),
        NULL);
    mpLayout = RPSysLayout::create(NULL, pAccessor, "training_01.brlyt");

    const char* anmNames[3] = {
        "training_01_blink_00.brlan",
        "training_01_in_00.brlan",
        "training_01_in_01.brlan",
    };
    for (s32 i = 2; i >= 0; i--) {
        mpAnm[i] = mpLayout->createAnmObj(NULL, pAccessor, anmNames[i]);
    }

    const char* paneNames[2] = {"N_remains_00", "T_remains_03"};
    for (i = 1; i >= 0; i--) {
        mpPane[i] = mpLayout->findPane(paneNames[i]);
    }

    const char* textNames[4] = {"T_remains_00", "T_remains_01", "T_remains_02",
                                "T_remains_03"};
    for (i = 3; i >= 0; i--) {
        mpTextBox[i] = mpLayout->findTextBox(textNames[i]);
    }

    RPSysMessage* pMessage = lbl_804BF768->GetMessage();
    switch (lbl_804BF770->mUnk08) {
    case 1:
    case 2:
        mpTextBox[2]->setMessage(pMessage, 0x5410, 0, 0);
        mpTextBox[3]->setMessage(pMessage, 0x5410, 0, 0);
        break;
    case 3:
        mpTextBox[2]->setMessage(pMessage, 0x5406, 0, 0);
        mpTextBox[3]->setMessage(pMessage, 0x5406, 0, 0);
        break;
    }
}

/**
 * @brief Resets the display to zero
 */
void Unk80244DC0::v1() {
    mFlags = 4;
    mpLayout->startDynAnmOut(0);
    mNumber = -1;
    SetNumber(0);
    mpAnm[0]->restart();
}

/**
 * @brief Opens or closes the layout and writes the number
 */
void Unk80244DC0::v3() {
    if (mFlags & 1) {
        if (!(mFlags & 2)) {
            mFlags = (mFlags | 2) & ~4;
            mpLayout->startDynAnmIn(0);
        } else if (mpLayout->isFinishedDynAnmIn()) {
            mFlags |= 4;
        } else {
            mFlags &= ~4;
        }
    } else {
        u32 isOpen = mFlags & 2;
        u32 isClosed = !isOpen && (mFlags & 4);
        if (isClosed) {
            return;
        }

        if (isOpen) {
            mFlags &= ~6;
            mpLayout->startDynAnmOut(0);
        } else if (mpLayout->isFinishedDynAnmOut()) {
            mFlags |= 4;
        } else {
            mFlags &= ~4;
        }
    }

    RPSysStringUtility::GetStringHalfSizeNumber(mNumber, mText, LENGTHOF(mText),
                                                false);
    mpTextBox[0]->setText(mText, 0);
    mpTextBox[1]->setText(mText, 0);
    mpLayout->calc();
}

/**
 * @brief Draws the display
 */
void Unk80244DC0::v4() {
    if (IsClosed()) {
        return;
    }

    mpLayout->draw();
}

/**
 * @brief Opens the display
 *
 * @param pObj Display
 */
extern "C" void fn_802474F4(Unk80244DC0* pObj) {
    pObj->mFlags |= 1;
}

/**
 * @brief Closes the display
 *
 * @param pObj Display
 */
extern "C" void fn_802474E4(Unk80244DC0* pObj) {
    pObj->mFlags &= ~1;
}

/**
 * @brief Sets the number, with an animation when it changes
 *
 * @param pObj Display
 * @param number Number to show
 */
extern "C" void fn_80247450(Unk80244DC0* pObj, s32 number) {
    pObj->SetNumber(number);
}
