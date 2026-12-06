#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

#include <nw4r/lyt.h>

#include <cstdio>

// Extern Functions
extern "C" void* fn_80353668(void* pSocket, int freeFlag);

//! Number of lanes tracked by the count layout
static const int LANE_COUNT = 10;
//! Number of ball color animations per lane
static const int BALL_COLOR_COUNT = 4;

/**
 * @brief Per-lane panes and animations of the count layout
 */
struct RPBowCountLane {
    RPSysLytAnmObj* mpAnmObjs[BALL_COLOR_COUNT]; // at 0x0
    s32 mColorIndex;                             // at 0x10
    nw4r::lyt::Pane* mpBallPane;                 // at 0x14
    nw4r::lyt::Pane* mpCheckPane;                // at 0x18
};

/**
 * @brief Bowling count layout
 * @details Shows the number of fallen pins and the ball color of each lane.
 */
struct RPBowCountLyt {
    void* mpVtbl;                 // at 0x0
    u8 unk4;                      // at 0x4
    u8 pad5[7];                   // at 0x5
    RPSysLayout* mpLayout;        // at 0xC
    u32 mState;                   // at 0x10
    nw4r::lyt::Pane* mpRootPane;  // at 0x14
    RPBowCountLane mLanes[LANE_COUNT]; // at 0x18
    RPSysLytTextBox* mpTexts[4];  // at 0x130
    void* mpUnk140;               // at 0x140
};

/**
 * @brief Destroys this layout from the address of its host I/O socket
 *
 * @param pSocket Host I/O socket of the layout
 * @param freeFlag Whether the layout should be freed
 */
extern "C" void* fn_803536C4(void* pSocket, int freeFlag) {
    return fn_80353668((u8*)pSocket - 0xC, freeFlag);
}

/**
 * @brief Tests whether this layout is in its idle state
 *
 * @param pThis Count layout
 */
extern "C" bool fn_803536CC(RPBowCountLyt* pThis) {
    return pThis->mState == 0;
}

/**
 * @brief Draws this layout
 *
 * @param pThis Count layout
 */
extern "C" void fn_803536DC(RPBowCountLyt* pThis) {
    pThis->mpLayout->draw();
}

/**
 * @brief Resets all lane animations of this layout
 *
 * @param pThis Count layout
 */
extern "C" void fn_80353AD8(RPBowCountLyt* pThis) {
    pThis->mpLayout->reset();
    pThis->mpLayout->unbindAllAnmObj();

    pThis->mState = 0;

    for (int i = 0; i < LANE_COUNT; i++) {
        pThis->mLanes[i].mColorIndex = -1;
    }
}

/**
 * @brief Creates the layout, its panes and its animations
 *
 * @param pThis Count layout
 * @param pAccessor Layout resource accessor
 * @param pArg Third creation parameter
 */
extern "C" void fn_80353B44(RPBowCountLyt* pThis,
                            RPSysLytResAccessor* pAccessor, void* pArg) {
    pThis->mpUnk140 = pArg;

    pThis->mpLayout =
        RPSysLayout::create(NULL, pAccessor, "bwgCount_01.brlyt");

    pThis->mpRootPane = pThis->mpLayout->findPane("RootPane");

    char name[64];
    RPBowCountLane* pLane = pThis->mLanes;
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
