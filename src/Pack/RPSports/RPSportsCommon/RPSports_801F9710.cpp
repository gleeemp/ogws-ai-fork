#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPSportsCommon/Unk801CBB00.h>
#include <Pack/RPSystem/RPSysQueuedScene.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>
#include <egg/gfxe.h>
#include <nw4r/lyt.h>
#include <nw4r/math.h>
#include <types.h>

/**
 * @brief Object with a virtual table at 0x0
 */
class Unk801FA5B8Vt {
public:
    virtual void mUnk08(s32 arg); // at 0x8
    virtual void mUnk0C();       // at 0xC
    virtual void mUnk10();       // at 0x10
    virtual void mUnk14();       // at 0x14
};

/**
 * @brief Cursor screen object
 * @details One class the cursor units all touch: fn_801FA014, fn_801FA610,
 * fn_801FA6D8, fn_801FA9B8 and fn_801F9784 view the same object.
 */
struct Unk801FA014Obj {
    u8 pad_00[0x4];                  // at 0x0
    s32 mUnk4;                       // at 0x4
    u8 pad_08[0x40 - 0x8];           // at 0x8
    // fabricated: the alpha stores at 0xB4 name the type
    nw4r::lyt::Pane* mpPanes[4];     // at 0x40
    RPSysLytTextBox* mpTextBoxes[7]; // at 0x50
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
    u8 pad_B8[0xC0 - 0xB8];          // at 0xB8
    s32 mUnkC0;                      // at 0xC0
    s32 mUnkC4;                      // at 0xC4
    s32 mUnkC8;                      // at 0xC8
    s32 mUnkCC;                      // at 0xCC
    s32 mUnkD0;                      // at 0xD0
    u8 mUnkD4;                       // at 0xD4
    u8 mUnkD5;                       // at 0xD5
    u8 mUnkD6;                       // at 0xD6
    u8 pad_D7[0xD8 - 0xD7];          // at 0xD7
    s32 mUnkD8;                      // at 0xD8
    void* mpUnkDC;                   // at 0xDC
    nw4r::math::VEC2 mCursorPos;     // at 0xE0
    nw4r::math::VEC2 mScreenPos;     // at 0xE8
    RPSysLayout* mpLayout;           // at 0xF0
    RPSysLytAnmObj* mpAnm;           // at 0xF4
    Unk801FA5B8Vt mUnkF8;            // at 0xF8
    u8 pad_FC[0x5A4 - 0xFC];         // at 0xFC
    RPSysMessage* mpMessageA;        // at 0x5A4
    RPSysMessage* mpMessageB;        // at 0x5A8
    RPSysLytResAccessor* mpAccessor; // at 0x5AC
    Unk801FA5B8Vt* mpUnk5B0;         // at 0x5B0
    char unk5B4[0x18];               // at 0x5B4
};

/**
 * @brief Object read by fn_801F99C0
 */
struct Unk801F99C0Obj {
    u8 pad_00[0x98];             // at 0x0
    void* mp98;                  // at 0x98
    u8 pad_9C[0x54];             // at 0x9C
    RPSysLayout* mpLayout;       // at 0xF0
};

// Declarations of functions defined in other units
extern "C" s32 fn_801CE28C(void* pObj, void* pPos, RPSysLayout* pLayout);
extern "C" void fn_801F9BA0(Unk801FA014Obj* pObj, RPSysLayout* pLayout, s16 frame,
                            RPSysLytAnmObj* pAnm);
extern "C" char lbl_80388624[];

/**
 * @brief Empty stub
 */
extern "C" void fn_801FA5B4() {}

/**
 * @brief Draws the layout and its sub objects
 */
extern "C" void fn_801FA5B8(Unk801FA014Obj* pObj) {
    pObj->mpLayout->draw();
    pObj->mpUnk5B0->mUnk14();
    pObj->mUnkF8.mUnk14();
}

/**
 * @brief Converts a position to normalized screen coordinates
 */
extern "C" void fn_801F9710(nw4r::math::VEC2* pOut, u32 unused,
                            const nw4r::math::VEC2* pIn) DECOMP_DONT_INLINE {
    (void)unused;
    pOut->x = pIn->x / (f32)(u16)((u32)EGG::Screen::GetSizeXMax() >> 1);
    pOut->y = pIn->y / (f32)(u16)((u32)EGG::Screen::GetSizeYMax() >> 1);
}

/**
 * @brief Copies the position and hands it to the layout helper
 */
extern "C" s32 fn_801F99C0(Unk801F99C0Obj* pObj, const u32* pPos)
    DECOMP_DONT_INLINE {
    u32 pos[2] = {pPos[0], pPos[1]};
    return fn_801CE28C(pObj->mp98, pos, pObj->mpLayout);
}

/**
 * @brief Creates the layout resource accessor
 */
extern "C" void fn_801FAAF8(Unk801FA014Obj* pObj) {
    pObj->mpAccessor = RPSysLytResAccessor::create(NULL);
}

/**
 * @brief Frees an object when a size is given
 */
extern "C" void* fn_801FAB2C(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" u8* spActiveController__19RPSysCoreController;

struct Unk801FA610Obj {
    u8 pad_00[0xD8];           // at 0x0
    s32 fieldD8;               // at 0xD8
    void* fieldDC;             // at 0xDC
    u8 pad_E0[0xF0 - 0xE0];     // at 0xE0
    RPSysLayout* mpLayout;     // at 0xF0
    u8 pad_F4[0x4];            // at 0xF4
    Unk801FA5B8Vt mUnkF8;      // at 0xF8
    u8 pad_FC[0x5A4 - 0xFC];    // at 0xFC
    u32 field5A4;              // at 0x5A4
    u8 pad_5A8[0x5B0 - 0x5A8];  // at 0x5A8
    Unk801FA5B8Vt* mpUnk5B0;    // at 0x5B0
};

struct Unk803885C8 {
    u32 mMessages[0x10][2]; // at 0x0
};

extern "C" const Unk803885C8 lbl_803885C8;
extern "C" void fn_801FA420(Unk801FA014Obj* pObj);
extern "C" void fn_801D79F0(void* p);
extern "C" void fn_801D6AE4(void* p1, s32 a, s32 b, s32 c, s32 d, ...);

extern "C" void fn_801C8A08(void* p, void* arg);

extern "C" void fn_801FA610(Unk801FA610Obj* pObj) {
    fn_801FA420((Unk801FA014Obj*)pObj);
    s32 count = pObj->fieldD8;
    if (count == 0) {
        fn_801D79F0(pObj->mpUnk5B0);
        fn_801D6AE4(pObj->mpUnk5B0, 0, pObj->field5A4, lbl_803885C8.mMessages[7][0],
                    lbl_803885C8.mMessages[7][1], 0);
        pObj->fieldD8 = pObj->fieldD8 - 1;
    } else if (count > 0) {
        pObj->fieldD8 = count - 1;
    }
    pObj->mpLayout->calc();
    if (pObj->fieldDC != 0) {
        fn_801C8A08(&pObj->mUnkF8, (void*)pObj->fieldDC);
    }
    pObj->mUnkF8.mUnk10();
    pObj->mpUnk5B0->mUnk10();
}


/**
 * @brief Controller state copied by fn_801F9784
 */
struct Unk801F9784Ctrl {
    u32 pad_00[0x17];   // at 0x0
    u8 pad_5C[0x2];     // at 0x5C
    s8 field5E;         // at 0x5E
    u8 pad_5F[0x84 - 0x5F]; // at 0x5F
};

/**
 * @brief Object updated by fn_801F9784
 */
struct Unk801F9784Obj {
    u8 pad_00[0xE0];             // at 0x0
    nw4r::math::VEC2 mCursorPos; // at 0xE0
    nw4r::math::VEC2 mScreenPos; // at 0xE8
};

/**
 * @brief Projects the active cursor position to screen coordinates
 */
extern "C" s32 fn_801F9784(Unk801F9784Obj* pObj) DECOMP_DONT_INLINE {
    Unk801F9784Ctrl ctrl =
        *(Unk801F9784Ctrl*)(spActiveController__19RPSysCoreController + 0x14);

    pObj->mCursorPos.x = -5000.0f;
    pObj->mCursorPos.y = -5000.0f;

    if (ctrl.field5E > 0) {
        const EGG::Vector2f& rCursor =
            RPSysCursorDrawMgr::instance()->getActiveCursorPos();
        pObj->mCursorPos.x = rCursor.x;
        pObj->mCursorPos.y = rCursor.y;

        nw4r::math::VEC2 pos = pObj->mCursorPos;
        nw4r::math::VEC2 screen;

        fn_801F9710(&screen, (u32)pObj, &pos);

        pObj->mScreenPos.x = screen.x;
        pObj->mScreenPos.y = screen.y;

        return 1;
    }

    return 0;
}
















/**
 * @brief View of the audio manager up to the stream handle
 */
struct UnkAudioMgrView {
    u8 pad_00[0x924];                     // at 0x0
    nw4r::snd::SoundHandle mHandleStream; // at 0x924
};

extern "C" void fn_801C8330(nw4r::math::VEC2* pOut, void* pCursor);
extern "C" void fn_801C9778(void* pCursor, s32 enable);
extern "C" u8 fn_801CDE0C(void* pCounter);
extern "C" s32 fn_801CE040(void* pMgr, s32 index);
extern "C" s32 fn_801CE134(void* pMgr, s32 index);
extern "C" void fn_801CE31C(void* pMgr, s32 index, s32 mode,
                            RPSysLayout* pLayout);
extern "C" u32 fn_801D0120(s32 playerNo);
extern "C" s32 fn_801F9848(Unk801FA014Obj* pObj, s32 index);
extern "C" void fn_801F95A0(Unk801FA014Obj* pObj, s32 index,
                            nw4r::math::VEC2 pos);
extern "C" void fn_801F9E48(Unk801FA014Obj* pObj, s32 index);

/**
 * @brief Cursor pane and animation names
 * @details One row of pane names per cursor item, the animation sets of the
 * menu items, then the animations of the four panes.
 */
struct Unk803C2E68 {
    const char* mItemPaneNames[7][3]; // at 0x0
    const char* mMenuAnmNames[3][3];  // at 0x54
    const char* mCursorAnmNames[4];   // at 0x78
};

extern "C" const Unk803C2E68 lbl_803C2E68;
const char* lbl_803C2EF0[4] = {
    "P_tevLine_00",
    "P_image43_00",
    "P_image169_00",
    "W_textBg_00",
};
const char* lbl_803C2F00[8] = {
    "T_bName_00",
    "T_bName_01",
    "T_bName_02",
    "T_bName_03",
    "T_bName_04",
    "T_title_00",
    "T_title_01",
    "??????",
};

extern "C" void* fn_801CBB00(void* pObj);
extern "C" void* fn_801CE528(void* pObj);
extern "C" void fn_801CB51C(Unk801CBB00* pObj, s32 index, u32 value);
extern "C" void fn_801CB524(Unk801CBB00* pObj, s32 index, u32 value);
extern "C" void fn_801CB56C(Unk801CBB00* pObj, nw4r::lyt::Pane* pPane);
extern "C" void fn_801CB574(Unk801CBB00* pObj, nw4r::lyt::Pane* pPane);
extern "C" void fn_801CB57C(Unk801CBB00* pObj, s32 index,
                            RPSysLytAnmObj* pAnm);
extern "C" void fn_801CDD90(void* pCounter, s32 level);
extern "C" void fn_801CDDFC(void* pCounter, s32 value);
extern "C" void fn_801CE228(void* pObj, RPSysLayout* pLayout);
extern "C" void fn_801CE404(void* pObj, u32 key, void* pValue);
extern "C" s32 fn_801EC6D4();

// TODO(fork): 96.01% registers: the nested else-chain reproduces retail's shared
// compare; the last two zero-stores still fall into the dead test where retail
// branches over it, and the inlined SetVisible(true) keeps the flag byte in r5
// where retail loads it into r0.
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
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->getFrameCtrl().mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;
    pObj->mpAnims[0]->mFrameCtrl.mPlayMode = RPSysFrameCtrl::EPlayMode_Loop;

    s32 item = pObj->mUnkC8;

    if (item < 5) {
        pObj->mUnk80 = item;
    } else {
        pObj->mUnk80 = 0;

        if (item < 5) {
            pObj->mUnk84 = item;
        } else {
            pObj->mUnk84 = 0;

            if (item < 5) {
                pObj->mUnk88 = item;
            } else {
                pObj->mUnk88 = 0;
            }
        }
    }

    pObj->mUnk8C = 5;
    pObj->mUnk90 = 1;
    pObj->mUnk94 = 1;
}

// TODO(fork): 92.91% registers: the frame now matches (0x30); the callee-saved
// set does not (r25-r31 here against r22-r31 in retail, which keeps one pointer
// per mMenuAnmNames row), so every register name is shifted.
/**
 * @brief Creates the cursor items and their animation objects
 *
 * @param pObj Cursor object
 * @param pLayout Layout the cursor belongs to
 * @param frame First frame of the cursor animation (unused)
 * @param pAnm Cursor animation (unused)
 */
extern "C" void fn_801F9BA0(Unk801FA014Obj* pObj, RPSysLayout* pLayout,
                            s16 frame, RPSysLytAnmObj* pAnm) {
    void* p;

    (void)frame;
    (void)pAnm;

    p = ::operator new(0x324);
    if (p != NULL) {
        p = fn_801CE528(p);
    }
    pObj->mpUnk98 = p;

    for (s32 i = 0; i < 7; i++) {
        p = ::operator new(0xBC);
        if (p != NULL) {
            p = fn_801CBB00(p);
        }
        pObj->mpUnk9C[i] = (Unk801CBB00*)p;

        if (i < 5) {
            const char* const* pMenuAnm = lbl_803C2E68.mMenuAnmNames[0];
            fn_801CB57C(pObj->mpUnk9C[i], 2,
                        pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                              pMenuAnm[0]));
            fn_801CB57C(pObj->mpUnk9C[i], 1,
                        pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                              pMenuAnm[1]));
            fn_801CB57C(pObj->mpUnk9C[i], 3,
                        pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                              pMenuAnm[2]));

            fn_801CB524(pObj->mpUnk9C[i], 1, 2);
            fn_801CB51C(pObj->mpUnk9C[i], 2, 2);

            pObj->mpUnk9C[i]->mUnkB6 = 1;
        } else if (i < 7) {
            if (i == 5) {
                const char* const* pMenuAnm = lbl_803C2E68.mMenuAnmNames[1];
                fn_801CB57C(
                    pObj->mpUnk9C[i], 2,
                    pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                          pMenuAnm[0]));
                fn_801CB57C(
                    pObj->mpUnk9C[i], 1,
                    pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                          pMenuAnm[1]));
                fn_801CB57C(
                    pObj->mpUnk9C[i], 3,
                    pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                          pMenuAnm[2]));

                fn_801CB524(pObj->mpUnk9C[i], 1, 2);
                fn_801CB51C(pObj->mpUnk9C[i], 2, 2);

                pObj->mpUnk9C[i]->mUnkB5 = 0;
                pObj->mpUnk9C[i]->mUnkB6 = 1;
            } else {
                const char* const* pMenuAnm = lbl_803C2E68.mMenuAnmNames[2];
                fn_801CB57C(
                    pObj->mpUnk9C[i], 2,
                    pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                          pMenuAnm[0]));
                fn_801CB57C(
                    pObj->mpUnk9C[i], 1,
                    pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                          pMenuAnm[1]));
                fn_801CB57C(
                    pObj->mpUnk9C[i], 3,
                    pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                          pMenuAnm[2]));

                fn_801CB524(pObj->mpUnk9C[i], 1, 2);
                fn_801CB51C(pObj->mpUnk9C[i], 2, 2);

                pObj->mpUnk9C[i]->mUnkB5 = 0;
            }
        }
    }

    for (s32 i = 0; i < 4; i++) {
        pObj->mpAnims[i] = pLayout->createAnmObj(
            NULL, pObj->mpAccessor, lbl_803C2E68.mCursorAnmNames[i]);
    }
}

/**
 * @brief Switches the cursor from one item to another
 * @details Hides the pane of the item the cursor leaves, shows the pane of the
 * item it enters and rewrites that item's text box and animation frame.
 *
 * @param pObj Cursor object
 * @param index Item the cursor points at
 */
extern "C" void fn_801F9E48(Unk801FA014Obj* pObj, s32 index) {
    s32 lastPane = -1;
    s32 pane = -1;
    s32 frame = 0;

    if (pObj->mUnkD0 != -1) {
        if (pObj->mUnkD0 < 5) {
            if (fn_801EC6D4() == 0) {
                lastPane = 1;
            } else {
                lastPane = 2;
            }
        } else if (pObj->mUnkD0 < 7) {
            lastPane = 3;
        }
    }

    if (index != -1) {
        if (index < 5) {
            if (fn_801EC6D4() == 0) {
                pane = 1;
            } else {
                pane = 2;
            }
        } else if (index < 7) {
            pane = 3;

            if (fn_801EC6D4() == 0) {
                frame = (index - 5) * 10;
            } else {
                frame = (index - 5) * 10 + 20;
            }
        }
    }

    if (lastPane != -1) {
        pObj->mpPanes[lastPane]->SetVisible(false);
    }

    if (index != pObj->mUnkD0) {
        fn_801CDD90(pObj->unk5B4, 2);
    }

    if (pane != -1) {
        RPSysLytAnmObj* pAnm = pObj->mpAnims[pane];

        pObj->mpPanes[pane]->SetVisible(true);

        if (pane < 3) {
            pAnm->mFrameCtrl.mIsEnabled = 0;
            pAnm->mFrameCtrl.mFrame = (f32)(index * 10);
        } else {
            pObj->mpTextBoxes[index]->setMessage(
                pObj->mpMessageB, lbl_803885C8.mMessages[index][0],
                lbl_803885C8.mMessages[index][1], 0);

            pAnm->mFrameCtrl.mIsEnabled = 0;
            pAnm->mFrameCtrl.mFrame = (f32)frame;
        }
    }
}

/**
 * @brief Walks the cursor along the item grid from the held buttons
 * @details The cursor only moves along one of the three columns of the item
 * grid at a time: the held direction picks the column, and the item index is
 * wrapped into the item count of that column.
 *
 * @param pObj Cursor object
 * @param index Item the cursor points at
 * @return Item the cursor points at after this frame
 */
extern "C" s32 fn_801F9848(Unk801FA014Obj* pObj, s32 index) {
    s32 dx = 0;
    s32 dy = 0;

    if (pObj->mUnkD5 == 1) {
        s32 item = pObj->mUnkCC;

        if (item < 5) {
            dx = 0;
            dy = 0;
        } else if (item < 7) {
            dx = item - 4;
            dy = 0;
        }

        u32 hold = RPSysCoreController::getActiveController()->mCursorHold;

        if (hold & 0x10008) {
            dy = dy - 1;
        }
        if (hold & 0x40001) {
            dx = dx - 1;
        }
        if (hold & 0x80002) {
            dx++;
        }
        if (hold & 0x20004) {
            dy++;
        }

        s32 count = (&pObj->mUnk8C)[((dx + 3) % 3)];
        s32 row = (&pObj->mUnk80)[((dx + 3) % 3)];
        s32 next = (row + (dy + (&pObj->mUnk8C)[((dx + 3) % 3)])) % count;

        s32 wrapped = dx + 3;
        if ((wrapped % 3) == 0) {
            pObj->mUnkCC = next;
            pObj->mUnk80 = next;
        } else if ((wrapped % 3) < 3) {
            pObj->mUnkCC = (wrapped % 3) + 4;
            pObj->mUnk84 = 0;
            pObj->mUnk88 = 0;
        }

        return pObj->mUnkCC;
    }

    u32 hold = RPSysCoreController::getActiveController()->mCursorHold;

    if ((hold & 0x10008) || (hold & 0x20004) || (hold & 0x40001) ||
        (hold & 0x80002)) {
        s32 item = pObj->mUnkC4;

        pObj->mUnkD5 = 1;
        pObj->mUnkCC = item;

        if (item < 5) {
            pObj->mUnk80 = item;
        } else if (item < 7) {
            pObj->mUnk84 = 0;
            pObj->mUnk88 = 0;
        }

        return item;
    }

    return index;
}

// TODO(fork): 99.46% registers: the name pointer and the audio manager swap
// r29/r30, and the VEC2 temporaries take 0x30/0x28 where retail uses 0x10/0x08.
// The extra test on the else branch is retail's: its else body opens with a
// branch on the flags the `index != -1` test left, which a plain `else` cannot
// produce, and both paths guard the second fn_801CE31C block the same way.
/**
 * @brief Updates the cursor selection of the object
 */
extern "C" void fn_801FA014(Unk801FA014Obj* pObj) {
    if (pObj->mState == 4) {
        if (--pObj->mUnkC0 < 0) {
            pObj->mUnk4 = 2;
        }
        return;
    }

    fn_801C9778(&pObj->mUnkF8, 0);

    if ((RPSysCoreController::getActiveController()->mCoreStatus[0].trig &
         0x800) != 0 &&
        pObj->mUnkD0 != -1) {
        const char* pName = lbl_80388624 + 0x2BA;

        if (pObj->mUnkD5 == 1) {
            nw4r::math::VEC2 dpdPos;
            fn_801C8330(&dpdPos, &pObj->mUnkF8);
            RPSndAudioMgr::instance()->startPointCursorSe(
                pName, dpdPos, 0.5f,
                fn_801D0120(RPSysCoreController::getActiveController()->mPlayerNo));
        } else {
            RPSndAudioMgr::instance()->startPointCursorSe(
                pName, pObj->mScreenPos, 0.5f,
                fn_801D0120(RPSysCoreController::getActiveController()->mPlayerNo));
        }

        pName = lbl_80388624 + 0x2D5;

        if (pObj->mUnkD5 == 1) {
            nw4r::math::VEC2 dpdPos;
            fn_801C8330(&dpdPos, &pObj->mUnkF8);
            RPSndAudioMgr::instance()->startPointCursorSe(
                pName, dpdPos, 0.5f,
                fn_801D0120(RPSysCoreController::getActiveController()->mPlayerNo));
        } else {
            RPSndAudioMgr::instance()->startPointCursorSe(
                pName, pObj->mScreenPos, 0.5f,
                fn_801D0120(RPSysCoreController::getActiveController()->mPlayerNo));
        }

        s32 sel = pObj->mUnkD0;
        pObj->mState = 4;
        fn_801CE31C(pObj->mpUnk98, sel, 3, pObj->mpLayout);
        pObj->mUnkC0 = fn_801CE040(pObj->mpUnk98, sel);

        if (pObj->mUnkD0 == 6) {
            if (((UnkAudioMgrView*)RPSndAudioMgr::instance())
                    ->mHandleStream.IsAttachedSound()) {
                ((UnkAudioMgrView*)RPSndAudioMgr::instance())
                    ->mHandleStream.Stop(30);
            }
        } else if (pObj->mUnkD0 == 5) {
            if (((UnkAudioMgrView*)RPSndAudioMgr::instance())
                    ->mHandleStream.IsAttachedSound()) {
                ((UnkAudioMgrView*)RPSndAudioMgr::instance())
                    ->mHandleStream.Stop(30);
            }
        }

        return;
    }

    nw4r::math::VEC2 point = pObj->mCursorPos;

    s32 index = fn_801F99C0((Unk801F99C0Obj*)pObj, (const u32*)&point);

    if (index != -1) {
        if (index != pObj->mUnkD0 || pObj->mUnkD5 == 1) {
            RPSysCoreController::getActiveController()->rumble(
                RPSysCoreController::ERumblePattern_Cursor);
            fn_801F95A0(pObj, index, pObj->mScreenPos);
        }

        pObj->mUnkD5 = 0;

        if (pObj->mUnkD0 != index) {
            if (pObj->mUnkD0 != -1) {
                fn_801CE31C(pObj->mpUnk98, pObj->mUnkD0, 2, pObj->mpLayout);
            }

            if (index != -1) {
                fn_801CE31C(pObj->mpUnk98, index, 1, pObj->mpLayout);
                pObj->mpUnkDC = (void*)fn_801CE134(pObj->mpUnk98, index);

                if (pObj->mpUnkDC != NULL) {
                    fn_801C8A08(&pObj->mUnkF8, pObj->mpUnkDC);
                }
            }

            fn_801F9E48(pObj, index);
        }
    } else if (index == -1) {
        index = fn_801F9848(pObj, index);

        if (pObj->mUnkD5 == 1) {
            fn_801C9778(&pObj->mUnkF8, 1);
        }

        if (pObj->mUnkD0 != index) {
            if (pObj->mUnkD0 != -1) {
                fn_801CE31C(pObj->mpUnk98, pObj->mUnkD0, 2, pObj->mpLayout);
            }

            if (index != -1) {
                fn_801CE31C(pObj->mpUnk98, index, 1, pObj->mpLayout);
                pObj->mpUnkDC = (void*)fn_801CE134(pObj->mpUnk98, index);

                if (pObj->mpUnkDC != NULL) {
                    fn_801C8A08(&pObj->mUnkF8, pObj->mpUnkDC);
                }
            }

            fn_801F9E48(pObj, index);
        }

        if (index != pObj->mUnkD0 && index != -1) {
            nw4r::math::VEC2 dpdPos;
            fn_801C8330(&dpdPos, &pObj->mUnkF8);
            fn_801F95A0(pObj, index, dpdPos);
        }
    }

    pObj->mUnkD0 = index;

    if (index != -1) {
        pObj->mUnkC4 = index;
    }

    for (s32 i = 0; i < 4; i++) {
        u8 alpha = fn_801CDE0C(pObj->unk5B4);
        pObj->mpPanes[i]->SetAlpha(alpha);
    }
}

// TODO(fork): 99.01% registers: the switch's out-of-range path needs a second
// `b` to the epilogue that retail kept after the dispatch tree, and no empty or
// returning `default:` block reproduces it here.
/**
 * @brief Moves the cursor while the mode it is in is counting down
 * @details In mode 0 the cursor runs down the frames of the item it points at
 * before it picks up a new one; mode 1 only refreshes the selection.
 *
 * @param pObj Cursor object
 */
extern "C" void fn_801FA420(Unk801FA014Obj* pObj) {

    pObj->mUnkD4 = fn_801F9784((Unk801F9784Obj*)pObj);

    switch (pObj->mUnk4) {
    case 0:
        if (pObj->mUnkC0 < 0) {
            pObj->mUnk4 = 1;
            pObj->mUnkD4 = 0;
            pObj->mUnkD5 = 1;
            pObj->mUnkD0 = -1;
            pObj->mUnkCC = pObj->mUnkC8;
            pObj->mUnkD6 = 0;
            fn_801CDD90(pObj->unk5B4, 2);

            fn_801F9784((Unk801F9784Obj*)pObj);

            nw4r::math::VEC2 point = pObj->mCursorPos;

            s32 index = fn_801F99C0((Unk801F99C0Obj*)pObj,
                                    (const u32*)&point);

            if (index == -1) {
                if (pObj->mUnkD0 != index) {
                    if (pObj->mUnkD0 != -1) {
                        fn_801CE31C(pObj->mpUnk98, pObj->mUnkD0, 2,
                                    pObj->mpLayout);
                    }

                    if (index != -1) {
                        fn_801CE31C(pObj->mpUnk98, index, 1, pObj->mpLayout);
                        pObj->mpUnkDC =
                            (void*)fn_801CE134(pObj->mpUnk98, index);

                        if (pObj->mpUnkDC != NULL) {
                            fn_801C8A08(&pObj->mUnkF8, pObj->mpUnkDC);
                        }
                    }

                    fn_801F9E48(pObj, index);
                }
            }

            if (index != -1) {
                pObj->mUnkD5 = 1;
                fn_801FA014(pObj);
                fn_801F95A0(pObj, index, pObj->mScreenPos);
                fn_801C9778(&pObj->mUnkF8, 0);
            }
        } else {
            pObj->mUnkC0 = pObj->mUnkC0 - 1;
        }
        break;
    case 1:
        fn_801FA014(pObj);
        break;
    }
}

// TODO(fork): 99.16% registers: all instructions match; the saved registers
// of the text box loop and the audio tail rotate among r27-r30, and no
// declaration order tried (counter inside, outside or at the top of the
// function, hoisted table pointers) moves them to retail's numbering.
/**
 * @brief Initializes the cursor screen
 * @details Winds the cursor animation to its first frame, binds the text boxes
 * to their messages and starts the screen's stream.
 *
 * @param pObj Cursor object
 * @param pUnk5B0 Callback the cursor is drawn through
 */
extern "C" void fn_801FA6D8(Unk801FA014Obj* pObj, Unk801FA5B8Vt* pUnk5B0) {
    RPSysLytAnmObj* pAnm = pObj->mpAnm;

    pObj->mUnkC0 = pAnm->getFrameCtrl().mEndFrame - pAnm->getFrameCtrl().mStartFrame;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->getFrameCtrl().mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;

    pObj->mUnk4 = 0;
    pObj->mpUnk5B0 = pUnk5B0;

    // TODO(fork): what 0xC8 selects is not recovered; the cases are the scene
    // IDs the table in the retail listing covers.
    s32 mode;

    switch (RPSysQueuedScene::instance()->getNextSceneID()) {
    case RPSysSceneCreator::ESceneID_RPTnsScene:
        mode = 0;
        break;
    case RPSysSceneCreator::ESceneID_RPBsbScene:
        mode = 1;
        break;
    case RPSysSceneCreator::ESceneID_RPBowScene:
        mode = 2;
        break;
    case RPSysSceneCreator::ESceneID_RPGolScene:
    case RPSysSceneCreator::ESceneID_RPGolCourseSelectScene:
        mode = 3;
        break;
    case RPSysSceneCreator::ESceneID_RPBoxScene:
        mode = 4;
        break;
    case RPSysSceneCreator::ESceneID_RPSportsTrainingMenuScene:
        mode = 5;
        break;
    case RPSysSceneCreator::ESceneID_RPSportsPhysicalMenuScene:
    case RPSysSceneCreator::ESceneID_RPSportsPhysicalPreviewScene:
    case RPSysSceneCreator::ESceneID_RPSportsPhysicalResultScene:
        mode = 6;
        break;
    default:
        mode = 0;
        break;
    }

    pObj->mUnkC8 = mode;
    pObj->mUnkCC = mode;
    pObj->mUnkD0 = 0;
    pObj->mUnkC4 = 0;

    fn_801F9A00(pObj, pObj->mpLayout);

    pObj->mpUnkDC = NULL;
    pObj->mUnkD4 = 1;
    pObj->mUnkD5 = 0;

    pObj->mUnkF8.mUnk0C();
    pObj->mpUnk5B0->mUnk0C();

    pObj->mUnkD8 = 0x14;

    fn_801CE228(pObj->mpUnk98, pObj->mpLayout);

    for (s32 i = 0; i < 7; i++) {
        pObj->mpTextBoxes[i] = pObj->mpLayout->findTextBox(lbl_803C2F00[i]);
        pObj->mpTextBoxes[i]->setMessage(
            pObj->mpMessageB, lbl_803885C8.mMessages[i][0],
            lbl_803885C8.mMessages[i][1], 0);
    }

    pObj->mUnkD6 = 0;

    pObj->mCursorPos.x = 0.0f;
    pObj->mCursorPos.y = 0.0f;
    pObj->mScreenPos.x = 0.0f;
    pObj->mScreenPos.y = 0.0f;

    fn_801CDDFC(pObj->unk5B4, 0x28);
    fn_801CDD90(pObj->unk5B4, 2);

    RPSndAudioMgr::instance()->startStream(lbl_80388624 + 0x2F0);
}

/**
 * @brief Builds the button layout, animation and messages
 */
extern "C" void fn_801FA9B8(Unk801FA014Obj* pObj, EGG::Archive* pArchive,
                            s32 arg2) {
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, (const char*)(lbl_80388624 + 0x306), NULL);
    pObj->mpAccessor->mountArchive(pFile, NULL);

    pObj->mpLayout = RPSysLayout::create(NULL, pObj->mpAccessor, (const char*)(lbl_80388624 + 0x314));
    pObj->mpAnm = pObj->mpLayout->createAnmObj(NULL, pObj->mpAccessor, (const char*)(lbl_80388624 + 0x327));
    pObj->mpAnm->mFrameCtrl.mPlayMode = 0;
    pObj->mpLayout->bindAnmObjToPane(pObj->mpAnm, (const char*)(lbl_80388624 + 0x345), true);

    s16 startFrame = pObj->mpAnm->getFrameCtrl().mStartFrame;
    pObj->mUnkC0 = pObj->mpAnm->getFrameCtrl().mEndFrame - startFrame;
    fn_801F9BA0(pObj, pObj->mpLayout, startFrame, pObj->mpAnm);

    pObj->mUnkF8.mUnk08(arg2);

    void* pMessage = RPSysResourceManager::GetMessageResource((const char*)(lbl_80388624 + 0x350));
    pObj->mpMessageB = new RPSysMessage(pMessage, NULL);

    pMessage = RPSysResourceManager::GetMessageResource((const char*)(lbl_80388624 + 0x363));
    pObj->mpMessageA = new RPSysMessage(pMessage, NULL);
}
