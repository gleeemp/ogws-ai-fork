#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSports/RPBowScene/RPBowLane.h>

#include <nw4r/lyt.h>

#include <cstdio>

// Extern Functions
extern "C" void* fn_80353668(void* pSocket, int freeFlag);

//! Number of lanes tracked by the count layout
static const int LANE_COUNT = 10;
//! Number of ball color animations per lane
static const int BALL_COLOR_COUNT = 4;

/**
 * @brief Creates the layout, its panes and its animations
 *
 * @param pThis Count layout
 * @param pAccessor Layout resource accessor
 * @param pMessage Message holder used by the textboxes
 */
extern "C" void fn_80353B44(Unk803CAE10* pThis,
                            RPSysLytResAccessor* pAccessor,
                            RPSysMessage* pMessage) {
    pThis->mpMessage = pMessage;

    pThis->mpLayout =
        RPSysLayout::create(NULL, pAccessor, "bwgCount_01.brlyt");

    pThis->mpRootPane = pThis->mpLayout->findPane("RootPane");

    char name[64];
    Unk803CAE10::Lane* pLane = pThis->mLanes;
    RPSysLytAnmObj** ppAnmObj;

    for (int i = 0; i < LANE_COUNT; i++, pLane++) {
        sprintf(name, "N_ball_%02d", i);
        pLane->mpBallPane = pThis->mpLayout->findPane(name);

        sprintf(name, "P_check_%02d", i);
        pLane->mpCheckPane = pThis->mpLayout->findPane(name);

        ppAnmObj = pLane->mpAnmObjs;

        for (int j = 0; j < BALL_COLOR_COUNT; j++, ppAnmObj++) {
            sprintf(name, "bwgCount_01_ballColor_%02d.brlan", j);
            *ppAnmObj = pThis->mpLayout->createAnmObj(NULL, pAccessor, name);
        }
    }

    pThis->mState = 0;

    pThis->mpTexts[0] = pThis->mpLayout->findTextBox("T_text_00");
    pThis->mpTexts[1] = pThis->mpLayout->findTextBox("T_text_01");
    pThis->mpTexts[2] = pThis->mpLayout->findTextBox("T_textS_00");
    pThis->mpTexts[3] = pThis->mpLayout->findTextBox("T_textS_01");
}

/**
 * @brief Resets all lane animations of this layout
 *
 * @param pThis Count layout
 */
extern "C" void fn_80353AD8(Unk803CAE10* pThis) {
    pThis->mpLayout->reset();
    pThis->mpLayout->unbindAllAnmObj();

    pThis->mState = 0;

    for (int i = 0; i < LANE_COUNT; i++) {
        pThis->mLanes[i].mColorIndex = -1;
    }
}

/**
 * @brief Advances the in and out animation of the count layout
 *
 * @param pThis Count layout to update
 * @param pState Scene state
 */
// fabricated
static inline void UpdateInOut(Unk803CAE10* pThis, RPBowSceneState* pState) {
    int frame = -pState->unkC34;

    if ((pThis->mState == 0 || pThis->mState == 3) && pThis->unk04) {
        pThis->mpLayout->startDynAnmIn(frame);
        pThis->mState = 1;
        pThis->mpLayout->unbindAllAnmObj();

        for (int i = 0; i < LANE_COUNT; i++) {
            pThis->mLanes[i].mColorIndex = -1;
        }
    }

    if ((pThis->mState == 1 || pThis->mState == 2) && !pThis->unk04) {
        pThis->mpLayout->startDynAnmOut(frame);
        pThis->mState = 3;
    }

    if (pThis->mState == 1 && pThis->mpLayout->isFinishedDynAnmIn()) {
        pThis->mState = 2;
    }

    if (pThis->mState == 3 && pThis->mpLayout->isFinishedDynAnmOut()) {
        pThis->mState = 0;
    }
}

/**
 * @brief Updates the count layout, its ball colors, panes and score texts
 *
 * @param pThis Count layout
 * @param pState Scene state
 */
extern "C" void fn_803536E4(Unk803CAE10* pThis, RPBowSceneState* pState) {
    wchar_t buf[0x20];
    s32 value;
    s32 idx;
    UpdateInOut(pThis, pState);

    for (int i = 0; i < LANE_COUNT; i++) {
        Unk803CAE10::Lane* pLane = &pThis->mLanes[i];
        s32 color = pState->unkC60 % BALL_COLOR_COUNT;

        if (pLane->mColorIndex != color) {
            if (pLane->mColorIndex >= 0) {
                RPSysLayout::unbindAnmObjToPane(
                    pLane->mpAnmObjs[pLane->mColorIndex], pLane->mpBallPane,
                    true);
            }

            RPSysLayout::bindAnmObjToPane(pLane->mpAnmObjs[color],
                                          pLane->mpBallPane, true);
            pLane->mpAnmObjs[color]->restart();
            pLane->mColorIndex = color;
        }
    }

    for (int i = 0; i < LANE_COUNT; i++) {
        Unk803CAE10::Lane* pLane = &pThis->mLanes[LANE_COUNT - 1 - i];

        if (i < pState->unkC40) {
            pLane->mpBallPane->SetVisible(false);
        } else {
            pLane->mpBallPane->SetVisible(true);
        }
    }

    for (int i = 0; i < LANE_COUNT; i++) {
        Unk803CAE10::Lane* pLane = &pThis->mLanes[LANE_COUNT - 1 - i];

        if (i < pState->unkC40 && pState->unkC45[i] != 0) {
            pLane->mpCheckPane->SetVisible(true);
        } else {
            pLane->mpCheckPane->SetVisible(false);
        }
    }

    value = pState->GetUnkC50();
    idx = !RPSysStringUtility::IsSingular(value);

    RPSysStringUtility::GetStringHalfSizeNumber(value, buf, 0x20, false);

    pThis->mpTexts[idx * 2]->setMessage(pThis->mpMessage, 0x6720, idx, 1, buf);
    pThis->mpTexts[idx * 2 + 1]->setMessage(pThis->mpMessage, 0x6720, idx, 1,
                                            buf);

    pThis->mpTexts[idx * 2]->SetVisible(true);
    pThis->mpTexts[idx * 2 + 1]->SetVisible(true);
    pThis->mpTexts[(1 - idx) * 2]->SetVisible(false);
    pThis->mpTexts[(1 - idx) * 2 + 1]->SetVisible(false);

    pThis->mpLayout->calc();
}

/**
 * @brief Draws this layout
 *
 * @param pThis Count layout
 */
extern "C" void fn_803536DC(Unk803CAE10* pThis) {
    pThis->mpLayout->draw();
}

/**
 * @brief Tests whether this layout is in its idle state
 *
 * @param pThis Count layout
 */
extern "C" bool fn_803536CC(Unk803CAE10* pThis) {
    return pThis->mState == 0;
}

/**
 * @brief Destroys this layout from the address of its host I/O socket
 *
 * @param pSocket Host I/O socket of the layout
 * @param freeFlag Whether the layout should be freed
 */
extern "C" void* fn_803536C4(void* pSocket, int freeFlag) {
    return fn_80353668((u8*)pSocket - 0xC, freeFlag);
}
