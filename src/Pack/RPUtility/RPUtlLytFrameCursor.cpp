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
extern char lbl_803C1B48[];

// Declarations of functions defined in other units
extern "C" void fn_801C4034(EGG::Archive* pArchive, const char* pName,
                           RPSysLytResAccessor* pAccessor);
extern "C" void fn_801C4074(RPUtlLytFrameCursor* pCursor);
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
extern "C" void fn_801C97E0(RPUtlLytFrameCursor* pCursor) {
    if (isPanesNull(pCursor)) {
        return;
    }

    if (pCursor->mState == 1 || pCursor->mSubState == 2) {
        pCursor->mpLayout->draw();
    }
}

/**
 * @brief Advances the cursor state machine and recalculates the layout
 */

extern "C" void fn_801C984C(RPUtlLytFrameCursor* pCursor) {
    if (isPanesNull(pCursor)) {
        return;
    }

    if (pCursor->mMode == 1) {
        if (pCursor->mPrevState == 1 && pCursor->mState == 0) {
            pCursor->mSubState = 2;
            pCursor->mTimer = 60;
        } else if (pCursor->mState == 1 && pCursor->mPrevState == 0) {
            pCursor->mSubState = 3;
            pCursor->mTimer = 0;
        }
    }

    if (pCursor->mState == 1 || (u32)(pCursor->mSubState - 2) <= 1) {
        fn_801C8744(pCursor, pCursor->mIndex);
    }

    pCursor->mpLayout->calc();
    pCursor->mPrevState = pCursor->mState;
}

/**
 * @brief Resets the cursor animation state
 *
 * @param pCursor Cursor
 */
extern "C" void fn_801C9950(RPUtlLytFrameCursor* pCursor) {
    if (isPanesNull(pCursor)) {
        return;
    }

    if (!isPanesNull(pCursor)) {
        pCursor->mState = 0;
    }

    fn_801C970C(pCursor, 0);

    pCursor->mFrame.mState.mWidth = lbl_804BF6C8.x;
    pCursor->mFrame.mState.mHeight = lbl_804BF6C8.y;
    pCursor->mFrame.mState.mScale.x = lbl_804BF6D0.x;
    pCursor->mFrame.mState.mScale.y = lbl_804BF6D0.y;
    pCursor->mFrame.mState.mPos.x = lbl_804A4880.x;
    pCursor->mFrame.mState.mPos.y = lbl_804A4880.y;
    pCursor->mFrame.mState.mPos.z = lbl_804A4880.z;
    pCursor->mUnk24C = 0;
    pCursor->mUnk250 = 0x23;
    pCursor->mPrevState = 0;
    pCursor->mMode = 1;

    pCursor->mAnims[0].mName.mFlag = 0;
    strcpy(pCursor->mAnims[0].mName.mText, lbl_80383830 + 0xA8);

    pCursor->mAnims[1].mName.mFlag = 0;
    strcpy(pCursor->mAnims[1].mName.mText, lbl_80383830 + 0xA8);

    pCursor->mSubState = 1;
    pCursor->mTimer = 0;

    pCursor->mAnims[1].mName.mFlag = 0;
    strcpy(pCursor->mAnims[1].mName.mText, lbl_80383830 + 0xA8);
    pCursor->mAnims[0].mName.mFlag = 0;
    strcpy(pCursor->mAnims[0].mName.mText, lbl_80383830 + 0xA8);
    pCursor->mAnims[2].mName.mFlag = 0;
    strcpy(pCursor->mAnims[2].mName.mText, lbl_80383830 + 0xA8);
}

/**
 * @brief Creates the layout and binds the cursor panes
 *
 * @param pCursor Cursor
 * @param pArchive Layout archive to mount
 */
extern "C" void fn_801C9CFC(RPUtlLytFrameCursor* pCursor,
                           EGG::Archive* pArchive) {
    if (RPSysProjectLocal::instance()->getPack() ==
        RPSysSceneCreator::EPackID_HealthPack) {
        fn_801C4034(pArchive, lbl_80383830 + 0xA9, pCursor->mpAccessor);
    } else {
        fn_801C4034(pArchive, lbl_80383830 + 0xBE, pCursor->mpAccessor);
    }

    pCursor->mpLayout =
        RPSysLayout::create(NULL, pCursor->mpAccessor, lbl_80383830 + 0xCD);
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
 * @brief Destroys the layout cursor
 *
 * @return Destroyed cursor
 */
extern "C" RPUtlLytFrameCursor* fn_801C9C8C(RPUtlLytFrameCursor* pCursor) {
    fn_801C4074(pCursor);

    pCursor->mAnims[0].mState.mWidth = 0.0f;
    pCursor->mpVTable = lbl_803C1B48;
    pCursor->mAnims[0].mState.mHeight = 0.0f;
    pCursor->mAnims[1].mState.mWidth = 0.0f;
    pCursor->mAnims[1].mState.mHeight = 0.0f;
    pCursor->mAnims[2].mState.mWidth = 0.0f;
    pCursor->mAnims[2].mState.mHeight = 0.0f;
    pCursor->mFrame.mState.mWidth = 0.0f;
    pCursor->mFrame.mState.mHeight = 0.0f;
    pCursor->mpPanes[0] = NULL;
    pCursor->mpPanes[1] = NULL;
    pCursor->mpPanes[2] = NULL;
    return pCursor;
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

// TODO(fork): 88.19% registers: the pane loop matches; the ratio/center
// conversion is scheduled differently (the base-position bytes load early)
// and the pane VEC3 stores add an frsp.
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
    f32 center = -2.0f + 2.0f * (2.0f * ratio);

    f32 pos[2];
    if (pCursor->mFrame.mState.mByte84 == 0) {
        pos[0] = pCursor->mFrame.mState.mPos.x +
                 pCursor->mFrame.mState.mWidth * 0.5f * pCursor->mFrame.mState.mScale.x;
    } else if (pCursor->mFrame.mState.mByte84 == 1) {
        pos[0] = pCursor->mFrame.mState.mPos.x;
    } else {
        pos[0] = pCursor->mFrame.mState.mPos.x +
                 -(pCursor->mFrame.mState.mWidth * 0.5f * pCursor->mFrame.mState.mScale.x);
    }

    if (pCursor->mFrame.mState.mByte85 == 0) {
        pos[1] = pCursor->mFrame.mState.mPos.y +
                 -(pCursor->mFrame.mState.mHeight * 0.5f * pCursor->mFrame.mState.mScale.y);
    } else if (pCursor->mFrame.mState.mByte85 == 1) {
        pos[1] = pCursor->mFrame.mState.mPos.y;
    } else {
        pos[1] = pCursor->mFrame.mState.mPos.y +
                 pCursor->mFrame.mState.mHeight * 0.5f * pCursor->mFrame.mState.mScale.y;
    }

    const char** ppName = lbl_803C1B18 + index * 4;
    for (int i = 0; i < 4; i++) {
        nw4r::lyt::Pane* pPane = pCursor->mpLayout->findPane(*ppName);

        if (pCursor->mMode == 1) {
            pPane->SetAlpha(fn_801C8430(pCursor));
        }

        f32 fx;
        if (i % 2 == 0) {
            fx = pos[0] + (center - pCursor->mFrame.mState.mWidth * 0.5f *
                                        pCursor->mFrame.mState.mScale.x);
        } else {
            fx = pos[0] + (center + pCursor->mFrame.mState.mWidth * 0.5f *
                                        pCursor->mFrame.mState.mScale.x);
        }

        f32 fy;
        if (i / 2 == 0) {
            fy = pos[1] + (center + pCursor->mFrame.mState.mHeight * 0.5f *
                                        pCursor->mFrame.mState.mScale.y);
        } else {
            fy = pos[1] + (center - pCursor->mFrame.mState.mHeight * 0.5f *
                                        pCursor->mFrame.mState.mScale.y);
        }

        nw4r::math::VEC3 pos;
        pos.x = fx;
        pos.y = fy;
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

// TODO(fork): 87.66% registers: the case bodies' arithmetic matches; the
// int-to-float conversion of the alpha multiplier and the scratch-double slot
// order still differ (retail converts 255 and the divisor before the product).
/**
 * @brief Steps the cursor animation state machine and returns the alpha of
 * the animated panes
 *
 * @param pCursor Cursor
 * @return Pane alpha
 */
extern "C" s32 fn_801C8430(RPUtlLytFrameCursor* pCursor) {
    if (pCursor->mSubState == 1) {
        s32 alpha = 0xFF;
        if (pCursor->mTimer > 0) {
            f32 t = (f32)pCursor->mTimer;
            alpha = (s32)((f32)0xFF *
                          ((f32)(s32)(t > 0.0f ? t : -t) / (f32)(pCursor->mSubState - 1)));
            pCursor->mTimer--;
        }
        return alpha;
    }

    if (pCursor->mSubState == 2) {
        s32 alpha = 0xFF;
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
        s32 alpha = 0xFF;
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
