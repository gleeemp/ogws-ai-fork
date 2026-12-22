#include <types.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPSportsCommon/Unk801CBB00.h>
#include <nw4r/lyt.h>

/**
 * @brief Cursor screen object, the fields fn_801F9A00 reads and writes
 */
struct Unk801FA014Obj {
    u8 pad_00[0x40];                 // at 0x0
    nw4r::lyt::Pane* mpPanes[4];     // at 0x40
    u8 pad_50[0x6C - 0x50];          // at 0x50
    RPSysLytAnmObj* mpAnims[4];      // at 0x6C
    s32 mState;                      // at 0x7C
    s32 mUnk80;                      // at 0x80
    s32 mUnk84;                      // at 0x84
    s32 mUnk88;                      // at 0x88
    s32 mUnk8C;                      // at 0x8C
    s32 mUnk90;                      // at 0x90
    s32 mUnk94;                      // at 0x94
    void* mpUnk98;                   // at 0x98
    Unk801CBB00* mpUnk9C[7];         // at 0x9C
    u8 pad_B8[0xC8 - 0xB8];          // at 0xB8
    s32 mUnkC8;                      // at 0xC8
};

/**
 * @brief Cursor pane and animation names
 */
struct Unk803C2E68 {
    const char* mItemPaneNames[7][3]; // at 0x0
    const char* mMenuAnmNames[3][3];  // at 0x54
    const char* mCursorAnmNames[4];   // at 0x78
};

extern "C" const Unk803C2E68 lbl_803C2E68;
extern "C" const char* lbl_803C2EF0[4];

extern "C" void fn_801CB56C(Unk801CBB00* pObj, nw4r::lyt::Pane* pPane);
extern "C" void fn_801CB574(Unk801CBB00* pObj, nw4r::lyt::Pane* pPane);
extern "C" void fn_801CE404(void* pObj, u32 key, void* pValue);

/**
 * @brief Binds the cursor items to their panes and animation objects
 *
 * @param pObj Cursor object
 * @param pLayout Layout the cursor belongs to
 */
extern "C" void fn_801F9A00(Unk801FA014Obj* pObj, RPSysLayout* pLayout) {
    pObj->mState = 0;

    for (s32 i = 0; i < 7; i++) {
        fn_801CB574(pObj->mpUnk9C[i],
                    pLayout->findPane(lbl_803C2E68.mItemPaneNames[i][0]));
        fn_801CB56C(pObj->mpUnk9C[i],
                    pLayout->findPane(lbl_803C2E68.mItemPaneNames[i][1]));
        fn_801CE404(pObj->mpUnk98, i, pObj->mpUnk9C[i]);
    }

    for (s32 i = 0; i < 4; i++) {
        pObj->mpPanes[i] = pLayout->findPane(lbl_803C2EF0[i]);
        pLayout->bindAnmObjToPane(pObj->mpAnims[i], pObj->mpPanes[i], true);
        pObj->mpPanes[i]->SetVisible(false);
    }

    pObj->mpPanes[0]->SetVisible(true);

    RPSysLytAnmObj* pAnm = pObj->mpAnims[0];
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;
    pAnm->mFrameCtrl.mPlayMode = RPSysFrameCtrl::EPlayMode_Loop;

    s32 item = pObj->mUnkC8;

    if (item < 5) {
        pObj->mUnk80 = item;
    } else {
        pObj->mUnk80 = 0;
    }

    pObj->mUnk84 = 0;
    pObj->mUnk88 = 0;
    pObj->mUnk8C = 5;
    pObj->mUnk90 = 1;
    pObj->mUnk94 = 1;
}
