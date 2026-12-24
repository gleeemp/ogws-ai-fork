#include <Pack/RPUtility.h>

#include <Pack/RPKernel.h>
#include <Pack/RPUtility/RPUtlLytFrameCursor.h>
#include <Pack/RPSystem.h>

#include <string.h>

// Declarations of data defined in this unit
extern nw4r::math::VEC2 lbl_804BF6C8;
extern nw4r::math::VEC2 lbl_804BF6D0;
extern nw4r::math::VEC3 lbl_804A4880;

// Declarations of data defined in other units
extern char lbl_80383830[];
extern const char* lbl_803C1B18[];

// Declarations of functions defined in other units
extern "C" void fn_801C4034(EGG::Archive* pArchive, const char* pName,
                           RPSysLytResAccessor* pAccessor);
extern "C" s32 fn_801C8430(RPUtlLytFrameCursor* pCursor);

// Declarations of functions defined in this unit
extern "C" void fn_801C8744(RPUtlLytFrameCursor* pCursor, u32 index);

/**
 * @brief Tests whether the cursor is in its initial state
 */
extern "C" int fn_801C9764(RPUtlLytFrameCursor* pCursor) {
    return pCursor->mState == 1;
}

/**
 * @brief Highlights one pane and clears the highlight of the others
 *
 * @param pCursor Cursor
 * @param index Pane index
 */
extern "C" void fn_801C970C(RPUtlLytFrameCursor* pCursor, u32 index) {
    pCursor->mIndex = index;

    for (int i = 0; i < 3; i++) {
        pCursor->mpPanes[i]->SetVisible(false);
    }

    pCursor->mpPanes[pCursor->mIndex]->SetVisible(true);
}

/**
 * @brief Tests whether any pane is missing
 *
 * @param pCursor Cursor
 * @return Whether any pane is missing
 */
static u32 isPanesNull(RPUtlLytFrameCursor* pCursor) {
    for (int i = 0; i < 3; i++) {
        if (pCursor->mpPanes[i] == NULL) {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Sets the cursor state if all panes are bound
 *
 * @param pCursor Cursor
 * @param mode Requested state
 */
extern "C" void fn_801C9778(RPUtlLytFrameCursor* pCursor, u32 mode) {
    if (isPanesNull(pCursor)) {
        return;
    }

    if (mode == 1) {
        pCursor->mState = 1;
    } else {
        pCursor->mState = 0;
    }
}

/**
 * @brief Draws the layout when the cursor is ready
 */
void RPUtlLytFrameCursor::draw() {
    if (isPanesNull(this)) {
        return;
    }

    if (mState == 1 || mSubState == 2) {
        mpLayout->draw();
    }
}

/**
 * @brief Advances the cursor state machine and recalculates the layout
 */

void RPUtlLytFrameCursor::calc() {
    if (isPanesNull(this)) {
        return;
    }

    if (mMode == 1) {
        if (mPrevState == 1 && mState == 0) {
            mSubState = 2;
            mTimer = 60;
        } else if (mState == 1 && mPrevState == 0) {
            mSubState = 3;
            mTimer = 0;
        }
    }

    if (mState == 1 || (u32)(mSubState - 2) <= 1) {
        fn_801C8744(this, mIndex);
    }

    mpLayout->calc();
    mPrevState = mState;
}

/**
 * @brief Resets the cursor animation state
 *
 * @param pCursor Cursor
 */
void RPUtlLytFrameCursor::reset() {
    if (isPanesNull(this)) {
        return;
    }

    if (!isPanesNull(this)) {
        mState = 0;
    }

    fn_801C970C(this, 0);

    mFrame.mState.mWidth = lbl_804BF6C8.x;
    mFrame.mState.mHeight = lbl_804BF6C8.y;
    mFrame.mState.mScale.x = lbl_804BF6D0.x;
    mFrame.mState.mScale.y = lbl_804BF6D0.y;
    mFrame.mState.mPos.x = lbl_804A4880.x;
    mFrame.mState.mPos.y = lbl_804A4880.y;
    mFrame.mState.mPos.z = lbl_804A4880.z;
    mUnk24C = 0;
    mUnk250 = 0x23;
    mPrevState = 0;
    mMode = 1;

    mAnims[0].mName.mFlag = 0;
    strcpy(mAnims[0].mName.mText, lbl_80383830 + 0xA8);

    mAnims[1].mName.mFlag = 0;
    strcpy(mAnims[1].mName.mText, lbl_80383830 + 0xA8);

    mSubState = 1;
    mTimer = 0;

    mAnims[1].mName.mFlag = 0;
    strcpy(mAnims[1].mName.mText, lbl_80383830 + 0xA8);
    mAnims[0].mName.mFlag = 0;
    strcpy(mAnims[0].mName.mText, lbl_80383830 + 0xA8);
    mAnims[2].mName.mFlag = 0;
    strcpy(mAnims[2].mName.mText, lbl_80383830 + 0xA8);
}

/**
 * @brief Creates the layout and binds the cursor panes
 *
 * @param pCursor Cursor
 * @param pArchive Layout archive to mount
 */
void RPUtlLytFrameCursor::create(EGG::Archive* pArchive) {
    if (RPSysProjectLocal::instance()->getPack() ==
        RPSysSceneCreator::EPackID_HealthPack) {
        fn_801C4034(pArchive, lbl_80383830 + 0xA9, mpAccessor);
    } else {
        fn_801C4034(pArchive, lbl_80383830 + 0xBE, mpAccessor);
    }

    mpLayout =
        RPSysLayout::create(NULL, mpAccessor, lbl_80383830 + 0xCD);
    mpPanes[0] = mpLayout->findPane(lbl_80383830 + 0xE1);
    mpPanes[1] = mpLayout->findPane(lbl_80383830 + 0xF1);
    mpPanes[2] = mpLayout->findPane(lbl_80383830 + 0x101);

    if (!isPanesNull(this)) {
        for (int i = 0; i < 3; i++) {
            mpPanes[i]->SetLocationAdjust(true);
        }
    }
}

/**
 * @brief Creates the layout in the specified heap and binds the cursor panes
 *
 * @param pCursor Cursor
 * @param pArchive Layout archive to mount
 * @param pHeap Heap to create the layout in
 */
extern "C" void fn_801C9B40(RPUtlLytFrameCursor* pCursor, EGG::Archive* pArchive,
                           EGG::Heap* pHeap) {
    if (RPSysProjectLocal::instance()->getPack() ==
        RPSysSceneCreator::EPackID_HealthPack) {
        fn_801C4034(pArchive, lbl_80383830 + 0xA9, pCursor->mpAccessor);
    } else {
        fn_801C4034(pArchive, lbl_80383830 + 0xBE, pCursor->mpAccessor);
    }

    pCursor->mpLayout = RPSysLayout::create(pHeap, pCursor->mpAccessor,
                                            lbl_80383830 + 0xCD);
    pCursor->mpPanes[0] = pCursor->mpLayout->findPane(lbl_80383830 + 0xE1);
    pCursor->mpPanes[1] = pCursor->mpLayout->findPane(lbl_80383830 + 0xF1);
    pCursor->mpPanes[2] = pCursor->mpLayout->findPane(lbl_80383830 + 0x101);

    if (!isPanesNull(pCursor)) {
        for (int i = 0; i < 3; i++) {
            pCursor->mpPanes[i]->SetLocationAdjust(true);
        }
    }
}

/**
 * @brief Constructor
 */
RPUtlLytFrameCursor::RPUtlLytFrameCursor() {
    mAnims[0].mState.mWidth = 0.0f;
    mAnims[0].mState.mHeight = 0.0f;
    mAnims[1].mState.mWidth = 0.0f;
    mAnims[1].mState.mHeight = 0.0f;
    mAnims[2].mState.mWidth = 0.0f;
    mAnims[2].mState.mHeight = 0.0f;
    mFrame.mState.mWidth = 0.0f;
    mFrame.mState.mHeight = 0.0f;
    mpPanes[0] = NULL;
    mpPanes[1] = NULL;
    mpPanes[2] = NULL;
}

nw4r::math::VEC2 lbl_804BF6C8;
nw4r::math::VEC2 lbl_804BF6D0;
nw4r::math::VEC3 lbl_804A4880;

/**
 * @brief Computes the cursor's position on screen, normalized to half the
 * screen size
 *
 * @param pOut Output position
 * @param pCursor Cursor
 */
extern "C" void fn_801C8330(nw4r::math::VEC2* pOut,
                           RPUtlLytFrameCursor* pCursor) {
    pOut->x = 0.0f;
    pOut->y = 0.0f;

    RPUtlLytAnim anim;
    anim.mName = pCursor->mAnims[1].mName;
    anim.mState = pCursor->mAnims[1].mState;

    if (anim.mName.mFlag != 0) {
        pOut->x = pCursor->mAnims[1].mState.mPos.x /
                  static_cast<f32>((u16)((u32)EGG::Screen::GetSizeXMax() >> 1));
        pOut->y = pCursor->mAnims[1].mState.mPos.y /
                  static_cast<f32>((u16)((u32)EGG::Screen::GetSizeYMax() >> 1));
    }
}

/**
 * @brief Initializes the cursor's global defaults
 */
extern "C" void fn_801C9E3C() {
    lbl_804BF6C8.x = 1000.0f;
    lbl_804BF6C8.y = 1000.0f;
    lbl_804BF6D0.x = 1.0f;
    lbl_804BF6D0.y = 1.0f;
    lbl_804A4880.x = 100.0f;
    lbl_804A4880.y = 100.0f;
    lbl_804A4880.z = 0.0f;
}

// TODO(fork): 95.70% scheduling: every block but the center matches; the
// center loads -2.0f from the pool where retail negates a 2.0f and reloads
// a second 2.0f for the outer multiply, and the mByte84 load is scheduled
// earlier.
/**
 * @brief Animates and lays out the four corner panes of one cursor group
 *
 * @param pCursor Cursor
 * @param index Cursor group (0 to 2)
 */
extern "C" void fn_801C8744(RPUtlLytFrameCursor* pCursor, u32 index) {
    pCursor->mUnk24C++;
    if (pCursor->mUnk24C < 0 || pCursor->mUnk24C > pCursor->mUnk250) {
        pCursor->mUnk24C = 0;
    }

    s32 half = pCursor->mUnk250 / 2;
    s32 cur = pCursor->mUnk24C;
    if (cur > half) {
        cur = pCursor->mUnk250 - cur;
    }

    f32 ratio = (f32)cur / (f32)half;
    f32 t = 2.0f * ratio;
    f32 center = -2.0f + t * 2.0f;

    f32 framePos[2];
    if (pCursor->mFrame.mState.mByte84 == 0) {
        framePos[0] = pCursor->mFrame.mState.mPos.x +
                      pCursor->mFrame.mState.mWidth / 2.0f *
                          pCursor->mFrame.mState.mScale.x;
    } else if (pCursor->mFrame.mState.mByte84 == 1) {
        framePos[0] = pCursor->mFrame.mState.mPos.x;
    } else {
        framePos[0] = pCursor->mFrame.mState.mPos.x +
                      -(pCursor->mFrame.mState.mWidth / 2.0f *
                        pCursor->mFrame.mState.mScale.x);
    }

    if (pCursor->mFrame.mState.mByte85 == 0) {
        framePos[1] = pCursor->mFrame.mState.mPos.y +
                      -(pCursor->mFrame.mState.mHeight / 2.0f *
                        pCursor->mFrame.mState.mScale.y);
    } else if (pCursor->mFrame.mState.mByte85 == 1) {
        framePos[1] = pCursor->mFrame.mState.mPos.y;
    } else {
        framePos[1] = pCursor->mFrame.mState.mPos.y +
                      pCursor->mFrame.mState.mHeight / 2.0f *
                          pCursor->mFrame.mState.mScale.y;
    }

    const char** ppName = lbl_803C1B18 + index * 4;
    for (int i = 0; i < 4; i++) {
        nw4r::lyt::Pane* pPane = pCursor->mpLayout->findPane(*ppName);

        if (pCursor->mMode == 1) {
            pPane->SetAlpha(fn_801C8430(pCursor));
        }

        nw4r::math::VEC3 pos;
        if (i % 2 == 0) {
            pos.x = framePos[0] + -(center + pCursor->mFrame.mState.mWidth /
                                                2.0f *
                                                pCursor->mFrame.mState.mScale.x);
        } else {
            pos.x = framePos[0] + (center + pCursor->mFrame.mState.mWidth /
                                              2.0f *
                                              pCursor->mFrame.mState.mScale.x);
        }

        if (i / 2 == 0) {
            pos.y = framePos[1] + (center + pCursor->mFrame.mState.mHeight /
                                              2.0f *
                                              pCursor->mFrame.mState.mScale.y);
        } else {
            pos.y = framePos[1] + -(center + pCursor->mFrame.mState.mHeight /
                                                2.0f *
                                                pCursor->mFrame.mState.mScale.y);
        }

        pos.z = 0.0f;
        pPane->SetTranslate(pos);

        ppName++;
    }
}

/**
 * @brief Copies the name part of an animation slot
 *
 * @param rDst Destination slot
 * @param rSrc Source slot
 */
static void copyName(RPUtlLytAnimName& rDst, const RPUtlLytAnimName& rSrc) {
    rDst.mFlag = rSrc.mFlag;
    strcpy(rDst.mText, rSrc.mText);
}

/**
 * @brief Copies the frame part of an animation slot
 *
 * @param rDst Destination slot
 * @param rSrc Source slot
 */
static void copyState(RPUtlLytAnimState& rDst, const RPUtlLytAnimState& rSrc) {
    rDst.mWidth = rSrc.mWidth;
    rDst.mHeight = rSrc.mHeight;
    rDst.mScale.x = rSrc.mScale.x;
    rDst.mScale.y = rSrc.mScale.y;
    rDst.mPos.x = rSrc.mPos.x;
    rDst.mPos.y = rSrc.mPos.y;
    rDst.mPos.z = rSrc.mPos.z;
    rDst.mByte84 = rSrc.mByte84;
    rDst.mByte85 = rSrc.mByte85;
}

/**
 * @brief Applies a layout bounding's size, transform and base position to an
 * animation slot
 *
 * @param rAnim Animation slot to update
 * @param pBounding Layout bounding
 */
static void setState(RPUtlLytAnimState& rState, RPSysLytBounding* pBounding) {
    nw4r::math::MTX34 mtx = pBounding->GetGlobalMtx();

    rState.mWidth = pBounding->GetSize().width;
    rState.mHeight = pBounding->GetSize().height;
    rState.mPos.x = mtx.m[0][3];
    rState.mPos.y = mtx.m[1][3];
    rState.mScale.x = mtx.m[0][0];
    rState.mScale.y = mtx.m[1][1];
    rState.mByte84 = pBounding->GetBasePositionH();
    rState.mByte85 = pBounding->GetBasePositionV();
}

// TODO(fork): 36.37% big: complete state machine rebuilt from the retail
// instruction stream and the sibling fn_801CA3DC; the per-branch animation
// copies and the register scheduling around the bounding reads still differ.
/**
 * @brief Applies one animation frame of a layout bounding to the cursor
 *
 * @param pCursor Cursor
 * @param pBounding Layout bounding supplying the frame
 */
extern "C" void fn_801C8A08(RPUtlLytFrameCursor* pCursor,
                           RPSysLytBounding* pBounding) {
    if (isPanesNull(pCursor)) {
        return;
    }

    if (pCursor->mState != 1 && pCursor->mSubState != 2) {
        return;
    }

    if (pCursor->mMode == 1) {
        {
            RPUtlLytAnim anim1;
            anim1.mName = pCursor->mAnims[1].mName;
            anim1.mState = pCursor->mAnims[1].mState;

            if (anim1.mName.mFlag != 0 && pCursor->mSubState == 2) {
                pCursor->mAnims[2].mName.mFlag = 1;
                strcpy(pCursor->mAnims[2].mName.mText, pBounding->GetName());
                setState(pCursor->mAnims[2].mState, pBounding);

                copyName(pCursor->mFrame.mName, anim1.mName);
                copyState(pCursor->mFrame.mState, anim1.mState);
                return;
            }
        }

        {
            RPUtlLytAnim anim2 = pCursor->mAnims[1];

            if (anim2.mName.mFlag != 0 &&
                strcmp(pBounding->GetName(), pCursor->mAnims[1].mName.mText) ==
                    0) {
                pCursor->mTimer = 0;

                pCursor->mAnims[0] = pCursor->mAnims[1];

                pCursor->mAnims[1].mName.mFlag = 1;
                strcpy(pCursor->mAnims[1].mName.mText, pBounding->GetName());
                setState(pCursor->mAnims[1].mState, pBounding);

                copyName(pCursor->mFrame.mName, pCursor->mAnims[0].mName);
                copyState(pCursor->mFrame.mState, pCursor->mAnims[0].mState);
                return;
            }
        }

        if (pCursor->mSubState == 1) {
            pCursor->mAnims[1].mName.mFlag = 1;
            strcpy(pCursor->mAnims[1].mName.mText, pBounding->GetName());
            setState(pCursor->mAnims[1].mState, pBounding);

            if (pCursor->mTimer > 0) {
                RPUtlLytAnim name = pCursor->mAnims[0];
                if (name.mName.mFlag != 0) {
                    copyName(pCursor->mFrame.mName, pCursor->mAnims[0].mName);
                    copyState(pCursor->mFrame.mState, pCursor->mAnims[0].mState);
                    return;
                }
            }

            copyName(pCursor->mFrame.mName, pCursor->mAnims[1].mName);
            copyState(pCursor->mFrame.mState, pCursor->mAnims[1].mState);
            return;
        }

        {
            RPUtlLytAnim name = pCursor->mAnims[1];

            if (name.mName.mFlag != 0 && pCursor->mSubState == 3) {
                pCursor->mFrame.mName.mFlag = 1;
                strcpy(pCursor->mFrame.mName.mText, pBounding->GetName());
                setState(pCursor->mFrame.mState, pBounding);

                pCursor->mAnims[1].mName.mFlag = 1;
                strcpy(pCursor->mAnims[1].mName.mText, pBounding->GetName());
                setState(pCursor->mAnims[1].mState, pBounding);

                pCursor->mAnims[2].mName.mFlag = 1;
                strcpy(pCursor->mAnims[2].mName.mText, pBounding->GetName());
                setState(pCursor->mAnims[2].mState, pBounding);
                return;
            }
        }
    }

    pCursor->mFrame.mName.mFlag = 1;
    strcpy(pCursor->mFrame.mName.mText, pBounding->GetName());
    setState(pCursor->mFrame.mState, pBounding);
}

// TODO(fork): 99.62% registers: case 1's alpha lands in r5 where retail
// uses r4, so the (mSubState - 1) divisor is computed from the register
// instead of folded to 0.
/**
 * @brief Steps the cursor animation state machine and returns the alpha of
 * the animated panes
 *
 * @param pCursor Cursor
 * @return Pane alpha
 */
extern "C" s32 fn_801C8430(RPUtlLytFrameCursor* pCursor) {
    if (pCursor->mSubState == 1) {
        u32 alpha = 0xFF;
        if (pCursor->mTimer > 0) {
            f32 t = (f32)pCursor->mTimer;
            alpha = (s32)((f32)alpha *
                          ((f32)(s32)(t > 0.0f ? t : -t) / (f32)(pCursor->mSubState - 1)));
            pCursor->mTimer--;
        }
        return alpha;
    }

    if (pCursor->mSubState == 2) {
        u32 alpha = 0xFF;
        if (pCursor->mTimer > 0) {
            s32 max = 0x3C;
            alpha = (s32)((f32)alpha * ((f32)pCursor->mTimer / (f32)max));
            pCursor->mTimer--;
        } else {
            pCursor->mSubState = 1;
            pCursor->mMode = 1;
            pCursor->mAnims[0].mName.mFlag = 0;
            strcpy(pCursor->mAnims[0].mName.mText, lbl_80383830 + 0xA8);
            pCursor->mAnims[1].mName.mFlag = 0;
            strcpy(pCursor->mAnims[1].mName.mText, lbl_80383830 + 0xA8);
        }
        return alpha;
    }

    if (pCursor->mSubState == 3) {
        u32 alpha = 0xFF;
        if (pCursor->mTimer < 0x78) {
            s32 max = 0x78;
            alpha = (s32)((f32)alpha * ((f32)pCursor->mTimer / (f32)max));
            pCursor->mTimer++;
        } else {
            pCursor->mSubState = 1;
            pCursor->mTimer = 0;

            RPUtlLytAnim anim;
            anim.mName = pCursor->mAnims[2].mName;
            anim.mState = pCursor->mAnims[2].mState;
            pCursor->mAnims[1].mName.mFlag = anim.mName.mFlag;
            strcpy(pCursor->mAnims[1].mName.mText, anim.mName.mText);
            pCursor->mAnims[1].mState.mWidth = anim.mState.mWidth;
            pCursor->mAnims[1].mState.mHeight = anim.mState.mHeight;
            pCursor->mAnims[1].mState.mScale.x = anim.mState.mScale.x;
            pCursor->mAnims[1].mState.mScale.y = anim.mState.mScale.y;
            pCursor->mAnims[1].mState.mPos.x = anim.mState.mPos.x;
            pCursor->mAnims[1].mState.mPos.y = anim.mState.mPos.y;
            pCursor->mAnims[1].mState.mPos.z = anim.mState.mPos.z;
            pCursor->mAnims[1].mState.mByte84 = anim.mState.mByte84;
            pCursor->mAnims[1].mState.mByte85 = anim.mState.mByte85;
        }
        return alpha;
    }

    return 0xFF;
}
