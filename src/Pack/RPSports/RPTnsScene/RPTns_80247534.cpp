#include <types.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <nw4r/lyt.h>

// Declarations of data defined in other units
extern "C" {
const char* lbl_8038C498[];
const char* lbl_8038C4A8[];
char lbl_8038C4B8[];
}

extern "C" {
const char* lbl_804C2F18;
const char* lbl_804C2F1C;
}

/**
 * @brief Unit-private view of the layout owner
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. The
 * offsets are the ones this unit's functions use: the layout at 0x8, three
 * animation objects, two panes and four text boxes.
 */
struct Unk80247534 {
    char unk00[0x8 - 0x0];          // at 0x0
    RPSysLayout* mpLayout;         // at 0x8
    RPSysLytAnmObj* mpAnmObj[3];    // at 0xC
    nw4r::lyt::Pane* mpPane[2];     // at 0x18
    RPSysLytTextBox* mpTextBox[4]; // at 0x20
    u32 mState;                    // at 0x30
    s32 mNumber;                   // at 0x34
    wchar_t mText[0x80];           // at 0x38
};

/**
 * @brief Unit-private view of the scene at lbl_804BF768
 */
struct TnsSceneView {
    char unk00[0x34 - 0x0];  // at 0x0
    RPSysMessage* mpMessage; // at 0x34
};

/**
 * @brief Unit-private view of the system object at lbl_804BF770
 */
struct TnsSystemView {
    char unk00[0x8 - 0x0]; // at 0x0
    s32 mState;           // at 0x8
};

extern "C" TnsSceneView* lbl_804BF768;
extern "C" TnsSystemView* lbl_804BF770;


// TODO(fork): 99.80% registers: the instruction stream is identical; only the
// message pointer that outlives the switch lands in r27 where retail has r30.
extern "C" void fn_80247740(Unk80247534* pObj) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    EGG::Archive* pArchive = RPUtlGameResourceMgr::instance()->getArchive(1);

    void* pFile =
        RPSysResourceManager::GetFileFromArchive(pArchive, lbl_8038C4B8 + 0x8C, NULL);
    pAccessor->mountArchive(pFile, NULL);
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038C4B8 + 0x97);

    s32 i = 0;
    const char* pAnmNames[3];
    const char* const* ppAnmName = lbl_8038C498;
    for (i = 0; i < 3; i++) {
        pAnmNames[i] = *ppAnmName++;
    }

    i = 2;
    do {
        pObj->mpAnmObj[i] =
            pObj->mpLayout->createAnmObj(NULL, pAccessor, pAnmNames[i]);
    } while (--i >= 0);

    const char* pPaneNames[2] = {lbl_804C2F18, lbl_804C2F1C};
    i = 1;
    do {
        pObj->mpPane[i] = pObj->mpLayout->findPane(pPaneNames[i]);
    } while (--i >= 0);

    const char* pTextNames[4];
    const char* const* ppTextName = lbl_8038C4A8;
    for (i = 0; i < 4; i++) {
        pTextNames[i] = *ppTextName++;
    }

    i = 3;
    do {
        pObj->mpTextBox[i] = pObj->mpLayout->findTextBox(pTextNames[i]);
    } while (--i >= 0);

    RPSysMessage* pMessage = lbl_804BF768->mpMessage;
    switch (lbl_804BF770->mState) {
    case 1:
    case 2:
        pObj->mpTextBox[2]->setMessage(pMessage, 0x5410, 0, 0);
        pObj->mpTextBox[3]->setMessage(pMessage, 0x5410, 0, 0);
        break;

    case 3:
        pObj->mpTextBox[2]->setMessage(pMessage, 0x5406, 0, 0);
        pObj->mpTextBox[3]->setMessage(pMessage, 0x5406, 0, 0);
        break;
    }
}

// TODO(fork): 89.37% registers: the two restart conversions are one register
// rotation off (retail reloads its magic constant, mwcc reuses it).

/**
 * @brief Rebinds this layout's animation objects after switching state
 *
 * @param pObj Layout owner
 */
extern "C" void fn_80247670(Unk80247534* pObj) {
    pObj->mState = 4;
    pObj->mpLayout->startDynAnmOut(0);
    pObj->mNumber = -1;
    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[1], pObj->mpPane[0], true);

    pObj->mpAnmObj[1]->restart();

    pObj->mNumber = 0;
    pObj->mpAnmObj[0]->restart();
}

/**
 * @brief Advances the number display of this layout owner
 *
 * @param pObj Layout owner
 */
extern "C" void fn_80247534(Unk80247534* pObj) {
    if ((pObj->mState & 1) != 0) {
        if ((pObj->mState & 2) == 0) {
            pObj->mState = (pObj->mState | 2) & ~4;
            pObj->mpLayout->startDynAnmIn(0);
        } else {
            if (pObj->mpLayout->isFinishedDynAnmIn()) {
                pObj->mState |= 4;
            } else {
                pObj->mState &= ~4;
            }
        }
    } else {
        u32 flagIn = pObj->mState & 2;
        u32 isGone = (flagIn == 0) && ((pObj->mState & 4) != 0);

        if (isGone) {
            return;
        }

        if (flagIn != 0) {
            pObj->mState &= ~6;
            pObj->mpLayout->startDynAnmOut(0);
        } else {
            if (pObj->mpLayout->isFinishedDynAnmOut()) {
                pObj->mState |= 4;
            } else {
                pObj->mState &= ~4;
            }
        }
    }

    RPSysStringUtility::GetStringHalfSizeNumber(pObj->mNumber, pObj->mText, 0x80,
                                                false);
    pObj->mpTextBox[0]->setText(pObj->mText, 0);
    pObj->mpTextBox[1]->setText(pObj->mText, 0);
    pObj->mpLayout->calc();
}
