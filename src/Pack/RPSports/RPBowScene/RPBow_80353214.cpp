#include <Pack/RPSports/RPBowScene/RPBowLane.h>
#include <Pack/RPKernel.h>
#include <Pack/RPKernel/RPSysLayout.h>

#include <cstdio>

#define nullptr 0

extern "C" void* __dt__18IRPSysHostIOSocketFv(IRPSysHostIOSocket* pSocket,
                                             int freeFlag);

// Extern Data
extern "C" s32 sTVMode__Q23EGG6Screen;
extern "C" f32 lbl_803CADA8[];

/**
 * @brief Destroys and optionally frees the specified count layout
 *
 * @param pObj Count layout to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
// TODO(fork): R13 kept, the compiler-generated deleting destructor is the only
// form that calls the base destructor with flag 0, and an explicit call passes
// -1; naming the class destructor here would add a primary vtable slot retail
// does not have.
extern "C" void* fn_80353668(Unk803CADC8* pObj, int freeFlag) {
    if (pObj != nullptr) {
        IRPSysHostIOSocket& rSocket = *pObj;
        __dt__18IRPSysHostIOSocketFv(&rSocket, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Creates the layout, its panes and its animations
 *
 * @param pObj Count layout to set up
 * @param pAccessor Layout resource accessor
 */
extern "C" void fn_80353560(Unk803CADC8* pObj,
                            RPSysLytResAccessor* pAccessor) {
    pObj->mpLayout = RPSysLayout::create(nullptr, pAccessor, "bwgCount_00.brlyt");
    pObj->mpRootPane = pObj->mpLayout->findPane("RootPane");

    char name[64];
    Unk803CADC8::Lane* pLane = pObj->mLanes;

    for (int i = 0; i < 5; i++, pLane++) {
        pLane->mpAnmObjs[0] = pObj->mpLayout->createAnmObj(
            nullptr, pAccessor, "bwgCount_00_bigBall_00.brlan");
        pLane->mpAnmObjs[1] = pObj->mpLayout->createAnmObj(
            nullptr, pAccessor, "bwgCount_00_smallBall_00.brlan");

        sprintf(name, "N_ball_%02d", i);
        pLane->mpPane = pObj->mpLayout->findPane(name);

        for (int j = 0; j < 5; j++) {
            sprintf(name, "bwgCount_00_ballColor_%02d.brlan", j);
            pLane->mpColorAnmObjs[j] =
                pObj->mpLayout->createAnmObj(nullptr, pAccessor, name);
        }
    }

    pObj->mState = 0;
}

/**
 * @brief Resets the layout and the lane entries of the count layout
 *
 * @param pObj Count layout to reset
 */
extern "C" void fn_803534F4(Unk803CADC8* pObj) {
    pObj->mpLayout->reset();
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mState = 0;

    for (int i = 0; i < 5; i++) {
        pObj->mLanes[i].mColorIndex = -1;
        pObj->mLanes[i].mAnmIndex = -1;
    }
}

/**
 * @brief Advances the in and out animation of the count layout
 *
 * @param pObj Count layout to update
 * @param pState Scene state
 */
// fabricated
static inline void UpdateInOut(Unk803CADC8* pObj, RPBowSceneState* pState) {
    int frame = -pState->unkC34;

    if ((pObj->mState == 0 || pObj->mState == 3) && pObj->unk04) {
        pObj->mpLayout->startDynAnmIn(frame);
        pObj->mState = 1;
        pObj->mpLayout->unbindAllAnmObj();

        for (int i = 0; i < 5; i++) {
            pObj->mLanes[i].mColorIndex = -1;
            pObj->mLanes[i].mAnmIndex = -1;
        }
    }

    if ((pObj->mState == 1 || pObj->mState == 2) && !pObj->unk04) {
        pObj->mpLayout->startDynAnmOut(frame);
        pObj->mState = 3;
    }

    if (pObj->mState == 1 && pObj->mpLayout->isFinishedDynAnmIn()) {
        pObj->mState = 2;
    }

    if (pObj->mState == 3 && pObj->mpLayout->isFinishedDynAnmOut()) {
        pObj->mState = 0;
    }
}

/**
 * @brief Updates the layout and the lane animations of the count layout
 *
 * @param pObj Count layout to update
 * @param pState Scene state
 */
extern "C" void fn_80353214(Unk803CADC8* pObj, RPBowSceneState* pState) {
    UpdateInOut(pObj, pState);

    for (int i = 0; i < 5; i++) {
        s32 index = 1;
        if (i == pState->unkC40) {
            index = 0;
        }
        Unk803CADC8::Lane* pLane = &pObj->mLanes[i];

        if (pLane->mAnmIndex != index) {
            if (pLane->mAnmIndex >= 0) {
                RPSysLayout::unbindAnmObjToPane(
                    pLane->mpAnmObjs[pLane->mAnmIndex], pLane->mpPane, true);
            }

            RPSysLayout::bindAnmObjToPane(pLane->mpAnmObjs[index],
                                          pLane->mpPane, true);
            pLane->mpAnmObjs[index]->restart();
            pLane->mAnmIndex = index;
        }
    }

    for (int i = 0; i < 5; i++) {
        s32 index;
        index = (i < pState->unkC40) ? 0 : (pState->unkC60 % 4) + 1;
        Unk803CADC8::Lane* pLane = &pObj->mLanes[i];

        if (pLane->mColorIndex != index) {
            if (pLane->mColorIndex >= 0) {
                RPSysLayout::unbindAnmObjToPane(
                    pLane->mpColorAnmObjs[pLane->mColorIndex], pLane->mpPane,
                    true);
            }

            RPSysLayout::bindAnmObjToPane(pLane->mpColorAnmObjs[index],
                                          pLane->mpPane, true);
            pLane->mpColorAnmObjs[index]->restart();
            pLane->mColorIndex = index;
        }
    }

    f32* pTable = lbl_803CADA8 + (sTVMode__Q23EGG6Screen != 0) * 4;
    f32 y, x;
    x = pTable[pState->unkC1C * 2];
    y = pTable[pState->unkC1C * 2 + 1];

    nw4r::math::VEC2 v(x, y);
    pObj->mpLayout->calc();
}
