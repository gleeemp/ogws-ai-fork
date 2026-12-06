#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>

// Declarations of functions defined in other units
extern "C" void fn_801EB5BC(void* pSel, s32 state);
extern "C" void fn_801EB5E0(void* pSel, s32 state);
extern "C" void fn_801EB5F4(void* pSel);

/**
 * @brief Layout animation controller, as seen by this unit
 */
struct RPSportsFrameCtrl {
    u8 mPlayMode;    // at 0x0
    u8 mFlags;       // at 0x1
    s16 mIsEnabled;  // at 0x2
    s16 mStartFrame; // at 0x4
    s16 mEndFrame;   // at 0x6
    s16 mLoopFrame;  // at 0x8
    f32 mUpdateRate; // at 0xC
    f32 mFrame;      // at 0x10
};

/**
 * @brief Layout animation object, as seen by this unit
 */
struct RPSportsLytAnm {
    void* mpAnimTrans;            // at 0x0
    RPSportsFrameCtrl mFrameCtrl; // at 0x4
};

/**
 * @brief Animation selector of the layout, as seen by this unit
 */
struct RPSportsAnmSel {
    u32 field_0x00; // at 0x0
    u32 field_0x04; // at 0x4
    u32 field_0x08; // at 0x8
    u32 field_0x0C; // at 0xC
    u8 field_0x10;  // at 0x10
    u8 field_0x11;  // at 0x11
};

/**
 * @brief Object operated on by this unit
 */
struct Unk801EAF88 {
    u8 pad_00[0x8];             // at 0x0
    RPSportsAnmSel* pAnmSel;    // at 0x8
    u8 pad_0C[0x4];             // at 0xC
    RPSysLayout* pLayout;       // at 0x10
    RPSysLytAnmObj* pAnmObj0;   // at 0x14
    RPSysLytAnmObj* pAnmObj1;   // at 0x18
    RPSysLytAnmObj* pAnmObj2;   // at 0x1C
    RPSysLytAnmObj* pAnmObj3;   // at 0x20
};

/**
 * @brief Resets the controller of one animation to the start of its range
 *
 * @param pAnmObj Animation object
 */
static void ResetAnmFrame(RPSysLytAnmObj* pAnmObj) {
    RPSportsFrameCtrl* pFrameCtrl = &((RPSportsLytAnm*)pAnmObj)->mFrameCtrl;

    pFrameCtrl->mFrame = (f32)pFrameCtrl->mStartFrame;
    pFrameCtrl->mFlags = 0;
}

/**
 * @brief Stops the controller of one animation
 *
 * @param pAnmObj Animation object
 */
static void StopAnmFrame(RPSysLytAnmObj* pAnmObj) {
    ((RPSportsLytAnm*)pAnmObj)->mFrameCtrl.mIsEnabled = 0;
}

/**
 * @brief Moves the controller of one animation to the specified frame
 *
 * @param pAnmObj Animation object
 * @param frame Frame to move to
 */
static void SetAnmFrame(RPSysLytAnmObj* pAnmObj, f32 frame) {
    ((RPSportsLytAnm*)pAnmObj)->mFrameCtrl.mFrame = frame;
}

/**
 * @brief Plays the third animation of the layout from its first frame
 *
 * @param pObj Object
 */
extern "C" void fn_801EAF88(Unk801EAF88* pObj) {
    RPSportsLytAnm* pAnm;

    pObj->pLayout->unbindAllAnmObj();
    pObj->pLayout->bindAnmObj(pObj->pAnmObj2);

    pAnm = (RPSportsLytAnm*)pObj->pAnmObj2;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;
}

/**
 * @brief Switches the animation selector to its third state when the second
 * animation has finished
 *
 * @param pObj Object
 */
extern "C" void fn_801EAFFC(Unk801EAF88* pObj) {
    RPSportsLytAnm* pAnm = (RPSportsLytAnm*)pObj->pAnmObj1;

    if (pAnm->mFrameCtrl.mFlags & 1) {
        fn_801EB5E0(pObj->pAnmSel, 3);
    }
}

/**
 * @brief Plays the second animation of the layout from its first frame
 *
 * @param pObj Object
 */
extern "C" void fn_801EB01C(Unk801EAF88* pObj) {
    RPSportsLytAnm* pAnm;

    pObj->pLayout->unbindAllAnmObj();
    pObj->pLayout->bindAnmObj(pObj->pAnmObj1);

    pAnm = (RPSportsLytAnm*)pObj->pAnmObj1;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;
}

/**
 * @brief Switches the animation selector to its second state once the first
 * animation has finished and the save data is written
 *
 * @param pObj Object
 */
extern "C" void fn_801EB090(Unk801EAF88* pObj) {
    RPSportsLytAnm* pAnm = (RPSportsLytAnm*)pObj->pAnmObj0;

    if ((pAnm->mFrameCtrl.mFlags & 1) != 0 &&
        RPSysSaveDataMgr::instance()->isAsyncFinish()) {
        fn_801EB5E0(pObj->pAnmSel, 2);
    }
}

/**
 * @brief Plays the first animation of the layout from its first frame
 *
 * @param pObj Object
 */
extern "C" void fn_801EB0E4(Unk801EAF88* pObj) {
    RPSportsLytAnm* pAnm;

    pObj->pLayout->unbindAllAnmObj();
    pObj->pLayout->bindAnmObj(pObj->pAnmObj0);

    pAnm = (RPSportsLytAnm*)pObj->pAnmObj0;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;
}

/**
 * @brief Updates the animation selector and recalculates the layout
 *
 * @param pObj Object
 */
extern "C" void fn_801EB158(Unk801EAF88* pObj) {
    fn_801EB5F4(pObj->pAnmSel);

    if (pObj->pAnmSel->field_0x00 != 0) {
        pObj->pLayout->calc();
    }
}

/**
 * @brief Stops every animation of the layout and rewinds them
 *
 * @param pObj Object
 */
extern "C" void fn_801EB1A0(Unk801EAF88* pObj) {
    fn_801EB5BC(pObj->pAnmSel, 0);

    ResetAnmFrame(pObj->pAnmObj0);
    StopAnmFrame(pObj->pAnmObj0);
    SetAnmFrame(pObj->pAnmObj0, 0.0f);
    ResetAnmFrame(pObj->pAnmObj1);
    StopAnmFrame(pObj->pAnmObj1);
    SetAnmFrame(pObj->pAnmObj1, 0.0f);
    ResetAnmFrame(pObj->pAnmObj2);
    StopAnmFrame(pObj->pAnmObj2);
    SetAnmFrame(pObj->pAnmObj2, 0.0f);
    ResetAnmFrame(pObj->pAnmObj3);
    StopAnmFrame(pObj->pAnmObj3);
    SetAnmFrame(pObj->pAnmObj3, 0.0f);

    pObj->pLayout->unbindAllAnmObj();

    ((RPSportsLytAnm*)pObj->pAnmObj2)->mFrameCtrl.mPlayMode =
        RPSysFrameCtrl::EPlayMode_Loop;
}
