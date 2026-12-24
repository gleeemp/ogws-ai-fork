#include <Pack/RPUtility.h>

#include <Pack/RPKernel.h>

#include <string.h>

nw4r::math::VEC2 lbl_804BF6D8;
nw4r::math::VEC2 lbl_804BF6E0;
nw4r::math::VEC3 lbl_804A4890;

/**
 * @brief Initializes the global vector defaults
 */
extern "C" void fn_801CB4C0() {
    lbl_804BF6D8.x = 1000.0f;
    lbl_804BF6D8.y = 1000.0f;
    lbl_804BF6E0.x = 1.0f;
    lbl_804BF6E0.y = 1.0f;
    lbl_804A4890.x = 100.0f;
    lbl_804A4890.y = 100.0f;
    lbl_804A4890.z = 0.0f;
}

/**
 * @brief Object operated on by this unit
 */
struct Unk801C9E7C {
    u8 pad00[0x8]; // at 0x0
    u32 unk8;      // at 0x8
};

/**
 * @brief Stores the specified flag in the object
 *
 * @param pObj Unknown object
 * @param flag Value to store
 */
extern "C" void fn_801CB0B8(Unk801C9E7C* pObj, u32 flag) {
    if (flag == 1) {
        pObj->unk8 = 1;
    } else {
        pObj->unk8 = 0;
    }
}

extern "C" void fn_801C4074(void* pObj);
extern char lbl_803C1B68[];

//! Layout-animation object with four float pairs
struct Unk801CB3B8 {
    void* mpVTable;    // at 0x0
    u8 pad04[0x84];    // at 0x4
    f32 m88;           // at 0x88
    f32 m8C;           // at 0x8C
    u8 pad90[0x80];    // at 0x90
    f32 m110;          // at 0x110
    f32 m114;          // at 0x114
    u8 pad118[0x80];   // at 0x118
    f32 m198;          // at 0x198
    f32 m19C;          // at 0x19C
    u8 pad1A0[0x84];   // at 0x1A0
    f32 m224;          // at 0x224
    f32 m228;          // at 0x228;
};

/**
 * @brief Constructs the layout-animation object
 *
 * @param pObj Object to construct
 */
extern "C" Unk801CB3B8* fn_801CB3B8(Unk801CB3B8* pObj) {
    fn_801C4074(pObj);
    pObj->mpVTable = lbl_803C1B68;
    pObj->m88 = 0.0f;
    pObj->m8C = 0.0f;
    pObj->m110 = 0.0f;
    pObj->m114 = 0.0f;
    pObj->m198 = 0.0f;
    pObj->m19C = 0.0f;
    pObj->m224 = 0.0f;
    pObj->m228 = 0.0f;
    return pObj;
}

//! Snapshot of one layout cursor target
struct Unk801CA3DCTarget {
    Unk801CA3DCTarget() : mSize(0.0f, 0.0f) {}

    bool mValid;                  // at 0x0
    char mName[100];              // at 0x1
    nw4r::lyt::Size mSize;        // at 0x68
    nw4r::math::VEC2 mScale;      // at 0x70
    nw4r::math::VEC3 mTrans;      // at 0x78
    u8 mBasePosH;                 // at 0x84
    u8 mBasePosV;                 // at 0x85
};

//! Object with layout pointers used by the update helpers
struct Unk801CB0D8 {
    u8 pad00[0x4];            // at 0x0
    void* m4;                 // at 0x4
    s32 m8;                   // at 0x8
    s32 mC;                   // at 0xC
    s32 m10;                  // at 0x10
    s32 m14;                  // at 0x14
    s32 m18;                  // at 0x18
    s32 m1C;                  // at 0x1C
    Unk801CA3DCTarget mTarget;      // at 0x20
    Unk801CA3DCTarget mPrevTarget;  // at 0xA8
    Unk801CA3DCTarget mNextTarget;  // at 0x130
    void* m1B8[1];                  // at 0x1B8
    Unk801CA3DCTarget mDrawTarget;  // at 0x1BC
    s32 m244;                       // at 0x244
    s32 m248;                       // at 0x248
    RPSysLayout* m24C;              // at 0x24C
};

extern char lbl_80383948[];

/**
 * @brief Absolute value of a float timer
 *
 * @param timer Timer value
 * @return Absolute value
 */
static inline f32 AbsTimer(f32 timer) {
    if (timer > 0.0f) {
        return timer;
    }
    return -timer;
}

/**
 * @brief Clears a target snapshot
 *
 * @param rTarget Target to clear
 */
static inline void ClearTarget(Unk801CA3DCTarget& rTarget) {
    rTarget.mValid = false;
    strcpy(rTarget.mName, "?????");
}

/**
 * @brief Copies one target into another
 *
 * @param rDst Destination target
 * @param src Source target
 */
static inline void CopyTarget(Unk801CA3DCTarget& rDst,
                              Unk801CA3DCTarget src) {
    rDst.mValid = src.mValid;
    strcpy(rDst.mName, src.mName);
    rDst.mSize = src.mSize;
    rDst.mScale = src.mScale;
    rDst.mTrans = src.mTrans;
    rDst.mBasePosH = src.mBasePosH;
    rDst.mBasePosV = src.mBasePosV;
}

/**
 * @brief Computes the fade alpha for the current layout state
 *
 * @param pObj Unknown object
 */
extern "C" s32 fn_801C9E7C(Unk801CB0D8* pObj) {
    if (pObj->m18 == 1) {
        s32 alpha = 255;
        if (pObj->m1C > 0) {
            s32 duration = 0;
            alpha = (f32)(u32)alpha *
                    ((f32)(s32)AbsTimer((f32)pObj->m1C) / (f32)duration);
            --pObj->m1C;
        }
        return alpha;
    } else if (pObj->m18 == 2) {
        s32 alpha = 255;
        if (pObj->m1C > 0) {
            s32 duration = 0;
            alpha = (f32)(u32)alpha * ((f32)pObj->m1C / (f32)duration);
            --pObj->m1C;
        } else {
            pObj->m18 = 1;
            pObj->m14 = 1;
            ClearTarget(pObj->mTarget);
            ClearTarget(pObj->mPrevTarget);
        }
        return alpha;
    } else if (pObj->m18 == 3) {
        s32 alpha = 255;
        if (pObj->m1C < 0) {
            s32 duration = 0;
            alpha = (f32)(u32)alpha * ((f32)pObj->m1C / (f32)duration);
            ++pObj->m1C;
        } else {
            pObj->m18 = 1;
            pObj->m1C = 0;
            CopyTarget(pObj->mPrevTarget, pObj->mNextTarget);
        }
        return alpha;
    }
    return 255;
}

/**
 * @brief Advances the layout animation state
 *
 * @param pObj Unknown object
 * @param value Window index
 */
extern "C" void fn_801CA18C(Unk801CB0D8* pObj, s32 value) {
    nw4r::math::VEC2 scale;
    nw4r::lyt::Size size(0.0f, 0.0f);
    if (++pObj->m244 < 0 || pObj->m244 > pObj->m248) {
        pObj->m244 = 0;
    }
    s32 frame = pObj->m244;
    s32 half = pObj->m248 / 2;
    if (frame > half) {
        frame = pObj->m248 - frame;
    }
    f32 progress = (f32)frame / (f32)half;
    if (pObj->m14 == 1) {
        static_cast<nw4r::lyt::Pane*>(pObj->m1B8[value])->SetAlpha(
            fn_801C9E7C(pObj));
    }
    Unk801CA3DCTarget& rDraw = pObj->mDrawTarget;
    rDraw.mTrans.z = -30.0f;
    nw4r::math::VEC3 trans(&rDraw.mTrans.x);
    const nw4r::math::VEC2& rScale =
        static_cast<nw4r::lyt::Pane*>(pObj->m1B8[value])->GetScale();
    scale.x = rScale.x;
    scale.y = rScale.y;
    nw4r::math::VEC2 center;
    if (rDraw.mBasePosH == 0) {
        trans.x = rDraw.mTrans.x +
                  -(rDraw.mSize.width / 2.0f * rDraw.mScale.x) / scale.x;
    } else if (rDraw.mBasePosH == 1) {
        center.x = rDraw.mTrans.x;
    } else {
        trans.x = rDraw.mTrans.x +
                  (rDraw.mSize.width / 2.0f * rDraw.mScale.x) / scale.x;
    }
    if (rDraw.mBasePosV == 0) {
        trans.y = rDraw.mTrans.y +
                  -(rDraw.mSize.height / 2.0f * rDraw.mScale.y) / scale.y;
    } else if (rDraw.mBasePosV == 1) {
        center.y = rDraw.mTrans.y;
    } else {
        trans.y = rDraw.mTrans.y +
                  (rDraw.mSize.height / 2.0f * rDraw.mScale.y) / scale.y;
    }
    static_cast<nw4r::lyt::Pane*>(pObj->m1B8[value])->SetTranslate(trans);
    size = static_cast<nw4r::lyt::Pane*>(pObj->m1B8[value])->GetSize();
    size.width = rDraw.mSize.width * rDraw.mScale.x / scale.x;
    size.height = rDraw.mSize.height * rDraw.mScale.y / scale.y;
    static_cast<nw4r::lyt::Pane*>(pObj->m1B8[value])->SetSize(size);
}

//! Layout cursor with one window pane
struct Unk801CA3DC {
    u8 pad00[0x8];                    // at 0x0
    s32 m8;                           // at 0x8
    s32 mC;                           // at 0xC
    s32 m10;                          // at 0x10
    s32 m14;                          // at 0x14
    s32 m18;                          // at 0x18
    s32 m1C;                          // at 0x1C
    Unk801CA3DCTarget mTarget;        // at 0x20
    Unk801CA3DCTarget mPrevTarget;    // at 0xA8
    Unk801CA3DCTarget mNextTarget;    // at 0x130
    nw4r::lyt::Pane* mpWindow;        // at 0x1B8
    Unk801CA3DCTarget mDrawTarget;    // at 0x1BC
    s32 m244;                         // at 0x244
    s32 m248;                         // at 0x248
    RPSysLayout* m24C;                // at 0x24C
};

/**
 * @brief Tests whether the cursor's window pane is missing
 *
 * @param pObj Cursor
 * @return Whether the pane is missing
 */
static inline bool IsWindowUnavailable(Unk801CA3DC* pObj) {
    nw4r::lyt::Pane** ppPanes = &pObj->mpWindow;
    for (s32 i = 0; i < 1; i++) {
        if (ppPanes[i] == NULL) {
            return true;
        }
    }
    return false;
}

/**
 * @brief Writes the layout-animation fields of a target
 *
 * @param rTarget Target to update
 * @param mtx Global matrix to take scale and translation from
 * @param width Pane width
 * @param height Pane height
 */
static inline void SetTargetLayout(Unk801CA3DCTarget& rTarget,
                                   nw4r::math::MTX34 mtx, f32 width,
                                   f32 height) {
    rTarget.mSize.width = width;
    rTarget.mSize.height = height;
    rTarget.mTrans.x = mtx._03;
    rTarget.mTrans.y = mtx._13;
    rTarget.mScale.x = mtx._00;
    rTarget.mScale.y = mtx._11;
}

/**
 * @brief Fills a target from a pane
 *
 * @param rTarget Target to fill
 * @param pPane Source pane
 */
static inline void SetTargetInfo(Unk801CA3DCTarget& rTarget,
                                 nw4r::lyt::Pane* pPane) {
    rTarget.mValid = true;
    strcpy(rTarget.mName, pPane->GetName());
    s32 baseH = pPane->GetBasePositionH();
    s32 baseV = pPane->GetBasePositionV();
    f32 width = pPane->GetSize().width;
    f32 height = pPane->GetSize().height;
    SetTargetLayout(rTarget, pPane->GetGlobalMtx(), width, height);
    rTarget.mBasePosH = baseH;
    rTarget.mBasePosV = baseV;
}

/**
 * @brief Copies a target
 *
 * @param rTarget Target to copy
 * @return Copy of the target
 */
static inline Unk801CA3DCTarget GetTarget(const Unk801CA3DCTarget& rTarget) {
    Unk801CA3DCTarget target = rTarget;
    return target;
}

/**
 * @brief Tests whether a pane has the specified name
 *
 * @param pPane Pane to test
 * @param pName Name to compare with
 * @return Whether the names are equal
 */
static inline bool SameTarget(nw4r::lyt::Pane* pPane, const char* pName) {
    Unk801CA3DCTarget paneTarget;
    SetTargetInfo(paneTarget, pPane);
    return strcmp(pPane->GetName(), pName) == 0;
}

/**
 * @brief Tests whether a target is valid
 *
 * @param rTarget Target to test
 * @return Whether the target is valid
 */
static inline bool IsValidTarget(const Unk801CA3DCTarget& rTarget) {
    Unk801CA3DCTarget target = rTarget;
    return target.mValid;
}

// TODO(fork): 91.01% scheduling: only the inlined SetTargetInfo load order differs
// (the pane size loads follow the matrix copy instead of interleaving with it).
/**
 * @brief Applies one animation frame of the data to the layout state
 *
 * @param pObj Layout state object
 * @param pPane Target pane
 */
extern "C" void fn_801CA3DC(Unk801CA3DC* pObj, nw4r::lyt::Pane* pPane) {
    if (IsWindowUnavailable(pObj)) {
        return;
    }
    // Two unused targets: their constructors are the four hoisted 0.0f stores
    Unk801CA3DCTarget t0;
    Unk801CA3DCTarget t1;
    if (pObj->m8 == 1 || pObj->m18 == 2) {
        if (pObj->m14 == 1) {
            if (GetTarget(pObj->mPrevTarget).mValid && pObj->m18 == 2) {
                SetTargetInfo(pObj->mNextTarget, pPane);
                CopyTarget(pObj->mDrawTarget, pObj->mPrevTarget);
                return;
            }
            if (GetTarget(pObj->mPrevTarget).mValid &&
                !SameTarget(pPane, pObj->mPrevTarget.mName)) {
                pObj->m1C = 0;
                CopyTarget(pObj->mTarget, pObj->mPrevTarget);
                SetTargetInfo(pObj->mPrevTarget, pPane);
                CopyTarget(pObj->mDrawTarget, pObj->mTarget);
                pObj->m18 = 1;
                return;
            }
            if (pObj->m18 == 1) {
                SetTargetInfo(pObj->mPrevTarget, pPane);
                if (pObj->m1C > 0 && IsValidTarget(pObj->mTarget)) {
                    pObj->mDrawTarget = pObj->mTarget;
                    return;
                }
                pObj->mDrawTarget = pObj->mPrevTarget;
                return;
            }
            if (GetTarget(pObj->mPrevTarget).mValid && pObj->m18 == 3) {
                SetTargetInfo(pObj->mDrawTarget, pPane);
                SetTargetInfo(pObj->mPrevTarget, pPane);
                SetTargetInfo(pObj->mNextTarget, pPane);
                return;
            }
        }
        SetTargetInfo(pObj->mDrawTarget, pPane);
    }
}

/**
 * @brief Draws the layout when the scene is in a drawable state
 *
 * @param pObj Unknown object
 */
static u32 IsHidden(Unk801CB0D8* pObj) {
    for (int i = 0; i < 1; i++) {
        if (pObj->m1B8[i] == 0) {
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_801CB0D8(Unk801CB0D8* pObj) {
    if (IsHidden(pObj)) {
        return;
    }
    if (pObj->m8 == 1 || pObj->m18 == 2) {
        pObj->m24C->draw();
    }
}

/**
 * @brief Advances the layout state machine and recalculates the layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801CB11C(Unk801CB0D8* pObj) {
    if (IsHidden(pObj)) {
        return;
    }

    if (pObj->m14 == 1) {
        if (pObj->mC == 1 && pObj->m8 == 0) {
            pObj->m18 = 2;
            pObj->m1C = 0;
        } else if (pObj->m8 == 1 && pObj->mC == 0) {
            pObj->m18 = 3;
            pObj->m1C = 0;
        }
    }

    if (pObj->m8 == 1 || (u32)(pObj->m18 - 2) <= 1) {
        fn_801CA18C(pObj, pObj->m10);
    }

    pObj->m24C->calc();
    pObj->mC = pObj->m8;
}

//! Layout pane wrapper (only the flags byte is used here)
struct RPUtlLytPane {
    u8 pad[0xB7];
    u8 mFlags; // at 0xB7
};

extern "C" void fn_801C4034(void* pAccessor, const char* pName,
                           void* pResource);
extern char lbl_80383948[];

/**
 * @brief Creates the layout and binds the window and pane
 *
 * @param pObj Unknown object
 * @param pAccessor Layout resource accessor
 */
extern "C" void fn_801CB418(Unk801CB0D8* pObj, void* pAccessor) {
    fn_801C4034(pAccessor, "cCursorCircle.arc", pObj->m4);
    pObj->m24C = RPSysLayout::create(
        NULL, reinterpret_cast<RPSysLytResAccessor*>(pObj->m4),
        "cCursorCircle_00.brlyt");
    pObj->m1B8[0] = pObj->m24C->findWindow("W_cursor_00");

    if (!IsHidden(pObj)) {
        RPUtlLytPane* pPane =
            reinterpret_cast<RPUtlLytPane*>(pObj->m24C->findPane("N_cursor_00"));
        pPane->mFlags = (pPane->mFlags & 0xFB) | 4;
    }
}

/**
 * @brief Resets the layout animation object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801CB1F8(Unk801CB0D8* pObj) {
    if (IsHidden(pObj)) {
        return;
    }

    pObj->m8 = 0;

    if (!IsHidden(pObj)) {
        pObj->m10 = 0;

        RPUtlLytPane* pPane =
            reinterpret_cast<RPUtlLytPane*>(pObj->m1B8[0]);
        pPane->mFlags &= 0xFE;

        pPane = reinterpret_cast<RPUtlLytPane*>(pObj->m1B8[pObj->m10]);
        pPane->mFlags = (pPane->mFlags & 0xFE) | 1;
    }

    pObj->mDrawTarget.mSize.width = lbl_804BF6D8.x;
    pObj->mDrawTarget.mSize.height = lbl_804BF6D8.y;
    pObj->mDrawTarget.mScale.x = lbl_804BF6E0.x;
    pObj->mDrawTarget.mScale.y = lbl_804BF6E0.y;
    pObj->mDrawTarget.mTrans.x = lbl_804A4890.x;
    pObj->mDrawTarget.mTrans.y = lbl_804A4890.y;
    pObj->mDrawTarget.mTrans.z = lbl_804A4890.z;
    pObj->m244 = 0;
    pObj->m248 = 0x23;
    pObj->mC = 0;
    pObj->m14 = 1;
    pObj->mTarget.mValid = false;
    strcpy(pObj->mTarget.mName, "?????");
    pObj->mPrevTarget.mValid = false;
    strcpy(pObj->mPrevTarget.mName, "?????");

    nw4r::ut::Color color;
    color.Set(0xFF, 0xFF, 0xFF, 0xFF);

    pObj->m18 = 1;
    pObj->m1C = 0;

    reinterpret_cast<nw4r::lyt::Window*>(pObj->m1B8[0])->SetVtxColor(
        0, color);

    pObj->mPrevTarget.mValid = false;
    strcpy(pObj->mPrevTarget.mName, "?????");
    pObj->mTarget.mValid = false;
    strcpy(pObj->mTarget.mName, "?????");
    pObj->mNextTarget.mValid = false;
    strcpy(pObj->mNextTarget.mName, "?????");
}
