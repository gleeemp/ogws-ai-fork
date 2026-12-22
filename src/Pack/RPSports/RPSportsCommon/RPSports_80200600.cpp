#include <types.h>

#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

#include <egg/core.h>
#include <nw4r/lyt.h>
#include <nw4r/math.h>

// Declarations of data defined in other units
extern s32 sTVMode__Q23EGG6Screen;
extern u16 sTVModeWidths__Q23EGG6Screen[2];

// Declarations of functions defined in other units
extern "C" void fn_80200418(void* pObj);
extern "C" void fn_801F18FC(void* pObj, void* pPos, s32 arg);
extern "C" s32 fn_801F9410(void* pMgr);
extern "C" void fn_801F1C2C(void* pObj);

// Declarations of data defined in other units
extern "C" void* lbl_804BF740;

/**
 * @brief Pane view used by fn_80200600 (fabricated)
 * @details The pane objects this function touches are nw4r::lyt::Pane, but it
 * reads their translation (at 0x2C), the global matrix elements at
 * 0x90/0xA0/0xB0 and the alpha bytes at 0xB4/0xB5 directly, so they are
 * modelled here by offset.
 */
struct Unk80200600Pane {
    u8 pad00[0x2C];                 // at 0x0
    nw4r::math::VEC3 mTranslate;    // at 0x2C
    u8 pad38[0x90 - 0x38];          // at 0x38
    f32 mUnk90;                     // at 0x90
    u8 pad94[0xA0 - 0x94];          // at 0x94
    f32 mUnkA0;                     // at 0xA0
    u8 padA4[0xB0 - 0xA4];          // at 0xA4
    f32 mUnkB0;                     // at 0xB0
    u8 mAlpha;                      // at 0xB4
    u8 mGlbAlpha;                   // at 0xB5
};

/**
 * @brief Object at 0x38 of an entry (fabricated)
 */
struct Unk80200600State {
    u8 pad00[0x80]; // at 0x0
    s32 mUnk80;     // at 0x80
};

/**
 * @brief Entry of the parallel arrays at 0x70 (fabricated)
 */
struct Unk80200600Entry {
    RPSysLayout* mpLayout;      // at 0x0
    u8 pad04[4];                // at 0x4
    Unk80200600Pane* mpPane;    // at 0x8
    u8 pad0C[0x18 - 0x0C];      // at 0xC
    nw4r::lyt::Pane* mpPane18;  // at 0x18
    u8 pad1C[0x34 - 0x1C];      // at 0x1C
    RPSysEffect* mpEffect;      // at 0x34
    Unk80200600State* mpUnk38;  // at 0x38
    s32 mUnk3C;                 // at 0x3C
    u8 pad40[0x5C - 0x40];      // at 0x40
    s32 mUnk5C;                 // at 0x5C
};

/**
 * @brief Cursor object updated by fn_80200600 (fabricated)
 * @details Named only by the offsets fn_80200600 uses: the layout at 0x24,
 * the animation objects at 0x28, their panes at 0x3C, the parallel pane and
 * entry arrays at 0x50 and 0x70, the state flags at 0x6C and the item count
 * and index at 0x80/0x84.
 */
struct Unk80200600 {
    u8 pad00[0x18];                          // at 0x0
    s32 mUnk18;                              // at 0x18
    u8 pad1C[0x24 - 0x1C];                   // at 0x1C
    RPSysLayout* mpLayout;                   // at 0x24
    RPSysLytAnmObj* mpAnmObjs[5];            // at 0x28
    nw4r::lyt::Pane* mpPanes[5];             // at 0x3C
    Unk80200600Pane* mpPanes50[7];           // at 0x50
    u32 mFlags;                              // at 0x6C
    Unk80200600Entry* mpEntries[4];          // at 0x70
    s32 mCount;                              // at 0x80
    s32 mIndex;                              // at 0x84
};

// TODO(fork): 93.58% registers: pObj, the loop induction pointer and the loop
// counter take rotated callee-saved registers (r31/r30/r29 instead of r29/r31/r30).
/**
 * @brief Resets the cursor entries and restarts the cursor animation
 *
 * @param pObj Object
 */
extern "C" void fn_80200A88(Unk80200600* pObj) {
    pObj->mFlags = 4;

    s32 i = 3;
    do {
        Unk80200600Entry* pEntry = pObj->mpEntries[i];
        pEntry->mpLayout->unbindAllAnmObj();

        if (pEntry->mUnk3C == 0) {
            if (pEntry->mpUnk38->mUnk80 == 2) {
                pEntry->mpPane18->SetVisible(true);
            } else {
                pEntry->mpPane18->SetVisible(false);
            }
        } else {
            pEntry->mpPane18->SetVisible(true);
        }
    } while (--i >= 0);

    s32 count = fn_801F9410(lbl_804BF740);
    pObj->mCount = count;
    if (count < 2) {
        pObj->mCount = 2;
    }

    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnmObjs[0], pObj->mpPanes[0], true);
    pObj->mpAnmObjs[0]->play(0);
    pObj->mpAnmObjs[0]->stop();
    pObj->mpAnmObjs[1]->play(0);
    pObj->mpAnmObjs[1]->stop();

    fn_801F1C2C(pObj);
    pObj->mUnk18 = 0;
    pObj->mIndex = 0x3C;
}

// TODO(fork): 97.36% scheduling: the instruction stream matches modulo
// register allocation; the remaining differences are block scheduling in the
// tail binds and final loop, the stack slots of the two loop vectors, and the
// FrameCtrl::restart magic-double reloc (local @ label vs lbl_804C2198).
/**
 * @brief Advances the cursor object one frame
 *
 * @param pObj Object
 */
extern "C" void fn_80200600(Unk80200600* pObj) {
    if ((pObj->mFlags & 1) != 0) {
        if ((pObj->mFlags & 2) == 0) {
            pObj->mFlags = (pObj->mFlags | 2) & ~0xC;
            fn_80200418(pObj);
            pObj->mpAnmObjs[0]->restart();
            pObj->mpAnmObjs[0]->mFrameCtrl.mPlayMode = 0;
            pObj->mpAnmObjs[0]->mFrameCtrl.mUpdateRate = 1.0f;
        } else if (pObj->mpAnmObjs[0]->isFinished()) {
            if ((pObj->mFlags & 4) == 0) {
                f32 fifty = 50.0f;
                f32 zero = 0.0f;
                s32 i = pObj->mCount - 1;
                do {
                    Unk80200600Entry* pEntry = pObj->mpEntries[i];
                    if (pEntry->mUnk5C == 0) {
                        nw4r::math::VEC3 pos(zero, fifty + pEntry->mpPane->mUnkA0, zero);
                        pEntry->mpEffect->create();
                        pEntry->mpEffect->setPos(pos);
                        pEntry->mpEffect->update();
                    } else {
                        pEntry->mpEffect->forceKill();
                    }
                } while (--i >= 0);
            }

            pObj->mFlags |= 4;
            if ((pObj->mFlags & 8) != 0) {
                if (pObj->mpAnmObjs[1]->isFinished()) {
                    pObj->mUnk18 = 1;
                }
            } else if (--pObj->mIndex < 0) {
                pObj->mIndex = 0;
                pObj->mFlags |= 8;
                pObj->mpAnmObjs[1]->restart();
                pObj->mpAnmObjs[1]->mFrameCtrl.mPlayMode = 0;
            }
        } else {
            pObj->mFlags &= ~4;
        }
    } else {
        bool flag = (pObj->mFlags & 2) == 0 && (pObj->mFlags & 4) != 0;
        if (flag) {
            return;
        }

        if ((pObj->mFlags & 2) != 0) {
            pObj->mFlags &= ~6;
            RPSysLytAnmObj* pAnmObj = pObj->mpAnmObjs[0];
            pAnmObj->play((s16)(pAnmObj->getFrameMax() - 1.0f));
            pAnmObj->mFrameCtrl.mPlayMode = 1;
            pAnmObj->mFrameCtrl.mUpdateRate = -1.0f;
        } else if (pObj->mpAnmObjs[0]->isFinished()) {
            if ((pObj->mFlags & 4) == 0) {
                s32 i = pObj->mCount - 1;
                do {
                    pObj->mpEntries[i]->mpEffect->forceKill();
                } while (--i >= 0);
            }
            pObj->mFlags |= 4;
        } else {
            pObj->mFlags &= ~4;
        }
    }

    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnmObjs[0], pObj->mpPanes[0], true);
    RPSysLayout::bindAnmObjToPane(pObj->mpAnmObjs[1], pObj->mpPanes[1], true);
    RPSysLayout::bindAnmObjToPane(pObj->mpAnmObjs[pObj->mCount], pObj->mpPanes[4], true);
    pObj->mpAnmObjs[pObj->mCount]->restart();

    EGG::Vector2f cursorPos = RPSysCursorDrawMgr::instance()->getActiveCursorPos();
    fn_801F18FC(pObj, &cursorPos, 1);
    pObj->mpLayout->calc();

    u8 alpha = ((Unk80200600Pane*)pObj->mpPanes[0])->mGlbAlpha;
    s32 i = pObj->mCount - 1;
    do {
        Unk80200600Pane* pPane50 = pObj->mpPanes50[i];
        Unk80200600Entry* pEntry = pObj->mpEntries[i];
        nw4r::math::VEC3 pos(pPane50->mUnk90, pPane50->mUnkA0, pPane50->mUnkB0);
        nw4r::math::VEC3 pos2 = pos;

        if (sTVMode__Q23EGG6Screen == 1) {
            pos2.x *= (f32)sTVModeWidths__Q23EGG6Screen[0] /
                      (f32)sTVModeWidths__Q23EGG6Screen[1];
        }

        pEntry->mpPane->mTranslate.x = pos2.x;
        pEntry->mpPane->mTranslate.y = pos2.y;
        pEntry->mpPane->mTranslate.z = pos2.z;
        pEntry->mpPane->mAlpha = alpha;
        pEntry->mpLayout->calc();
    } while (--i >= 0);
}
