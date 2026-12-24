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
    f32 m228;          // at 0x228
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

//! Name entry: a flag byte followed by a 100-byte text buffer
struct Name101 {
    u8 flag;       // at 0x0
    char text[100]; // at 0x1
};

//! Animation state snapped back into the object when a fade ends
struct AnimState {
    f32 m00; // at 0x0
    f32 m04; // at 0x4
    f32 m08; // at 0x8
    f32 m0C; // at 0xC
    f32 m10; // at 0x10
    f32 m14; // at 0x14
    f32 m18; // at 0x18
    u8 m1C;  // at 0x1C
    u8 m1D;  // at 0x1D
};

// fabricated: frame state of the single-pane layout object, grouped like its copy
struct Unk801CB0D8State {
    nw4r::lyt::Size mSize;       // at 0x0
    nw4r::math::VEC2 mScale;     // at 0x8
    nw4r::math::VEC3 mTranslate; // at 0x10
    u8 m1C;                      // at 0x1C
    u8 m1D;                      // at 0x1D
};

//! Object with layout pointers used by the update helpers
struct Unk801CB0D8 {
    //! Gets the value at m234
    f32 GetM234() const {
        return m234;
    }

    u8 pad00[0x4];     // at 0x0
    void* m4;          // at 0x4
    s32 m8;            // at 0x8
    s32 mC;            // at 0xC
    s32 m10;           // at 0x10
    s32 m14;           // at 0x14
    s32 m18;           // at 0x18
    s32 m1C;           // at 0x1C
    Name101 mName0;    // at 0x20
    u8 pad85[0x3];     // at 0x85
    Unk801CB0D8State mState0; // at 0x88
    Name101 mName1;           // at 0xA8
    u8 pad10D[0x3];           // at 0x10D
    Unk801CB0D8State mState1; // at 0x110
    Name101 mName2;           // at 0x130
    Unk801CB0D8State mState2; // at 0x198
    void* m1B8[1];            // at 0x1B8
    u8 pad1BC[0x68];   // at 0x1BC
    f32 m224;          // at 0x224
    f32 m228;          // at 0x228
    f32 m22C;          // at 0x22C
    f32 m230;          // at 0x230
    f32 m234;          // at 0x234
    f32 m238;          // at 0x238
    f32 m23C;          // at 0x23C
    u8 m240;           // at 0x240
    u8 m241;           // at 0x241
    u8 pad242[0x2];    // at 0x242
    s32 m244;          // at 0x244
    s32 m248;          // at 0x248
    RPSysLayout* m24C; // at 0x24C
};

extern char lbl_80383948[];

// TODO(fork): 78% registers: case 3 else copy order and register schedule differ.
/**
 * @brief Computes the fade alpha for the current layout state
 *
 * @param pObj Unknown object
 */
extern "C" s32 fn_801C9E7C(Unk801CB0D8* pObj) {
    if (pObj->m18 == 1) {
        u32 alpha = 0xFF;
        if (pObj->m1C > 0) {
            f32 t = (f32)pObj->m1C;
            s32 absT = (s32)(t > 0.0f ? t : -t);
            s32 denom = 0;
            alpha = (s32)((f32)alpha * ((f32)absT / (f32)denom));
            pObj->m1C = pObj->m1C - 1;
        }
        return (s32)alpha;
    }

    if (pObj->m18 == 2) {
        u32 alpha = 0xFF;
        if (pObj->m1C > 0) {
            s32 denom = 0;
            alpha = (s32)((f32)alpha * ((f32)pObj->m1C / (f32)denom));
            pObj->m1C = pObj->m1C - 1;
        } else {
            pObj->m18 = 1;
            pObj->m14 = 1;
            pObj->mName0.flag = 0;
            strcpy(pObj->mName0.text, "?????");
            pObj->mName1.flag = 0;
            strcpy(pObj->mName1.text, "?????");
        }
        return (s32)alpha;
    }

    if (pObj->m18 == 3) {
        u32 alpha = 0xFF;
        if (pObj->m1C < 0) {
            s32 denom = 0;
            alpha = (s32)((f32)alpha * ((f32)pObj->m1C / (f32)denom));
            pObj->m1C = pObj->m1C + 1;
        } else {
            pObj->m18 = 1;
            pObj->m1C = 0;

            Name101 name = pObj->mName2;
            Unk801CB0D8State state = pObj->mState2;
            pObj->mName1.flag = name.flag;
            strcpy(pObj->mName1.text, name.text);
            pObj->mState1.mSize.width = state.mSize.width;
            pObj->mState1.mSize.height = state.mSize.height;
            pObj->mState1.mScale.x = state.mScale.x;
            pObj->mState1.mScale.y = state.mScale.y;
            pObj->mState1.mTranslate.x = state.mTranslate.x;
            pObj->mState1.mTranslate.y = state.mTranslate.y;
            pObj->mState1.mTranslate.z = state.mTranslate.z;
            pObj->mState1.m1C = state.m1C;
            pObj->mState1.m1D = state.m1D;
        }
        return (s32)alpha;
    }

    return 0xFF;
}

// TODO(fork): 94% registers: FPR allocation and one reused load differ.
/**
 * @brief Advances the layout animation state
 *
 * @param pObj Unknown object
 * @param value Window index
 */
extern "C" void fn_801CA18C(Unk801CB0D8* pObj, s32 value) {
    nw4r::math::VEC3 cur;
    f32 limit[2];
    nw4r::lyt::Size size;
    nw4r::math::VEC2 zero;

    s32 frame = pObj->m244 + 1;
    pObj->m244 = frame;

    if (frame < 0 || frame > pObj->m248) {
        pObj->m244 = 0;
    }

    s32 half = pObj->m248 / 2;
    frame = pObj->m244;
    if (frame > half) {
        frame = pObj->m248 - frame;
    }

    f32 frameF = (f32)frame;
    f32 halfF = (f32)half;

    if (pObj->m14 == 1) {
        static_cast<nw4r::lyt::Pane*>(pObj->m1B8[value])
            ->SetAlpha((u8)fn_801C9E7C(pObj));
    }

    pObj->m23C = -30.0f;

    cur.x = pObj->GetM234();
    cur.y = pObj->m238;
    cur.z = pObj->m23C;

    limit[0] = static_cast<nw4r::lyt::Pane*>(pObj->m1B8[value])
                   ->GetScale()
                   .x;
    limit[1] = static_cast<nw4r::lyt::Pane*>(pObj->m1B8[value])
                   ->GetScale()
                   .y;

    if (pObj->m240 == 0) {
        cur.x = pObj->m234 +
                (-(pObj->m224 / 2.0f * pObj->m22C) / limit[0]);
    } else if (pObj->m240 == 1) {
        zero.x = pObj->m234;
    } else {
        cur.x = pObj->m234 +
                ((pObj->m224 / 2.0f * pObj->m22C) / limit[0]);
    }

    if (pObj->m241 == 0) {
        cur.y = pObj->m238 +
                (-(pObj->m228 / 2.0f * pObj->m230) / limit[1]);
    } else if (pObj->m241 == 1) {
        zero.y = pObj->m238;
    } else {
        cur.y = pObj->m238 +
                ((pObj->m228 / 2.0f * pObj->m230) / limit[1]);
    }

    static_cast<nw4r::lyt::Pane*>(pObj->m1B8[value])->SetTranslate(cur);

    size = static_cast<nw4r::lyt::Pane*>(pObj->m1B8[value])->GetSize();
    size.width = (pObj->m224 * pObj->m22C) / limit[0];
    size.height = (pObj->m228 * pObj->m230) / limit[1];
    static_cast<nw4r::lyt::Pane*>(pObj->m1B8[value])->SetSize(size);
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

    pObj->m224 = lbl_804BF6D8.x;
    pObj->m228 = lbl_804BF6D8.y;
    pObj->m22C = lbl_804BF6E0.x;
    pObj->m230 = lbl_804BF6E0.y;
    pObj->m234 = lbl_804A4890.x;
    pObj->m238 = lbl_804A4890.y;
    pObj->m23C = lbl_804A4890.z;
    pObj->m244 = 0;
    pObj->m248 = 0x23;
    pObj->mC = 0;
    pObj->m14 = 1;
    pObj->mName0.flag = 0;
    strcpy(pObj->mName0.text, "?????");
    pObj->mName1.flag = 0;
    strcpy(pObj->mName1.text, "?????");

    nw4r::ut::Color color;
    color.Set(0xFF, 0xFF, 0xFF, 0xFF);

    pObj->m18 = 1;
    pObj->m1C = 0;

    reinterpret_cast<nw4r::lyt::Window*>(pObj->m1B8[0])->SetVtxColor(
        0, color);

    pObj->mName1.flag = 0;
    strcpy(pObj->mName1.text, "?????");
    pObj->mName0.flag = 0;
    strcpy(pObj->mName0.text, "?????");
    pObj->mName2.flag = 0;
    strcpy(pObj->mName2.text, "?????");
}
