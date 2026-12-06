#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

#include <nw4r/lyt.h>

// Extern Functions
extern "C" void __dt__18IRPSysHostIOSocketFv(void* pSocket, int freeFlag);

/**
 * @brief Layout animation controller seen from the debug layout
 */
struct RPSportsKokeshiLytFrameCtrl {
    u8 mPlayMode;     // at 0x0
    u8 mFlags;        // at 0x1
    s16 mIsEnabled;   // at 0x2
    s16 mStartFrame;  // at 0x4
    s16 mEndFrame;    // at 0x6
    s16 mLoopFrame;   // at 0x8
    f32 mUpdateRate;  // at 0xC
    f32 mFrame;       // at 0x10
};

/**
 * @brief Layout animation object seen from the debug layout
 */
struct RPSportsKokeshiLytAnm {
    void* mpAnimTrans;                       // at 0x0
    RPSportsKokeshiLytFrameCtrl mFrameCtrl;  // at 0x4
};

/**
 * @brief Debug layout that shows a Mii's layout panes and animations
 */
struct RPSportsKokeshiLytDebug {
    RPSysLayout* mpLayout;         // at 0x0
    RPSysLayout* mpPaneLayout;     // at 0x4
    RPSysLytAnmObj* mpAnmObj;      // at 0x8
    u32 mSocketVtbl;               // at 0xC
    nw4r::lyt::Pane* mpPane;       // at 0x10
    nw4r::lyt::Pane* mpChildPane;  // at 0x14
    RPSysLytAnmObj* mpPaneAnmObj;  // at 0x18
    u32 mState;                    // at 0x1C
    u8 unk20;                      // at 0x20
    u8 unk21;                      // at 0x21
};

/**
 * @brief Destroys this layout and optionally frees it
 *
 * @param pThis Debug layout
 * @param freeFlag Whether the layout should be freed
 * @return Destroyed layout
 */
extern "C" void* fn_801CFC60(RPSportsKokeshiLytDebug* pThis,
                             int freeFlag) DECOMP_DONT_INLINE;

extern "C" void* fn_801CFC60(RPSportsKokeshiLytDebug* pThis, int freeFlag) {
    if (pThis != NULL) {
        __dt__18IRPSysHostIOSocketFv(&pThis->mSocketVtbl, 0);

        if (freeFlag > 0) {
            ::operator delete(pThis);
        }
    }

    return pThis;
}

/**
 * @brief Destroys this layout from the address of its host I/O socket
 *
 * @param pSocket Host I/O socket of the layout
 * @param freeFlag Whether the layout should be freed
 */
extern "C" void* fn_801CFCBC(void* pSocket, int freeFlag) {
    return fn_801CFC60((RPSportsKokeshiLytDebug*)((u8*)pSocket - 0xC), freeFlag);
}

/**
 * @brief Tests whether this layout is in its idle state
 *
 * @param pThis Debug layout
 */
extern "C" bool fn_801CFCC4(RPSportsKokeshiLytDebug* pThis) {
    return pThis->mState == 0;
}

/**
 * @brief Tests whether this layout has finished its animation
 *
 * @param pThis Debug layout
 */
extern "C" bool fn_801CFCD4(RPSportsKokeshiLytDebug* pThis) {
    return pThis->mState == 2;
}

/**
 * @brief Restarts the animation bound to this layout
 *
 * @param pThis Debug layout
 */
extern "C" void fn_801CFCE8(RPSportsKokeshiLytDebug* pThis) {
    pThis->mpLayout->unbindAllAnmObj();
    pThis->mpLayout->bindAnmObj(pThis->mpAnmObj);

    RPSportsKokeshiLytAnm* pAnmObj =
        (RPSportsKokeshiLytAnm*)pThis->mpAnmObj;

    pAnmObj->mFrameCtrl.mFrame = (f32)pAnmObj->mFrameCtrl.mStartFrame;
    pAnmObj->mFrameCtrl.mFlags = 0;
    pAnmObj->mFrameCtrl.mIsEnabled = 1;

    pThis->mState = 3;
}
