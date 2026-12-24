#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

extern "C" Unk80244BF768* lbl_804BF768;

/**
 * @brief Constructor
 */
Unk80244D98::Unk80244D98() : mFlags(0) {}

/**
 * @brief Creates the layout of the point display
 */
void Unk80244D98::v0() {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    pAccessor->mountArchive(
        RPSysResourceManager::GetFileFromArchive(
            RPUtlGameResourceMgr::instance()->getArchive(1), "tennis.arc"),
        NULL);
    mpLayout = RPSysLayout::create(NULL, pAccessor, "training_00.brlyt");

    const char* anmNames[1] = {"training_00_in_00.brlan"};
    s32 i = 0;
    do {
        mpAnm[i] = mpLayout->createAnmObj(NULL, pAccessor, anmNames[i]);
    } while (--i >= 0);

    const char* paneNames[1] = {"N_point_00"};
    i = 0;
    do {
        mpPane[i] = mpLayout->findPane(paneNames[i]);
    } while (--i >= 0);

    const char* textNames[6] = {
        "T_point_00", "T_point_01", "T_point_02",
        "T_point_03", "T_point_04", "T_point_05",
    };
    for (i = 5; i >= 0; i--) {
        mpTextBox[i] = mpLayout->findTextBox(textNames[i]);
    }

    RPSysMessage* pMessage = lbl_804BF768->GetMessage();
    mpTextBox[2]->setMessage(pMessage, 0x533E, 0, 0);
    mpTextBox[3]->setMessage(pMessage, 0x533E, 0, 0);
    mpTextBox[4]->setMessage(pMessage, 0x533E, 1, 0);
    mpTextBox[5]->setMessage(pMessage, 0x533E, 1, 0);
}

/**
 * @brief Resets the display to zero points
 */
void Unk80244D98::v1() {
    mFlags = 4;
    mpLayout->startDynAnmOut(0);
    mNumber = -1;
    SetNumber(0);
}

/**
 * @brief Opens or closes the layout and writes the points
 */
void Unk80244D98::v3() {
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

    s32 isSingular = RPSysStringUtility::IsSingular(mNumber);
    mpTextBox[2]->SetVisible(isSingular);
    mpTextBox[3]->SetVisible(isSingular);
    mpTextBox[4]->SetVisible(!isSingular);
    mpTextBox[5]->SetVisible(!isSingular);

    mpLayout->calc();
}

/**
 * @brief Draws the display
 */
void Unk80244D98::v4() {
    if (IsClosed()) {
        return;
    }

    mpLayout->draw();
}

/**
 * @brief Opens the display
 *
 * @param pObj Point display
 */
extern "C" void fn_80246F90(Unk80244D98* pObj) {
    pObj->mFlags |= 1;
}

/**
 * @brief Closes the display
 *
 * @param pObj Point display
 */
extern "C" void fn_80246F80(Unk80244D98* pObj) {
    pObj->mFlags &= ~1;
}

/**
 * @brief Sets the points, with an animation when they change
 *
 * @param pObj Point display
 * @param number Points
 */
extern "C" void fn_80246EEC(Unk80244D98* pObj, s32 number) {
    pObj->SetNumber(number);
}
