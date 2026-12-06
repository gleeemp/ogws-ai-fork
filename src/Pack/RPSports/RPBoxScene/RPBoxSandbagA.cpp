#include <Pack/RPSports/RPBoxScene.h>

extern "C" {
// Extern Functions
void __dl__FPv(void* pBlock);

// Data left in the retail binary, not yet reproduced from source
extern char lbl_803C9890[];  // Delete helper of the object
extern const f32 lbl_804C53D8; // 0.0f
extern const f32 lbl_804C53E8; // 1.0f
}

/**
 * @brief Sandbag state, as seen by this unit
 */
struct Unk802F6CD8 {
    // total size: 0x3C
    u16 mFlags;         // offset 0x0, size 0x2
    s16 mHitCount;      // offset 0x2, size 0x2
    f32 mHitTimer;      // offset 0x4, size 0x4
    f32 mShakeTimer;    // offset 0x8, size 0x4
    f32 mShakeStep;     // offset 0xC, size 0x4
    s16 mShakeFrames;   // offset 0x10, size 0x2
    u8 pad_12[0x2];     // offset 0x12, size 0x2
    f32 mShakeOffset;   // offset 0x14, size 0x4
    u32 mKind;          // offset 0x18, size 0x4
    s32 mState;         // offset 0x1C, size 0x4
    s32 mRequest;       // offset 0x20, size 0x4
    s32 mPrevRequest;   // offset 0x24, size 0x4
    s32 mPrevState;     // offset 0x28, size 0x4
    f32 mTimer;         // offset 0x2C, size 0x4
    f32 mGoalTimer;     // offset 0x30, size 0x4
    s32 mCounter;       // offset 0x34, size 0x4
    void** ppDelete;    // offset 0x38, size 0x4
};

/**
 * @brief Prepares the sandbag state for the given kind
 *
 * @param pObj Sandbag state
 * @param kind Sandbag kind
 */
extern "C" void fn_802F6CD8(Unk802F6CD8* pObj, u32 kind) {
    pObj->mKind = kind;
    pObj->mPrevState = -1;
    pObj->mPrevRequest = -1;
    pObj->mGoalTimer = lbl_804C53D8;
    pObj->mTimer = lbl_804C53D8;
    pObj->mCounter = 0;
    pObj->mRequest = 1;
    pObj->mState = 1;
}

/**
 * @brief Resets the sandbag state
 *
 * @param pObj Sandbag state
 */
extern "C" void fn_802F70E8(Unk802F6CD8* pObj) {
    pObj->mPrevState = -1;
    pObj->mPrevRequest = -1;
    pObj->mGoalTimer = lbl_804C53D8;
    pObj->mTimer = lbl_804C53D8;
    pObj->mCounter = 0;
    pObj->mRequest = 0;
    pObj->mState = 0;
    pObj->mHitCount = 0;
    pObj->mHitTimer = lbl_804C53D8;
    pObj->mShakeTimer = lbl_804C53D8;
    pObj->mShakeFrames = 0;
    pObj->mShakeStep = lbl_804C53E8;
    pObj->mShakeOffset = lbl_804C53D8;
    pObj->mKind = 0;
    pObj->mFlags = 0;
}

/**
 * @brief Resets the animation state of the sandbag
 *
 * @param pObj Sandbag state
 */
extern "C" void fn_802F7138(Unk802F6CD8* pObj) {
    pObj->mRequest = -1;
    pObj->ppDelete = (void**)lbl_803C9890;
    pObj->mPrevState = -1;
    pObj->mPrevRequest = -1;
    pObj->mState = -1;
    pObj->mGoalTimer = lbl_804C53D8;
    pObj->mTimer = lbl_804C53D8;
    pObj->mCounter = 0;
}

/**
 * @brief Deletes the sandbag state and optionally frees it
 *
 * @param pObj Object to delete
 * @param freeFlag Whether the object should be freed
 * @return Deleted object
 */
extern "C" void* fn_802F7170(Unk802F6CD8* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

// Extern Functions
extern "C" void fn_802DA280(void* pObj, u16 value);
extern "C" void fn_802DA288(void* pObj, f32 value);
extern "C" void fn_802DFB30(void* pObj, u16 value);
extern "C" void fn_802DFA50(void* pObj, f32 value);

// Extern Data
extern "C" void* lbl_804BF958;
extern f32 lbl_804C53DC;

/**
 * @brief Object reached through lbl_804BF958
 */
struct Unk802F6D0CSub {
    u8 pad00[0xC]; // at 0x00
    u16 mFlags;    // at 0x0C
};

/**
 * @brief Object reached through lbl_804BF958
 */
struct Unk802F6D0CMid {
    u8 pad00[0x40C];            // at 0x00
    void* unk40C;               // at 0x40C
    u32 unk410;                 // at 0x410
    Unk802F6D0CSub* mSub[2];    // at 0x414
};

/**
 * @brief Object reached through lbl_804BF958
 */
struct Unk802F6D0CTop {
    u8 pad00[0x9C];         // at 0x00
    Unk802F6D0CMid* mMid;   // at 0x9C
};

/**
 * @brief Updates the sandbag state
 *
 * @param pObj Sandbag state
 */
extern "C" void fn_802F6D0C(Unk802F6CD8* pObj) {
    switch (pObj->mState) {
    case 0:
        if (pObj->mFlags & 0x4) {
            for (s32 i = 0; i < 2; i++) {
                Unk802F6D0CSub* pSub =
                    ((Unk802F6D0CTop*)lbl_804BF958)->mMid->mSub[(u8)i];
                if (pSub->mFlags & 0x1) {
                    fn_802DA280(pSub, (u16)pObj->mHitCount);
                }
            }
            fn_802DFB30(((Unk802F6D0CTop*)lbl_804BF958)->mMid->unk40C,
                        (u16)pObj->mHitCount);
        }
        break;
    case 1: {
        f32 v = (f32)(u16)pObj->mHitCount + pObj->mShakeTimer -
                (f32)(u16)pObj->mShakeFrames;
        while (v < 0.0f) {
            v += lbl_804C53DC;
        }
        while (v >= lbl_804C53DC) {
            v -= lbl_804C53DC;
        }
        pObj->mShakeOffset = v;
        for (s32 i = 0; i < 2; i++) {
            Unk802F6D0CSub* pSub =
                ((Unk802F6D0CTop*)lbl_804BF958)->mMid->mSub[(u8)i];
            if (pSub->mFlags & 0x1) {
                fn_802DA288(pSub, pObj->mShakeOffset);
            }
        }
        fn_802DFA50(((Unk802F6D0CTop*)lbl_804BF958)->mMid->unk40C,
                    pObj->mShakeOffset);
        break;
    }
    case 2:
    default:
        break;
    }
    pObj->mFlags &= 0xFFFC;
}
