#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80247C44.h>

extern "C" Unk80244BF768* lbl_804BF768;

/**
 * @brief Constructor
 */
Unk803C4DE8::Unk803C4DE8() : mFlags(0) {}

/**
 * @brief Creates the layout of the object, its animations, panes and text boxes
 */
void Unk803C4DE8::v0() {
    s32 i;
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    pAccessor->mountArchive(
        RPSysResourceManager::GetFileFromArchive(
            RPUtlGameResourceMgr::instance()->getArchive(1), "tennis.arc"),
        NULL);
    mpLayout = RPSysLayout::create(NULL, pAccessor, "tennisText_00.brlyt");

    const char* anmNames[2] = {"tennisText_00_in_00.brlan",
                               "tennisText_00_out_00.brlan"};
    for (s32 i = 1; i >= 0; i--) {
        mpAnmObj[i] = mpLayout->createAnmObj(NULL, pAccessor, anmNames[i]);
    }

    const char* paneNames[3] = {"N_textRoot_00", "N_textOnly_00",
                                "N_textIcon_00"};
    for (i = 2; i >= 0; i--) {
        mpPane[i] = mpLayout->findPane(paneNames[i]);
    }

    const char* textNames[2] = {"T_text_00", "T_text_01"};
    for (i = 1; i >= 0; i--) {
        mpTextBox[i] = mpLayout->findTextBox(textNames[i]);
    }
}

/**
 * @brief Rewinds the first animation of the object
 */
void Unk803C4DE8::v1() {
    mFlags = 4;
    mCount = 0x50;

    mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(mpAnmObj[0], mpPane[0], true);

    mpAnmObj[0]->restart();
    mpAnmObj[0]->stop();
}

/**
 * @brief Runs the animation state machine
 */
void Unk803C4DE8::v3() {
    if (mFlags & 1) {
        if (!(mFlags & 2)) {
            mFlags = (mFlags | 2) & ~4;
            mCount = 0x50;

            mpLayout->unbindAllAnmObj();
            RPSysLayout::bindAnmObjToPane(mpAnmObj[0], mpPane[0], true);

            mpAnmObj[0]->restart();

        } else {
            if (mpAnmObj[0]->isFinished()) {
                mFlags |= 4;
                if (--mCount < 0) {
                    mFlags &= ~1;
                }
            } else {
                mFlags &= ~4;
            }
        }
    } else {
        bool skip = !(mFlags & 2) && (mFlags & 4);
        if (skip) {
            return;
        }

        if (mFlags & 2) {
            mFlags &= ~6;

            mpLayout->unbindAllAnmObj();
            RPSysLayout::bindAnmObjToPane(mpAnmObj[1], mpPane[0], true);

            mpAnmObj[1]->restart();

        } else {
            if (mpAnmObj[1]->isFinished()) {
                mFlags |= 4;
            } else {
                mFlags &= ~4;
            }
        }
    }

    mpLayout->calc();
}

// Defined after its callers, which keeps it out of line
extern "C" u32 fn_802479CC(Unk803C4DE8* pObj);

/**
 * @brief Draws the message unless it is closed
 */
void Unk803C4DE8::v4() {
    if (fn_802479CC(this)) {
        return;
    }

    mpLayout->draw();
}

/**
 * @brief Replaces the text of this object and restarts its sound
 *
 * @param pObj Object
 * @param type Text and sound to select
 */
extern "C" void fn_802479FC(Unk803C4DE8* pObj, u32 type) {
    RPSndAudioMgr* pMgr;
    RPSysMessage* pMessage;
    u32 group;
    u32 idx;

    switch (type) {
    case 0:
        group = 0x5295;
        idx = 0;
        break;
    case 1:
        pMgr = RPSndAudioMgr::instance();
        group = 0x5295;
        idx = 1;
        pMgr->startSystemSe((unsigned int)0x61);
        break;
    case 2:
        pMgr = RPSndAudioMgr::instance();
        group = 0x5295;
        idx = 2;
        pMgr->startSystemSe((unsigned int)0x60);
        break;
    case 3:
        pMgr = RPSndAudioMgr::instance();
        group = 0x5295;
        idx = 3;
        pMgr->startSystemSe((unsigned int)0x62);
        break;
    }

    pMessage = lbl_804BF768->mpMessage;

    pObj->mpTextBox[0]->setMessage(pMessage, group, idx, 0);
    pObj->mpTextBox[1]->setMessage(pMessage, group, idx, 0);

    pObj->mpPane[1]->SetVisible(true);
    pObj->mpPane[2]->SetVisible(false);

    pObj->mFlags |= 1;
}

/**
 * @brief Clears a flag of this object
 *
 * @param pObj Object
 */
extern "C" void fn_802479EC(Unk803C4DE8* pObj) {
    pObj->mFlags &= ~1;
}

/**
 * @brief Tests the flags of this object
 *
 * @param pObj Object
 */
extern "C" u32 fn_802479CC(Unk803C4DE8* pObj) {
    u32 ret = 0;

    if (!(pObj->mFlags & 0x2)) {
        if (pObj->mFlags & 0x4) {
            ret = 1;
        }
    }

    return ret;
}
