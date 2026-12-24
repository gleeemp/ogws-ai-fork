#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytBounding.h>
#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801F14F0.h>
#include <Pack/RPUtility/RPUtlLytFrameCursor.h>

// Extern Functions
extern "C" void fn_801F133C(Unk801F14F0Node* pNode, s32 mode);

/**
 * @brief Draws the cursor of the list
 *
 * @param pList List
 */
extern "C" void fn_801F18E8(Unk801F18FCList* pList) {
    pList->mpCursor->draw();
}

// TODO(fork): 86.74% registers: the prologue stores come before the argument
// loads retail hoists into them, and the clear loop keeps pointer/counter in
// the opposite registers.
/**
 * @brief Builds the layout, the panes and the animation objects of one item
 *
 * @param pNode Item to build
 * @param pInfo Layout, names and index to build it from
 * @return Item
 */
extern "C" Unk801F14F0Node* fn_801F17D4(Unk801F14F0Node* pNode,
                                        const Unk801F14F0Info* pInfo) {
    s32 i;

    pNode->mIndex = pInfo->mIndex;
    pNode->mpLayout = pInfo->mpLayout;
    pNode->mpPane = pNode->mpLayout->findPane(pInfo->mpPaneName);
    pNode->mpBounding = RPSysLayout::castToBounding(
        pNode->mpLayout->findPane(pInfo->mpBoundingName));
    pNode->mpAnm[0] = pNode->mpLayout->createAnmObj(NULL, pInfo->mpAccessor,
                                                    pInfo->mpAnmName0);
    if (pInfo->mpAnmName1 == NULL) {
        pNode->mIsSharedAnm = 1;
        pNode->mpAnm[1] = pNode->mpLayout->createAnmObj(NULL, pInfo->mpAccessor,
                                                        pInfo->mpAnmName0);
    } else {
        pNode->mIsSharedAnm = 0;
        pNode->mpAnm[1] = pNode->mpLayout->createAnmObj(NULL, pInfo->mpAccessor,
                                                        pInfo->mpAnmName1);
    }
    pNode->mpAnm[2] = pNode->mpLayout->createAnmObj(NULL, pInfo->mpAccessor,
                                                    pInfo->mpAnmName2);

    i = 3;

    do {
        pNode->mpNeighbour[i] = NULL;
    } while (--i >= 0);

    pNode->mpNext = NULL;
    pNode->mpPrev = NULL;
    pNode->mpList = NULL;
    return pNode;
}

/**
 * @brief Resets the animation objects and starts the layout
 */
extern "C" void fn_801F1770(Unk801F14F0Node* pNode) {
    s32 i = 2;

    do {
        pNode->mpAnm[i]->setFrame(0.0f);
    } while (--i >= 0);
    pNode->mMode = 1;
    fn_801F133C(pNode, 1);
    pNode->mIsPointed = 0;
}

/**
 * @brief Updates the layout state
 */
// TODO(fork): 98.96% registers: the two sound-name literals materialize as a
// folded address (the second as the first + 0x20) where retail computes
// lbl_80387DE0 + offset in each block; writing the pool base by hand moves the
// pointer into r26 and shifts every callee-saved register.
extern "C" s32 fn_801F14F0(Unk801F14F0Node* pNode, u32 button, s32 bind) {
    s32 result = 0;
    s32 i = 2;
    s32 pressed;

    do {
        RPSysLayout::unbindAnmObjToPane(pNode->mpAnm[i], pNode->mpPane, true);
    } while (--i >= 0);

    if (pNode->mpList->mUnk18 != 0 && pNode->mpList->mUnk1C != 0) {
        u32 trigger = RPSysCoreController::getActiveController()
                          ->getCoreStatus()
                          ->getTrigger();
        pressed = trigger >> 11 & 1;
        button |= pNode->mIsPointed;
    } else {
        pressed = 0;
        button = 0;
    }

    switch (pNode->mMode) {
    case 1:
        if (button != 0) {
            fn_801F133C(pNode, 0);
        }
        break;
    case 0:
        if (button != 0) {
            if (pressed == 0) {
                break;
            }

            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                "SE_TR_Common_Sports_Decide_TVSP", 0xF);
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                "SE_TR_Common_Sports_Decide", 1);
            RPSndAudioMgr::instance()->setAutoFadeOnRetry();
            pNode->mpList->mUnk1C = 0;
            fn_801F133C(pNode, 2);
        } else if (pNode->mpList->mUnk18 != 0 && pNode->mpList->mUnk1C != 0) {
            fn_801F133C(pNode, 1);
        }
        break;
    case 2:
        if (pNode->mpAnm[2]->isFinished()) {
            result = 1;
        }
        break;
    }

    if (bind != 0) {
        RPSysLayout::forceBindAnmObjToPane(pNode->mpAnm[pNode->mMode],
                                           pNode->mpPane, true);
    } else {
        RPSysLayout::bindAnmObjToPane(pNode->mpAnm[pNode->mMode], pNode->mpPane,
                                      true);
    }

    return result;
}
