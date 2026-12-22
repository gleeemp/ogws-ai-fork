#include <Pack/RPSports/RPBoxScene.h>

extern "C" {
// Extern Functions

// Data left in the retail binary, not yet reproduced from source
extern char lbl_803C9890[];  // Delete helper of the object
extern const f32 lbl_804C53D8; // 0.0f
extern const f32 lbl_804C53E8; // 1.0f
extern const u16 lbl_804C53D4;
extern const u16 lbl_804C53D6;
extern f32 lbl_804BDC30;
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
 * @brief Deletes the sandbag state and optionally frees it
 *
 * @param pObj Object to delete
 * @param freeFlag Whether the object should be freed
 * @return Deleted object
 */
extern "C" void* fn_802F7170(Unk802F6CD8* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Resets the animation state of the sandbag
 *
 * @param pObj Sandbag state
 */
extern "C" void fn_802F7138(Unk802F6CD8* pObj) {
    pObj->ppDelete = (void**)lbl_803C9890;
    pObj->mRequest = -1;
    pObj->mPrevState = -1;
    pObj->mPrevRequest = -1;
    pObj->mState = -1;
    pObj->mGoalTimer = lbl_804C53D8;
    pObj->mTimer = lbl_804C53D8;
    pObj->mCounter = 0;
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

// TODO(fork): 96.39% registers: retail reloads mState at the switch and mFlags in case 0, with old/next in f1/f2 and deg/rem conversion slots swapped
extern "C" void fn_802F6E80(Unk802F6CD8* pObj) {
    pObj->mFlags &= ~0x4;
    pObj->mGoalTimer = pObj->mTimer;

    if (pObj->mRequest != -1) {
        if (pObj->mRequest != pObj->mState) {
            pObj->mPrevRequest = pObj->mState;
            pObj->mState = pObj->mRequest;
        }
        pObj->mRequest = -1;
    }

    if (pObj->mState != pObj->mPrevRequest) {
        pObj->mPrevState = pObj->mPrevRequest;
        pObj->mGoalTimer = 0.0f;
        pObj->mTimer = 0.0f;
        pObj->mCounter = 0;
    } else {
        pObj->mTimer += 1.0f;
    }

    s32 timer = (s32)pObj->mTimer;
    pObj->mPrevRequest = pObj->mState;

    switch (pObj->mState) {
    case 0: {
        if (timer == 0) {
            pObj->mHitCount = 0;
            pObj->mHitTimer = 0.0f;
            break;
        }
        if (!(pObj->mFlags & 0x1)) {
            break;
        }
        f32 old = pObj->mHitTimer;
        f32 next = old + lbl_804BDC30;
        s32 oldInt = (s32)old;
        s32 nextInt = (s32)next;
        pObj->mHitTimer = next;
        if (nextInt > oldInt) {
            s32 rem = (u16)nextInt % 360;
            u16 deg = (u16)nextInt;
            pObj->mFlags |= 0x4;
            pObj->mHitCount = rem;
            pObj->mHitTimer = next - (f32)deg + (f32)(u16)rem;
        }
        break;
    }
    case 1: {
        if (timer == 0) {
            u16 frames[2] = {lbl_804C53D4, lbl_804C53D6};
            pObj->mShakeTimer = 0.0f;
            pObj->mShakeStep = (pObj->mKind == 1) ? 0.2f : 1.0f;
            pObj->mShakeFrames = frames[pObj->mKind];
            break;
        }
        if (pObj->mKind == 0 && timer == 0xDC) {
            pObj->mShakeStep = 0.2f;
        }
        pObj->mShakeTimer += pObj->mShakeStep;
        if (pObj->mShakeTimer >= (f32)(pObj->mShakeFrames - 1)) {
            pObj->mShakeTimer = (f32)(pObj->mShakeFrames - 1);
            if (!(pObj->mFlags & 0x2)) {
                pObj->mRequest = 2;
            }
        }
        break;
    }
    case 2:
        pObj->mRequest = 0;
        break;
    }
}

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

/**
 * @brief Sandbag state, as seen by this unit
 *
 * Declared in RPBoxScene.h: the boxing scene owns one at 0xB0 and
 * RPBoxMainGame.cpp reads it too.
 */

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
