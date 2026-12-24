// Behaviour-equivalent tier: the sandbag's per-frame state update, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene.h>

extern const u16 lbl_804C53D4;
extern const u16 lbl_804C53D6;
extern const f32 lbl_804C53D8;
extern const f32 lbl_804C53E8;
extern const f32 lbl_804C53EC;
extern f32 lbl_804BDC30;

/**
 * @brief Updates the sandbag's state machine and the animation driven by it
 *
 * The state update is spelled out rather than calling RPUtlStateBase::Calc: retail
 * reads the step values from the unit's constant pool, and the equivalent tier is
 * certified by behaviour, so the body has to read the same objects.
 *
 * @param pObj Sandbag state
 */
extern "C" void fn_802F6E80(Unk802F6CD8* pObj) {
    pObj->mFlags &= ~0x4;

    pObj->mState.mLastTimer = pObj->mState.mTimer;
    if (pObj->mState.mNextState != EUnk802F6CD8State_None) {
        if (pObj->mState.mNextState != pObj->mState.mState) {
            pObj->mState.mLastState = pObj->mState.mState;
            pObj->mState.mState = pObj->mState.mNextState;
        }
        pObj->mState.mNextState = EUnk802F6CD8State_None;
    }
    if (pObj->mState.mState != pObj->mState.mLastState) {
        pObj->mState.mPrevState = pObj->mState.mLastState;
        pObj->mState.mLastTimer = lbl_804C53D8;
        pObj->mState.mTimer = lbl_804C53D8;
        pObj->mState.mUnk18 = 0;
    } else {
        pObj->mState.mTimer += lbl_804C53E8;
    }
    pObj->mState.mLastState = pObj->mState.mState;

    s32 timer = (s32)pObj->mState.mTimer;

    switch (pObj->mState.mState) {
    case EUnk802F6CD8State_Idle: {
        if (timer == 0) {
            pObj->mHitCount = 0;
            pObj->mHitTimer = lbl_804C53D8;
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
            u16 deg = (u16)nextInt;
            s32 rem = deg % 360;
            pObj->mFlags |= 0x4;
            pObj->mHitCount = rem;
            pObj->mHitTimer = next - (f32)deg + (f32)(u16)rem;
        }
        break;
    }
    case EUnk802F6CD8State_Shake: {
        if (timer == 0) {
            u16 frames[2] = {lbl_804C53D4, lbl_804C53D6};
            pObj->mShakeTimer = lbl_804C53D8;
            pObj->mShakeStep = (pObj->mKind == 1) ? lbl_804C53EC : lbl_804C53E8;
            pObj->mShakeFrames = frames[pObj->mKind];
            break;
        }
        if (pObj->mKind == 0 && timer == 0xDC) {
            pObj->mShakeStep = lbl_804C53EC;
        }
        pObj->mShakeTimer += pObj->mShakeStep;
        if (pObj->mShakeTimer >= (f32)(pObj->mShakeFrames - 1)) {
            pObj->mShakeTimer = (f32)(pObj->mShakeFrames - 1);
            if (!(pObj->mFlags & 0x2)) {
                pObj->mState.mNextState = EUnk802F6CD8State_End;
            }
        }
        break;
    }
    case EUnk802F6CD8State_End:
        pObj->mState.mNextState = EUnk802F6CD8State_Idle;
        break;
    }
}
