#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>
#include <Pack/RPKernel/RPSysLayout.h>

#include <cstdio>

#define nullptr 0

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
