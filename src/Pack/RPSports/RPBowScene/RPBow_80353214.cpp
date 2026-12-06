#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel/RPSysLayout.h>

#include <cstdio>

#define nullptr 0

extern "C" void* __dt__18IRPSysHostIOSocketFv(IRPSysHostIOSocket* pSocket,
                                             int freeFlag);

// Extern Data
extern "C" s32 sTVMode__Q23EGG6Screen;
extern "C" f32 lbl_803CADA8[];

/**
 * @brief Per-lane panes and animations
 */
struct RPBowLane {
    RPSysLytAnmObj* mpAnmObjs[2];      // at 0x0
    s32 mAnmIndex;                    // at 0x8
    RPSysLytAnmObj* mpColorAnmObjs[5]; // at 0xC
    s32 mColorIndex;                  // at 0x20
    nw4r::lyt::Pane* mpPane;           // at 0x24
};

/**
 * @brief Bowling object holding five lane entries
 */
struct RPBowLanesObj {
    u8 pad_0x0[0x4];            // at 0x0
    u8 field_0x4;              // at 0x4
    u8 pad_0x5[0x7];           // at 0x5
    IRPSysHostIOSocket socket;  // at 0xC
    RPSysLayout* mpLayout;      // at 0x10
    s32 mState;                 // at 0x14
    nw4r::lyt::Pane* mpRootPane; // at 0x18
    RPBowLane mLanes[5];        // at 0x1C
};

/**
 * @brief Scene state read by the lane update
 */
struct RPBowSceneState {
    u8 pad_0x0[0xC1C];        // at 0x0
    u8 field_0xC1C;          // at 0xC1C
    u8 pad_0xC1D[0xC34 - 0xC1D]; // at 0xC1D
    u8 field_0xC34;          // at 0xC34
    u8 pad_0xC35[0xC40 - 0xC35]; // at 0xC35
    s32 field_0xC40;         // at 0xC40
    u8 pad_0xC44[0xC60 - 0xC44]; // at 0xC44
    s32 field_0xC60;         // at 0xC60
};

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80353668(RPBowLanesObj* pObj, int freeFlag) {
    if (pObj != nullptr) {
        __dt__18IRPSysHostIOSocketFv(&pObj->socket, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Resets the layout and the lane entries of the object
 */
extern "C" void fn_803534F4(RPBowLanesObj* pObj) {
    pObj->mpLayout->reset();
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mState = 0;

    for (int i = 0; i < 5; i++) {
        pObj->mLanes[i].mColorIndex = -1;
        pObj->mLanes[i].mAnmIndex = -1;
    }
}

/**
 * @brief Creates the layout, its panes and its animations
 *
 * @param pObj Object to set up
 * @param pAccessor Layout resource accessor
 */
extern "C" void fn_80353560(RPBowLanesObj* pObj,
                            RPSysLytResAccessor* pAccessor) {
    pObj->mpLayout = RPSysLayout::create(nullptr, pAccessor, "bwgCount_00.brlyt");
    pObj->mpRootPane = pObj->mpLayout->findPane("RootPane");

    char name[64];
    RPBowLane* pLane = pObj->mLanes;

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
 * @brief Updates the layout and the lane animations of the object
 *
 * @param pObj Object to update
 * @param pState Scene state
 */
extern "C" void fn_80353214(RPBowLanesObj* pObj, RPBowSceneState* pState) {
    int frame = -pState->field_0xC34;

    if ((pObj->mState == 0 || pObj->mState == 3) && pObj->field_0x4) {
        pObj->mpLayout->startDynAnmIn(frame);
        pObj->mState = 1;
        pObj->mpLayout->unbindAllAnmObj();

        for (int i = 0; i < 5; i++) {
            pObj->mLanes[i].mColorIndex = -1;
            pObj->mLanes[i].mAnmIndex = -1;
        }
    }

    if ((pObj->mState == 1 || pObj->mState == 2) && !pObj->field_0x4) {
        pObj->mpLayout->startDynAnmOut(frame);
        pObj->mState = 3;
    }

    if (pObj->mState == 1 && pObj->mpLayout->isFinishedDynAnmIn()) {
        pObj->mState = 2;
    }

    if (pObj->mState == 3 && pObj->mpLayout->isFinishedDynAnmOut()) {
        pObj->mState = 0;
    }

    for (int i = 0; i < 5; i++) {
        s32 index = 1;
        if (i == pState->field_0xC40) {
            index = 0;
        }
        RPBowLane* pLane = &pObj->mLanes[i];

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
        if (i < pState->field_0xC40) {
            index = 0;
        } else {
            index = (pState->field_0xC60 % 4) + 1;
        }
        RPBowLane* pLane = &pObj->mLanes[i];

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
    x = pTable[pState->field_0xC1C * 2];
    y = pTable[pState->field_0xC1C * 2 + 1];

    nw4r::math::VEC2 v(x, y);
    pObj->mpLayout->calc();
}
