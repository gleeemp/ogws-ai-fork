#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80247C44.h>

/**
 * @brief Names of the panes the text layout animates
 */
struct PaneNames {
    const char* pNames[3];
};

extern "C" {
// Extern Functions
void fn_802400A4(Unk8023F968* pObj); // Unk8023F968's constructor

// Data left in the retail binary, not yet reproduced from source
extern const PaneNames lbl_8038C568;    // Pane names
extern const char lbl_8038C574[];       // Archive and layout names
extern const char* const lbl_804C2F28;  // Animation name
extern const char* const lbl_804C2F2C;  // Animation name
extern const char* const lbl_804C2F30;  // Text box name
extern const char* const lbl_804C2F34;  // Text box name
extern void* lbl_803C4DE8[];            // Virtual function table
}


/**
 * @brief Destructor
 */
Unk803C4DE8::~Unk803C4DE8() {}

// TODO(fork): fn_80247E74 is 94%: the compiler schedules the animation-name
// loads before the layout store where retail stores the layout first.

/**
 * @brief Constructs the object
 *
 * @param pObj Object to construct
 */
extern "C" Unk803C4DE8* fn_80247FB0(Unk803C4DE8* pObj) {
    fn_802400A4(pObj);

    pObj->mState = 0;
    *(void**)pObj = lbl_803C4DE8;

    return pObj;
}

/**
 * @brief Creates the layout of the object, its animations, panes and text boxes
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_80247E74(Unk803C4DE8* pObj) {
    const char* pAnmNames[2];
    PaneNames paneNames;
    const char* pTextNames[2];
    EGG::Archive* pArchive;
    RPSysLytResAccessor* pAccessor;
    s32 i;

    pAccessor = RPSysLytResAccessor::create(NULL);

    pArchive = RPUtlGameResourceMgr::instance()->getArchive(1);
    pAccessor->mountArchive(
        RPSysResourceManager::GetFileFromArchive(pArchive,
                                                 lbl_8038C574 + 0x73),
        NULL);

    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038C574 + 0x7E);

    pAnmNames[0] = lbl_804C2F28;
    pAnmNames[1] = lbl_804C2F2C;

    for (i = 1; i >= 0; i--) {
        pObj->mpAnmObj[i] =
            pObj->mpLayout->createAnmObj(NULL, pAccessor, pAnmNames[i]);
    }

    paneNames = lbl_8038C568;

    for (i = 2; i >= 0; i--) {
        pObj->mpPane[i] = pObj->mpLayout->findPane(paneNames.pNames[i]);
    }

    pTextNames[0] = lbl_804C2F30;
    pTextNames[1] = lbl_804C2F34;

    for (i = 1; i >= 0; i--) {
        pObj->mpTextBox[i] = pObj->mpLayout->findTextBox(pTextNames[i]);
    }
}

/**
 * @brief Rewinds the first animation of the object
 *
 * @param pObj Object to update
 */
extern "C" void fn_80247DE4(Unk803C4DE8* pObj) {
    pObj->mState = 4;
    pObj->mCount = 0x50;

    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[0], pObj->mpPane[0], true);

    pObj->mpAnmObj[0]->mFrameCtrl.restart();
    pObj->mpAnmObj[0]->mFrameCtrl.stop();
}

/**
 * @brief Runs the animation state machine
 *
 * @param pObj Object to update
 */
extern "C" void fn_80247C44(Unk803C4DE8* pObj) {
    if (pObj->mState & 1) {
        if (!(pObj->mState & 2)) {
            pObj->mState = (pObj->mState | 2) & ~4;
            pObj->mCount = 0x50;

            pObj->mpLayout->unbindAllAnmObj();
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[0], pObj->mpPane[0], true);

            pObj->mpAnmObj[0]->mFrameCtrl.restart();

        } else {
            if (pObj->mpAnmObj[0]->mFrameCtrl.isFinished()) {
                pObj->mState = pObj->mState | 4;
                if (--pObj->mCount < 0) {
                    pObj->mState &= ~1;
                }
            } else {
                pObj->mState = pObj->mState & ~4;
            }
        }
    } else {
        bool skip = !(pObj->mState & 2) && (pObj->mState & 4);
        if (skip) {
            return;
        }

        if (pObj->mState & 2) {
            pObj->mState &= ~6;

            pObj->mpLayout->unbindAllAnmObj();
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[1], pObj->mpPane[0], true);

            pObj->mpAnmObj[1]->mFrameCtrl.restart();

        } else {
            if (pObj->mpAnmObj[1]->mFrameCtrl.isFinished()) {
                pObj->mState |= 4;
            } else {
                pObj->mState &= ~4;
            }
        }
    }

    pObj->mpLayout->calc();
}
